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
#include "MadLabUtils.h"
#include "Room_FireAndIce.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "Utilities/Trigger.h"

#include <NiCameraController.h>
#include <NiAnimation.h>

const char* Room_FireAndIce::ms_pFilename = "FIREICE\\GIRL.NIF";
const float g_fScale = 2.5f;

#include "NiSkinParticleLinkup.h"
#include "NiTriBasedGeomColorizer.h"
#include "NiTriBasedGeomConnectivity.h"
#include "Flocking.h"

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
char* Room_FireAndIce::ms_apszSoundFiles[FIREANDICE_SOUNDS_COUNT] = {
    "SOUNDS/FIRE.WAV",      //FIREANDICE_SOUNDS_FIRE
    "SOUNDS/ICE.WAV",       //FIREANDICE_SOUNDS_ICE
    "SOUNDS/FORMING.WAV",   //FIREANDICE_SOUNDS_FORMING
    "SOUNDS/BURST.WAV"      //FIREANDICE_SOUNDS_BURST
};
#endif  //#if !defined(NO_SOUND)
//---------------------------------------------------------------------------
Room_FireAndIce::Room_FireAndIce(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_FIREICE)
{
    m_pkColorizer = NULL;
    m_pkParticleLink = NULL;
    m_pkSkinConnect = NULL;

    m_pkVels = NULL;

    m_pkFireflies = NULL;

#if !defined(NO_SOUND)
    m_uiSoundCount = FIREANDICE_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
Room_FireAndIce::~Room_FireAndIce()
{
    m_spRoot = 0;
    m_spGirl = 0;
    
    m_spParticlesRoot = 0;

    m_spAlpha = 0;
    m_spInvAlpha = 0;
    m_spBlack = 0;

    unsigned int i;
    for (i = 0; i < m_kTextures.GetSize(); i++)
        m_kTextures.SetAt(i, NULL);
    for (i = 0; i < m_kOriginalTextures.GetSize(); i++)
        m_kOriginalTextures.SetAt(i, NULL);

    delete m_pkSkinConnect;
    m_pkSkinConnect = NULL;
    delete m_pkColorizer;
    m_pkColorizer = NULL;
    delete m_pkParticleLink;
    m_pkParticleLink = NULL;
    delete m_pkFireflies;
    m_pkFireflies = NULL;

    m_spFireflyMat = 0;

    delete[] m_pkVels;
    m_pkVels = NULL;

    m_spEnvMap = 0;
    m_spEnvMapState = 0;
    m_spLightState = 0;
}
//---------------------------------------------------------------------------
Room* Room_FireAndIce::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_FIREICE);

    // Throw away the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_FireAndIce* pkRoom_FireAndIce = new Room_FireAndIce(
        Room::ROOM_TYPE_FIREICE);

    if (!pkRoom_FireAndIce)
        return 0;

    pkRoom_FireAndIce->SetName(pszName);

    pkRoom = (Room*)pkRoom_FireAndIce;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_FireAndIce::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);

    m_spRoot = new NiNode;

    NiNode* pkCenterNode = GetCenterNode();
    pkCenterNode->AttachChild(m_spRoot);
    m_spRoot->SetAppCulled(true);

    // Load character from file
    NiStream stream;

    if (! stream.Load(NiApplication::ConvertMediaFilename(ms_pFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return false;
    }

    unsigned int count = stream.GetObjectCount();
    assert( count > 0 );
    
    // Find root of scene graph and the animated camera
    unsigned int i;
    for (i = 0; i < count; i++)
    {
        NiObject* pObject = stream.GetObjectAt(i);

        if (NiIsKindOf(NiNode, pObject))
        {
            // Set first node as root
            m_spGirl = (NiNode*)pObject;

            // Detach any lights that might have been attached in the modeler
            PrepCharacter(m_spGirl, m_kTextures);

            m_spGirl->SetScale(g_fScale);
        }
    }

    unsigned int j;
    for (j = 0; j < m_kTextures.GetSize(); j++)
    {
        if (m_kTextures.GetAt(j))
        {
            m_kOriginalTextures.SetAtGrow(j, 
                m_kTextures.GetAt(j)->GetBaseTexture());
        }
        else
        {
            m_kOriginalTextures.SetAtGrow(j, NULL);
        }
    }

    // Attach both the room and the character to the scene
    m_spRoot->AttachChild(m_spGirl);

    NiDitherProperty* pD = new NiDitherProperty;
    pD->SetDithering(true);
    m_spRoot->AttachProperty(pD);

    m_spBlack = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename("FIREICE\\BLACK.BMP"));

    NiVertexColorProperty* pkVC = new NiVertexColorProperty;
    pkVC->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    pkVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spGirl->AttachProperty(pkVC);

    m_spAlpha = new NiAlphaProperty;
    m_spAlpha->SetAlphaBlending(true);

    m_spInvAlpha = new NiAlphaProperty;
    m_spInvAlpha->SetAlphaBlending(true);
    m_spInvAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    m_spInvAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);

    NiPoint3 lightDir(-2.0f, 4.0f, -2.0f);
    
    // Create a rotation matrix that will rotate the model-space X vector
    // towards the desired light direction
    NiMatrix3 rot;
    RotateModelXToVector(lightDir, rot);

    // Create a basic light, pointing towards the face of the character
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetRotate(rot);
    spLight->SetAmbientColor(NiColor(0.0f,0.0f,0.0f));
    spLight->SetDiffuseColor(NiColor(0.95f,0.95f,0.62f));
    spLight->SetSpecularColor(NiColor(1.0f,1.0f,1.0f));
    spLight->SetDimmer(1.0f);
    m_spGirl->AttachEffect(spLight);
    m_spRoot->AttachChild(spLight);

    NiTriBasedGeom* apkSkins[32];
    unsigned int uiSkins = 0;
    FindPrepSkinObjs(m_spGirl, apkSkins, uiSkins, 32);

    NiNodePtr spSkinParent = (NiNode*)(apkSkins[0]->GetParent());

    m_spParticlesRoot = new NiNode;
    m_spParticlesRoot->SetTranslate(apkSkins[0]->GetTranslate());
    m_spParticlesRoot->SetRotate(apkSkins[0]->GetRotate());
    m_spParticlesRoot->SetScale(apkSkins[0]->GetScale());

    spSkinParent->AttachChild(m_spParticlesRoot);
    m_spParticlesRoot->SetAppCulled(true);
    
    m_spRoot->Update(0.0f);

    m_pkSkinConnect = new NiTriBasedGeomConnectivity(apkSkins, uiSkins);

    m_pkColorizer = new NiTriBasedGeomColorizer(m_pkSkinConnect);

    m_pkParticleLink = new NiSkinParticleLinkup(apkSkins, uiSkins);

    m_pkVels = new NiPoint3[
        m_pkParticleLink->GetParticlesObject()->GetVertexCount()];

    CreateLinkupParticles();

    CreateFlock();
    
    // Create the environment map
    CreateEnvMap();

    m_spParticlesRoot->AttachChild(m_pkParticleLink->GetParticlesObject());
    m_spParticlesRoot->AttachChild(m_pkFireflies->GetParticlesObject());

    m_spRoot->Update(0.0f);
    m_spRoot->UpdateProperties();
    m_spRoot->UpdateEffects();

    // Store the effect state applied to the girl
    m_spLightState = m_spGirl->UpdateEffectsUpward();

    m_uiPhase = 0;
    m_fPhaseTime = 0.0f;

    NiMatrix3 kRootRot;
    kRootRot.MakeZRotation(NI_PI * 0.5f);
    m_spRoot->SetRotate(kRootRot);

    m_fLastTime = -10.0f;

    // Create the Sounds
    CreateSounds();

#if !defined(NO_SOUND)
    PlaySound(FIREANDICE_SOUNDS_FORMING);
#endif  //#if !defined(NO_SOUND)

    return bResult;
}
//---------------------------------------------------------------------------
int Room_FireAndIce::RenderRoom(float fTime)
{
    NiCamera* pkCamera = MadLab::GetMadLab()->GetCamera();

    m_spNode_Root->CullShow(MadLab::GetMadLab()->GetCamera());
    float fDeltaTime = fTime - m_fLastTime;
    
    if (m_fLastTime < 0.0f)
        fDeltaTime = 0.0f;

    m_fLastTime = fTime;

    NiRenderer* pkRenderer = MadLab::GetMadLab()->GetRenderer();

    // Save and disable the sorter
    NiAccumulatorPtr spOriginalSorter = pkRenderer->GetSorter();
    pkRenderer->SetSorter(NULL);

    bool bCrossFade = false;
    bool bDrawColorized = false;
    bool bDrawParticles = false;
    bool bLinkParticles = false;
    bool bDrawCharacter = false;
    bool bDrawFireflies = false;
    NiColorA kColor(0.0f, 0.0f, 0.0f, 0.0f);

    float fGoalLevel = 0.0f;

    float fDist = 180.0f;

    float fAnimTime = fTime - m_fPhaseTime;
    
    switch (m_uiPhase)
    {
        case 0:
        {
            if (m_pkColorizer->Completed())
            {
                m_pkColorizer->SetReverse(true);
                m_pkColorizer->Reset();
                // L Ear
                m_pkColorizer->AddSeedPoint(1000);
            }

            fDist = 300.0f;

            if (fAnimTime >= 0.5f)
            {
                m_fPhaseTime = fTime;
                m_uiPhase = 1;
                m_pkParticleLink->Reset();
#if !defined(NO_SOUND)
                PlaySound(FIREANDICE_SOUNDS_FIRE);

                        // Make sure there IS a sound
                if (m_ppkSounds[FIREANDICE_SOUNDS_FIRE])
                {
                    m_ppkSounds[FIREANDICE_SOUNDS_FIRE]->SetGain(0.0f);
                    m_ppkSounds[FIREANDICE_SOUNDS_FIRE]->FadeToGain(0.75f, fTime, 2.0f);
                }

#endif  //#if !defined(NO_SOUND)
            }
        }
        break;
        case 1:
        {
            float fColorFade = (fAnimTime  - 10.0f) / 2.5f;
            fColorFade = ((fColorFade > 1.0f) ? 1.0f : 
                ((fColorFade < 0.0f) ? 0.0f : fColorFade));
            kColor = fColorFade * NiColorA(0.25f, 0.05f, 0.025f, 0.1f);

            fDist = 300.0f - fColorFade * 120.0f;

            fGoalLevel = (fAnimTime < 10.0f) ? (fAnimTime / 1.0f) : 
                10.0f;

            float fFireflyFade = 0.0f;
            
            if (fAnimTime < 2.5f)
            {
                fFireflyFade = fAnimTime / 2.5f;
                bDrawFireflies = true;
            }
            else if (fAnimTime < 10.0f)
            {
                fFireflyFade = 1.0f;
                bDrawFireflies = true;
            }
            else if (fAnimTime < 11.0f)
            {
                fFireflyFade = 11.0f - fAnimTime;
                bDrawFireflies = true;
            }

            m_spFireflyMat->SetEmittance(
                fFireflyFade * NiColor(0.5f, 0.1f, 0.05f));
            
            bDrawParticles = true;
            if (fAnimTime > 7.5f)
            {
                bDrawColorized = true;
                bDrawCharacter = true;
            }
            bLinkParticles = true;
            if (fAnimTime >= 15.0f)
            {
                m_fPhaseTime = fTime;
                m_uiPhase = 2;
            }
        }
        break;
        case 2:
        {
            kColor = NiColorA(0.25f, 0.05f, 0.025f, 0.1f);
            bDrawColorized = true;
            bDrawParticles = true;
            bLinkParticles = true;
            bDrawCharacter = true;
            m_pkColorizer->Update(0.1f);

            if (m_pkColorizer->Completed())
            {
                m_pkColorizer->SetReverse(false);
                m_pkColorizer->Reset();

#if defined(WIN32) || defined(_XBOX)
                // R Hand
                m_pkColorizer->AddSeedPoint(1165);
                // L Hand
                m_pkColorizer->AddSeedPoint(1200);
                // L Foot
                m_pkColorizer->AddSeedPoint(1360);
                // R Foot
                m_pkColorizer->AddSeedPoint(1375);
#else //#if defined(WIN32) || defined(_XBOX)
                // R Hand
                m_pkColorizer->AddSeedPoint(1100);
                // L Hand
                m_pkColorizer->AddSeedPoint(1200);
                // L Foot
                m_pkColorizer->AddSeedPoint(1300);
                // R Foot
                m_pkColorizer->AddSeedPoint(1250);
#endif //#if defined(WIN32) || defined(_XBOX)

                m_fPhaseTime = fTime;
                m_uiPhase = 3;
            }
        }
        break;
        case 3:
        {
            float fColorFade = (2.5f - fAnimTime) / 2.5f;
            fColorFade = (fColorFade < 0.0f) ? 0.0f : fColorFade;

            kColor = fColorFade * 
                NiColorA(fColorFade * 0.25f, 0.05f, 0.025f, 0.1f);
            bDrawParticles = true;
            bLinkParticles = true;
            bDrawCharacter = true;

            if (fAnimTime >= 2.5f)
            {
                m_fPhaseTime = fTime;
                m_uiPhase = 4;
#if !defined(NO_SOUND)
                PlaySound(FIREANDICE_SOUNDS_ICE);

                    // Fade Out The Fire
                if (m_ppkSounds[FIREANDICE_SOUNDS_FIRE])
                    m_ppkSounds[FIREANDICE_SOUNDS_FIRE]->FadeToGain(0.0f, fTime, 2.0f);

                    // Fade in the Ice
                if (m_ppkSounds[FIREANDICE_SOUNDS_ICE])
                    m_ppkSounds[FIREANDICE_SOUNDS_ICE]->FadeToGain(0.25f, fTime, 2.0f);
#endif  //#if !defined(NO_SOUND)
            }
        }
        break;
        case 4:
        {
            if (m_pkColorizer->Completed())
            {
                if (!m_pkColorizer->GetReverse())
                {
                    m_pkColorizer->SetReverse(true);
                    m_pkColorizer->Reset();
#if defined(WIN32) || defined(_XBOX)
                    // R Hand
                    m_pkColorizer->AddSeedPoint(1165);
                    // L Hand
                    m_pkColorizer->AddSeedPoint(1200);
                    // L Foot
                    m_pkColorizer->AddSeedPoint(1360);
                    // R Foot
                    m_pkColorizer->AddSeedPoint(1375);
#else //#if defined(WIN32) || defined(_XBOX)
                    // R Hand
                    m_pkColorizer->AddSeedPoint(1100);
                    // L Hand
                    m_pkColorizer->AddSeedPoint(1200);
                    // L Foot
                    m_pkColorizer->AddSeedPoint(1300);
                    // R Foot
                    m_pkColorizer->AddSeedPoint(1250);
#endif //#if defined(WIN32) || defined(_XBOX)
                }
                else
                {
                    m_fPhaseTime = fTime;
                    m_uiPhase = 5;
#if !defined(NO_SOUND)
                        // Fade in the Fire
                    if (m_ppkSounds[FIREANDICE_SOUNDS_FIRE])
                        m_ppkSounds[FIREANDICE_SOUNDS_FIRE]->FadeToGain(0.75f, fTime, 2.0f);

                        // Fade out the Ice
                    if (m_ppkSounds[FIREANDICE_SOUNDS_ICE])
                        m_ppkSounds[FIREANDICE_SOUNDS_ICE]->FadeToGain(0.0f, fTime, 2.0f);

#endif  //#if !defined(NO_SOUND)
                }
            }

            bDrawCharacter = true;
            bCrossFade = true;
            bDrawColorized = true;
            m_pkColorizer->Update(0.05f);
        }
        break;
        case 5:
        {
            float fColorFade = fAnimTime / 2.5f;
            fColorFade = (fColorFade > 1.0f) ? 1.0f : fColorFade;
            kColor = fColorFade * 
                NiColorA(fColorFade * 0.25f, 0.05f, 0.025f, 0.1f);
            bDrawParticles = true;
            bLinkParticles = true;
            bDrawCharacter = true;

            if (fAnimTime >= 2.5f)
            {
                m_pkColorizer->SetReverse(false);
                m_pkColorizer->Reset();
                m_pkColorizer->AddSeedPoint(1000);
                m_fPhaseTime = fTime;
                m_uiPhase = 6;
            }
        }
        break;
        case 6:
        {
            kColor = NiColorA(0.25f, 0.05f, 0.025f, 0.1f);
            bDrawColorized = true;
            bDrawParticles = true;
            bLinkParticles = true;
            bDrawCharacter = true;

            m_pkColorizer->Update(0.05f);

            if (m_pkColorizer->Completed())
            {
                m_fPhaseTime = fTime;
                m_uiPhase = 7;
#if !defined(NO_SOUND)
                StopSound(FIREANDICE_SOUNDS_FIRE);
                PlaySound(FIREANDICE_SOUNDS_BURST);
#endif  //#if !defined(NO_SOUND)

                TriggerParticleExplosion();
            }
        }
        break;
        case 7:
        {
            float fColorFade = ((3.0f - fAnimTime) / 3.0f);
            fColorFade = (fColorFade < 0.0f) ? 0.0f : fColorFade;

            fDist = 300.0f - fColorFade * 120.0f;

            kColor = fColorFade * 
                NiColorA(0.25f, 0.05f * fColorFade, 0.025f * fColorFade, 0.1f);
            bDrawParticles = true;

            UpdateParticleExplosion();

            if (fAnimTime >= 3.0f)
            {
                m_fPhaseTime = fTime;
                m_uiPhase = 0;
                m_pkParticleLink->Update(fTime, fDeltaTime, true);

#if !defined(NO_SOUND)
                PlaySound(FIREANDICE_SOUNDS_FORMING);
#endif  //#if !defined(NO_SOUND)

                ResetFlock();
            }
        }
        break;
    };

    // Update animated character
    m_spRoot->Update(fTime);

    // Update the particle link, which deforms the skin.
    m_pkParticleLink->Update(fTime, fDeltaTime, bLinkParticles);

    if (bDrawFireflies)
    {
        m_pkFireflies->Update(fTime * 3.0f, 
            m_pkParticleLink->GetVertexPositions(), 5, fGoalLevel,
            1.0f, fDeltaTime);
    }

    if (bDrawParticles)
    {
        NiColorA* pkC = m_pkParticleLink->GetParticlesObject()->GetColors();
        const unsigned int uiVerts 
            = m_pkParticleLink->GetParticlesObject()->GetVertexCount();
        unsigned int i;
        for (i = 0; i < uiVerts; i++)
        {
            *(pkC++) = kColor;
        }
    }

    if (bDrawCharacter)
    {
        if (bCrossFade)
        {
            m_spGirl->CullShow(pkCamera);

            unsigned int i;
            for (i = 0; i < m_kTextures.GetSize(); i++)
            {
                if (m_kTextures.GetAt(i))
                    m_kTextures.GetAt(i)->SetBaseTexture(m_spBlack);
            }
            m_spGirl->UpdateEffectsDownward(m_spEnvMapState);

            if (bDrawColorized)
            {
                m_spGirl->AttachProperty(m_spInvAlpha);
                m_spGirl->UpdateProperties();
            }

            m_spGirl->CullShow(pkCamera);

            m_spGirl->UpdateEffectsDownward(m_spLightState);

            for (i = 0; i < m_kTextures.GetSize(); i++)
            {
                if (m_kTextures.GetAt(i))
                {
                    m_kTextures.GetAt(i)->SetBaseTexture(
                       m_kOriginalTextures.GetAt(i));
                }
            }

            if (bDrawColorized)
            {
                m_spGirl->DetachProperty(m_spInvAlpha);
                m_spGirl->UpdateProperties();
            }
        }
        else
        {
            if (bDrawColorized)
            {
                m_spGirl->AttachProperty(m_spAlpha);
                m_spGirl->UpdateProperties();
            }

            m_spGirl->CullShow(pkCamera);

            if (bDrawColorized)
            {
                m_spGirl->DetachProperty(m_spAlpha);
                m_spGirl->UpdateProperties();
            }
        }
    }

    if (bDrawParticles)
        m_pkParticleLink->GetParticlesObject()->CullShow(pkCamera);
    
    if (bDrawFireflies)
        m_pkFireflies->GetParticlesObject()->CullShow(pkCamera);

    pkRenderer->SetSorter(spOriginalSorter);

    return 0;
}
//---------------------------------------------------------------------------
void Room_FireAndIce::CreateEnvMap()
{    
    m_spEnvMap = new NiTextureEffect;
    m_spEnvMap->SetEffectTexture(NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename("FIREICE\\ENVMAP.BMP")));
    m_spEnvMap->SetTextureType(NiTextureEffect::ENVIRONMENT_MAP);
    m_spEnvMap->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spEnvMap->SetTextureClamp(NiTexturingProperty::WRAP_S_WRAP_T);
    m_spEnvMap->SetTextureCoordGen(NiTextureEffect::SPHERE_MAP);
    m_spEnvMap->SetSwitch(true);
    m_spEnvMap->Update(0.0f);

    m_spEnvMapState = new NiDynamicEffectState;
    m_spEnvMapState->AddEffect(m_spEnvMap);
}
//---------------------------------------------------------------------------
void Room_FireAndIce::FindPrepSkinObjs(NiAVObject* pkRoot, 
    NiTriBasedGeom** ppkSkins, unsigned int& uiSkinCount, 
    const unsigned int uiMaxCount)
{
    if (uiSkinCount == uiMaxCount)
        return;

    if(NiIsKindOf(NiNode, pkRoot))
    {
        NiNode *pNode = (NiNode*)pkRoot;

        for (unsigned int i=0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if(pChild)
            {
                FindPrepSkinObjs(pChild, ppkSkins, 
                    uiSkinCount, uiMaxCount);
            }
        }
    }
    else if (NiIsKindOf(NiTriBasedGeom, pkRoot))
    {
        NiTriBasedGeom* pkData = (NiTriBasedGeom*)pkRoot;

        if (pkData->GetSkinInstance())
        {
            ppkSkins[uiSkinCount] = pkData;

            if (pkData->GetTextureSets() == 0)
                pkData->CreateTextures(true, 1);

            pkData->CreateColors(false);
            const unsigned int uiVerts = pkData->GetVertexCount();
            NiColorA* pkColors = pkData->GetColors();
            unsigned int i;
            for (i = 0; i < uiVerts; i++)
                *(pkColors++) = NiColorA(0.75f, 0.75f, 0.75f, 0.0f);

            // Sort the main skin to the first element
            if (uiSkinCount && (ppkSkins[uiSkinCount]->GetVertexCount() 
                > ppkSkins[0]->GetVertexCount()))
            {
                NiTriBasedGeom* pkTemp = ppkSkins[0];
                ppkSkins[0] = ppkSkins[uiSkinCount];
                ppkSkins[uiSkinCount] = pkTemp;
            }

            uiSkinCount++;
        }
    }
}
//---------------------------------------------------------------------------
void Room_FireAndIce::PrepCharacter(NiAVObject* pObj, 
    NiTArray<NiTexturingPropertyPtr>& kProps)
{
    pObj->RemoveProperty(NiAlphaProperty::GetType());
    pObj->RemoveProperty(NiVertexColorProperty::GetType());
    NiTexturingProperty* pkTex = 
        (NiTexturingProperty*)pObj->GetProperty(NiTexturingProperty::GetType());

    if (pkTex)
    {
        pkTex->SetGlossMap(0);
        pkTex->SetDarkMap(0);

        unsigned int i;
        for (i = 0; i < kProps.GetSize(); i++)
        {
            if (kProps.GetAt(i) == pkTex)
                break;
        }

        if (i >= kProps.GetEffectiveSize())
        {
            kProps.SetAtGrow(i, pkTex);
        }
    }

    NiTimeController *pControl;

    // Process any animation controllers to set them to LOOP and be APP_TIMEd
    for (pControl = pObj->GetControllers(); pControl;
        pControl = pControl->GetNext())
     {
         pControl->SetCycleType(NiTimeController::LOOP);
         pControl->SetAnimType(NiTimeController::APP_TIME);
     }

    if(NiIsKindOf(NiNode, pObj))
    {
        NiNode *pNode = (NiNode*)pObj;

        pNode->DetachAllEffects();

        for (unsigned int i=0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if(pChild)
                PrepCharacter(pChild, kProps);
        }
    }
}
//---------------------------------------------------------------------------
void Room_FireAndIce::RotateModelXToVector(const NiPoint3& vec, 
    NiMatrix3& rot)
{
    NiPoint3 xvec = vec;
    xvec.Unitize();

    NiPoint3 yvec = xvec.Perpendicular();
    NiPoint3 zvec = xvec.UnitCross(yvec);

    rot.SetCol( 0, xvec );
    rot.SetCol( 1, yvec );
    rot.SetCol( 2, zvec );
}
//---------------------------------------------------------------------------
void Room_FireAndIce::CreateLinkupParticles()
{
    NiParticles* pkParticles = m_pkParticleLink->GetParticlesObject();
    //pkParticles->SetRadius(1.0f);

    NiTexturingProperty* pkPointTex 
        = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("FIREICE\\GLOWPNT.BMP"));
    pkPointTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    pkPointTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkParticles->AttachProperty(pkPointTex);

    NiVertexColorProperty* pkVC = new NiVertexColorProperty;
    pkVC->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pkVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkParticles->AttachProperty(pkVC);

    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(true);
    pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkParticles->AttachProperty(pkAlpha);

    NiZBufferProperty* pkZB = new NiZBufferProperty;
    pkZB->SetZBufferTest(true);
    pkZB->SetZBufferWrite(false);
    pkParticles->AttachProperty(pkZB);

    pkParticles->CreateColors(false);
    NiColorA* pkColors = pkParticles->GetColors();
    const unsigned int uiVerts = pkParticles->GetVertexCount();
    unsigned int i;

    for (i = 0; i < uiVerts; i++)
    {
        *pkColors = NiColorA(0.0f, 0.0f, 0.0f, 1.0f);
        pkColors++;
    }
}
//---------------------------------------------------------------------------
void Room_FireAndIce::CreateFlock()
{
    const unsigned int uiFireflies = 256;
    NiPoint3* pkVerts = new NiPoint3[uiFireflies];

    m_pkFireflies = new Flocking(pkVerts, uiFireflies);
    ResetFlock();

    NiParticles* pkFireflyParticles = m_pkFireflies->GetParticlesObject();

    NiTexturingProperty* pkPointTex 
        = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("FIREICE\\GLOWPNT.BMP"));
    pkPointTex->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    pkPointTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pkFireflyParticles->AttachProperty(pkPointTex);

    NiVertexColorProperty* pkVC = new NiVertexColorProperty;
    pkVC->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pkVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pkFireflyParticles->AttachProperty(pkVC);

    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    pkAlpha->SetAlphaBlending(true);
    pkFireflyParticles->AttachProperty(pkAlpha);

    m_spFireflyMat = new NiMaterialProperty;
    m_spFireflyMat->SetEmittance(NiColor(0.8f, 0.4f, 0.16f));
    pkFireflyParticles->AttachProperty(m_spFireflyMat);

    NiZBufferProperty* pkZB = new NiZBufferProperty;
    pkZB->SetZBufferTest(false);
    pkZB->SetZBufferWrite(false);
    pkFireflyParticles->AttachProperty(pkZB);
}
//---------------------------------------------------------------------------
void Room_FireAndIce::ResetFlock()
{
    NiParticles* pkFireflyParticles = m_pkFireflies->GetParticlesObject();
    const unsigned int uiVerts = pkFireflyParticles->GetVertexCount();

    NiPoint3* pkVerts = pkFireflyParticles->GetVertices();

    for (unsigned int i = 0; i < uiVerts; i++)
    {
        pkVerts[i] = NiPoint3(
            (float)((rand() % 4000) - 2000), 
            (float)((rand() % 4000) - 2000), 
            (float)(rand() % 2000));
    }
}
//---------------------------------------------------------------------------
void Room_FireAndIce::TriggerParticleExplosion()
{
    const NiMatrix3& kWorldRot 
        = m_pkParticleLink->GetGeom(0)->GetWorldRotate();

    NiPoint3* pkVels = m_pkVels;
    const unsigned int uiVerts 
        = m_pkParticleLink->GetParticlesObject()->GetVertexCount();
    unsigned int i;
    for (i = 0; i < uiVerts; i++)
    {
        *(pkVels++) = NiPoint3(((rand() % 256) - 128) * 0.25f,
            ((rand() % 256) - 128) * 0.25f,
            (rand() % 256) * 0.25f) * kWorldRot;
    }
}
//---------------------------------------------------------------------------
void Room_FireAndIce::UpdateParticleExplosion()
{
    const NiMatrix3& kWorldRot 
        = m_pkParticleLink->GetGeom(0)->GetWorldRotate();

    NiPoint3 kUp;
    kWorldRot.GetRow(2, kUp);

    NiPoint3* pkVels = m_pkVels;
    NiPoint3* pkVerts 
        = m_pkParticleLink->GetParticlesObject()->GetVertices();
    const unsigned int uiVerts 
        = m_pkParticleLink->GetParticlesObject()->GetVertexCount();
    unsigned int i;
    for (i = 0; i < uiVerts; i++)
    {
        *pkVerts += (*pkVels) * 0.02f;
        *pkVels = (*pkVels - kUp);

        pkVerts++;
        pkVels++;
    }

    m_pkParticleLink->GetParticlesObject()->Update(0.0f);
}
//---------------------------------------------------------------------------
void Room_FireAndIce::CreateSounds()
{
#if !defined(NO_SOUND)
    // Initialize the sound pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    unsigned int uiType = NiAudioSource::TYPE_3D;
    float fMaxDistance = 1500.0f;
    int iLoopCount = 1;

    float fGain;
    float fMinDistance;
    float fReferenceDistance;

    for (unsigned int ui = 0; ui < FIREANDICE_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
        case FIREANDICE_SOUNDS_FIRE:
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.75f;
            fMinDistance = 100.0f;
            fReferenceDistance = 100.0f;
            break;
        case FIREANDICE_SOUNDS_ICE:
            iLoopCount = NiAudioSource::LOOP_INFINITE;
            fGain = 0.25f;
            fMinDistance = 100.0f;
            fReferenceDistance = 100.0f;
            break;
        case FIREANDICE_SOUNDS_FORMING:
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 300.0f;
            fReferenceDistance = 300.0f;
            break;
        case FIREANDICE_SOUNDS_BURST:
            iLoopCount = 1;
            fGain = 1.0f;
            fMinDistance = 300.0f;
            fReferenceDistance = 300.0f;
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(
            NiAudioSource::TYPE_3D,
            ms_apszSoundFiles[ui], m_spGirl, false, fGain, fMinDistance, 
            fMaxDistance, fReferenceDistance, iLoopCount);
        if (m_ppkSounds[ui] == 0)
        {
            // missing/failed sound
        }
    }

    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_FireAndIce::PlayAllSounds()
{
#if !defined(NO_SOUND)
    // Empty so that function does nothing!
    // The base implementation (Room::PlayAllSounds) will actually play
    // all the sounds. We do not want that happening in this room.
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
