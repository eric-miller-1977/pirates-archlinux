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

#include "NiD3DShader.h"
#include "NiD3DPass.h"
#include "NiD3DShaderDeclaration.h"
#include "NiD3DRenderStateGroup.h"
#include "NiD3DRendererHeaders.h"
#include "NiD3DSCM_Pixel.h"
#include "NiD3DSCM_Vertex.h"
#include "NiD3DError.h"
#include "NiVBChip.h"
#include "NiD3DShaderProgramFactory.h"
#include "NiD3DShaderFactory.h"

#if defined(_DX8)
    #include "NiDX8PropertyData.h"
#elif defined(_DX9)
    #include "NiDX9PropertyData.h"
#elif defined(_XBOX)
    #include "NiXBoxPropertyData.h"
    #include "NiXBoxVBCache.h"
#endif

const char* NiD3DShader::m_pcNDLShaderMapName = "__NDL_SCMData";

NiImplementRTTI(NiD3DShader, NiD3DShaderInterface);
//---------------------------------------------------------------------------
NiD3DShader::~NiD3DShader()
{
    if (m_pszName && strcmp(m_pszName, ""))
    {
        NiD3DShaderFactory* pkShaderFactory = 
            NiD3DShaderFactory::GetD3DShaderFactory();

        // Attempt to remove the shader wherever it has been added
        if (this == 
            pkShaderFactory->FindShader(m_pszName, GetImplementation()))
        {
            pkShaderFactory->RemoveShader(m_pszName, GetImplementation());
        }
        if (GetIsBestImplementation() && (this ==
            pkShaderFactory->FindShader(m_pszName, 
            NiShader::DEFAULT_IMPLEMENTATION)))
        {
            pkShaderFactory->RemoveShader(m_pszName, 
                NiShader::DEFAULT_IMPLEMENTATION);
        }
    }
    if (m_pkD3DRenderer)
        m_pkD3DRenderer->ReleaseD3DShader(this);

    m_bInitialized = false;
    NiD3DRenderStateGroup::ReleaseRenderStateGroup(m_pkRenderStateGroup);
    m_uiCurrentPass = 0;
    m_uiPassCount = 0;
    for (unsigned int ui = 0; ui < m_kPasses.GetSize(); ui++)
    {
        m_kPasses.SetAt(ui, 0);
    }

    m_kPasses.RemoveAll();
}
//---------------------------------------------------------------------------
bool NiD3DShader::Initialize(NiD3DRenderer* pkRenderer)
{
    // If we aren't given a valid renderer, we can't work!
    if (!pkRenderer)
        return false;

    // Setup the renderer access pointers
    NiD3DShaderInterface::Initialize(pkRenderer);

    // By default, we don't do anything in this call. (At the current moment)
    // A derived class would want to load any shader files at this point,
    // as well as any other 'miscellaneous' data it requires. This call is
    // provided to allow for shaders to be instantiated during streaming,
    // but not initialized. This prevents the shader from interfering with
    // load times by requiring a random seek during the loading of a nif 
    // file.

    // Set the flag indicating we are initialized
    m_bInitialized = true;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::FirstPass()
{
    // Open first pass
    m_uiCurrentPass = 0;
    m_spCurrentPass = m_kPasses.GetAt(m_uiCurrentPass);

    return m_uiPassCount;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::NextPass()
{
    // Close out the current pass
    if (m_spCurrentPass != NULL)
        m_spCurrentPass->PostProcessRenderingPass(m_uiCurrentPass);

    // Advance to the next pass
    m_uiCurrentPass++;
    if (m_uiCurrentPass == m_uiPassCount)
        return 0;

    m_spCurrentPass = m_kPasses.GetAt(m_uiCurrentPass);

    return (m_uiPassCount - m_uiCurrentPass);
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::PreProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, 
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Safety catch - fail if the shader hasn't been initialized
    if (!m_bInitialized)
    {
        return 0xFFFFFFFF;
    }

    if (m_bUsesNiRenderState)
    {
        // UPdate the render state
        m_pkD3DRenderState->UpdateRenderState(pkState);
    }

    if (m_bUsesNiLightState)
    {
        // Update the light state
        if (m_pkD3DRenderer->GetLightManager())
        {
            m_pkD3DRenderer->GetLightManager()->SetState(pkEffects, 
                pkState->GetTexturing(), pkState->GetVertexColor());
        }
    }

    // Set the 'global' rendering states
    if (m_pkRenderStateGroup != NULL)
    {
        NiD3DError kErr = m_pkRenderStateGroup->SetRenderStates();
    }

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::UpdatePipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, 
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // By default, nothing to do in UpdatePipline

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::SetupRenderingPass(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, 
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    unsigned int uiRet = 0;

    // Setup the current pass
    uiRet = m_spCurrentPass->SetupRenderingPass(pkGeometry, pkSkin, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound);

    return uiRet;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::SetupTransformations(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    if (pkPartition)
    {
        if (m_uiCurrentPass == 0)
            m_pkD3DRenderer->CalculateBoneMatrices(pkSkin, kWorld);

        m_pkD3DRenderState->SetBoneCount(pkPartition->m_usBonesPerVertex);
        m_pkD3DRenderer->SetSkinnedModelTransforms(pkSkin, pkPartition, 
            kWorld);
    }
    else if (m_uiCurrentPass == 0 || m_pkD3DRenderer->GetBatchRendering())
    {
        m_pkD3DRenderState->SetBoneCount(0);
        m_pkD3DRenderer->SetModelTransform(kWorld);
    }

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::SetupShaderPrograms(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound)
{
    unsigned int uiRet = 0;

    // If there is an NiSCMExtraData object on this geometry, we want to 
    // reset the iterator to 0 so we can hit that cache when we set 
    // attribute constants.
    ResetSCMExtraData(pkGeometry);

    // Setup the shader programs and constants for the current pass.
    // If this is the first pass, then also set the 'global' constants
    // and render states.
    // Set the shader constants
    uiRet = m_spCurrentPass->SetupShaderPrograms(pkGeometry, pkSkin, 
        pkPartition, pkBuffData, pkState, pkEffects, kWorld, kWorldBound, 
        m_uiCurrentPass);

    // Now that the shaders have been set, if there are any 'global' 
    // mappings, set them now. This has to occur now since the pixel
    // shader has to be set prior to setting pixel shader constants.
    // This must be done every pass, since using a different shader on
    // a different pass may require constant remapping.
    NiD3DError eErr = NISHADERERR_OK;

    // Pixel shader mappings
    if (m_spPixelConstantMap && m_spCurrentPass->GetPixelShader())
    {
        eErr = m_spPixelConstantMap->SetShaderConstants(
            m_spCurrentPass->GetPixelShader(), pkGeometry, pkSkin, 
            pkPartition, pkBuffData, pkState, pkEffects, kWorld, kWorldBound, 
            m_uiCurrentPass, true);
    }

    // Vertex shader mappings
    if (m_spVertexConstantMap && m_spCurrentPass->GetVertexShader())
    {
        eErr = m_spVertexConstantMap->SetShaderConstants(
            m_spCurrentPass->GetVertexShader(), pkGeometry, pkSkin, 
            pkPartition, pkBuffData, pkState, pkEffects, kWorld, kWorldBound, 
            m_uiCurrentPass, true);
    }

    // On the FIRST pass only:
    if (m_uiCurrentPass == 0)
    {
        if (m_spShaderDecl)
        {
            m_pkD3DRenderState->SetDeclaration(
                m_spShaderDecl->GetD3DDeclaration());
        }
    }

    return uiRet;
}
//---------------------------------------------------------------------------
NiGeometryBufferData* NiD3DShader::PrepareGeometryForRendering(
    NiGeometry* pkGeometry, const NiSkinPartition::Partition* pkPartition,
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState)
{
    assert (pkBuffData);
    // On the first pass, the geometry should be packed. This call is a 
    // safety net to catch geometry that was not precached.
    // If the geometry has already been packed, this part of the function 
    // will quick-out.
    // 
    // Special case: volatile HW-skinned geometry must be repacked each pass
    //
    // Each pass, the stream sources and index buffers (if they apply) should
    // be set in this function.
    if (pkGeometry != NULL && (m_uiCurrentPass == 0 || 
        (pkGeometry->GetConsistency() == NiGeometryData::VOLATILE &&
        pkPartition != NULL)))
    {
        NiRendererExtraData* pkExtraData = NULL;

        NiRendererSpecificProperty* pkRSProp = 
            (NiRendererSpecificProperty*)pkState->GetRendererSpecific();

        if (pkRSProp)
        {
#if defined(_DX8)
            NiDX8PropertyData* pkRenderData = (NiDX8PropertyData*)
                pkRSProp->GetRendererData(NI_DX8_RENDER_ID);
#elif defined(_DX9)
            NiDX9PropertyData* pkRenderData = (NiDX9PropertyData*)
                pkRSProp->GetRendererData(NI_DX9_RENDER_ID);
#elif defined(_XBOX)
            NiXBoxPropertyData* pkRenderData = (NiXBoxPropertyData*)
                pkRSProp->GetRendererData(NI_XBOX_RENDER_ID);
#endif
            if (pkRenderData)
            {
                pkExtraData = pkRenderData->GetExtraData();
            }
        }

        NiGeometryData* pkData = pkGeometry->GetModelData();
        NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();

        if (pkPartition)
        {
            NiSkinPartition::Partition* pkSkinPartition = 
                (NiSkinPartition::Partition*)pkPartition;

            pkBuffData = pkPartition->m_pkBuffData;

            m_pkD3DRenderer->PackSkinnedGeometryBuffer(pkBuffData,
                pkData, pkSkinInstance, pkSkinPartition,
                m_spShaderDecl, pkExtraData);
        }
        else
        {
            pkBuffData = pkData->GetRendererData();

            m_pkD3DRenderer->PackGeometryBuffer(pkBuffData, pkData, 
                pkSkinInstance, m_spShaderDecl, pkExtraData);
        }
    }

    if (pkBuffData)
    {
        // Set the streams
#if defined(_XBOX)
        unsigned int ui;
        for (ui = 0; ui < pkBuffData->GetStreamCount(); ui++)
        {
            NiXBoxVBCacheEntry* pkVBCacheEntry = 
                m_pkVBCache->GetVBEntry(pkBuffData->GetVBChip(ui));
            assert(pkVBCacheEntry);
            m_pkD3DRenderState->SetStreamSource(ui, 
                pkVBCacheEntry->GetD3DVertexBuffer(), 
                pkBuffData->GetVertexStride(ui));
        }

#elif defined(_DX9)
        for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
        {
            m_pkD3DDevice->SetStreamSource(i, 
                pkBuffData->GetVBChip(i)->GetVB(), 0, 
                pkBuffData->GetVertexStride(i));
        }
        m_pkD3DDevice->SetIndices(pkBuffData->GetIB());
#elif defined(_DX8)
        for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
        {
            m_pkD3DDevice->SetStreamSource(i, 
                pkBuffData->GetVBChip(i)->GetVB(), 
                pkBuffData->GetVertexStride(i));
        }
        m_pkD3DDevice->SetIndices(pkBuffData->GetIB(), 
            pkBuffData->GetBaseVertexIndex());
#endif
    }

    return pkBuffData;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShader::PostProcessPipeline(NiGeometry* pkGeometry, 
    const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, 
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Restore the 'global' rendering states
    if (m_pkRenderStateGroup != NULL)
    {
        NiD3DError kErr = m_pkRenderStateGroup->RestoreRenderStates();
    }

    return 0;
}
//---------------------------------------------------------------------------
NiD3DShaderDeclaration* NiD3DShader::GetShaderDecl() const
{
    return m_spShaderDecl;
}
//---------------------------------------------------------------------------
void NiD3DShader::SetShaderDecl(NiD3DShaderDeclaration* pkShaderDecl)
{
    m_spShaderDecl = pkShaderDecl;
}
//---------------------------------------------------------------------------
void NiD3DShader::ResetPasses()
{
    for (unsigned int i = 0; i < m_uiPassCount; i++)
        m_kPasses.SetAt(i, 0);

    m_spCurrentPass = NULL;
    m_uiCurrentPass = 0;
    m_uiPassCount = 0;
}
//---------------------------------------------------------------------------
void NiD3DShader::InitializePools()
{
    NiD3DPass::InitializePools();
    NiD3DTextureStage::InitializePools();
}
//---------------------------------------------------------------------------
void NiD3DShader::ShutdownPools()
{
    // Needs to be called by Ni***RendererSDM::Shutdown so all passes and
    // stages are destroyed before the pools.
    NiD3DPass::ShutdownPools();
    NiD3DTextureStage::ShutdownPools();
}
//---------------------------------------------------------------------------
bool NiD3DShader::SetupGeometry(NiGeometry* pkGeometry)
{
    // Fill this in with the geometry getting assigned 'default' extra
    // data instances the shader expects to see. By default, NiD3DShader
    // simply sets up the NiSCMExtraData so that the engine does not have
    // to call strcmp too many times when rendering.
    SetupSCMExtraData(this, pkGeometry);

    return true;
}
//---------------------------------------------------------------------------
void NiD3DShader::DestroyRendererData()
{
    for (unsigned int i = 0; i < m_uiPassCount; i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass)
        {
            NiD3DPixelShader* pkPS = pkPass->GetPixelShader();
            if (pkPS)
                pkPS->DestroyRendererData();

            NiD3DVertexShader* pkVS = pkPass->GetVertexShader();
            if (pkVS)
                pkVS->DestroyRendererData();
        }
    }
    m_bInitialized = false;
}
//---------------------------------------------------------------------------
void NiD3DShader::RecreateRendererData()
{
    if (!m_pkD3DRenderer)
    {
        assert(!"NiD3DShader::RecreateRendererData> Invalid renderer!");
        return;
    }

    for (unsigned int i = 0; i < m_uiPassCount; i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass)
        {
            NiD3DPixelShader* pkPS = pkPass->GetPixelShader();
            if (pkPS)
                pkPS->RecreateRendererData();

            NiD3DVertexShader* pkVS = pkPass->GetVertexShader();
            if (pkVS)
                pkVS->RecreateRendererData();
        }
    }
    m_bInitialized = true;
}
//---------------------------------------------------------------------------
bool NiD3DShader::GetVSPresentAllPasses() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetVertexShader() == NULL)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShader::GetVSPresentAnyPass() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetVertexShader())
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiD3DShader::GetPSPresentAllPasses() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetPixelShader() == NULL)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShader::GetPSPresentAnyPass() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetPixelShader())
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiD3DShader::SetupSCMExtraData(NiD3DShader* pkD3DShader,
    NiGeometry* pkGeometry)
{
    // Remove any previous instances of the extra data cache.
    pkGeometry->RemoveExtraData(m_pcNDLShaderMapName);

    // Determine the number of entries and allocate a new instance so that
    // we get a tightly packed array of entries.
    unsigned int uiNumVertexEntries = 0;
    unsigned int uiNumPixelEntries = 0;
    unsigned int uiCount = 0;

    // Establish the number of entries in the global constant map times the
    // number of passes.

    // Vertex Shader Constants
    if (pkD3DShader->m_spVertexConstantMap != 0)
    {
        unsigned int uiCount = 
            pkD3DShader->m_spVertexConstantMap->GetEntryCount();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            NiD3DShaderConstantMapEntry* pkEntry = 
                pkD3DShader->m_spVertexConstantMap->GetEntryAtIndex(ui);
            if (pkEntry && pkEntry->IsAttribute())
            {
                ++uiNumVertexEntries;
            }
        }
        // If the passes array is not tightly packed, this could cause some
        // waste in the arrays, but that is not likely.
        uiNumVertexEntries *= pkD3DShader->m_kPasses.GetSize();
    }

    // Pixel Shader Constants
    if (pkD3DShader->m_spPixelConstantMap != 0)
    {
        unsigned int uiCount = 
            pkD3DShader->m_spPixelConstantMap->GetEntryCount();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            NiD3DShaderConstantMapEntry* pkEntry = 
                pkD3DShader->m_spPixelConstantMap->GetEntryAtIndex(ui);
            if (pkEntry && pkEntry->IsAttribute())
            {
                ++uiNumPixelEntries;
            }
        }
        // If the passes array is not tightly packed, this could cause some
        // waste in the arrays, but that is not likely.
        uiNumPixelEntries *= pkD3DShader->m_kPasses.GetSize();
    }
    
    unsigned int uiPasses;
    unsigned int uiNumPasses = pkD3DShader->m_kPasses.GetSize();
    for (uiPasses = 0; uiPasses < uiNumPasses; uiPasses++)
    {
        NiD3DPass* pkPass = pkD3DShader->m_kPasses.GetAt(uiPasses);
        if (pkPass)
        {
            // Check each pass for constant maps and then increment the entry
            // count if that entry is an attribute type entry.
			NiD3DShaderConstantMap* pkMap = pkPass->GetPixelConstantMap();
            if (pkMap)
            {
                
                unsigned int uiCount = pkMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        ++uiNumPixelEntries;
                    }
                }
            }
            
			pkMap = pkPass->GetVertexConstantMap();
			if (pkMap)
            {
                unsigned int uiCount = pkMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        ++uiNumVertexEntries;
                    }
                }
            }
        }
    }

    // Create the extra data cache table if necessary. We don't want to waste
    // time if there are no attribute type constant map entries.
    NiSCMExtraData* pkShaderExtraData = 0;
    if (uiNumVertexEntries > 0 || uiNumPixelEntries > 0)
    {
        pkShaderExtraData = new NiSCMExtraData(m_pcNDLShaderMapName, 
            uiNumVertexEntries, uiNumPixelEntries);
    }
    else
    {
        return;
    }

    // Populate the extra data with pointers. Again, we only insert entries
    // into our cache when the entry in the constant map is of the attribute
    // type.
    for (uiPasses = 0; uiPasses < uiNumPasses; uiPasses++)
    {
        NiD3DPass* pkPass = pkD3DShader->m_kPasses.GetAt(uiPasses);
        if (pkPass)
        {
            // Add global constant maps per pass so that we hit them
            // multiple times when iterating through the lists.
            if (pkD3DShader->m_spPixelConstantMap != 0)
            uiCount = pkD3DShader->m_spPixelConstantMap->GetEntryCount();
            unsigned int uiEntry;
            for (uiEntry = 0; uiEntry < uiCount; uiEntry++)
            {
                NiD3DShaderConstantMapEntry* pkEntry = 
                    pkD3DShader->
                        m_spPixelConstantMap->GetEntryAtIndex(uiEntry);
                if (pkEntry && pkEntry->IsAttribute())
                {
                    NiExtraData* pkExtra = 
                        pkGeometry->GetExtraData(pkEntry->GetKey());
                    if (pkExtra)
                    {
                        pkShaderExtraData->AddEntry(
                            pkEntry->GetShaderRegister(), 0, 
                            NiSCMExtraData::PIXEL, pkExtra, true);
                    }
                }
            }

            uiCount = 0;
	        if (pkD3DShader->m_spVertexConstantMap != 0)
                uiCount = pkD3DShader->m_spVertexConstantMap->GetEntryCount();
            for (uiEntry = 0; uiEntry < uiCount; uiEntry++)
            {
                NiD3DShaderConstantMapEntry* pkEntry = 
                    pkD3DShader->
                        m_spVertexConstantMap->GetEntryAtIndex(uiEntry);
                if (pkEntry && pkEntry->IsAttribute())
                {
                    NiExtraData* pkExtra = 
                        pkGeometry->GetExtraData(pkEntry->GetKey());
                    if (pkExtra)
                    {
                        pkShaderExtraData->AddEntry(
                            pkEntry->GetShaderRegister(),0, 
                            NiSCMExtraData::VERTEX, pkExtra, true);
                    }
                }
            }

            // Add per pass pixel shader constants.
			NiD3DSCM_Pixel* pkPixelMap = pkPass->GetPixelConstantMap();
            if (pkPixelMap)
            {
                uiCount = pkPixelMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkPixelMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        NiExtraData* pkExtra = 
                            pkGeometry->GetExtraData(pkEntry->GetKey());
                        if (pkExtra)
                        {
                            pkShaderExtraData->AddEntry(
                                pkEntry->GetShaderRegister(),
                                0, NiSCMExtraData::PIXEL,
                                pkExtra, false);
                        }
                    }
                }
            }

            // Add per pass vertex shader constants.
            NiD3DSCM_Vertex* pkVertexMap = pkPass->GetVertexConstantMap();
            if (pkVertexMap)
            {
                unsigned int uiCount = pkVertexMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkVertexMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        NiExtraData* pkExtra = 
                            pkGeometry->GetExtraData(pkEntry->GetKey());
                        if (pkExtra)
                        {
                            pkShaderExtraData->AddEntry(
                                pkEntry->GetShaderRegister(),
                                0, NiSCMExtraData::VERTEX,
                                pkExtra, false);
                        }
                    }
                }
            }
        }
    }

    // Attach the NiSCMExtraData object which holds our cached values.
    pkGeometry->AddExtraData(pkShaderExtraData);
}
//---------------------------------------------------------------------------
