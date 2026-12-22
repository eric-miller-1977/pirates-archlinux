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
//---------------------------------------------------------------------------
#include "ObjectPickShader.h"

//---------------------------------------------------------------------------
unsigned int ObjectPickShader::ms_uiColorIncrement = 0x00000002;
unsigned int ObjectPickShader::ms_uiPickDataAllocBlockSize = 16;
//---------------------------------------------------------------------------
ObjectPickShader::ObjectPickShader() :
    m_pkCurrentGeometry(NULL),
    m_pkObjectPickDataFreePool(NULL)
{
    //  Create the local stages and passes we will use...
    CreateStagesAndPasses();

    // Setup the geometry array
    m_pkColorObjectMap = new NiTMap<unsigned int, ObjectPickData*>;
    assert(m_pkColorObjectMap);

    m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    m_pkRenderStateGroup->SetRenderState(D3DRS_LIGHTING, FALSE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, TRUE, true);
    m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE, true);
}
//---------------------------------------------------------------------------
ObjectPickShader::~ObjectPickShader()
{
    m_kPasses.RemoveAll();

    FreeObjectPickData();
}
//---------------------------------------------------------------------------
unsigned int ObjectPickShader::PreProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkBuffData, pkState,
        pkEffects, kWorld, kWorldBound);

    m_uiSetConstantsCount = 0;

    m_uiLastColor = 0x00000000;
    m_uiNextColor = 0x00000000;

    m_pkCurrentGeometry = 0;
    m_uiGeometryIndex = 0;

    ResetColorObjectMap();

    return 0;
}
//---------------------------------------------------------------------------
unsigned int ObjectPickShader::SetupShaderPrograms(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    NiD3DShader::SetupShaderPrograms(pkGeometry, pkSkin, pkPartition, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound);

    //  Determine a color for the object and assign it
    unsigned int uiColor = DetermineNextAvailableColor();
    m_pkD3DRenderState->SetRenderState(D3DRS_TEXTUREFACTOR, uiColor);

    if (!m_pkObjectPickDataFreePool)
        AllocateObjectPickDataBlock();
    assert(m_pkObjectPickDataFreePool);

    ObjectPickData* pkPickData = m_pkObjectPickDataFreePool;
    if (m_pkObjectPickDataFreePool->m_pkNext)
        m_pkObjectPickDataFreePool = m_pkObjectPickDataFreePool->m_pkNext;
    else
        m_pkObjectPickDataFreePool = 0;

    m_pkCurrentGeometry = pkPartition ? 
        m_kGeometryArray.GetAt(m_uiGeometryIndex) : pkGeometry;
    m_uiGeometryIndex++;

    pkPickData->m_pkNext = 0;
    pkPickData->m_pkPrev = 0;
    pkPickData->m_pkGeometry = m_pkCurrentGeometry;

    // This is to eliminate issues with the alpha value read from the
    // back buffer. On some cards, it will be 0, on others 0xff...
    uiColor |= 0xff000000;
    m_pkColorObjectMap->SetAt(uiColor, pkPickData);

    m_pkCurrentGeometry = 0;

    m_uiSetConstantsCount++;

    return 0;
}
//---------------------------------------------------------------------------
unsigned int ObjectPickShader::PostProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    NiD3DShader::PostProcessPipeline(pkGeometry, pkSkin, pkBuffData, 
        pkState, pkEffects, kWorld, kWorldBound);

    return 0;
}
//---------------------------------------------------------------------------
void ObjectPickShader::ResetGeometryIndex()
{
    m_uiGeometryIndex = 0;
}
//---------------------------------------------------------------------------
void ObjectPickShader::SetCurrentGeometry(NiGeometry* pkGeometry)
{
    m_kGeometryArray.SetAtGrow(m_uiGeometryIndex++, pkGeometry);
    m_pkCurrentGeometry = pkGeometry;
}
//---------------------------------------------------------------------------
ObjectPickShader::ObjectPickData* ObjectPickShader::GetPickData(
    unsigned int uiColor)
{
    assert(m_pkColorObjectMap);

    ObjectPickData* pkPickData;

    // This is to eliminate issues with the alpha value read from the
    // back buffer. On some cards, it will be 0, on others 0xff...
    uiColor |= 0xff000000;
    if (m_pkColorObjectMap->GetAt(uiColor, pkPickData))
        return pkPickData;

    return NULL;
}
//---------------------------------------------------------------------------
bool ObjectPickShader::CreateStagesAndPasses()
{
    NiD3DPassPtr spPass = NiD3DPass::CreateNewPass();
    assert(spPass);

    NiD3DTextureStagePtr spStage = NiD3DTextureStage::CreateNewStage();
    assert(spStage);

    //  Preset the stages
    PresetStages(spStage);

    spPass->AppendStage(spStage);
    m_kPasses.SetAt(0, spPass);
    m_uiPassCount = 1;

    return true;
}
//---------------------------------------------------------------------------
bool ObjectPickShader::PresetStages(NiD3DTextureStage* pkStage)
{
    pkStage->SetStage(0);
    pkStage->SetTexture(0);
    pkStage->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    pkStage->SetStageState(D3DTSS_COLORARG1, D3DTA_TFACTOR);
    pkStage->SetStageState(D3DTSS_COLORARG2, D3DTA_DIFFUSE);

    pkStage->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    pkStage->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TFACTOR);
    pkStage->SetStageState(D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    pkStage->SetStageState(D3DTSS_TEXCOORDINDEX, 0);
    
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSU, 
        D3DTADDRESS_WRAP);
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSV, 
        D3DTADDRESS_WRAP);
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_ADDRESSW, 
        D3DTADDRESS_WRAP);
    
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_MAGFILTER, 
        D3DTEXF_LINEAR);
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_MINFILTER, 
        D3DTEXF_LINEAR);
    pkStage->SetSamplerState(NiD3DRenderState::NISAMP_MIPFILTER, 
        D3DTEXF_NONE);

    pkStage->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);

    return true;
}
//---------------------------------------------------------------------------
unsigned int ObjectPickShader::DetermineNextAvailableColor()
{
    m_uiLastColor  = m_uiNextColor;
    m_uiNextColor += ms_uiColorIncrement;

    return m_uiNextColor;
}
//---------------------------------------------------------------------------
void ObjectPickShader::ResetGeometryArray()
{
    m_kGeometryArray.RemoveAll();
}
//---------------------------------------------------------------------------
void ObjectPickShader::ResetColorObjectMap()
{
    ObjectPickData* pkPickData;

    //  Empty the map and put the entries on the free list
    unsigned int uiColor;
    NiTMapIterator pos = m_pkColorObjectMap->GetFirstPos();
    while (pos)
    {
        m_pkColorObjectMap->GetNext(pos, uiColor, pkPickData);
        if (pkPickData)
        {
            if (m_pkObjectPickDataFreePool)
                m_pkObjectPickDataFreePool->m_pkPrev = pkPickData;
            pkPickData->m_pkNext = m_pkObjectPickDataFreePool;
            m_pkObjectPickDataFreePool = pkPickData;

            pkPickData->m_pkGeometry = 0;
        }
    }
    m_pkColorObjectMap->RemoveAll();
}
//---------------------------------------------------------------------------
void ObjectPickShader::AllocateObjectPickDataBlock()
{
    ObjectPickData* pkPickData;

    for (unsigned int ui = 0; ui < ms_uiPickDataAllocBlockSize; ui++)
    {
        pkPickData = new ObjectPickData();

        if (m_pkObjectPickDataFreePool)
            m_pkObjectPickDataFreePool->m_pkPrev = pkPickData;
        pkPickData->m_pkNext = m_pkObjectPickDataFreePool;
        m_pkObjectPickDataFreePool = pkPickData;
    }
}
//---------------------------------------------------------------------------
void ObjectPickShader::FreeObjectPickData()
{
    //  Empty the free list
    ObjectPickData* pkPickData = m_pkObjectPickDataFreePool;
    ObjectPickData* pkNextPickData;
    while(pkPickData)
    {
        pkNextPickData = pkPickData->m_pkNext;
        delete pkPickData;
        pkPickData = pkNextPickData;
    }
    m_pkObjectPickDataFreePool = 0;

    //  Empty and delete the map
    unsigned int uiColor;
    NiTMapIterator pos = m_pkColorObjectMap->GetFirstPos();
    while (pos)
    {
        m_pkColorObjectMap->GetNext(pos, uiColor, pkPickData);
        if (pkPickData)
            delete pkPickData;
    }
    m_pkColorObjectMap->RemoveAll();
    delete m_pkColorObjectMap;
    m_pkColorObjectMap = 0;
}
//---------------------------------------------------------------------------
