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
#include "Room.h"
#include "MadLabUtils.h"
#include "Utilities/Trigger.h"
#include "Utilities/RoomSplashScreen.h"
#include "Rooms_Hub/Room_Hub.h"
#include "MadLab.h"
#include "RoomManager.h"
#include "MadLab_StateMachine.h"

#include <NiCameraController.h>
#include <NiCollisionData.h>
#if !defined(NO_SOUND)
#include <NiAudio.h>
#endif  //#if !defined(NO_SOUND)

//---------------------------------------------------------------------------
NiCameraController* Room::ms_pkCameraController = 0;
RoomManagerPtr Room::ms_spRoomManager = 0;
MadLab_StateMachinePtr Room::ms_spStateMachine = 0;
//---------------------------------------------------------------------------
Room::Room(RoomType eType) :
    m_eType(eType), m_pszName(0), m_bInitialized(false), m_spRenderer(0), 
    m_spNode_Root(0), m_spNode_Center(0), m_bInRoom(false), 
    m_spNode_BoundRoot(0), m_uiAnimNodeCount(0), m_pspAnimationNodes(0)
#if !defined(NO_SOUND)
    , m_uiSoundCount(0), m_ppkSounds(0)
#endif  //#if !defined(NO_SOUND)
{
}
//---------------------------------------------------------------------------
Room::~Room(void)
{
    // Reset the collision collidees.
    MadLab::GetMadLab()->GetCameraController()->ResetCollisionCollidees();

    // Release the sounds for the room
    StopAllSounds();
    DestroySounds();

    // Release the animation nodes
    if (m_pspAnimationNodes)
    {
        for (unsigned int ui = 0; ui < m_uiAnimNodeCount; ui++)
            m_pspAnimationNodes[ui] = 0;
        delete [] m_pspAnimationNodes;
    }
    m_uiAnimNodeCount = 0;
    m_pspAnimationNodes = 0;

    // Release all resources possible, BUT maintain the general information
    // about the room...
    m_spNode_Root = 0;
    m_spNode_Center = 0;
    m_spNode_BoundRoot = 0;

    // Flip the initialized flag so it will initialize the next time the room
    // is needed, we will load it up.
    m_bInitialized = false;

    delete [] m_pszName;
    
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
// Static creation function - all derived classes should
// provide a similar function... one which returns
// a pointer to the base class (NiSampleEffect)
//---------------------------------------------------------------------------
Room* Room::Create(RoomType eType, char* pszName)
{
    assert(!"Room::Create - This should never be called!");

    Room* pkRoom = new Room(eType);
    if (pkRoom)
    {
        pkRoom->SetName(pszName);
    }

    return pkRoom;
}
//---------------------------------------------------------------------------
// Static load function - loads the nif for the given room
//---------------------------------------------------------------------------
NiNodePtr Room::LoadNifFile(RoomType eType)
{
    // Fetch the filename
    char szFileName[256];

    if (!ms_spRoomManager->GetRoomNifFileName(eType, szFileName))
        return NULL;

    //  Load the nif, get the root node, and return it.
    NiStream kStream;

    if (!kStream.Load(NiApplication::ConvertMediaFilename(szFileName)))
    {
        NiMessageBox("Error loading file.","Error");
        return 0;
    }

    assert(kStream.GetObjectCount() > 0);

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
// Initialize the room, finding the center node, updating properties and
// effects, and also setup collision for it.
//---------------------------------------------------------------------------
bool Room::Initialize(NiRenderer* pkRenderer)
{
    // Don't initialize the room more than once
    if (m_bInitialized)
    {
        return true;
    }

    // Set the renderer
    m_spRenderer = 0;
    m_spRenderer = pkRenderer;

    // Load the resources required to update and render it.
    // Load the room
    m_spNode_Root = LoadNifFile(m_eType);
    if (m_spNode_Root == 0)
        return false;

    // Grab the center node
    m_spNode_Center = (NiNode*)m_spNode_Root->GetObjectByName("node_center");
    assert(m_spNode_Center);

    // Reset all geometry to have the center node as it's parent
    ResetRootParent(m_spNode_Root, m_spNode_Center);

    // Update
    m_spNode_Root->UpdateProperties();
    m_spNode_Root->UpdateEffects();
    m_spNode_Root->Update(0.0f);

    // Setup the collision system for the room
    InitializeRoomCollision();

    // Set the initialized flag so we don't do this agian
    m_bInitialized = true;

    return true;
}
//---------------------------------------------------------------------------
// Free all the resources from this room
//---------------------------------------------------------------------------
bool Room::Shutdown(void)
{
    // Have we already shut down?
    if (!m_bInitialized)
        return true;

    // Reset the collision collidees.
    MadLab::GetMadLab()->GetCameraController()->ResetCollisionCollidees();

    // Release the sounds for the room
    StopAllSounds();
    DestroySounds();

    // Release the animation nodes
    if (m_pspAnimationNodes)
    {
        for (unsigned int ui = 0; ui < m_uiAnimNodeCount; ui++)
            m_pspAnimationNodes[ui] = 0;
        delete [] m_pspAnimationNodes;
    }
    m_uiAnimNodeCount = 0;
    m_pspAnimationNodes = 0;

    // Release all resources possible, BUT maintain the general information
    // about the room...
    m_spNode_Root = 0;
    m_spNode_Center = 0;
    m_spNode_BoundRoot = 0;

    // Flip the initialized flag so it will initialize the next time the room
    // is needed, we will load it up.
    m_bInitialized = false;

    return true;
}
//---------------------------------------------------------------------------
// This function is called prior to a PreCacheGeometry call on it.
// It is intended to allow for the room to process the room geometry before
// the NiGeometryData data is potentially thrown away by the precache.
//---------------------------------------------------------------------------
bool Room::PrePrecacheProcess(void)
{
    //Originally this function reset the world ABV's on the objects.  With
    //the 5.0 rewrite of the collision system, that was unnecessary, but this
    //function was not removed in case it was later needed.
    return true;
}
//---------------------------------------------------------------------------
// Precaches the geometry in the room.
//---------------------------------------------------------------------------
bool Room::PrecacheRoom(void)
{
    assert(m_spRenderer);

#if defined(NGC)
    m_spNode_Root->UpdateEffects();
#endif
    // Recurse the rooms scene, precaching all geometry found.
    MadLabUtils::PrecacheGeometryRecursive(m_spNode_Root);

    return true;
}
//---------------------------------------------------------------------------
// Called when the PrecacheRoom call is complete. Allows derived rooms to
// do any processing required at this stage.
//---------------------------------------------------------------------------
bool Room::PostPrecacheProcess(void)
{
    // Nothing to do in the base
    return true;
}
//---------------------------------------------------------------------------
// This function is called prior to the standard Update call on the scene
// graph. It allows for any special processing that a derived room may need
// to occur inside the demo framework.
//---------------------------------------------------------------------------
int Room::PreUpdateRoom(float fTime)
{
    return 0;
}
//---------------------------------------------------------------------------
// Update the room
//---------------------------------------------------------------------------
int Room::UpdateRoom(float fTime)
{
    if (!m_bInRoom)
        return 0;

    // Increment the entrace delay, to avoid 'instant-exit' occurance.
    m_uiEntranceDelay++;

    // Test against the trigger nodes...
    CheckTriggerNodes(fTime);

    // Update the room scene
    if (m_spNode_Root)
        m_spNode_Root->Update(fTime);

    return 0;
}
//---------------------------------------------------------------------------
// This function allows for a derived room to do any special processing
// required prior to actual rendering of the room.
//---------------------------------------------------------------------------
int Room::PreRenderRoom(float fTime)
{
    return 0;
}
//---------------------------------------------------------------------------
// Render the room - assumes that Clear, BeginScene, etc. has been called
// already!
//---------------------------------------------------------------------------
int Room::RenderRoom(float fTime)
{
    // Renderer the room scene graph
    if (m_spNode_Root)
        m_spNode_Root->CullShow(MadLab::GetMadLab()->GetCamera());

    return 0;
}
//---------------------------------------------------------------------------
// Input-handling overrides
//---------------------------------------------------------------------------
void Room::ProcessInput()
{
}
//---------------------------------------------------------------------------
// Find the door node(s) for this room.
//---------------------------------------------------------------------------
bool Room::FindDoorNodes(void)
{
    // The base implementation does nothing, as the room may have multiple
    // doors, etc.
    return false;
}
//---------------------------------------------------------------------------
// Called when the user enters this room.
//---------------------------------------------------------------------------
void Room::OnEnterRoom(void)
{
    if (!m_bInRoom)
    {
        MadLabUtils::LogMessage("On Enter Room!\n");

        // Set the InRoom flag
        m_bInRoom = true;
        // Reset the entrance delay to avoid instant-exit conditions
        m_uiEntranceDelay = 0;
        // Start up all the default sounds
        PlayAllSounds();
    }
}
//---------------------------------------------------------------------------
// Called when the user exits this room.
//---------------------------------------------------------------------------
void Room::OnExitRoom(void)
{
    if (m_bInRoom)
    {
        MadLabUtils::LogMessage("On Exit Room!\n");
        // Clear the InRoom flag
        m_bInRoom = false;
        // Stop all the playing sounds
        StopAllSounds();
        DestroySounds();
    }
}
//---------------------------------------------------------------------------
// Return true if the user is in this room
//---------------------------------------------------------------------------
bool Room::InRoom(void)
{
    return m_bInRoom;
}
//---------------------------------------------------------------------------
// Return true if the room is initialized
//---------------------------------------------------------------------------
bool Room::IsInitialized(void)
{
    return m_bInitialized;
}
//---------------------------------------------------------------------------
// This function will check available trigger node for hits. The base 
// implementation does nothing, as there is not enough knowledge about what
// triggers there will be in a given room.
//---------------------------------------------------------------------------
bool Room::CheckTriggerNodes(float fTime)
{
    return false;
}
//---------------------------------------------------------------------------
void Room::SetCameraController(NiCameraController* pkCameraController)
{
    ms_pkCameraController = pkCameraController;
}
//---------------------------------------------------------------------------
void Room::SetRoomManager(RoomManager* pkRoomManager)
{
    ms_spRoomManager = pkRoomManager;
}
//---------------------------------------------------------------------------
void Room::SetStateMachine(MadLab_StateMachine* pkStateMachine)
{
    ms_spStateMachine = pkStateMachine;
}
//---------------------------------------------------------------------------
// Search the current object and all it's children, reseting their root 
// parent nodes to the node pointer.
//---------------------------------------------------------------------------
void Room::ResetRootParent(NiAVObject* pkObject, 
    NiAVObject* pkNewRootParent)
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, pkObject);
    if (pkGeom)
    {
        NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
        if (pkSkin)
            pkSkin->SetRootParent(pkNewRootParent);
    }
    else
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
        if (pkNode)
        {
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if (pkChild)
                    ResetRootParent(pkChild, pkNewRootParent);
            }
        }
    }
}
//---------------------------------------------------------------------------
// Recurse the scene, adding objects which contain ABV information to the
// collision system.
//---------------------------------------------------------------------------
void RecursiveAddABVs(NiAVObject* pkBoundRoot,
    NiCameraController* pkCamControl)
{
    NiCollisionData* pkCollisionData =
        NiSmartPointerCast(
            NiCollisionData, pkBoundRoot->GetCollisionObject());
    if(pkCollisionData)
    {
        if (pkCollisionData->GetModelSpaceABV())
            pkCamControl->AddCollisionCollidee(pkBoundRoot);
    }

    if(NiIsKindOf(NiNode, pkBoundRoot))
    {
        NiNode* pkNode = (NiNode*)pkBoundRoot;
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);

            if (pkChild)
                RecursiveAddABVs(pkChild, pkCamControl);
        }
    }
}
//---------------------------------------------------------------------------
//
//---------------------------------------------------------------------------
void Room::InitializeRoomCollision()
{
    assert(m_spNode_Root);

    // All collision proxy nodes hang from BoundRoot
    NiNodePtr spBoundRoot = (NiNode*)m_spNode_Root->GetObjectByName(
        "BoundRoot");
    if (!spBoundRoot)
        return;

    // Now, we need to re-attach this to be a child of the center node
    // We need to get the world transform of the bound root and the world
    // transform of the center node.  The difference between these is the
    // conversion factor.
    const NiTransform& kBoundWorld = spBoundRoot->GetWorldTransform();
    const NiTransform& kCenterWorld = m_spNode_Center->GetWorldTransform();
    NiTransform kCenterInvWorld;
    kCenterWorld.Invert(kCenterInvWorld);
    NiTransform kDifference = kCenterInvWorld * kBoundWorld;

    if (spBoundRoot->GetParent())
        spBoundRoot->GetParent()->DetachChild(spBoundRoot);

    spBoundRoot->SetRotate(kDifference.m_Rotate);
    spBoundRoot->SetTranslate(kDifference.m_Translate);
    spBoundRoot->SetScale(kDifference.m_fScale);

    m_spNode_Center->AttachChild(spBoundRoot);
    m_spNode_Center->Update(0.0f);

    NiCameraController* pkCamControl = 
        MadLab::GetMadLab()->GetCameraController();

    // This call is recursive on nodes.
//    spBoundRoot->ResetWorldABV();

    RecursiveAddABVs(spBoundRoot, pkCamControl);

    m_spNode_BoundRoot = spBoundRoot;
}
//---------------------------------------------------------------------------
// Find the given list of nodes and reset their animations according to the
// provided parameters. 
// bAppTime indicates whether to flag the animations as
// NiTimeController::APP_TIME or NiTimeController::APP_INIT.
// bClamp indicates whether to tag the animations as clamped or looping.
// bStart indicates whether to start the animations or not.
//---------------------------------------------------------------------------
bool Room::FindAnimationNodes(unsigned int uiNodeCount, char** ppszNodeNames, 
    bool bAppTime, bool bClamp, bool bStart)
{
    assert(ppszNodeNames);

    // Allocate the node pointer array.
    m_uiAnimNodeCount = uiNodeCount;
    if (m_uiAnimNodeCount == 0)
        return true;

    unsigned int ui;

    m_pspAnimationNodes = new NiNodePtr[m_uiAnimNodeCount];
    assert(m_pspAnimationNodes);
    for (ui = 0; ui < uiNodeCount; ui++)
        m_pspAnimationNodes[ui] = 0;
    
    // Grab the nodes.
    for (ui = 0; ui < uiNodeCount; ui++)
    {
        if ((ppszNodeNames[ui]) &&
            (strcmp(ppszNodeNames[ui], "")))
        {
            m_pspAnimationNodes[ui] = 
                (NiNode*)m_spNode_Root->GetObjectByName(ppszNodeNames[ui]);

            if (m_pspAnimationNodes[ui])
            {
                MadLabUtils::ResetAnimation(m_pspAnimationNodes[ui],
                    bAppTime, bClamp);
            }
        }
    }

    for (ui = 0; ui < uiNodeCount; ui++)
    {
        if (m_pspAnimationNodes[ui])
        {
            if (bStart)
                NiTimeController::StartAnimations(m_pspAnimationNodes[ui]);
            else
                NiTimeController::StopAnimations(m_pspAnimationNodes[ui]);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
// Sound Functions
//---------------------------------------------------------------------------
void Room::CreateSounds()
{
#if !defined(NO_SOUND)
    // Just create the sound pointer array!
    if (m_uiSoundCount)
    {
        // Safety catch - prevents multiple calls from leaking memory!
        delete [] m_ppkSounds;

        m_ppkSounds = new NiAudioSource*[m_uiSoundCount];
        assert(m_ppkSounds);

        for (unsigned int ui = 0; ui < m_uiSoundCount; ui++)
            m_ppkSounds[ui] = 0;
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room::DestroySounds()
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds)
        return;

    if (m_uiSoundCount)
    {
        NiNode* pkParent;
        NiAVObjectPtr spTemp;

        for (unsigned int ui = 0; ui < m_uiSoundCount; ui++)
        {
            if (!m_ppkSounds[ui])
                continue;

            pkParent = m_ppkSounds[ui]->GetParent();
            spTemp = pkParent->DetachChild(m_ppkSounds[ui]);
            m_ppkSounds[ui] = 0;
        }
    }

    delete [] m_ppkSounds;
    m_ppkSounds = 0;
//    m_uiSoundCount = 0;
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room::PlayAllSounds()
{
#if !defined(NO_SOUND)
    for (unsigned int ui = 0; ui < m_uiSoundCount; ui++)
    {
        // Make sure there IS a sound
        if (m_ppkSounds[ui] == 0)
            continue;

        // Don't start the sounds if they are already playing
        if (m_ppkSounds[ui]->GetStatus() == NiAudioSource::PLAYING)
            continue;

        m_ppkSounds[ui]->Play();
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room::StopAllSounds()
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds)
        return;

    for (unsigned int ui = 0; ui < m_uiSoundCount; ui++)
    {
        // Make sure there IS a sound
        if (m_ppkSounds[ui] == 0)
            continue;

        m_ppkSounds[ui]->Stop();
    }
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room::PlaySound(unsigned int uiIndex)
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds)
        return;

    if (uiIndex >= m_uiSoundCount)
        return;

    // Make sure there IS a sound
    if (m_ppkSounds[uiIndex] == 0)
        return;

    m_ppkSounds[uiIndex]->Play();
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
void Room::StopSound(unsigned int uiIndex)
{
#if !defined(NO_SOUND)
    if (!m_ppkSounds)
        return;

    if (uiIndex >= m_uiSoundCount)
        return;

    // Make sure there IS a sound
    if (m_ppkSounds[uiIndex] == 0)
        return;

    m_ppkSounds[uiIndex]->Stop();
#endif  //#if !defined(NO_SOUND)
}
//---------------------------------------------------------------------------
#if !defined(NO_SOUND)
NiAudioSource::Status Room::GetSoundStatus(unsigned int uiIndex)
{
    if (!m_ppkSounds)
        return NiAudioSource::NOT_SET;

    if (uiIndex >= m_uiSoundCount)
        return NiAudioSource::NOT_SET;

    // Make sure there IS a sound
    if (m_ppkSounds[uiIndex] == 0)
        return NiAudioSource::NOT_SET;

    return m_ppkSounds[uiIndex]->GetStatus();
}
//---------------------------------------------------------------------------
NiAudioSource* Room::CreateAndInitializeSound(unsigned int uiType,
    const char* pcFilename, NiNode* pkLinkNode, bool bStreaming,
    float fGain, float fMinDistance, float fMaxDistance,
    float fReferenceDistance, int iLoopCount, NiPoint3* pkTrans)
{
    if (!pcFilename || (strcmp(pcFilename, "") == 0))
        return 0;

    NiAudioSource* pkSound = NiAudioSystem::GetAudioSystem()->CreateSource(uiType);
    if (!pkSound)
    {
        NiOutputDebugString("*** Warning: Failed to load sound ");
        NiOutputDebugString(pcFilename);
        NiOutputDebugString("\n");
        return 0;
    }

    pkSound->SetFilename(NiApplication::ConvertMediaFilename(pcFilename));

    pkSound->SetStreamed(bStreaming);
    if (!pkSound->Load())
    {
        delete pkSound;
        NiOutputDebugString("*** Warning: Failed to load sound ");
        NiOutputDebugString(pcFilename);
        NiOutputDebugString("\n");
        return 0;
    }
    
    if (pkLinkNode)
        pkLinkNode->AttachChild(pkSound);

    pkSound->SetGain(fGain);
    pkSound->SetMinMaxDistance(fMinDistance, fMaxDistance);
//* Reference Distance isn't part of the Base Class
//    pkSound->SetReferenceDistance(fReferenceDistance);
    pkSound->SetLoopCount(iLoopCount);

    if (pkTrans)
        pkSound->SetTranslate(pkTrans->x, pkTrans->y, pkTrans->z);

    pkSound->Update(0.0f);

    return pkSound;
}
#endif  //#if !defined(NO_SOUND)
//---------------------------------------------------------------------------
