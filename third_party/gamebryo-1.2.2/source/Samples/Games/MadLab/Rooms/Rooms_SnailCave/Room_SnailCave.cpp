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
#include "Room_SnailCave.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "Utilities/Trigger.h"
#include <NiCameraController.h>
#include "BaseShader.h"
#include "NiDot3RendererEffectCreator.h"
#include "NiTextureBlendRendererEffectCreator.h"

#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

#if defined (WIN32) && !defined(_XBOX)
#include <NiD3DRendererHeaders.h>
#include <NiOS.h>
#endif //#if defined (WIN32) && !defined(_XBOX)

#define USE_SHADERS

#define MINIMUM_PIXELSHADER_VERSION    0x101
#define MINIMUM_VERTEXSHADER_VERSION   0x101

//---------------------------------------------------------------------------
// Animation node names
#if 0
char* Room_SnailCave::m_apszAnimationNodes[RMSNAILCAVE_ANIMNODE_COUNT] = {
    };
#endif
//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
// Animation node names
char* Room_SnailCave::ms_apszSoundFiles[RMSNAILCAVE_SOUNDS_COUNT];
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
Room_SnailCave::Room_SnailCave(RoomType eType) : 
    Room_SingleDoor(Room::ROOM_TYPE_SNAILCAVE)
{
#if !defined(NO_SOUND)
    m_uiSoundCount = RMSNAILCAVE_SOUNDS_COUNT;
#endif  //#if !defined(NO_SOUND)
    m_pszShaderPath = new char[512];
    sprintf(m_pszShaderPath, "%s", 
        NiApplication::ConvertMediaFilename("SNAILCAVE/"));
    NiStandardizeFilePath(m_pszShaderPath);
}
//---------------------------------------------------------------------------
Room_SnailCave::~Room_SnailCave()
{
    delete [] m_pszShaderPath;
    BaseShader::SetDefaultShaderPath(0);
}
//---------------------------------------------------------------------------
Room* Room_SnailCave::Create(RoomType eType, char* pszName)
{
    assert(eType == Room::ROOM_TYPE_SNAILCAVE);

    // Disable the sky dome
    ms_spRoomManager->EnableSkyDome(false);

    Room* pkRoom = 0;

    Room_SnailCave* pkRoom_SnailCave = new Room_SnailCave(
        Room::ROOM_TYPE_SNAILCAVE);
    if (!pkRoom_SnailCave)
        return 0;

    pkRoom_SnailCave->SetName(pszName);

    pkRoom = (Room*)pkRoom_SnailCave;

    return pkRoom;
}
//---------------------------------------------------------------------------
bool Room_SnailCave::Initialize(NiRenderer* pkRenderer)
{
    bool bResult = Room_SingleDoor::Initialize(pkRenderer);
    if (!bResult)
        return false;

    NiNodePtr spChild = LoadNif("SNAILCAVE/Snails.NIF");
    m_spNode_Center->AttachChild(spChild);
    m_spNode_Center->UpdateProperties();
    m_spNode_Center->UpdateEffects();

    CreateSounds();

    return true;
}
//---------------------------------------------------------------------------
bool Room_SnailCave::PrePrecacheProcess(void)
{
    Room_SingleDoor::PrePrecacheProcess();
    AttachPixelAndVertexShaders(m_spNode_Root);
    m_spNode_Root->UpdateEffects();

    return true;
}
//---------------------------------------------------------------------------
int Room_SnailCave::UpdateRoom(float fTime)
{
    Room_SingleDoor::UpdateRoom(fTime);

    return 0;
}
//---------------------------------------------------------------------------
void Room_SnailCave::OnEnterRoom(void)
{
    Room_SingleDoor::OnEnterRoom();
}
//---------------------------------------------------------------------------
void Room_SnailCave::CreateSounds()
{
#if !defined(NO_SOUND)
#if 0
    // Create the pointer array
    Room_SingleDoor::CreateSounds();

    if (!m_ppkSounds)
        return;

    NiNode* pkNode;

    unsigned int uiType = NiAudioSource::TYPE_3D;
    float fGain;
    float fMinDistance;
    float fMaxDistance;
    float fReferenceDistance;
    int iLoopCount = 1;

    for (unsigned int ui = 0; ui < RMSNAILCAVE_SOUNDS_COUNT; ui++)
    {
        switch (ui)
        {
            break;
        }

        m_ppkSounds[ui] = Room_SingleDoor::CreateAndInitializeSound(uiType, 
            ms_apszSoundFiles[ui], pkNode, false, fGain, fMinDistance, 
            fMaxDistance, fReferenceDistance, iLoopCount);
        if (m_ppkSounds[ui] == 0)
        {
            // missing/failed sound
        }
    }

    // Update the Sound System before we play all of the sounds
    NiAudioSystem::GetAudioSystem()->Click(true);
#endif
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_SnailCave::PlayAllSounds()
{
#if !defined(NO_SOUND)
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room_SnailCave::AttachPixelAndVertexShaders(NiNode* pkRoot)
{
    NiD3DRenderer* pkRenderer = NiDynamicCast(NiD3DRenderer, m_spRenderer);
    BaseShader::SetDefaultShaderPath(m_pszShaderPath);
    NiDot3RendererEffectCreator kDot3Creator(pkRenderer);
    NiTextureBlendRendererEffectCreator kTBCreator(pkRenderer);
#ifdef USE_SHADERS
    kDot3Creator.Attach(pkRoot);
    kTBCreator.Attach(pkRoot);
#endif
    pkRoot->UpdateProperties();
}
//---------------------------------------------------------------------------
NiNodePtr Room_SnailCave::LoadNif(char* pcFilename)
{
    //  Load the nif, get the root node, and return it.
    NiStream kStream;

    if (!kStream.Load(NiApplication::ConvertMediaFilename(pcFilename)))
    {
        NiMessageBox("Error loading file.","Error");
        return 0;
    }

    int count = kStream.GetObjectCount();
    assert( count > 0 );

    // Create a new node to represent the loaded scene.
    NiNodePtr spNode = new NiNode;
    assert(spNode != NULL);

    // Cycle trough the children of the loaded stream, adding them to the 
    // newly created node.
    unsigned int uiChild = 0;
    for (unsigned int i = 0; i < kStream.GetObjectCount(); i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);
        if (NiIsKindOf(NiNode, pkObject) || NiIsKindOf(NiGeometry, pkObject))
        {
            NiAVObject* pkChild = (NiAVObject*) pkObject;
            spNode->SetAt(uiChild++, pkChild);
        }
        else if (NiIsKindOf(NiCamera, pkObject))
        {
            // Skip it??
#if defined(_INCLUDE_CAMERAS_FROM_NIF_)
            NiCamera* pkCamera = (NiCamera*) pkObject;
            AddCamera(pkCamera);
#endif  //#if defined(_INCLUDE_CAMERAS_FROM_NIF_)
        }
        else if (NiIsKindOf(NiLight, pkObject))
        {
            // Skip it??
#if defined(_INCLUDE_LIGHTS_FROM_NIF_)
            NiLight* pkLight = (NiLight*) pkObject;
            pkLight->Update(0.0f);
            m_kLights.Add(pkLight);
#endif  //#if defined(_INCLUDE_LIGHTS_FROM_NIF_)
        }
        else
        {
            assert(0);
        }
    }

    // Update the node.
    spNode->Update(0.0f);

    return spNode;
}
//---------------------------------------------------------------------------
bool CardMatchesShaderVersion()
{
#if defined (WIN32) && !defined(_XBOX)
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    NiD3DRenderer* pkD3DRenderer = NiDynamicCast(NiD3DRenderer, pkRenderer);

    DWORD dwVertexShaderVersion = pkD3DRenderer->GetVertexShaderVersion();
    WORD dwVertexMainVersion = LOWORD(dwVertexShaderVersion);
    WORD dwVertexMinorVersion = HIWORD(dwVertexShaderVersion);
    DWORD dwPixelShaderVersion = pkD3DRenderer->GetPixelShaderVersion();
    WORD dwPixelMainVersion = LOWORD(dwPixelShaderVersion);
    WORD dwPixelMinorVersion = HIWORD(dwPixelShaderVersion);

    if (dwVertexMainVersion >= MINIMUM_VERTEXSHADER_VERSION && 
        dwPixelMainVersion >= MINIMUM_PIXELSHADER_VERSION)
    {
        return true;
    }
#endif //#if defined (WIN32) && !defined(_XBOX)
    return false;
}