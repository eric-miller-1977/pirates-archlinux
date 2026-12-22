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

#include "NiDX8LightManager.h"
#include "NiDX8RenderState.h"
#include "NiD3DRendererHeaders.h"

#include <NiAmbientLight.h>
#include <NiDirectionalLight.h>
#include <NiDynamicEffectState.h>
#include <NiPointLight.h>
#include <NiSpotLight.h>
#include <NiTexturingProperty.h>
#include <NiVertexColorProperty.h>

const float NiDX8LightManager::LightEntry::ms_fRangeMax 
    = (float)(sqrt(FLT_MAX));

//---------------------------------------------------------------------------
NiImplementRootSmartPointers(NiDX8LightManager);
//---------------------------------------------------------------------------
NiDX8LightManager::LightEntry::LightEntry(const NiLight& kLight) :
    m_uiRevID(0), // rev ID's start at 1, so this will always cause an update
    m_iIndex(kLight.GetIndex()),
    m_bNeedsRemoval(false),
    m_bActive(false)
{
    bool bUpdated = Update(kLight);
    assert(bUpdated);
}
//---------------------------------------------------------------------------
bool NiDX8LightManager::LightEntry::Update(const NiLight& kLight)
{
    unsigned int uiRevID = kLight.GetRevisionID();

    bool bAttenuation = false;

    if (m_uiRevID != uiRevID)
    {
        m_uiRevID = uiRevID;

        memset(&m_kD3DLight, 0, sizeof(D3DLIGHT8));

        NiDynamicEffect::EffectType eType = kLight.GetEffectType();

        assert(eType != NiDynamicEffect::AMBIENT_LIGHT);

        switch (eType)
        {
        case NiDynamicEffect::DIR_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_DIRECTIONAL;            

                const NiPoint3& kDir 
                    = ((NiDirectionalLight*)(&kLight))->GetWorldDirection();

                m_kD3DLight.Direction.x = kDir.x;        
                m_kD3DLight.Direction.y = kDir.y;        
                m_kD3DLight.Direction.z = kDir.z;        
            }
            break;
        case NiDynamicEffect::POINT_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_POINT;            

                const NiPoint3& kPos 
                    = ((NiPointLight*)(&kLight))->GetWorldLocation();

                m_kD3DLight.Position.x = kPos.x;         
                m_kD3DLight.Position.y = kPos.y;         
                m_kD3DLight.Position.z = kPos.z;         

                bAttenuation = true;
            }
            break;
        case NiDynamicEffect::SPOT_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_SPOT;            

                NiSpotLight* pkSpot = (NiSpotLight*)&kLight;
                const NiPoint3& kPos = pkSpot->GetWorldLocation();
                const NiPoint3& kDir = pkSpot->GetWorldDirection();

                m_kD3DLight.Position.x = kPos.x;         
                m_kD3DLight.Position.y = kPos.y;         
                m_kD3DLight.Position.z = kPos.z;         

                m_kD3DLight.Direction.x = kDir.x;        
                m_kD3DLight.Direction.y = kDir.y;        
                m_kD3DLight.Direction.z = kDir.z;        

                // We use the half-angle in NI, D3D uses the full angle,
                // so we multiply by 2 in the conversion to radians
                m_kD3DLight.Theta = 0.0f;
                m_kD3DLight.Phi = pkSpot->GetSpotAngle()*NI_PI/90.0f;
                
                m_kD3DLight.Falloff = pkSpot->GetSpotExponent();          

                bAttenuation = true;
            }
            break;
        };

        if (bAttenuation)
        {
            // we assume that bAttenuation is only set if the kLight is a
            // point kLight or a spot kLight
            NiPointLight* pkPoint = (NiPointLight*)&kLight;

            m_kD3DLight.Attenuation0 = pkPoint->GetConstantAttenuation();     
            m_kD3DLight.Attenuation1 = pkPoint->GetLinearAttenuation();     
            m_kD3DLight.Attenuation2 = pkPoint->GetQuadraticAttenuation();     

            m_kD3DLight.Range = ms_fRangeMax;    
        }

        float fDimmer = kLight.GetDimmer();
        const NiColor& ambient = kLight.GetAmbientColor() * fDimmer;
        const NiColor& diffuse = kLight.GetDiffuseColor() * fDimmer;
        const NiColor& specular = kLight.GetSpecularColor() * fDimmer;

        m_kD3DLight.Ambient.r = ambient.r;         
        m_kD3DLight.Ambient.g = ambient.g;         
        m_kD3DLight.Ambient.b = ambient.b;         

        m_kD3DLight.Diffuse.r = diffuse.r;         
        m_kD3DLight.Diffuse.g = diffuse.g;         
        m_kD3DLight.Diffuse.b = diffuse.b;         

        m_kD3DLight.Specular.r = specular.r;         
        m_kD3DLight.Specular.g = specular.g;         
        m_kD3DLight.Specular.b = specular.b;         

        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
D3DLIGHT8* NiDX8LightManager::LightEntry::GetD3DLight()
{ 
    return &m_kD3DLight; 
}
//---------------------------------------------------------------------------
int NiDX8LightManager::LightEntry::GetIndex() const
{ 
    return m_iIndex; 
}
//---------------------------------------------------------------------------
void NiDX8LightManager::LightEntry::SetRemoval(bool bRemove)
{
    m_bNeedsRemoval = bRemove;
}
//---------------------------------------------------------------------------
bool NiDX8LightManager::LightEntry::GetRemoval() const
{
    return m_bNeedsRemoval;
}
//---------------------------------------------------------------------------
void NiDX8LightManager::LightEntry::SetActive(bool bActive)
{
    m_bActive = bActive;
}
//---------------------------------------------------------------------------
bool NiDX8LightManager::LightEntry::GetActive() const
{
    return m_bActive;
}
//---------------------------------------------------------------------------
NiDX8LightManager::NiDX8LightManager(NiDX8RenderState* pkRenderState,
    LPDIRECT3DDEVICE8 pkD3DDevice8)
{
    assert(pkRenderState);

    m_pkRenderState = pkRenderState;
    m_pkD3DDevice8 = pkD3DDevice8;
    D3D_POINTER_REFERENCE(m_pkD3DDevice8);

    InitRenderModes();
};
//---------------------------------------------------------------------------
void NiDX8LightManager::InitRenderModes()
{
    D3DCOLOR kD3DAmbient = 0x00000000;
    m_pkRenderState->SetRenderState(D3DRS_AMBIENT, kD3DAmbient);
    m_pkRenderState->SetRenderState(D3DRS_LIGHTING, FALSE);

    m_eApply = NiTexturingProperty::APPLY_REPLACE;
    m_bAmbientDiffuse = false;

    m_eSourceMode = NiVertexColorProperty::SOURCE_IGNORE;

    m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
        D3DMCS_MATERIAL);
    m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
        D3DMCS_MATERIAL);
    m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
        D3DMCS_MATERIAL);

    m_pkLastState = NULL;
    m_bLastAmbientDiffuse = false;
}
//---------------------------------------------------------------------------
NiDX8LightManager::~NiDX8LightManager()
{
    while (m_kLights.GetCount())
    {
        NiLight* pkLight;
        LightEntry* pkLightEntry;

        NiTMapIterator kIter = m_kLights.GetFirstPos();
        m_kLights.GetNext(kIter, pkLight, pkLightEntry);
        
        m_kLights.RemoveAt(pkLight);
        pkLight->SetRendererData(NULL);

        delete pkLightEntry;
    }

    while (m_kDeviceLights.GetSize())
        m_kDeviceLights.RemoveHead();

    if (m_pkD3DDevice8)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice8);
        m_pkD3DDevice8 = 0;
    }
}
//---------------------------------------------------------------------------
void NiDX8LightManager::NextFrame()
{
    // Disable all active lights
    while (m_kDeviceLights.GetSize())
    {
        NiLight* pkActive = m_kDeviceLights.RemoveHead();
        m_pkD3DDevice8->LightEnable(pkActive->GetIndex(), FALSE);
        LightEntry* pkLightEntry = (LightEntry*)pkActive->GetRendererData();
        pkLightEntry->SetActive(false);
    }

    m_pkLastState = 0;
}
//---------------------------------------------------------------------------
void NiDX8LightManager::SetState(const NiDynamicEffectState* pkState, 
    const NiTexturingProperty* pkTex, const NiVertexColorProperty* pkColor)
{
    m_eApply = pkTex->GetApplyMode();

    // If the apply mode is replace, and we have a texture, then we just
    // want to disable vertex colors and lighting and return to ensure that
    // we don't have a chance of computing expensive and unused vertex colors
    const NiTexturingProperty::Map* pkBase = pkTex->GetBaseMap();
    if (pkBase && pkBase->GetTexture() && 
        (m_eApply == NiTexturingProperty::APPLY_REPLACE))
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, false);

        return;
    }

    NiVertexColorProperty::SourceVertexMode eSource 
        = pkColor->GetSourceMode();
    NiVertexColorProperty::LightingMode eLighting 
        = pkColor->GetLightingMode();

    bool bLighting = false;

    if (eLighting == NiVertexColorProperty::LIGHTING_E)
    {
        switch (eSource)
        {
        case NiVertexColorProperty::SOURCE_IGNORE:
        case NiVertexColorProperty::SOURCE_AMB_DIFF:
            bLighting = true;
            m_bAmbientDiffuse = false;
            if (m_eSourceMode == NiVertexColorProperty::SOURCE_EMISSIVE)
            {
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_eSourceMode = NiVertexColorProperty::SOURCE_IGNORE;
            }

            break;

        case NiVertexColorProperty::SOURCE_EMISSIVE:
            bLighting = false;
            break;
        }
    }
    else
    {
        if (eSource != m_eSourceMode)
        {
            switch (eSource)
            {
            case NiVertexColorProperty::SOURCE_IGNORE:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                break;
            
            case NiVertexColorProperty::SOURCE_AMB_DIFF:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                break;
            
            case NiVertexColorProperty::SOURCE_EMISSIVE:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                break;
            }
            m_eSourceMode = eSource;
        }
        bLighting = true;
        m_bAmbientDiffuse = true;
    }

    if (bLighting)
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, true);

        if ((pkState != m_pkLastState) || 
            (m_bAmbientDiffuse != m_bLastAmbientDiffuse))
        {
            UpdateLights(pkState);
            m_pkLastState = pkState;
            m_bLastAmbientDiffuse = m_bAmbientDiffuse; 
        }
    }
    else
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, false);
    }
}
//---------------------------------------------------------------------------
void NiDX8LightManager::RemoveLight(NiLight& kLight)
{
    LightEntry* pkLightEntry = (LightEntry*)kLight.GetRendererData();
    if (pkLightEntry)
    {
        LightEntry* pkStoredLightEntry;
        m_kLights.GetAt(&kLight, pkStoredLightEntry);

        assert (pkStoredLightEntry == pkLightEntry);

        m_pkD3DDevice8->LightEnable(kLight.GetIndex(), FALSE);
        pkLightEntry->SetActive(false);
        
        m_kLights.RemoveAt(&kLight);
        m_kDeviceLights.Remove(&kLight);

        kLight.SetRendererData(NULL);

        delete pkLightEntry;
    }
    else if (m_kLights.GetAt(&kLight, pkLightEntry))
    {
        m_kLights.RemoveAt(&kLight);
        m_kDeviceLights.Remove(&kLight);

        kLight.SetRendererData(NULL);
    }        
}
//---------------------------------------------------------------------------
bool NiDX8LightManager::IsLit() const
{ 
    return (m_pkRenderState->GetRenderState(D3DRS_LIGHTING) != FALSE); 
}
//---------------------------------------------------------------------------
void NiDX8LightManager::UpdateLights(const NiDynamicEffectState* pkState)
{
    // add to this as we progress
    NiColorA kAmbient(0.0f, 0.0f, 0.0f, 1.0f);

    // Mark all active lights for removal
    NiTListIterator kLightIter = m_kDeviceLights.GetHeadPos();
    while (kLightIter)
    {
        NiLight* pkLight = m_kDeviceLights.GetNext(kLightIter);
        LightEntry* pkLightEntry = (LightEntry*)pkLight->GetRendererData();
        pkLightEntry->SetRemoval(true);
    }

    if (m_bAmbientDiffuse)
    {
        NiDynEffectStateIter pkIter = NULL;
    
        if (pkState)
            pkIter = pkState->GetLightHeadPos();

        while (pkIter)
        {
            NiLight* pkLight = pkState->GetNextLight(pkIter);

            if (!pkLight->GetSwitch() || pkLight->GetDimmer() < 0.01f)
                continue;

            if (pkLight->GetEffectType() == NiDynamicEffect::AMBIENT_LIGHT)
            {
                const NiColor& kLightAmb = pkLight->GetAmbientColor();
                float fDimmer = pkLight->GetDimmer();
                kAmbient.r += kLightAmb.r*fDimmer;
                kAmbient.g += kLightAmb.g*fDimmer;
                kAmbient.b += kLightAmb.b*fDimmer;
            }
            else
            {
                LightEntry* pkLightEntry = 
                    (LightEntry*)pkLight->GetRendererData();
                bool bChanged = false;

                if (pkLightEntry)
                {
                    bChanged = pkLightEntry->Update(*pkLight);
                }
                else
                {
                    pkLightEntry = new LightEntry(*pkLight);

                    m_kLights.SetAt(pkLight, pkLightEntry);
                    pkLight->SetRendererData(pkLightEntry);

                    bChanged = true;
                }

                if (bChanged)
                {
                    // update kLight info to device
                    m_pkD3DDevice8->SetLight(pkLightEntry->GetIndex(), 
                        pkLightEntry->GetD3DLight());

                }

                // turn kLight on if necessary
                if (pkLightEntry->GetActive() == false)
                {
                    m_pkD3DDevice8->LightEnable(pkLightEntry->GetIndex(), 
                        TRUE);
                    pkLightEntry->SetActive(true);
                    m_kDeviceLights.AddHead(pkLight);
                }

                // Mark this light so it's not removed
                pkLightEntry->SetRemoval(false);
            }
        }
    }

    // Remove all lights that are no longer active
    kLightIter = m_kDeviceLights.GetHeadPos();
    while (kLightIter)
    {
        NiTListIterator kPrevIter = kLightIter;
        NiLight* pkLight = m_kDeviceLights.GetNext(kLightIter);
        LightEntry* pkLightEntry = (LightEntry*)pkLight->GetRendererData();
        if (pkLightEntry->GetRemoval())
        {
            m_pkD3DDevice8->LightEnable(pkLight->GetIndex(), FALSE);
            pkLightEntry->SetActive(false);
            m_kDeviceLights.RemovePos(kPrevIter);
        }
    }

    // Ensure ambient lights are capped to 1.0f.
    unsigned int uiA = (unsigned int)(kAmbient.a * 255.0f);
    if (uiA > 255)
        uiA = 255;
    unsigned int uiR = (unsigned int)(kAmbient.r * 255.0f);
    if (uiR > 255)
        uiR = 255;
    unsigned int uiG = (unsigned int)(kAmbient.g * 255.0f);
    if (uiG > 255)
        uiG = 255;
    unsigned int uiB = (unsigned int)(kAmbient.b * 255.0f);
    if (uiB > 255)
        uiB = 255;

    D3DCOLOR kD3dAmbient =
        (((unsigned char)(uiA)) << 24) |
        (((unsigned char)(uiR)) << 16) |
        (((unsigned char)(uiG)) << 8) |
        ((unsigned char)(uiB));

    m_pkRenderState->SetRenderState(D3DRS_AMBIENT, kD3dAmbient);
}
//---------------------------------------------------------------------------
void NiDX8LightManager::ReleaseLights()
{
    NiTMapIterator kPos = m_kLights.GetFirstPos();
    while (kPos)
    {
        NiLight* pkLight;
        LightEntry* pkLightEntry = 0;
        m_kLights.GetNext(kPos, pkLight, pkLightEntry);

        assert (pkLightEntry == pkLight->GetRendererData());

        if (pkLightEntry == 0)
            continue;

        m_pkD3DDevice8->LightEnable(pkLightEntry->GetIndex(), FALSE);

        m_kLights.RemoveAt(pkLight);
        m_kDeviceLights.Remove(pkLight);

        pkLight->SetRendererData(NULL);

        delete pkLightEntry;
    }
}
//---------------------------------------------------------------------------
