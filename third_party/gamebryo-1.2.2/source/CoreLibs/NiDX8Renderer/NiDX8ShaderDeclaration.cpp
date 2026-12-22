// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited. 
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiPackerMacros.h"
#include "NiDX8ShaderDeclaration.h"
#include "NiRendererExtraData.h"
#include "NiVBChip.h"
#include "NiDX8VBManager.h"
#include "NiDX8RenderState.h"
#include "NiGeometryBufferData.h"
#include "NiDX8Renderer.h"

#include <NiGeometryData.h>
#include <NiMemManager.h>
#include <NiSkinInstance.h>

//---------------------------------------------------------------------------
NiD3DShaderDeclaration::ShaderRegisterEntry::ShaderRegisterEntry() :
    m_uiRegister(0xFFFFFFFF),
    m_uiPackingOffset(0),
    m_eInput(NiD3DShaderDeclaration::SHADERPARAM_INVALID), 
    m_eType(SPTYPE_NONE)
{ /* */ }
//---------------------------------------------------------------------------
NiDX8ShaderDeclaration* NiDX8ShaderDeclaration::Create(NiRenderer* pkRenderer,
    bool bFixedFunction, unsigned int uiMaxStreamEntryCount, 
    unsigned int uiStreamCount)
{
    assert(pkRenderer && NiIsKindOf(NiD3DRenderer, pkRenderer));

    // Check against max stream count for card
    if (uiStreamCount > ((NiD3DRenderer*)pkRenderer)->GetMaxStreams())
        return NULL;

    NiDX8ShaderDeclaration* pkShaderDeclaration = 
        new NiDX8ShaderDeclaration(bFixedFunction);

    if (pkShaderDeclaration)
    {
        if (pkShaderDeclaration->Initialize(pkRenderer, uiMaxStreamEntryCount, 
            uiStreamCount) == false)
        {
            delete pkShaderDeclaration;
            pkShaderDeclaration = 0;
        }
    }

    return pkShaderDeclaration;
}
//---------------------------------------------------------------------------
NiDX8ShaderDeclaration::NiDX8ShaderDeclaration(bool bFixedFunction) :
    NiD3DShaderDeclaration(),
    m_pdwDeclaration(0),
    m_bFixedFunction(bFixedFunction),
    m_dwHandle(0),
    m_dwFVF(0),
    m_pfConstantData(NULL),
    m_uiConstantStartRegister(0),
    m_uiConstantNumRegisters(0),
    m_bSoftwareVB(false)
{ /* */ }
//---------------------------------------------------------------------------
NiDX8ShaderDeclaration::~NiDX8ShaderDeclaration()
{
    if (m_pdwDeclaration)
        delete [] m_pdwDeclaration;
    m_pdwDeclaration = 0;

    delete[] m_pfConstantData;

    ReleaseShaderHandle();

    m_pkRenderer = 0;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::SetEntry(unsigned int uiEntry, 
    unsigned int uiRegister, ShaderParameter eInput, 
    ShaderParameterType eType, unsigned int uiStream)
{
    assert (m_pkStreamEntries);
    
    //  Check entry slot
    if (uiEntry >= m_uiMaxStreamEntryCount)
        return false;

    //  Check stream validity
    if (uiStream >= m_uiStreamCount)
        return false;

    //  Set it
    ShaderRegisterStream* pkStream;
    ShaderRegisterEntry* pkEntry;

    pkStream = &(m_pkStreamEntries[uiStream]);
    assert(pkStream);
    pkEntry = &(pkStream->m_pkEntries[uiEntry]);
    assert(pkEntry);

    if ((pkEntry->m_uiRegister != uiRegister) ||
        (pkEntry->m_eInput != eInput) ||
        (pkEntry->m_eType != eType))
    {
        pkEntry->m_uiRegister = uiRegister;
        pkEntry->m_eInput = eInput;
        pkEntry->m_eType = eType;
        //  Force blend weights to output float 3
        if (eInput == SHADERPARAM_NI_BLENDWEIGHT)
            pkEntry->m_eType = SPTYPE_FLOAT3;
        if (eInput == SHADERPARAM_NI_BLENDINDICES)
        {
#if defined(_XBOX)
            pkEntry->m_eType = SPTYPE_PBYTE4;
#else   //#if defined(_XBOX)
            pkEntry->m_eType = SPTYPE_UBYTE4;
#endif  //#if defined(_XBOX)
        }
        m_bModified = true;
        ReleaseShaderHandle();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::SetEntry(unsigned int uiStream, 
    unsigned int uiEntry, unsigned int uiRegister, ShaderParameter eInput, 
    ShaderParameterType eType, ShaderParameterUsage eUsage,
    unsigned int uiIndex, ShaderParameterTesselator eTess)
{
    return SetEntry(uiEntry, uiRegister, eInput, eType, uiStream);
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::RemoveEntry(unsigned int uiEntry, 
    unsigned int uiStream)
{
    assert (m_pkStreamEntries);
    
    //  Check entry slot
    if (uiEntry >= m_uiMaxStreamEntryCount)
        return false;

    //  Check stream validity
    if (uiStream >= m_uiStreamCount)
        return false;

    //  Set it
    ShaderRegisterStream* pkStream = &(m_pkStreamEntries[uiStream]);
    assert(pkStream);
    ShaderRegisterEntry* pkEntry = &(pkStream->m_pkEntries[uiEntry]);
    assert(pkEntry);

    //  Set it to invalid
    pkEntry->m_uiRegister = 0xFFFFFFFF;
    pkEntry->m_eInput = SHADERPARAM_INVALID;
    pkEntry->m_eType = SPTYPE_NONE;

    m_bModified = true;
    ReleaseShaderHandle();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::ClearAllEntries(unsigned int uiStream)
{
    assert (m_pkStreamEntries);
    
    //  Check stream validity
    if (uiStream >= m_uiStreamCount)
        return false;

    //  Set it
    ShaderRegisterEntry* pkEntry;

    ShaderRegisterStream* pkStream = &(m_pkStreamEntries[uiStream]);
    assert(pkStream);
    for (unsigned int ui = 0; ui < m_uiMaxStreamEntryCount; ui++)
    {
        pkEntry = &(pkStream->m_pkEntries[ui]);
        assert(pkEntry);
        //  Set it to invalid
        pkEntry->m_uiRegister = 0xFFFFFFFF;
        pkEntry->m_eInput = SHADERPARAM_INVALID;
        pkEntry->m_eType = SPTYPE_NONE;
    }

    m_bModified = true;
    ReleaseShaderHandle();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::SetConstantData(unsigned int uiStartRegister, 
    unsigned int uiNumRegisters, float* pfData)
{
    delete[] m_pfConstantData;
    if (uiNumRegisters)
    {
        m_pfConstantData = new float[uiNumRegisters * 4];
        memcpy(m_pfConstantData, pfData, 
            uiNumRegisters * 4 * sizeof(*pfData));
    }
    else
    {
        m_pfConstantData = NULL;
    }

    m_uiConstantStartRegister = uiStartRegister;
    m_uiConstantNumRegisters = uiNumRegisters;
    
    return true;
}
//---------------------------------------------------------------------------
DWORD NiDX8ShaderDeclaration::CreateVertexShader(DWORD* pdwFunction, 
    DWORD dwUsage)
{
    DWORD* pdwDeclaration = GetD3DDeclaration();
    if (!pdwDeclaration)
        return 0;

    if (!m_bFixedFunction && !pdwFunction)
        return 0;

    if (!pdwFunction && (m_dwHandle != 0) && !m_bModified)
        return m_dwHandle;

    if (!pdwFunction)
        ReleaseShaderHandle();

    DWORD dwHandle = 0;

    HRESULT eD3DRet = m_pkD3DDevice->CreateVertexShader(pdwDeclaration, 
        pdwFunction, &dwHandle, dwUsage);
    if (eD3DRet != 0)
        return 0;

    if (!pdwFunction)
        m_dwHandle = dwHandle;

    return m_dwHandle;
}
//---------------------------------------------------------------------------
unsigned int NiDX8ShaderDeclaration::GetVertexStride(unsigned int uiStream)
{
    if (uiStream >= m_uiStreamCount)
        return 0;

    // Force an update, if one is required
    GetD3DDeclaration();

    return m_pkStreamEntries[uiStream].m_uiStride;
}
//---------------------------------------------------------------------------
void NiDX8ShaderDeclaration::SetSoftwareVertexProcessing(bool bSoftwareVB)
{
    m_bSoftwareVB = bSoftwareVB;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::GetSoftwareVertexProcessing() const
{
    return m_bSoftwareVB;
}
//---------------------------------------------------------------------------
NiVBChip* NiDX8ShaderDeclaration::PackUntransformedVB(NiGeometryData* pkData,
    NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, 
    NiRendererExtraData* pkExtraData, unsigned short usDirtyFlags, 
    NiVBChip* pkOldVBChip, unsigned int uiStream, void* pvLockedBuff)
{
    unsigned short usVerts;

    // Need to handle partitions correctly!
    if (pkPartition)
        usVerts = pkPartition->m_usVertices;
    else
        usVerts = pkData->GetActiveVertexCount();

    // Return existing VB immediately if the object has no active vertices
    if (!usVerts)
        return pkOldVBChip;

    unsigned int uiVertexDecl = 0;
    NiD3DVertexDeclaration pkVertexDecl = (DWORD*)&uiVertexDecl;
    unsigned int uiStreamCount = 0;

    //  Determine the total size of the buffer needed
    bool bValid = GenerateVertexParameters(pkVertexDecl, uiStreamCount); 
    if (!bValid)
        return NULL;

    assert (uiStream < uiStreamCount);

    NiGeometryBufferData* pkBuffData = NULL;
    if (pkPartition)
        pkBuffData = pkPartition->m_pkBuffData;
    else
        pkBuffData = pkData->GetRendererData();

    pkBuffData->SetFVF(uiVertexDecl);
    pkBuffData->SetVertexStride(uiStream, 
        m_pkStreamEntries[uiStream].m_uiStride);

    if (m_pkRenderer->GetSWVertexCapable())
        pkBuffData->SetSoftwareVP(GetSoftwareVertexProcessing());

    // get a buffer of the right type and size and lock it
    NiVBChip* pkVBChip = NULL;
    bool bUnlock = true;

    if (pvLockedBuff)
    {
        // Already locked - chip must already exist
        pkVBChip = pkOldVBChip;
        bUnlock = false;

        assert (pkVBChip);
    }
    else
    {
        if (pkOldVBChip && pkOldVBChip->GetVB() && 
            pkData->GetConsistency() != NiGeometryData::VOLATILE)
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            // if the size or format has changed, or the buffer was optimized,
            // then skip the old VB
            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) && 
                (kVBDesc.Size >= (usVerts * GetVertexStride(uiStream))))
            {
               pkVBChip = pkOldVBChip;
            }
        }

        if (!pkVBChip)
        {
            // Since this is a shader declration, the assumption is that the
            // geometry will be rendered with a vertex shader. In this case,
            // the vertex buffer should be created with an FVF of 0, so we
            // will ensure this is the case. (This could not be the case if
            // the geometry is being repacked... The FVF would have been set
            // after the VB was originally packed.)
            pkBuffData->SetFVF(0);
            if (!m_pkVBManager->AllocateBufferSpace(pkBuffData, uiStream))
                return NULL;

            pkVBChip = pkBuffData->GetVBChip(uiStream);

            // New vertex buffer - we must repack all elements, even if the
            // upper level did not ask for it
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }

        pvLockedBuff = m_pkVBManager->LockVB(pkVBChip->GetVB(), 
            pkVBChip->GetOffset(), pkVBChip->GetSize(), 
            pkVBChip->GetLockFlags());

        assert (pkVBChip && pvLockedBuff);
    }

    // now, copy the values into the locked buffer
    unsigned int uiPackedSize = 0;

    // Check for software skinning
    bool bSoftwareDeform = (pkSkin != 0 && pkPartition == 0);
    NiPoint3* pkPos = NULL;
    NiPoint3* pkNorm = NULL;
    NiPoint3* pkBinorm = NULL;
    NiPoint3* pkTan = NULL;
    ShaderRegisterStream* pkStream = &(m_pkStreamEntries[uiStream]);
    if (pkStream)
    {
        if (!pkStream->m_bValid)
            assert(0);

        unsigned char* pucTmp;
        ShaderRegisterEntry* pkEntry;

        for (unsigned int uiEntry = 0; uiEntry < m_uiMaxStreamEntryCount; 
            uiEntry++)
        {
            pkEntry = &(pkStream->m_pkEntries[uiEntry]);
            assert(pkEntry);

            pucTmp = (unsigned char*)pvLockedBuff + pkEntry->m_uiPackingOffset;
            bool bPack = false;

            switch (pkEntry->m_eInput)
            {
            case SHADERPARAM_NI_POSITION:
                if ((usDirtyFlags & NiGeometryData::VERTEX_MASK) != 0)
                {
                    assert (pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkPos = (NiPoint3*)pucTmp;
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_NORMAL:
                if ((usDirtyFlags & NiGeometryData::NORMAL_MASK) != 0)
                {
                    assert (pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkNorm = (NiPoint3*)pucTmp;
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_BINORMAL:
                if ((usDirtyFlags & NiGeometryData::NORMAL_MASK) != 0)
                {
                    assert (pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkBinorm = (NiPoint3*)pucTmp;
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_TANGENT:
                if ((usDirtyFlags & NiGeometryData::NORMAL_MASK) != 0)
                {
                    assert (pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkTan = (NiPoint3*)pucTmp;
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_COLOR:
                if ((usDirtyFlags & NiGeometryData::COLOR_MASK) != 0)
                    bPack = true;
                break;
            case SHADERPARAM_NI_TEXCOORD0:
            case SHADERPARAM_NI_TEXCOORD1:
            case SHADERPARAM_NI_TEXCOORD2:
            case SHADERPARAM_NI_TEXCOORD3:
            case SHADERPARAM_NI_TEXCOORD4:
            case SHADERPARAM_NI_TEXCOORD5:
            case SHADERPARAM_NI_TEXCOORD6:
            case SHADERPARAM_NI_TEXCOORD7:
                if ((usDirtyFlags & NiGeometryData::TEXTURE_MASK) != 0)
                    bPack = true;
                break;
            case SHADERPARAM_INVALID:
                bPack = false;
                break;
            default:
                // Pack everything else
                bPack = true;
                break;
            }

            if (bPack)
            {
                uiPackedSize += PackEntry(usVerts, pkData, pkSkin, 
                    pkPartition, pkExtraData, pkEntry, pkStream->m_uiStride, 
                    pucTmp);
            }
            else
            {
                uiPackedSize += ms_auiTypeSizes[pkEntry->m_eType] * usVerts;
            }
        }
    }

    if (bSoftwareDeform)
    {
        assert ((pkBinorm == NULL) == (pkTan == NULL));
        // This assumes that only positions and NBT will be deformed.
        pkSkin->Deform(pkData, pkPos, pkNorm, pkBinorm, pkTan, 
            pkStream->m_uiStride);
    }

    if (uiPackedSize != pkVBChip->GetSize())
    {
        //  This is an error case?
    }

    // unlock the buffer and return it
    if (bUnlock)
    {
        if (m_pkVBManager->UnlockVB(pkVBChip->GetVB()) == false)
            return NULL;
    }

    if (m_bFixedFunction)
    {
        // Set the buffer data FVF to the 'calculated' FVF...
        // We do it here because if we do it earlier, the vertex buffer
        // will be created using it. This leads to D3D spewing debug messages
        // about a VB w/ an FVF being used in the programmable pipe.
        pkBuffData->SetFVF(m_dwFVF);
    }

    return pkVBChip;
}
//---------------------------------------------------------------------------
bool NiDX8ShaderDeclaration::GenerateVertexParameters(
    NiD3DVertexDeclaration& pkDeclaration, unsigned int& uiNumStreams)
{
    pkDeclaration = GetD3DDeclaration();
    uiNumStreams = m_uiStreamCount;

    // Is there a better way to validate?
    return (m_pkStreamEntries[0].m_uiStride != 0);
}
//---------------------------------------------------------------------------
NiD3DVertexDeclaration NiDX8ShaderDeclaration::GetD3DDeclaration()
{
    //  Do we need to fill it in?
    if (!m_bModified)
        return m_pdwDeclaration;

    //  Determine the needed size...
    m_dwFVF = 0;

    unsigned int uiDeclSize = 0;
    if (m_uiConstantNumRegisters)
        uiDeclSize = m_uiConstantNumRegisters * 4 + 1;

    //  Examine each stream...
    unsigned int uiStream;
    unsigned int uiEntry;
    ShaderRegisterStream* pkStream;
    ShaderRegisterEntry* pkEntry;
    for (uiStream = 0; uiStream < m_uiStreamCount; uiStream++)
    {
        pkStream = &(m_pkStreamEntries[uiStream]);
        if (pkStream)
        {
            pkStream->m_bValid = false;
            for (uiEntry = 0; uiEntry < m_uiMaxStreamEntryCount; uiEntry++)
            {
                pkEntry = &(pkStream->m_pkEntries[uiEntry]);

                if ((pkEntry->m_uiRegister != 0xFFFFFFFF) && 
                    (pkEntry->m_eInput != SHADERPARAM_INVALID) &&
                    (pkEntry->m_eType != SPTYPE_NONE))
                {
                    //  Each entry takes one 'slot' in the declaration
                    uiDeclSize++;
                    //  Valid!
                    pkStream->m_bValid = true;
                }
            }
            
            if (pkStream->m_bValid)
            {
                //  Each valid stream requires on entry to declare it
                uiDeclSize++;
            }
        }
    }

    //  Make sure we have some valid entries...
    if (uiDeclSize > 0)
    {
        //  The END() takes one 'slot'
        uiDeclSize++;
    }

    //  If we have one allocated, check the size...
    if (m_uiDeclSize < uiDeclSize)
    {
        delete [] m_pdwDeclaration;
        m_pdwDeclaration = 0;
    }

    //  Quick out...
    if (uiDeclSize == 0)
    {
        m_uiDeclSize = 0;
        return 0;
    }

    //  Do we need to allocate?
    if (m_pdwDeclaration == 0)
    {
        //  Allocate it
        m_uiDeclSize = uiDeclSize;
        m_pdwDeclaration = new DWORD[m_uiDeclSize];
        assert(m_pdwDeclaration);
    }

    m_uiCurrDeclIndex = 0;

    // Add constants
    if (m_uiConstantNumRegisters)
    {
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_CONST(m_uiConstantStartRegister, m_uiConstantNumRegisters);
        for (unsigned int i = 0; i < m_uiConstantNumRegisters * 4; i++)
        {
            m_pdwDeclaration[m_uiCurrDeclIndex++] = 
                *((DWORD*)&m_pfConstantData[i]);
        }
    }

    // Add vertex data
    for (uiStream = 0; uiStream < m_uiStreamCount; uiStream++)
    {
        pkStream = &(m_pkStreamEntries[uiStream]);
        if (pkStream->m_bValid)
        {
            m_pdwDeclaration[m_uiCurrDeclIndex++] = D3DVSD_STREAM(uiStream);

            unsigned int uiOffset = 0;
            unsigned int uiNewOffset;

            for (uiEntry = 0; uiEntry < m_uiMaxStreamEntryCount; 
                uiEntry++)
            {
                pkEntry  = &(pkStream->m_pkEntries[uiEntry]);
                if ((pkEntry->m_uiRegister != 0xFFFFFFFF) && 
                    (pkEntry->m_eInput != SHADERPARAM_INVALID) &&
                    (pkEntry->m_eType != SPTYPE_NONE))
                {
                    pkEntry->m_uiPackingOffset = uiOffset;
                    
                    uiNewOffset = AddDeclarationEntry(pkEntry, uiStream);
                    uiOffset += uiNewOffset;
                }
            }
            pkStream->m_uiStride = uiOffset;
        }
    }

    m_pdwDeclaration[m_uiCurrDeclIndex++] = D3DVSD_END();

    assert(m_uiCurrDeclIndex == m_uiDeclSize);

    m_bModified = false;

    return m_pdwDeclaration;
}
//---------------------------------------------------------------------------
void NiDX8ShaderDeclaration::ReleaseShaderHandle()
{
    if (m_dwHandle != 0)
    {
        m_pkRenderer->GetRenderState()->SetVertexShader(D3DFVF_XYZ);
        m_pkD3DDevice->DeleteVertexShader(m_dwHandle);
    }
    m_dwHandle = 0;
}
//---------------------------------------------------------------------------
//  Returns the size of the field...
//  This is to allow for determining offsets into the data and to calculate
//  the stride of the buffer being packed.
unsigned int NiDX8ShaderDeclaration::AddDeclarationEntry(
    ShaderRegisterEntry* pkEntry, unsigned int uiStream)
{
    unsigned int uiRet = 0;

    //  Make sure we aren't going to exceed our bounds!
    assert(m_uiCurrDeclIndex < m_uiDeclSize);

    uiRet = ms_auiTypeSizes[pkEntry->m_eType];
    switch (pkEntry->m_eType)
    {
    case SPTYPE_FLOAT1:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_FLOAT1);
        break;
    case SPTYPE_FLOAT2:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_FLOAT2);
        break;
    case SPTYPE_FLOAT3:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_FLOAT3);
        break;
    case SPTYPE_FLOAT4:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_FLOAT4);
        break;
    case SPTYPE_UBYTECOLOR:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_D3DCOLOR);
        break;
    case SPTYPE_SHORT2:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_SHORT2);
        break;
    case SPTYPE_SHORT4:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_SHORT4);
        break;
    case SPTYPE_UBYTE4:
        m_pdwDeclaration[m_uiCurrDeclIndex++] = 
            D3DVSD_REG(pkEntry->m_uiRegister, D3DVSDT_D3DCOLOR);
        break;
    case SPTYPE_NONE:
    default:
        assert(0);
        uiRet = 0;
        break;
    }

    if (m_bFixedFunction)
    {
        switch (pkEntry->m_eInput)
        {
        case SHADERPARAM_NI_POSITION:
            if ((m_dwFVF & D3DFVF_XYZB3) == 0)
                m_dwFVF |= D3DFVF_XYZ;
            break;
        case SHADERPARAM_NI_BLENDWEIGHT:
            m_dwFVF &= D3DFVF_XYZ;
            m_dwFVF |= D3DFVF_XYZB3;
            break;
        case SHADERPARAM_NI_BLENDINDICES:
            assert(!"BlendIndices not supports in FixedFunction!");
            break;
        case SHADERPARAM_NI_NORMAL:
            m_dwFVF |= D3DFVF_NORMAL;
            break;
        case SHADERPARAM_NI_COLOR:
            m_dwFVF |= D3DFVF_DIFFUSE;
            break;
        case SHADERPARAM_NI_TEXCOORD0:
            m_dwFVF |= D3DFVF_TEX1;
            break;
        case SHADERPARAM_NI_TEXCOORD1:
            m_dwFVF |= D3DFVF_TEX2;
            break;
        case SHADERPARAM_NI_TEXCOORD2:
            m_dwFVF |= D3DFVF_TEX3;
            break;
        case SHADERPARAM_NI_TEXCOORD3:
            m_dwFVF |= D3DFVF_TEX4;
            break;
        case SHADERPARAM_NI_TEXCOORD4:
            m_dwFVF |= D3DFVF_TEX5;
            break;
        case SHADERPARAM_NI_TEXCOORD5:
            m_dwFVF |= D3DFVF_TEX6;
            break;
        case SHADERPARAM_NI_TEXCOORD6:
            m_dwFVF |= D3DFVF_TEX7;
            break;
        case SHADERPARAM_NI_TEXCOORD7:
            m_dwFVF |= D3DFVF_TEX8;
            break;
        case SHADERPARAM_NI_TANGENT:
            assert(!"TangentData not supported in FixedFunction!");
            break;
        case SHADERPARAM_NI_BINORMAL:
            assert(!"BinormalData not supported in FixedFunction!");
            break;
        }
    }

    return uiRet;
}
//---------------------------------------------------------------------------
void NiD3DShaderDeclaration::SetDefaultPackingFunction(
    ShaderParameterType eType, unsigned int uiREDType)
{
    NiPackerEntry* pPackEntry = ms_pkPackFunctions->GetAt(eType);
    if (pPackEntry == 0)
    {
        assert(0);
    }

    Packer pfnPack = 0;

    if (uiREDType == NiRendererExtraData::RED_NITYPE_INVALID)
    {
        pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
        pPackEntry->m_kPackFunctions.SetAt(uiREDType, pfnPack);
        return;
    }

    if ((eType >= SPTYPE_FLOAT1) && (eType <= SPTYPE_FLOAT4))
    {
        //  Output Float functions
        switch (uiREDType)
        {
        case NiRendererExtraData::RED_NITYPE_FLOAT1:
        case NiRendererExtraData::RED_NITYPE_FLOAT2:
        case NiRendererExtraData::RED_NITYPE_FLOAT3:
        case NiRendererExtraData::RED_NITYPE_FLOAT4:
            {
                unsigned int uiIn = uiREDType - 
                    NiRendererExtraData::RED_NITYPE_FLOAT1;
                unsigned int uiOut = eType - SPTYPE_FLOAT1;
                
                if (uiIn == uiOut)
                {
                    pfnPack = NiD3DShaderDeclaration::Pack_FloatToFloat;
                }
                else
                if (uiIn < uiOut)
                {
                    pfnPack = 
                        NiD3DShaderDeclaration::Pack_Float_ExtraOutsToOne;
                }
                else
                {
                    pfnPack = NiD3DShaderDeclaration::Pack_DropInFields;
                }
            }
            break;
        case NiRendererExtraData::RED_NITYPE_LONG1:
        case NiRendererExtraData::RED_NITYPE_LONG2:
        case NiRendererExtraData::RED_NITYPE_LONG3:
        case NiRendererExtraData::RED_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_ULONG1:
        case NiRendererExtraData::RED_NITYPE_ULONG2:
        case NiRendererExtraData::RED_NITYPE_ULONG3:
        case NiRendererExtraData::RED_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedLongToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_SHORT1:
        case NiRendererExtraData::RED_NITYPE_SHORT2:
        case NiRendererExtraData::RED_NITYPE_SHORT3:
        case NiRendererExtraData::RED_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_USHORT1:
        case NiRendererExtraData::RED_NITYPE_USHORT2:
        case NiRendererExtraData::RED_NITYPE_USHORT3:
        case NiRendererExtraData::RED_NITYPE_USHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedShortToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BYTE1:
        case NiRendererExtraData::RED_NITYPE_BYTE2:
        case NiRendererExtraData::RED_NITYPE_BYTE3:
        case NiRendererExtraData::RED_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_UBYTE1:
        case NiRendererExtraData::RED_NITYPE_UBYTE2:
        case NiRendererExtraData::RED_NITYPE_UBYTE3:
        case NiRendererExtraData::RED_NITYPE_UBYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedByteToFloat;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BLEND1:
        case NiRendererExtraData::RED_NITYPE_BLEND2:
        case NiRendererExtraData::RED_NITYPE_BLEND3:
        case NiRendererExtraData::RED_NITYPE_BLEND4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_Float_ExtraOutsToZero;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiREDType, pfnPack);
    }
    else
    if (eType == SPTYPE_UBYTECOLOR)
    {
        //  Output UByteColor (D3DCOLOR) function
        switch (uiREDType)
        {
        case NiRendererExtraData::RED_NITYPE_FLOAT1:
        case NiRendererExtraData::RED_NITYPE_FLOAT2:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_FLOAT3:
        case NiRendererExtraData::RED_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_LONG1:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_LONG2:
        case NiRendererExtraData::RED_NITYPE_LONG3:
        case NiRendererExtraData::RED_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_ULONG1:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedLongToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_ULONG2:
        case NiRendererExtraData::RED_NITYPE_ULONG3:
        case NiRendererExtraData::RED_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_SHORT1:
        case NiRendererExtraData::RED_NITYPE_SHORT2:
        case NiRendererExtraData::RED_NITYPE_SHORT3:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_USHORT1:
        case NiRendererExtraData::RED_NITYPE_USHORT2:
        case NiRendererExtraData::RED_NITYPE_USHORT3:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_USHORT4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedShortToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BYTE1:
        case NiRendererExtraData::RED_NITYPE_BYTE2:
        case NiRendererExtraData::RED_NITYPE_BYTE3:
        case NiRendererExtraData::RED_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToUByteColor;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_UBYTE1:
        case NiRendererExtraData::RED_NITYPE_UBYTE2:
        case NiRendererExtraData::RED_NITYPE_UBYTE3:
        case NiRendererExtraData::RED_NITYPE_UBYTE4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedByteToUByteColor;
            }
            break;

        case NiRendererExtraData::RED_NITYPE_BLEND1:
        case NiRendererExtraData::RED_NITYPE_BLEND2:
        case NiRendererExtraData::RED_NITYPE_BLEND3:
        case NiRendererExtraData::RED_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUByteColor;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiREDType, pfnPack);
    }
    else
    if ((eType == SPTYPE_SHORT2) || (eType == SPTYPE_SHORT4))
    {
        switch (uiREDType)
        {
        case NiRendererExtraData::RED_NITYPE_FLOAT1:
        case NiRendererExtraData::RED_NITYPE_FLOAT2:
        case NiRendererExtraData::RED_NITYPE_FLOAT3:
        case NiRendererExtraData::RED_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_LONG1:
        case NiRendererExtraData::RED_NITYPE_LONG2:
        case NiRendererExtraData::RED_NITYPE_LONG3:
        case NiRendererExtraData::RED_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_ULONG1:
        case NiRendererExtraData::RED_NITYPE_ULONG2:
        case NiRendererExtraData::RED_NITYPE_ULONG3:
        case NiRendererExtraData::RED_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedLongToShort;
            }
            break;

        case NiRendererExtraData::RED_NITYPE_SHORT1:
        case NiRendererExtraData::RED_NITYPE_SHORT2:
        case NiRendererExtraData::RED_NITYPE_SHORT3:
        case NiRendererExtraData::RED_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_USHORT1:
        case NiRendererExtraData::RED_NITYPE_USHORT2:
        case NiRendererExtraData::RED_NITYPE_USHORT3:
        case NiRendererExtraData::RED_NITYPE_USHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedShortToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BYTE1:
        case NiRendererExtraData::RED_NITYPE_BYTE2:
        case NiRendererExtraData::RED_NITYPE_BYTE3:
        case NiRendererExtraData::RED_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_UBYTE1:
        case NiRendererExtraData::RED_NITYPE_UBYTE2:
        case NiRendererExtraData::RED_NITYPE_UBYTE3:
        case NiRendererExtraData::RED_NITYPE_UBYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedByteToShort;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BLEND1:
        case NiRendererExtraData::RED_NITYPE_BLEND2:
        case NiRendererExtraData::RED_NITYPE_BLEND3:
        case NiRendererExtraData::RED_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiREDType, pfnPack);
    }
    else
    if (eType == SPTYPE_UBYTE4)
    {
        switch (uiREDType)
        {
        case NiRendererExtraData::RED_NITYPE_FLOAT1:
        case NiRendererExtraData::RED_NITYPE_FLOAT2:
        case NiRendererExtraData::RED_NITYPE_FLOAT3:
        case NiRendererExtraData::RED_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_LONG1:
        case NiRendererExtraData::RED_NITYPE_LONG2:
        case NiRendererExtraData::RED_NITYPE_LONG3:
        case NiRendererExtraData::RED_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_ULONG1:
        case NiRendererExtraData::RED_NITYPE_ULONG2:
        case NiRendererExtraData::RED_NITYPE_ULONG3:
        case NiRendererExtraData::RED_NITYPE_ULONG4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedLongToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_SHORT1:
        case NiRendererExtraData::RED_NITYPE_SHORT2:
        case NiRendererExtraData::RED_NITYPE_SHORT3:
        case NiRendererExtraData::RED_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_USHORT1:
        case NiRendererExtraData::RED_NITYPE_USHORT2:
        case NiRendererExtraData::RED_NITYPE_USHORT3:
        case NiRendererExtraData::RED_NITYPE_USHORT4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedShortToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BYTE1:
        case NiRendererExtraData::RED_NITYPE_BYTE2:
        case NiRendererExtraData::RED_NITYPE_BYTE3:
        case NiRendererExtraData::RED_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_UBYTE1:
        case NiRendererExtraData::RED_NITYPE_UBYTE2:
        case NiRendererExtraData::RED_NITYPE_UBYTE3:
        case NiRendererExtraData::RED_NITYPE_UBYTE4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedByteToUnsignedByte;
            }
            break;
        case NiRendererExtraData::RED_NITYPE_BLEND1:
        case NiRendererExtraData::RED_NITYPE_BLEND2:
        case NiRendererExtraData::RED_NITYPE_BLEND3:
        case NiRendererExtraData::RED_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiREDType, pfnPack);
    }
}
//---------------------------------------------------------------------------
//  Short output packers
//---------------------------------------------------------------------------
// Signed shorts map to the range [-32768, 32767]
unsigned int NiD3DShaderDeclaration::Pack_FloatToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInFloats - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInFloats;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_FLOAT_TO_SHORT(*pfInData, *psOutData);
            psOutData++;
            pfInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_LongToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_LONG4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_LONG1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInLongs - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_SHORT(*plInData, *psOutData);
            psOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_ULONG4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_ULONG1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInLongs - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_SHORT(*plInData, *psOutData);
            psOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ShortToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_SHORT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_SHORT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInShorts - usOutShorts;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutShorts;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInShorts;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        memcpy(psOutData, psInData, uiPackSize);
        psOutData++;
        psInData++;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_USHORT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_USHORT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInShorts - usOutShorts;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutShorts;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInShorts;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        memcpy(psOutData, psInData, uiPackSize);
        psOutData++;
        psInData++;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ByteToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_BYTE4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_BYTE1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInBytes - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_BYTE_TO_SHORT(*pbyInData, *psOutData);
            psOutData++;
            pbyInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    SHORT* psOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_UBYTE4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_UBYTE1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInBytes - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_UBYTE_TO_SHORT(*pbyInData, *psOutData);
            psOutData++;
            pbyInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Normalized short output packers
//---------------------------------------------------------------------------
// (signed, normalized short maps from -1.0 to 1.0)
unsigned int NiD3DShaderDeclaration::Pack_FloatToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_LongToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ShortToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ByteToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToNormalizeShort(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
//  Normalize packed output packers
//---------------------------------------------------------------------------
// 3 signed, normalized components packed in 32-bits.  (11,11,10).  
// Each component ranges from -1.0 to 1.0.  
// Expanded to (value, value, value, 1.)
unsigned int NiD3DShaderDeclaration::Pack_FloatToNormalizedPacked(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packed byte output packers
//---------------------------------------------------------------------------
// Packed bytes map to the range [0, 1]
unsigned int NiD3DShaderDeclaration::Pack_FloatToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_LongToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ShortToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ByteToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToPackedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//-----------------------------------------------------------------------
//  Unsigned byte output packers
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_FloatToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInFloats - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInFloats;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_FLOAT_TO_UBYTE(*pfInData, *pbyOutData);
            pbyOutData++;
            pfInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_LongToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_LONG4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_LONG1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInLongs - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_UBYTE(*plInData, *pbyOutData);
            pbyOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_ULONG4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_ULONG1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInLongs - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_UBYTE(*plInData, *pbyOutData);
            pbyOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ShortToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_SHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_SHORT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInShorts - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_SHORT_TO_UBYTE(*psInData, *pbyOutData);
            pbyOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiRendererExtraData::RED_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= 
        NiRendererExtraData::RED_NITYPE_USHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_USHORT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInShorts - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_USHORT_TO_UBYTE(*psInData, *pbyOutData);
            pbyOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_ByteToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_BYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_BYTE1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInBytes - usOutUBytes;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutUBytes;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInBytes;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        memcpy(pbyOutData, pbyInData, uiPackSize);
        pbyOutData++;
        pbyInData++;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToUnsignedByte(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    BYTE* pbyOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_UBYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_UBYTE1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInBytes - usOutUBytes;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutUBytes;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInBytes;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        memcpy(pbyOutData, pbyInData, uiPackSize);
        pbyOutData += uiPackSize;
        pbyInData += uiPackSize;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  2D Homogeneous float output packers
//---------------------------------------------------------------------------
// 2D homogeneous float expanded to (value, value,0., value.)
// Useful for projective texture coordinates.
unsigned int NiD3DShaderDeclaration::Pack_FloatTo2DHomogenous(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    return uiPacked;
}
//---------------------------------------------------------------------------
