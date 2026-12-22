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
#include "NiD3DShaderDeclaration.h"
#include "NiD3DRendererHeaders.h"
#include "NiRendererExtraData.h"
#include "NiVBChip.h"

#include <NiGeometryData.h>
#include <NiMemManager.h>
#include <NiSkinInstance.h>

//---------------------------------------------------------------------------
void NiD3DShaderDeclaration::_SDMInit()
{
    ms_pkPackFunctions = new NiTArray<NiPackerEntry*>;

    InitializePackingFunctions();
}
//---------------------------------------------------------------------------
void NiD3DShaderDeclaration::_SDMShutdown()
{
    for (unsigned int i = 0; i < ms_pkPackFunctions->GetSize(); i++)
    {
        delete ms_pkPackFunctions->GetAt(i);
    }
    ms_pkPackFunctions->RemoveAll();
    delete ms_pkPackFunctions;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::ms_auiTypeSizes[SPTYPE_COUNT];
NiTArray<NiD3DShaderDeclaration::NiPackerEntry*>* 
    NiD3DShaderDeclaration::ms_pkPackFunctions;
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::NiD3DShaderDeclaration() :
    m_pkRenderer(NULL),
    m_pkVBManager(NULL),
    m_pkD3DDevice(NULL),
    m_uiDeclSize(0),
    m_uiCurrDeclIndex(0),
    m_uiMaxStreamEntryCount(0),
    m_uiStreamCount(0),
    m_pkStreamEntries(NULL),
    m_bModified(false)
{ /* */ }
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::~NiD3DShaderDeclaration()
{
    if (m_pkStreamEntries)
    {
        for (unsigned int ui = 0; ui < m_uiStreamCount; ui++)
        {
            ShaderRegisterStream* pkStream = &(m_pkStreamEntries[ui]);
            if (pkStream)
                delete [] pkStream->m_pkEntries;
        }
        delete[] m_pkStreamEntries;
    }
    m_pkStreamEntries = 0;

    m_pkRenderer = 0;
    D3D_POINTER_RELEASE(m_pkD3DDevice);
    m_pkD3DDevice = 0;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration::Packer 
NiD3DShaderDeclaration::RegisterPackingFunction(
    ShaderParameterType eType, unsigned int uiREDType, Packer pfnPack)
{
    Packer pfnOld = 0;

    assert(pfnPack);

    assert(uiREDType < NiRendererExtraData::RED_NITYPE_COUNT);

    //  Test it...
    NiD3DShaderDeclaration::NiPackerEntry* pkPackEntry = 
        NiD3DShaderDeclaration::ms_pkPackFunctions->GetAt(
            (unsigned int)eType);
    if (pkPackEntry != 0)
    {
        assert(pkPackEntry->m_uiShaderParameterType == (unsigned int)eType);

        pfnOld = pkPackEntry->m_kPackFunctions.GetAt(uiREDType);

        if (pfnPack)
        {
            pkPackEntry->m_kPackFunctions.SetAtGrow(uiREDType, pfnPack);
        }
        else
        {
            NiD3DShaderDeclaration::SetDefaultPackingFunction(eType, 
                uiREDType);
        }
    }

    return pfnOld;
}
//---------------------------------------------------------------------------
bool NiD3DShaderDeclaration::InitializePackingFunctions()
{
    unsigned int uiSize = 
        NiD3DShaderDeclaration::ms_pkPackFunctions->GetSize();
    if (uiSize == NiD3DShaderDeclaration::SPTYPE_COUNT)
    {
        //  Already initialized...
        return true;
    }

    //  Fill in the packing sizes...
    unsigned int* pSizes = NiD3DShaderDeclaration::ms_auiTypeSizes;

    pSizes[SPTYPE_FLOAT1] = sizeof(float) * 1;
    pSizes[SPTYPE_FLOAT2] = sizeof(float) * 2;
    pSizes[SPTYPE_FLOAT3] = sizeof(float) * 3;
    pSizes[SPTYPE_FLOAT4] = sizeof(float) * 4;
    pSizes[SPTYPE_UBYTECOLOR] = sizeof(unsigned int);
#if defined(_XBOX)
    pSizes[SPTYPE_SHORT1] = sizeof(short) * 1;
    pSizes[SPTYPE_SHORT2] = sizeof(short) * 2;
    pSizes[SPTYPE_SHORT3] = sizeof(short) * 3;
    pSizes[SPTYPE_SHORT4] = sizeof(short) * 4;
    pSizes[SPTYPE_NORMSHORT1] = sizeof(short) * 1;
    pSizes[SPTYPE_NORMSHORT2] = sizeof(short) * 2;
    pSizes[SPTYPE_NORMSHORT3] = sizeof(short) * 3;
    pSizes[SPTYPE_NORMSHORT4] = sizeof(short) * 4;
    pSizes[SPTYPE_NORMPACKED3] = sizeof(unsigned int);
    pSizes[SPTYPE_PBYTE1] = sizeof(unsigned char) * 1;
    pSizes[SPTYPE_PBYTE2] = sizeof(unsigned char) * 2;
    pSizes[SPTYPE_PBYTE3] = sizeof(unsigned char) * 3;
    pSizes[SPTYPE_PBYTE4] = sizeof(unsigned char) * 4;
    pSizes[SPTYPE_FLOAT2H] = sizeof(float) * 2;
#elif defined(_DX8)
    pSizes[SPTYPE_SHORT2] = sizeof(short) * 2;
    pSizes[SPTYPE_SHORT4] = sizeof(short) * 4;
    pSizes[SPTYPE_UBYTE4] = sizeof(unsigned char) * 4;
#elif defined(_DX9)
    pSizes[SPTYPE_UBYTE4] = sizeof(unsigned char) * 4;
    pSizes[SPTYPE_SHORT2] = sizeof(short) * 2;
    pSizes[SPTYPE_SHORT4] = sizeof(short) * 4;
    pSizes[SPTYPE_NORMUBYTE4] = sizeof(unsigned char) * 4;
    pSizes[SPTYPE_NORMSHORT2] = sizeof(short) * 2;
    pSizes[SPTYPE_NORMSHORT4] = sizeof(short) * 4;
    pSizes[SPTYPE_NORMUSHORT2] = sizeof(unsigned short) * 2;
    pSizes[SPTYPE_NORMUSHORT4] = sizeof(unsigned short) * 4;
    pSizes[SPTYPE_UDEC3] = sizeof(unsigned int); // 32-bit value???
    pSizes[SPTYPE_NORMDEC3] = sizeof(unsigned int); // 32-bit value???
    pSizes[SPTYPE_FLOAT16_2] = sizeof(unsigned short) * 2; // 32-bit value???
    pSizes[SPTYPE_FLOAT16_4] = sizeof(unsigned short) * 4; // 64-bit value???
#else
    assert(!"NiD3DShaderDeclaration::InitializePackingFunctions> NO COMPILE "
        "TIME RENDERER SELECTED!");
#endif  //#if defined(_XBOX)

    //  Create it
    for (unsigned int ui = 0; ui < SPTYPE_COUNT; ui++)
    {
        NiD3DShaderDeclaration::NiPackerEntry* pkPackEntry = 
            new NiD3DShaderDeclaration::NiPackerEntry();
        if (pkPackEntry == 0)
        {
            assert(0);
        }

        pkPackEntry->m_uiShaderParameterType = ui;
        pkPackEntry->m_kPackFunctions.SetSize(
            NiRendererExtraData::RED_NITYPE_COUNT + 5);

        NiD3DShaderDeclaration::ms_pkPackFunctions->SetAtGrow(ui, pkPackEntry);
    }

    //  Fill it...
    SetDefaultPackingFunctions();

    return true;
}
//---------------------------------------------------------------------------
NiD3DVertexDeclaration NiD3DShaderDeclaration::GetD3DDeclaration()
{
    // Base implementation returns 0
    return 0;
}
//---------------------------------------------------------------------------
bool NiD3DShaderDeclaration::Initialize(NiRenderer* pkRenderer, 
    unsigned int uiMaxStreamEntryCount, unsigned int uiStreamCount)
{
    assert(NiIsKindOf(NiD3DRenderer, pkRenderer));
    m_pkRenderer = (NiD3DRenderer*)pkRenderer;
    m_pkVBManager = m_pkRenderer->GetVBManager();
    m_pkD3DDevice = m_pkRenderer->GetD3DDevice();
    assert(m_pkD3DDevice);
    D3D_POINTER_REFERENCE(m_pkD3DDevice);

    m_uiMaxStreamEntryCount = uiMaxStreamEntryCount;
    m_uiStreamCount = uiStreamCount;

    assert(m_uiMaxStreamEntryCount > 0);
    assert(m_uiStreamCount > 0);

    m_pkStreamEntries = new ShaderRegisterStream[m_uiStreamCount];
    assert(m_pkStreamEntries);

    for (unsigned int ui = 0; ui < m_uiStreamCount; ui++)
    {
        m_pkStreamEntries[ui].m_pkEntries = 
            new ShaderRegisterEntry[m_uiMaxStreamEntryCount];
        assert(m_pkStreamEntries[ui].m_pkEntries);
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderDeclaration::SetConstantData(unsigned int, unsigned int,
    float*)
{
    // Do nothing by default
    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::PackEntry(unsigned short usCount, 
    NiGeometryData* pkData, const NiSkinInstance* pkSkin, 
    NiSkinPartition::Partition* pkPartition, NiRendererExtraData* pkExtraData, 
    ShaderRegisterEntry* pkEntry, unsigned int uiStride, 
    unsigned char* pucData)
{
    assert(pkEntry);
    assert(pucData);

    NiD3DShaderDeclaration::NiPackerEntry* pkPackEntry;
    NiD3DShaderDeclaration::PackingParameters kPackParams;
    Packer pfnPack;

    kPackParams.m_usCount = usCount;
    kPackParams.m_uiOutStride = uiStride;
    kPackParams.m_pvOutData = (void*)pucData;

    switch (pkEntry->m_eType)
    {
    case SPTYPE_NONE:
        return 0;
    }

    kPackParams.m_uiOutSize = 
        NiD3DShaderDeclaration::ms_auiTypeSizes[pkEntry->m_eType];

    pkPackEntry = NiD3DShaderDeclaration::ms_pkPackFunctions->GetAt(
        pkEntry->m_eType);
    if (pkPackEntry == 0)
    {
        assert(0);
        return 0;
    }

    //  Need to use the data type to grab the actual packing function
    unsigned int uiDataType;

    switch (pkEntry->m_eInput)
    {
    case SHADERPARAM_INVALID:
        {
            assert(0);
            return 0;
        }
        break;
    case SHADERPARAM_NI_POSITION:
        kPackParams.m_pvInData = (void*)pkData->GetVertices();
        kPackParams.m_uiInSize = sizeof(NiPoint3);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
        break;
    case SHADERPARAM_NI_NORMAL:
        kPackParams.m_pvInData = (void*)pkData->GetNormals();
        kPackParams.m_uiInSize = sizeof(NiPoint3);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
        break;
    case SHADERPARAM_NI_BLENDWEIGHT:
        {
            if (pkPartition == 0)
            {
                //  No partition - no bones...
                assert(0);
                return 0;
            };

            //  Determine the vertex format (w/ Blend Weights)
            assert(pkPartition->m_usBonesPerVertex >= 1);
            assert(pkPartition->m_usBonesPerVertex <= 
                NiD3DRenderer::HW_BONE_LIMIT);

            //  Determine the weights (and FVF flag)...
            switch (pkPartition->m_usBonesPerVertex)
            {
            case 1:
                uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT1;
                kPackParams.m_uiInSize = sizeof(float) * 1;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 2:
                uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT2;
                kPackParams.m_uiInSize = sizeof(float) * 2;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 3:
                uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
                kPackParams.m_uiInSize = sizeof(float) * 3;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 4:
                uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
                kPackParams.m_uiInSize = sizeof(float) * 3;
                kPackParams.m_uiInStride = sizeof(float) * 4;
                break;
            }
            kPackParams.m_pvInData = (void*)pkPartition->m_pfWeights;
        }
        break;
    case SHADERPARAM_NI_BLENDINDICES:
        {
            if (pkPartition == 0)
            {
                //  No partition - no bones...
                assert(0);
                return 0;
            }

            if (pkPartition->m_pucBonePalette == 0)
            {
                //  No indices
                assert(0);
                return 0;
            }

            //  Make sure we are clear here...
            assert(pkPartition->m_usBonesPerVertex >= 1);
            assert(pkPartition->m_usBonesPerVertex <= 
                NiD3DRenderer::HW_BONE_LIMIT);

            //  Determine the bone index count (and FVF flag)...
            switch (pkPartition->m_usBonesPerVertex)
            {
            case 1:
                uiDataType = NiRendererExtraData::RED_NITYPE_UBYTE1;
                kPackParams.m_uiInSize = sizeof(unsigned char) * 1;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 2:
                uiDataType = NiRendererExtraData::RED_NITYPE_UBYTE2;
                kPackParams.m_uiInSize = sizeof(unsigned char) * 2;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 3:
                uiDataType = NiRendererExtraData::RED_NITYPE_UBYTE3;
                kPackParams.m_uiInSize = sizeof(unsigned char) * 3;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            case 4:
                uiDataType = NiRendererExtraData::RED_NITYPE_UBYTE4;
                kPackParams.m_uiInSize = sizeof(unsigned char) * 4;
                kPackParams.m_uiInStride = kPackParams.m_uiInSize;
                break;
            }
            kPackParams.m_pvInData = (void*)pkPartition->m_pucBonePalette;
        }
        break;
    case SHADERPARAM_NI_COLOR:
        kPackParams.m_pvInData = (void*)pkData->GetColors();
        kPackParams.m_uiInSize = sizeof(NiColorA);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT4;
        break;
    case SHADERPARAM_NI_TEXCOORD0:
    case SHADERPARAM_NI_TEXCOORD1:
    case SHADERPARAM_NI_TEXCOORD2:
    case SHADERPARAM_NI_TEXCOORD3:
    case SHADERPARAM_NI_TEXCOORD4:
    case SHADERPARAM_NI_TEXCOORD5:
    case SHADERPARAM_NI_TEXCOORD6:
    case SHADERPARAM_NI_TEXCOORD7:
        kPackParams.m_pvInData = (void*)pkData->GetTextureSet(
            pkEntry->m_eInput - SHADERPARAM_NI_TEXCOORD0);
        kPackParams.m_uiInSize = sizeof(NiPoint2);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT2;
        break;
    case SHADERPARAM_NI_BINORMAL:
        kPackParams.m_pvInData = 
            (void*)(pkData->GetNormals() + pkData->GetVertexCount());
        kPackParams.m_uiInSize = sizeof(NiPoint3);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
        break;
    case SHADERPARAM_NI_TANGENT:
        kPackParams.m_pvInData = 
            (void*)(pkData->GetNormals() + 2 * pkData->GetVertexCount());
        kPackParams.m_uiInSize = sizeof(NiPoint3);
        kPackParams.m_uiInStride = kPackParams.m_uiInSize;
        uiDataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
        break;
    default:
        {
            if (pkEntry->m_eInput & SHADERPARAM_EXTRA_DATA_MASK)
            {
                unsigned int uiStream = pkEntry->m_eInput & 
                    ~SHADERPARAM_EXTRA_DATA_MASK;
                
                kPackParams.m_pvInData = 
                    (void*)(pkExtraData->GetDataStreamData(uiStream));
                kPackParams.m_uiInSize = 
                    pkExtraData->GetDataStreamUnitSize(uiStream);
                kPackParams.m_uiInStride = 
                    pkExtraData->GetDataStreamStride(uiStream);
                uiDataType = pkExtraData->GetDataStreamType(uiStream);
            }
        }
        break;
    }

    pfnPack = pkPackEntry->m_kPackFunctions.GetAt(uiDataType);
    if (pfnPack == 0)
    {
        //  No packing function for this combination!
        //  Probably don't want to assert, just 'fail'.
        assert(0);
        return 0;
    }

    if (pkPartition && (pkEntry->m_eInput != SHADERPARAM_NI_BLENDWEIGHT) &&
        (pkEntry->m_eInput != SHADERPARAM_NI_BLENDINDICES))
        kPackParams.m_pusVertexMap = pkPartition->m_pusVertexMap;
    else
        kPackParams.m_pusVertexMap = 0;

    kPackParams.m_ePackType = pkEntry->m_eType;
    kPackParams.m_uiDataType = uiDataType;

    return pfnPack(kPackParams);
}
//---------------------------------------------------------------------------
void NiD3DShaderDeclaration::SetDefaultPackingFunctions()
{
    unsigned int uiSPType;
    unsigned int uiREDType;

    for (uiSPType = SPTYPE_FLOAT1; uiSPType < SPTYPE_COUNT; uiSPType++)
    {
        for (uiREDType = NiRendererExtraData::RED_NITYPE_INVALID;
            uiREDType < NiRendererExtraData::RED_NITYPE_COUNT; 
            uiREDType++)
        {
            SetDefaultPackingFunction((ShaderParameterType)uiSPType,
                uiREDType);
        }
    }
}

//---------------------------------------------------------------------------
//  Default data packing functions
//---------------------------------------------------------------------------
#define _PACK_ILLEGALCOMBINATION_ASSERT_
//#define _PACK_ILLEGALCOMBINATION_ZERO_
//#define _PACK_ILLEGALCOMBINATION_NOTHING_
//---------------------------------------------------------------------------
unsigned int NiD3DShaderDeclaration::Pack_IllegalCombination(
    PackingParameters& kParams)
{
    //  Allow for customer to determine what to do here...
#if defined(_PACK_ILLEGALCOMBINATION_ASSERT_)
    //  Throw an assertion to indicate an invalid pack.
    assert(0);
    return 0;
#endif  //#if defined(_PACK_ILLEGALCOMBINATION_ASSERT_)

#if defined(_PACK_ILLEGALCOMBINATION_NOTHING_)
    //  Pack nothing here, and don't increase the size
    return 0;
#endif  //#if defined(_PACK_ILLEGALCOMBINATION_NOTHING_)

#if defined(_PACK_ILLEGALCOMBINATION_ZERO_)
    //  Pack zeros into the data...
    unsigned int uiPacked = 0;
    unsigned char* pucData = (unsigned char*)(kParams.m_pvOutData);

    for (unsigned short us = 0; us < kParams.m_usCount; us++)
    {
        memset((void*)pucData, 0, kParams.m_uiOutSize);
        pucData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
#endif  //#if defined(_PACK_ILLEGALCOMBINATION_ZERO_)
}
//---------------------------------------------------------------------------
//  Packing an equal number of equal type ins to out...
unsigned int NiD3DShaderDeclaration::Pack_DirectMapping(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Assumes that the in and out sizes are the same!
    assert(kParams.m_uiInSize == kParams.m_uiOutSize);
    assert(kParams.m_pusVertexMap == 0);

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

    for (unsigned short us = 0; us < kParams.m_usCount; us++)
    {
        memcpy(pucOutData, pucInData, kParams.m_uiInSize);

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a greater number of in parameters into the out fields.
//  Drop the additional in values.
//  These MUST be the same type.
unsigned int NiD3DShaderDeclaration::Pack_DropInFields(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Assumes that the in size is greater than the out size are the same!
    assert(kParams.m_uiInSize > kParams.m_uiOutSize);
    assert(kParams.m_pusVertexMap == 0);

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

    for (unsigned short us = 0; us < kParams.m_usCount; us++)
    {
        //  Drop the additional input fields...
        memcpy(pucOutData, pucInData, kParams.m_uiOutSize);

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Float output packers
//---------------------------------------------------------------------------
//  Packing in > out floats, dropping additional ins
unsigned int NiD3DShaderDeclaration::Pack_Float_DropIns(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize < kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;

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

    if (pusVertMap)
    {
        pfOutData = (float*)(pucOutData);
        unsigned short usMapIndex = 0;

        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfInData = &(((float*)(pucInData))[pusVertMap[usMapIndex++]]);
            memcpy(pfOutData, pfInData, kParams.m_uiOutSize);
            
            pfOutData += kParams.m_uiInStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            //  
            memcpy(pucOutData, pucInData, kParams.m_uiOutSize);

            pucInData += kParams.m_uiInStride;
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing in < out floats, filling the additional outs w/ 0.0f
unsigned int NiD3DShaderDeclaration::Pack_Float_ExtraOutsToZero(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize < kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    unsigned short usExtraOuts = usOutFloats - usInFloats;
    unsigned short usExtra;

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

    if (pusVertMap)
    {
        pfOutData = (float*)(pucOutData);
        unsigned short usMapIndex = 0;

        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfInData = &(((float*)(pucInData))[
                pusVertMap[usMapIndex++] * usInFloats]);
            memcpy(pfOutData, pfInData, kParams.m_uiInSize);
            
            pfOutData += kParams.m_uiInStride;

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 0.0f;

            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            //  
            memcpy(pucOutData, pucInData, kParams.m_uiInSize);

            pfOutData = (float*)(pucOutData + kParams.m_uiInSize);

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 0.0f;

            pucInData += kParams.m_uiInStride;
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing in < out floats, filling the additional outs w/ 1.0f
unsigned int NiD3DShaderDeclaration::Pack_Float_ExtraOutsToOne(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize < kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    unsigned short usExtraOuts = usOutFloats - usInFloats;
    unsigned short usExtra;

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

    if (pusVertMap)
    {
        pfOutData = (float*)(pucOutData);
        unsigned short usMapIndex = 0;

        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfInData = &(((float*)(pucInData))[
                pusVertMap[usMapIndex++] * usInFloats]);
            memcpy(pfOutData, pfInData, kParams.m_uiInSize);
            
            pfOutData += kParams.m_uiInStride;

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 1.0f;

            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            //  
            memcpy(pucOutData, pucInData, kParams.m_uiInSize);

            pfOutData = (float*)(pucOutData + kParams.m_uiInSize);

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 1.0f;

            pucInData += kParams.m_uiInStride;
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a float to float. Direct Mapping...
unsigned int NiD3DShaderDeclaration::Pack_FloatToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize == kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    unsigned short usExtraOuts = usOutFloats - usInFloats;

    assert(usExtraOuts == 0);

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

    if (pusVertMap)
    {
        unsigned short usMapIndex = 0;
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfOutData = (float*)(pucOutData);
            pfInData = &(((float*)(pucInData))[
                pusVertMap[usMapIndex++] * usInFloats]);
            memcpy(pfOutData, pfInData, kParams.m_uiInSize);
        
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            //  
            memcpy(pucOutData, pucInData, kParams.m_uiInSize);

            pucInData += kParams.m_uiInStride;
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a long to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_LONG_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_LongToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_LONG4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInLongs - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_FLOAT(*plInData, *pfOutData);
            pfOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a long to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_ULONG_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_ULONG4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInLongs - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_FLOAT(*plInData, *pfOutData);
            pfOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a short to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_SHORT_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_ShortToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_SHORT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInShorts - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_SHORT_TO_FLOAT(*psInData, *pfOutData);
            pfOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a short to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_USHORT_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_USHORT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInShorts - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_USHORT_TO_FLOAT(*psInData, *pfOutData);
            pfOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a byte to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_BYTE_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_ByteToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_BYTE4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInBytes - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_BYTE_TO_FLOAT(*pbyInData, *pfOutData);
            pfOutData++;
            pbyInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Packing a byte to a float. Handles count differences w/in the function.
//  Uses the macro NIPACKER_UBYTE_TO_FLOAT
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToFloat(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_UBYTE4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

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
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInBytes - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_UBYTE_TO_FLOAT(*pbyInData, *pfOutData);
            pfOutData++;
            pbyInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  UByteColor output packers
//---------------------------------------------------------------------------
//  UByte is a D3DCOLOR...
//  Float - assumes there will be 3 or 4 floats per color...
//  order Red,Green,Blue<,Alpha>
unsigned int NiD3DShaderDeclaration::Pack_FloatToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    unsigned int* puiOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_FLOAT3);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_FLOAT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_FLOAT1 + 1;
    
    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        puiOutData = (unsigned int*)(pucOutData);

        if (usInFloats == 3)
        {
            if (pfInData)
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, pfInData[0], pfInData[1], 
                    pfInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, 1.0f, 1.0f, 1.0f, 
                    *puiOutData);
            }
        }
        else
        {
            if (pfInData)
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(pfInData[3], pfInData[0], 
                    pfInData[1], pfInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, 1.0f, 1.0f, 1.0f, 
                    *puiOutData);
            }
        }

        if (pfInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Long - assumes one long per color (already calculated...)
unsigned int NiD3DShaderDeclaration::Pack_LongToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    unsigned int* puiOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType == NiRendererExtraData::RED_NITYPE_LONG1);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (plInData)
        {
            NIPACKER_LONG_TO_UBYTECOLOR(*plInData, *puiOutData);
        }
        else
        {
            NIPACKER_LONG_TO_UBYTECOLOR(0xffffffff, *puiOutData);
        }

        if (plInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Long - assumes one long per color (already calculated...)
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    unsigned int* puiOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType == NiRendererExtraData::RED_NITYPE_ULONG1);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (plInData)
        {
            NIPACKER_ULONG_TO_UBYTECOLOR(*plInData, *puiOutData);
        }
        else
        {
            NIPACKER_ULONG_TO_UBYTECOLOR(0xffffffff, *puiOutData);
        }

        if (plInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Assumes that there a 3 or 4 shorts per output color.
//  Ordering to be R,G,B<,A>
//  Will truncate the shorts to form the color.
unsigned int NiD3DShaderDeclaration::Pack_ShortToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    unsigned int* puiOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_SHORT3);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_SHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_SHORT1 + 1;

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (usInShorts == 3)
        {
            if (psInData)
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, psInData[0], psInData[1], 
                    psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }
        else
        {
            if (psInData)
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(psInData[3], psInData[0], 
                    psInData[1], psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }

        if (psInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Assumes that there a 3 or 4 shorts per output color.
//  Ordering to be R,G,B<,A>
//  Will truncate the shorts to form the color.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    unsigned int* puiOutData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_USHORT3);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_USHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_USHORT1 + 1;

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (usInShorts == 3)
        {
            if (psInData == 0)
            {
                NIPACKER_USHORT_TO_UBYTECOLOR(0xFFFF, psInData[0], psInData[1], 
                    psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }
        else
        {
            if (psInData == 0)
            {
                NIPACKER_USHORT_TO_UBYTECOLOR(psInData[3], psInData[0], 
                    psInData[1], psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }

        if (psInData == 0)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Assumes that there a 3 or 4 bytes per output color.
//  Ordering to be R,G,B<,A>
unsigned int NiD3DShaderDeclaration::Pack_ByteToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_BYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0xFF, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_BYTE1 + 1;
    unsigned short usOutBytes = 4;
    
    short sDiff = usInBytes - usOutBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutBytes;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);

        for (us = 0; us < usPackCount; us++)
            *pucOutData++ = *pbyInData++;

        //  Fill empty outs, if needed
        for (us; us < usOutBytes; us++)
            *pucOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
//  Assumes that there a 3 or 4 bytes per output color.
//  Ordering to be R,G,B<,A>
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToUByteColor(
    PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Safety check!
    assert(kParams.m_uiDataType >= NiRendererExtraData::RED_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= NiRendererExtraData::RED_NITYPE_UBYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0xFF, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiRendererExtraData::RED_NITYPE_UBYTE1 + 1;
    unsigned short usOutBytes = 4;
    
    short sDiff = usInBytes - usOutBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutBytes;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        for (us = 0; us < usPackCount; us++)
            pucOutData[us] = pucInData[us];

        //  Fill empty outs, if needed
        for (us; us < usOutBytes; us++)
            pucOutData[us] = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}
//---------------------------------------------------------------------------
