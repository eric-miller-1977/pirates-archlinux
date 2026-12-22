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

#include "NiD3DShaderConstantMap.h"
#include "NiD3DRendererHeaders.h"
#include "NiD3DShaderFactory.h"
#include <NiMain.h>

//---------------------------------------------------------------------------
D3DVECTOR4 NiD3DShaderConstantMap::ms_vTaylorSin = 
    { 1.0f, -0.16161616f, 0.0083333f, -0.00019841f };
D3DVECTOR4 NiD3DShaderConstantMap::ms_vTaylorCos = 
    { -0.5f, -0.041666666f, -0.0013888889f, 0.000024801587f };

#if defined(_DX9)
BOOL NiD3DShaderConstantMap::ms_bMappingValue = false;
int NiD3DShaderConstantMap::ms_aiMappingValue[4] = {0, 0, 0, 0};
#endif //#if defined(_DX9)

D3DXVECTOR4 NiD3DShaderConstantMap::ms_vMappingValue;
D3DXMATRIX NiD3DShaderConstantMap::ms_mMappingValue;

const char* NiD3DShaderConstantMap::ms_pcTimeExtraDataName = 
    "NDL_UpdateTime";

//---------------------------------------------------------------------------
D3DXALIGNEDMATRIX NiD3DShaderConstantMap::ms_kD3DMat[2];
D3DXVECTOR4 NiD3DShaderConstantMap::ms_kD3DVector4[2];
D3DXALIGNEDMATRIX NiD3DShaderConstantMap::ms_kD3DMatResult;
D3DXVECTOR4 NiD3DShaderConstantMap::ms_kD3DVector4Result;
//---------------------------------------------------------------------------
// Device and renderer access functions
//---------------------------------------------------------------------------
void NiD3DShaderConstantMap::SetD3DDevice(D3DDevicePtr pkD3DDevice)
{
    // Safety check the constant map entry value
    // This is done here so it is only performed once per run of the app.
    assert(NiShaderAttributeDesc::ATTRIB_TYPE_COUNT < 
        NiD3DShaderConstantMapEntry::GetAttributeMask());

    if (m_pkD3DDevice)
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    m_pkD3DDevice = pkD3DDevice;
    if (m_pkD3DDevice)
        D3D_POINTER_REFERENCE(m_pkD3DDevice);
}
//---------------------------------------------------------------------------
void NiD3DShaderConstantMap::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
    {
        SetD3DDevice(m_pkD3DRenderer->GetD3DDevice());
        SetD3DRenderState(m_pkD3DRenderer->GetRenderState());
    }
    else
    {
        SetD3DDevice(0);
        SetD3DRenderState(0);
    }
}
//---------------------------------------------------------------------------
void NiD3DShaderConstantMap::SetD3DRenderState(NiD3DRenderState* pkRS)
{
    m_pkD3DRenderState = pkRS;
}
//---------------------------------------------------------------------------
NiD3DShaderConstantMap::~NiD3DShaderConstantMap()
{
    assert(m_pkD3DRenderer);

    // We need to release any entries which are global
    for (unsigned int ui = 0; ui < m_aspEntries.GetAllocatedSize(); ui++)
    {
        NiD3DShaderConstantMapEntryPtr spEntry = m_aspEntries.GetAt(ui);
        if (spEntry && spEntry->IsGlobal())
            NiD3DShaderFactory::ReleaseGlobalShaderConstant(spEntry->GetKey());
    }
    m_aspEntries.RemoveAll();
    SetD3DRenderer(0);
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddEntry(const char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName, unsigned int uiDataSize, 
    unsigned int uiDataStride, const void* pvDataSource, bool bCopyData)
{
    m_eLastError = NISHADERERR_OK;

    // See if the entry is in the list...
    NiD3DShaderConstantMapEntry* pkEntry = GetEntry(pszKey);
    if (pkEntry)
    {
        // Was already in the list. Return an error
        m_eLastError = NID3DERR_DUPLICATEENTRYKEY;
        return m_eLastError;
    }

    // Check what the entry is
    if (NiD3DShaderConstantMapEntry::IsAttribute(uiFlags))
    {
        m_eLastError = AddAttributeEntry(pszKey, uiFlags, uiExtra, 
            uiShaderRegister, uiRegisterCount, pszVariableName, uiDataSize, 
            uiDataStride, pvDataSource, bCopyData);
    }
    else
    if (NiD3DShaderConstantMapEntry::IsConstant(uiFlags))
    {
        m_eLastError = AddConstantEntry(pszKey, uiFlags, uiExtra, 
            uiShaderRegister, uiRegisterCount, pszVariableName, uiDataSize, 
            uiDataStride, pvDataSource, bCopyData);
    }
    else
    if (NiD3DShaderConstantMapEntry::IsDefined(uiFlags))
    {
        m_eLastError = AddPredefinedEntry(pszKey, uiExtra, 
            uiShaderRegister, pszVariableName);
    }
    else
    if (NiD3DShaderConstantMapEntry::IsGlobal(uiFlags))
    {
        m_eLastError = AddGlobalEntry(pszKey, uiFlags, uiExtra, 
            uiShaderRegister, uiRegisterCount, pszVariableName, uiDataSize, 
            uiDataStride, pvDataSource, bCopyData);
    }
    else
    if (NiD3DShaderConstantMapEntry::IsOperator(uiFlags))
    {
        m_eLastError = AddOperatorEntry(pszKey, uiFlags, uiExtra, 
            uiShaderRegister, uiRegisterCount, pszVariableName);
    }
    else
    {
        assert(!"ConstantMap AddEntry - Invalid mapping type!");
        m_eLastError = NID3DERR_INVALIDMAPPING;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddPredefinedEntry(const char* pszKey, 
    unsigned int uiExtra, unsigned int uiShaderRegister, 
    const char* pszVariableName)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    pkEntry->SetKey(pszKey);
    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetVariableName(pszVariableName);

    // Set the flags to just the DEFINED type. The setup predefined call
    // will fill in the position masks
    pkEntry->SetFlags(NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED);

    // Look-up and set the data.
    m_eLastError = SetupPredefinedEntry(pkEntry);

    // Insert it!
    if (m_eLastError == NISHADERERR_OK)
    {
        m_eLastError = InsertEntry(pkEntry);
    }
    else
    {
        delete pkEntry;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddAttributeEntry(const char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName, unsigned int uiDataSize, 
    unsigned int uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // Attributes will have to be retrieved from the geoemtry each time they
    // are set...
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;

    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    if (pvDataSource)
    {
        pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
            bCopyData);
    }

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddConstantEntry(const char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName, unsigned int uiDataSize, 
    unsigned int uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;

    if (uiDataSize == 2 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    else if (uiDataSize == 3 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    else if (uiDataSize == 4 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    else if (uiDataSize == 8 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    else if (uiDataSize == 9 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    else if (uiDataSize == 12 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    else if (uiDataSize == 16 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
        bCopyData);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddGlobalEntry(const char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName, unsigned int uiDataSize, 
    unsigned int uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;
    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
        bCopyData);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::AddOperatorEntry(const char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR;
    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::RemoveEntry(const char* pszKey)
{
    unsigned int uiIndex = GetEntryIndex(pszKey);
    if (uiIndex != 0xffffffff)
        m_aspEntries.SetAt(uiIndex, 0);
    else
        m_eLastError = NID3DERR_ENTRYNOTFOUND;

    return m_eLastError;
}
//---------------------------------------------------------------------------
NiD3DShaderConstantMapEntry* NiD3DShaderConstantMap::GetEntry(
    const char* pszKey)
{
    NiD3DShaderConstantMapEntry* pkEntry = 0;
    bool bFound = false;

    unsigned int uiSize = m_aspEntries.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkEntry = m_aspEntries.GetAt(ui);
        if (pkEntry)
        {
            if (stricmp(pszKey, pkEntry->GetKey()) == 0)
            {
                bFound = true;
                break;
            }
        }
    }

    if (!bFound)
        return 0;

    return pkEntry;
}
//---------------------------------------------------------------------------
NiD3DShaderConstantMapEntry* 
NiD3DShaderConstantMap::GetEntryAtIndex(unsigned int uiIndex)
{
    return m_aspEntries.GetAt(uiIndex);
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::SetShaderConstants(
    NiD3DShaderProgram* pkShaderProgram, NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound,  
    unsigned int uiPass, bool bGlobal)
{
    m_pkLastShaderProgram = pkShaderProgram;

    // The implementation just cycles through the list, updating the 
    // constants.
    NiD3DShaderConstantMapEntry* pkEntry;

    bool bSuccess = true;

    // Grab the NiSCMExtraData object which basically holds cached
    // values for extra data pointers so we don't have to call strcmp
    // too much.
    NiSCMExtraData* pkShaderData = 
        (NiSCMExtraData*)
        pkGeometry->GetExtraData(NiD3DShader::m_pcNDLShaderMapName);
	
	for (unsigned int ui = 0; ui < m_aspEntries.GetSize(); ui++)
    {
        pkEntry = m_aspEntries.GetAt(ui);
        if (!pkEntry)
            continue;

        // Allow for skipping of entries if the have a -1 in the 
        // shader register.
        if ((int)(pkEntry->GetShaderRegister()) == -1 &&
            pkEntry->GetVariableName() == 0)
        {
            continue;
        }
        // If the shader register is > max constants, skip that too
//        if (pkEntry->GetShaderRegister() >= ...)
//            continue;

        NiD3DError eResult = NISHADERERR_OK;
        if (pkEntry->IsDefined())
        {
            eResult = SetDefinedConstant(pkShaderProgram, pkEntry, pkGeometry, 
                pkSkin, pkPartition, pkBuffData, pkState, pkEffects, kWorld, 
                kWorldBound, uiPass);
        }
        else if (pkEntry->IsConstant())
        {
            eResult = SetConstantConstant(pkShaderProgram, pkEntry, uiPass);
        }
        else if (pkEntry->IsAttribute())
        {
            eResult = SetAttributeConstant(pkShaderProgram, pkEntry, 
                pkGeometry, pkSkin, pkPartition, pkBuffData, pkState, 
                pkEffects, kWorld, kWorldBound, uiPass, bGlobal, 
                pkShaderData);
        }
        else if (pkEntry->IsGlobal())
        {
            eResult = SetGlobalConstant(pkShaderProgram, pkEntry, uiPass);
        }
        else if (pkEntry->IsOperator())
        {
            eResult = SetOperatorConstant(pkShaderProgram, pkEntry, 
                pkGeometry, pkSkin, pkState, kWorld, kWorldBound, uiPass);
        }
        else
        {
            eResult = NID3DERR_INVALIDMAPPING;
        }
        if (eResult != NISHADERERR_OK)
        {
            switch (eResult)
            {
            case NID3DERR_INVALIDMAPPING:
                NiD3DRenderer::Error(
                    "NiD3DShaderConstantMap::SetShaderConstants - "
                    "Constant %s has invalid mapping 0x%8x\n",
                    pkEntry->GetKey(), (pkEntry->GetFlags() & 
                    NiD3DShaderConstantMapEntry::SCME_MAP_MASK));
                break;
            case NID3DERR_SETCONSTANTFAILED:
                NiD3DRenderer::Error(
                    "NiD3DShaderConstantMap::SetShaderConstants - "
                    "Constant %s failed to be set\n",
                    pkEntry->GetKey());
                break;
            case NID3DERR_ENTRYNOTFOUND:
                NiD3DRenderer::Error(
                    "NiD3DShaderConstantMap::SetShaderConstants - "
                    "Constant %s has unknown entry 0x%8x\n",
                    pkEntry->GetKey(), pkEntry->GetInternal());
                break;
            default:
                NiD3DRenderer::Error(
                    "NiD3DShaderConstantMap::SetShaderConstants - "
                    "Constant %s failed to be set with unknown error\n",
                    pkEntry->GetKey());
                break;
            }
            bSuccess = false;
        }
    }
    return bSuccess ? NISHADERERR_OK : NISHADERERR_UNKNOWN;
}
//---------------------------------------------------------------------------
const void* NiD3DShaderConstantMap::MapAttributeValue(
    NiD3DShaderConstantMapEntry* pkEntry,
    NiExtraData* pkExtra)
{
    assert(pkEntry);
    assert(pkExtra);

    if (pkEntry->IsBool())
    {
        NiBooleanExtraData* pkBoolED = (NiBooleanExtraData*)pkExtra;

#if defined(_DX9)
        ms_bMappingValue = pkBoolED->GetValue();
        return &ms_bMappingValue;
#else //#if defined(_DX9)
        ms_vMappingValue.x = (pkBoolED->GetValue() ? 1.0f : 0.0f);
        ms_vMappingValue.y = ms_vMappingValue.x;
        ms_vMappingValue.z = ms_vMappingValue.x;
        ms_vMappingValue.w = ms_vMappingValue.x;

        return ms_vMappingValue;
#endif //#if defined(_DX9)
    }
    else
    if (pkEntry->IsString())
    {
        // How do we actually set this???
        // This should never happen!
        // A string attribute should NOT be mapped
        return 0;
    }
    else
    if (pkEntry->IsUnsignedInt())
    {
        NiIntegerExtraData* pkIntED = (NiIntegerExtraData*)pkExtra;
        
#if defined(_DX9)
        ms_aiMappingValue[0] = pkIntED->GetValue();
        ms_aiMappingValue[1] = ms_aiMappingValue[0];
        ms_aiMappingValue[2] = ms_aiMappingValue[0];
        ms_aiMappingValue[3] = ms_aiMappingValue[0];

        return ms_aiMappingValue;
#else //#if defined(_DX9)
        ms_vMappingValue.x = (float)(pkIntED->GetValue());
        ms_vMappingValue.y = ms_vMappingValue.x;
        ms_vMappingValue.z = ms_vMappingValue.x;
        ms_vMappingValue.w = ms_vMappingValue.x;

        return ms_vMappingValue;
#endif //#if defined(_DX9)
    }
    else
    if (pkEntry->IsFloat())
    {
        NiFloatExtraData* pkFloatED = (NiFloatExtraData*)pkExtra;
        
        ms_vMappingValue.x = pkFloatED->GetValue();
        ms_vMappingValue.y = ms_vMappingValue.x;
        ms_vMappingValue.z = ms_vMappingValue.x;
        ms_vMappingValue.w = ms_vMappingValue.x;

        return ms_vMappingValue;
    }
    else
    if (pkEntry->IsPoint2())
    {
        NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;

        unsigned int uiSize;
        float* pfValue;

        pkFloatsED->GetArray(uiSize, pfValue);

        // For now, we will set XYZW to XYXY
        ms_vMappingValue.x = pfValue[0];
        ms_vMappingValue.y = pfValue[1];
        ms_vMappingValue.z = pfValue[0];
        ms_vMappingValue.w = pfValue[1];

        return ms_vMappingValue;
    }
    else
    if (pkEntry->IsPoint3())
    {
        NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;

        unsigned int uiSize;
        float* pfValue;

        pkFloatsED->GetArray(uiSize, pfValue);

        ms_vMappingValue.x = pfValue[0];
        ms_vMappingValue.y = pfValue[1];
        ms_vMappingValue.z = pfValue[2];
        // We assume that W = 1.0 not supplied
        ms_vMappingValue.w = 1.0f;

        return ms_vMappingValue;
    }
    else
    if (pkEntry->IsPoint4())
    {
        NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;

        unsigned int uiSize;
        float* pfValue;

        pkFloatsED->GetArray(uiSize, pfValue);

        ms_vMappingValue.x = pfValue[0];
        ms_vMappingValue.y = pfValue[1];
        ms_vMappingValue.z = pfValue[2];
        ms_vMappingValue.w = pfValue[3];

        return ms_vMappingValue;
    }
    else
    if (pkEntry->IsMatrix3())
    {
        NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;

        unsigned int uiSize;
        float* pfValue;

        pkFloatsED->GetArray(uiSize, pfValue);

        if (uiSize < 9)
        {
            // This is a problem... There should be a 3x3 matrix here!
            assert(!"Matrix Mapping Entry does not have 9 entries!");
        }

        assert(pkEntry->GetRegisterCount() == 3);

        ms_mMappingValue._11 = pfValue[0];
        ms_mMappingValue._12 = pfValue[1];
        ms_mMappingValue._13 = pfValue[2];
        ms_mMappingValue._14 = 0.0f;
        ms_mMappingValue._21 = pfValue[3];
        ms_mMappingValue._22 = pfValue[4];
        ms_mMappingValue._23 = pfValue[5];
        ms_mMappingValue._24 = 0.0f;
        ms_mMappingValue._31 = pfValue[6];
        ms_mMappingValue._32 = pfValue[7];
        ms_mMappingValue._33 = pfValue[8];
        ms_mMappingValue._34 = 0.0f;

        return ms_mMappingValue;
    }
    else
    if (pkEntry->IsMatrix4())
    {
        NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;

        unsigned int uiSize;
        float* pfValue;

        pkFloatsED->GetArray(uiSize, pfValue);

        if (uiSize < 16)
        {
            // This is a problem... There should be a 4x4 matrix here!
            assert(!"Transform Mapping Entry does not have 16 entries!");
        }

        assert(pkEntry->GetRegisterCount() == 4);

        return pfValue;
    }
    else
    if (pkEntry->IsColor())
    {
        NiColorExtraData* pkColorED = (NiColorExtraData*)pkExtra;
        
        ms_vMappingValue.x = pkColorED->GetRed();
        ms_vMappingValue.y = pkColorED->GetGreen();
        ms_vMappingValue.z = pkColorED->GetBlue();
        // We are assuming the alpha will be set, even when it's an 'NiColor'
        ms_vMappingValue.w = pkColorED->GetAlpha();

        return ms_vMappingValue;
    }
    else
    if (pkEntry->IsTexture())
    {
        return 0;
    }

    return 0;
}
//---------------------------------------------------------------------------
const void* NiD3DShaderConstantMap::MapConstantValue(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    assert(pkEntry);
    unsigned int uiCount = pkEntry->GetDataSize() / pkEntry->GetDataStride();
    switch (uiCount)
    {
    case 1:
        {
#if defined(_DX9)
            if (pkEntry->IsBool())
            {
                ms_bMappingValue = *(bool*)(pkEntry->GetDataSource());
                return &ms_bMappingValue;
            }
            else if (pkEntry->IsUnsignedInt())
            {
                ms_aiMappingValue[0] = *(int*)(pkEntry->GetDataSource());
                ms_aiMappingValue[1] = ms_aiMappingValue[0];
                ms_aiMappingValue[2] = ms_aiMappingValue[0];
                ms_aiMappingValue[3] = ms_aiMappingValue[0];
                return ms_aiMappingValue;
            }
#endif //#if defined(_DX9)
            float* pfValue = (float*)(pkEntry->GetDataSource());
        
            ms_vMappingValue.x = *pfValue;
            ms_vMappingValue.y = ms_vMappingValue.x;
            ms_vMappingValue.z = ms_vMappingValue.x;
            ms_vMappingValue.w = ms_vMappingValue.x;

            return ms_vMappingValue;
        }
    case 2:
        {
#if defined(_DX9)
            if (pkEntry->IsUnsignedInt())
            {
                int* piValue = (int*)(pkEntry->GetDataSource());
                ms_aiMappingValue[0] = piValue[0];
                ms_aiMappingValue[1] = piValue[1];
                ms_aiMappingValue[2] = ms_aiMappingValue[0];
                ms_aiMappingValue[3] = ms_aiMappingValue[1];
                return ms_aiMappingValue;
            }
#endif //#if defined(_DX9)
            float* pfValue = (float*)(pkEntry->GetDataSource());
        
            ms_vMappingValue.x = pfValue[0];
            ms_vMappingValue.y = pfValue[1];
            ms_vMappingValue.z = ms_vMappingValue.x;
            ms_vMappingValue.w = ms_vMappingValue.y;

            return ms_vMappingValue;
        }
    case 3:
        {
#if defined(_DX9)
            if (pkEntry->IsUnsignedInt())
            {
                int* piValue = (int*)(pkEntry->GetDataSource());
                ms_aiMappingValue[0] = piValue[0];
                ms_aiMappingValue[1] = piValue[1];
                ms_aiMappingValue[2] = piValue[2];
                ms_aiMappingValue[3] = 1;
                return ms_aiMappingValue;
            }
#endif //#if defined(_DX9)
            float* pfValue = (float*)(pkEntry->GetDataSource());
        
            ms_vMappingValue.x = pfValue[0];
            ms_vMappingValue.y = pfValue[1];
            ms_vMappingValue.z = pfValue[2];
            // We assume that W = 1.0 when not present
            ms_vMappingValue.w = 1.0f;

            return ms_vMappingValue;
        }
    case 4:
        {
#if defined(_DX9)
            if (pkEntry->IsUnsignedInt())
            {
                int* piValue = (int*)(pkEntry->GetDataSource());
                ms_aiMappingValue[0] = piValue[0];
                ms_aiMappingValue[1] = piValue[1];
                ms_aiMappingValue[2] = piValue[2];
                ms_aiMappingValue[3] = piValue[3];
                return ms_aiMappingValue;
            }
#endif //#if defined(_DX9)
            float* pfValue = (float*)(pkEntry->GetDataSource());
        
            ms_vMappingValue.x = pfValue[0];
            ms_vMappingValue.y = pfValue[1];
            ms_vMappingValue.z = pfValue[2];
            ms_vMappingValue.w = pfValue[3];

            return ms_vMappingValue;
        }
    case 8:
        {
            float* pfValue = (float*)(pkEntry->GetDataSource());

            ms_mMappingValue._11 = pfValue[0];
            ms_mMappingValue._12 = pfValue[1];
            ms_mMappingValue._13 = pfValue[2];
            ms_mMappingValue._14 = pfValue[3];
            ms_mMappingValue._21 = pfValue[4];
            ms_mMappingValue._22 = pfValue[5];
            ms_mMappingValue._23 = pfValue[6];
            ms_mMappingValue._24 = pfValue[7];
            ms_mMappingValue._31 = 0.0f;
            ms_mMappingValue._32 = 0.0f;
            ms_mMappingValue._33 = 0.0f;
            ms_mMappingValue._34 = 0.0f;
            ms_mMappingValue._41 = 0.0f;
            ms_mMappingValue._42 = 0.0f;
            ms_mMappingValue._43 = 0.0f;
            ms_mMappingValue._44 = 0.0f;

            return ms_mMappingValue;
        }
    case 9:
        {
            float* pfValue = (float*)(pkEntry->GetDataSource());

            ms_mMappingValue._11 = pfValue[0];
            ms_mMappingValue._12 = pfValue[1];
            ms_mMappingValue._13 = pfValue[2];
            ms_mMappingValue._14 = 0.0f;
            ms_mMappingValue._21 = pfValue[3];
            ms_mMappingValue._22 = pfValue[4];
            ms_mMappingValue._23 = pfValue[5];
            ms_mMappingValue._24 = 0.0f;
            ms_mMappingValue._31 = pfValue[6];
            ms_mMappingValue._32 = pfValue[7];
            ms_mMappingValue._33 = pfValue[8];
            ms_mMappingValue._34 = 0.0f;
            ms_mMappingValue._41 = 0.0f;
            ms_mMappingValue._42 = 0.0f;
            ms_mMappingValue._43 = 0.0f;
            ms_mMappingValue._44 = 0.0f;

            return ms_mMappingValue;
        }
    case 12:
        {
            float* pfValue = (float*)(pkEntry->GetDataSource());

            ms_mMappingValue._11 = pfValue[ 0];
            ms_mMappingValue._12 = pfValue[ 1];
            ms_mMappingValue._13 = pfValue[ 2];
            ms_mMappingValue._14 = pfValue[ 3];
            ms_mMappingValue._21 = pfValue[ 4];
            ms_mMappingValue._22 = pfValue[ 5];
            ms_mMappingValue._23 = pfValue[ 6];
            ms_mMappingValue._24 = pfValue[ 7];
            ms_mMappingValue._31 = pfValue[ 8];
            ms_mMappingValue._32 = pfValue[ 9];
            ms_mMappingValue._33 = pfValue[10];
            ms_mMappingValue._34 = pfValue[11];
            ms_mMappingValue._41 = 0.0f;
            ms_mMappingValue._42 = 0.0f;
            ms_mMappingValue._43 = 0.0f;
            ms_mMappingValue._44 = 0.0f;

            return ms_mMappingValue;
        }
    case 16:
        {
            float* pfValue = (float*)(pkEntry->GetDataSource());

            ms_mMappingValue._11 = pfValue[ 0];
            ms_mMappingValue._12 = pfValue[ 1];
            ms_mMappingValue._13 = pfValue[ 2];
            ms_mMappingValue._14 = pfValue[ 3];
            ms_mMappingValue._21 = pfValue[ 4];
            ms_mMappingValue._22 = pfValue[ 5];
            ms_mMappingValue._23 = pfValue[ 6];
            ms_mMappingValue._24 = pfValue[ 7];
            ms_mMappingValue._31 = pfValue[ 8];
            ms_mMappingValue._32 = pfValue[ 9];
            ms_mMappingValue._33 = pfValue[10];
            ms_mMappingValue._34 = pfValue[11];
            ms_mMappingValue._41 = pfValue[12];
            ms_mMappingValue._42 = pfValue[13];
            ms_mMappingValue._43 = pfValue[14];
            ms_mMappingValue._44 = pfValue[15];

            return ms_mMappingValue;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderConstantMap::GetEntryIndex(const char* pszKey)
{
    NiD3DShaderConstantMapEntry* pkEntry;
    unsigned int uiSize = m_aspEntries.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkEntry = m_aspEntries.GetAt(ui);
        if (pkEntry)
        {
            if (stricmp(pszKey, pkEntry->GetKey()) == 0)
            {
                return ui;
            }
        }
    }

    return 0xffffffff;
}
//---------------------------------------------------------------------------
NiD3DError NiD3DShaderConstantMap::InsertEntry(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    if (m_aspEntries.AddFirstEmpty(pkEntry) == 0xffffffff)
    {
        // FAILED
        m_eLastError = NID3DERR_ENTRYNOTADDED;
    }

    return m_eLastError;
}
//---------------------------------------------------------------------------
