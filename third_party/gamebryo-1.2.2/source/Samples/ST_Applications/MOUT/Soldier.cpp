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

#include "Soldier.h"
#include "STSoldier_Anim.h"
#include "CameraController.h"
#include "TerrainManager.h"
#include "WorldManager.h"

#include <NiApplication.h>
#include <NiCollision.h>

//---------------------------------------------------------------------------
Soldier::Soldier() :
    BipedCharacter(), 
    m_fLastUpdate(0.0f),
    m_kDesiredDir(NiPoint2::ZERO)
{
    // The height offset represents the height for the camera relative to 
    // the ground.  Height is the actual full height of the character.  
    // These numbers are obtained directly from artist.
    SetHeightOffset(5.78f);
    SetHeight(6.61f);
}
//---------------------------------------------------------------------------
Soldier::~Soldier()
{
    /* */
}
//---------------------------------------------------------------------------
bool Soldier::Initialize(const NiTransform& kSpawn)
{
    // Load the actor KFM file used by the NiActorManager system
    m_spActorManager = NiActorManager::Create(NiApplication::
        ConvertMediaFilename("Soldier/STSOLDIER.kfm"));

    if (!m_spActorManager)
    {
        WorldManager::Log("Soldier::Initialize -- KFM Load Failed\n");
        return false;
    }

    // Traverse the character's scene graph and pre-pack the geometry
    WorldManager::RecursivePrepack(m_spCharacterRoot);
    // Add the character to the scene lights' list of affected objects
    WorldManager::LightObject(m_spCharacterRoot);

    // Setup references to objects that are manipulated directly be Soldier
    // code for "lookat" head/neck functionality
    NiAVObject* pkTorso = m_spActorManager->GetNIFRoot()->
        GetObjectByName("node_lookat");
    m_spTorsoBone = NiDynamicCast(NiNode, pkTorso);
    if (!m_spTorsoBone)
    {
        WorldManager::Log("Soldier::Initialize -- Can't Find Torso Bone\n");
        return false;
    }
    m_kBaseTorsoRotate = m_spTorsoBone->GetRotate();
    m_fHeadHorizontal = 0.0f;
    m_fHeadVertical = 0.0f;

    NiAVObject* pkNeck = m_spActorManager->GetNIFRoot()->
        GetObjectByName("node_lookat_head");
    m_spNeckBone = NiDynamicCast(NiNode, pkNeck);
    if (!m_spNeckBone)
    {
        WorldManager::Log("Soldier::Initialize -- Can't Find Neck Bone\n");
        return false;
    }
    m_kBaseNeckRotate = m_spNeckBone->GetRotate();

    // Grab a reference to the object that maintains the collision ABV object
    NiAVObject* pkABVRoot = m_spActorManager->GetNIFRoot()->
        GetObjectByName("character_root");
    m_spABVRoot = NiDynamicCast(NiNode, pkABVRoot);
    if (!m_spABVRoot)
    {
        WorldManager::Log("Soldier::Initialize -- Can't Find ABV Root\n");
        return false;
    }

    // The following lines of code are intended to make the character's
    // ABV more rotationally invariant.  By aligning and centering the
    // model space ABV it decreases the liklihood that rotation can put
    // the character into a collision.  This is not a guarantee due 
    // to floating point issues, although it improves the issue.
    // The Soldier NIF is assumed to be exported with an NiCapsuleABV
    NiCollisionData* pkCD = NiGetCollisionData(pkABVRoot);
    assert(pkCD);
    assert(pkCD->GetModelSpaceABV());
    assert(pkCD->GetModelSpaceABV()->Type() == 
        NiBoundingVolume::CAPSULE_BV);
    ((NiCapsuleBV*)pkCD->GetModelSpaceABV())->SetAxis(NiPoint3::UNIT_Y);
    NiPoint3 kCenter = ((NiCapsuleBV*)pkCD->GetModelSpaceABV())->GetCenter();
    kCenter.x = kCenter.z = 0.0f;
    ((NiCapsuleBV*)pkCD->GetModelSpaceABV())->SetCenter(kCenter);

    // Set the initial animation and Update
    SetTargetAnimation(STSOLDIER_Anim::IDLE1);
    m_spActorManager->Update(0.0f);

    m_kSpawnTranslate = kSpawn.m_Translate;

    // Ground the soldier in his initial position
    if (!WorldManager::GetTerrainManager()->GetHeight(
        m_kSpawnTranslate.x, m_kSpawnTranslate.y, m_kSpawnTranslate.z))
    {
        WorldManager::Log(
            "Soldier::Initialize -- Can't Ground Soldier at %f %f\n",
            m_kSpawnTranslate.x, m_kSpawnTranslate.y);
        return false;        
    }

    m_kSpawnRotate = kSpawn.m_Rotate;
    m_spCharacterRoot->SetTranslate(m_kSpawnTranslate);
    m_spCharacterRoot->SetRotate(m_kSpawnRotate);

    unsigned int uiShadowSizeLog2 = 8;
    unsigned int uiMaxShadowMeshTriCount = 100;
    BipedCharacter::Initialize(uiShadowSizeLog2, uiMaxShadowMeshTriCount);

    return true;
}
//---------------------------------------------------------------------------
void Soldier::Reset()
{
    BipedCharacter::Reset();

    m_spCharacterRoot->SetTranslate(m_kSpawnTranslate);
    m_spCharacterRoot->SetRotate(m_kSpawnRotate);
}
//---------------------------------------------------------------------------
void Soldier::Update(float fTime)
{
    BipedCharacter::Update(fTime);

    // Maintain "last frame" data
    m_fLastUpdate = fTime;
}
//---------------------------------------------------------------------------
void Soldier::Draw(NiCamera* pkCamera)
{
    CheckForBlockedCameraView(pkCamera);

    DrawShadow(pkCamera);

    // Draw the entire soldier hierarchy
    GetNIFRoot()->CullShow(pkCamera);
}
//---------------------------------------------------------------------------
void Soldier::InitializeRandomIdle()
{
    m_pkRandomIdle = new NiTArray<NiActorManager::EventCode>(10);
    assert(m_pkRandomIdle);
    m_pkRandomIdle->SetAt(0, STSOLDIER_Anim::IDLE1);
    m_pkRandomIdle->SetAt(1, STSOLDIER_Anim::IDLE1);
    m_pkRandomIdle->SetAt(2, STSOLDIER_Anim::IDLE1);
    m_pkRandomIdle->SetAt(3, STSOLDIER_Anim::IDLE1);
    m_pkRandomIdle->SetAt(4, STSOLDIER_Anim::IDLE2);
    m_pkRandomIdle->SetAt(5, STSOLDIER_Anim::IDLE2);
    m_pkRandomIdle->SetAt(6, STSOLDIER_Anim::IDLE2);
    m_pkRandomIdle->SetAt(7, STSOLDIER_Anim::IDLE3);
    m_pkRandomIdle->SetAt(8, STSOLDIER_Anim::IDLE3);
    m_pkRandomIdle->SetAt(9, STSOLDIER_Anim::IDLE3);
}
//---------------------------------------------------------------------------
void Soldier::UpdateBipedRootTransforms(float fTime)
{
    float fDelta = fTime - m_fLastUpdate;
    // Desired direction is set based on user input -- it is determined
    // in Soldier::InterpretInput
    NiPoint2 kDir = m_kDesiredDir;
    NiQuaternion kDirQuat;

    // Grab speed from animated extra data -- this is set up in the art package
    // by the animator and represents the translational speed for the
    // character
    float fSpeed = ((NiFloatExtraData*)(GetBoneRoot()->
        GetExtraData("speed")))->GetValue();
    fSpeed *= m_fSpeedMultiplier;

    // Compute the heading rotation
    float fHeading = WorldManager::GetCameraController()->GetCameraHeading();
    NiMatrix3 kHeadingRot;
    kHeadingRot.MakeZRotation(fHeading);

    // Update soldier velocity based on user input -- values are negated
    // based on the way the character was modeled (facing = -y, right = -x)
    float fForward = fSpeed * m_kDesiredDir.x;
    float fHorz = fSpeed * m_kDesiredDir.y;
    float fVert = 0.0f;
    NiPoint3 kLocVelocity(-fHorz, -fForward, fVert);

    // Update soldier position based on current position, delta time and 
    // velocity.  The collision system is used dynamically...
    UpdateCollisionBasedPosition(fDelta, kHeadingRot, kLocVelocity);

    // Update head and torso lookats
    float fYaw = WorldManager::GetCameraController()->GetCameraFrameYaw();
    float fPitch = WorldManager::GetCameraController()->GetCameraFramePitch();

    // These hard-coded limit and damping values were determined empirically - 
    // damping is done to smooth large changes in pitch or yaw and reduce 
    // the effects of lookat motion at extremes of motion.
    const float fDamp = 0.0625f;
    const float fOneMinusDamp = 1.0f - fDamp;
    if ((fYaw > 2.0f) || (fYaw < -2.0f))
        m_fHeadHorizontal *= fOneMinusDamp;
    else
        m_fHeadHorizontal = m_fHeadHorizontal * fOneMinusDamp - fYaw * fDamp;

    if ((fPitch > 2.0f) || (fPitch < -2.0f))
        m_fHeadVertical *= fOneMinusDamp;
    else
        m_fHeadVertical = m_fHeadVertical * fOneMinusDamp - fPitch * fDamp;

    NiMatrix3 kTorsoRotate;
    kTorsoRotate.MakeYRotation(m_fHeadHorizontal * 0.5f);
    m_spTorsoBone->SetRotate(m_kBaseTorsoRotate * kTorsoRotate);

    NiMatrix3 kNeckHeading;
    kNeckHeading.MakeYRotation(m_fHeadHorizontal);
    NiMatrix3 kNeckPitch;
    kNeckPitch.MakeXRotation(-m_fHeadVertical);
    m_spNeckBone->SetRotate(m_kBaseNeckRotate * kNeckPitch * kNeckHeading);
}
//---------------------------------------------------------------------------
void Soldier::UpdateCollisionBasedPosition(float fDelta, 
    const NiMatrix3& kDesiredRot, const NiPoint3& kLocVelocity)
{
    CollisionManager* pkCM = WorldManager::GetCollisionManager();

    NiPoint3 kOldTrans = m_spCharacterRoot->GetTranslate();
    NiMatrix3 kOldRot = m_spCharacterRoot->GetRotate();
    NiCollisionData* pkCD = NiGetCollisionData(m_spABVRoot);
    assert(pkCD);

    // Rotation takes precedence and is ALWAYS done (first and regardless
    // of collision state)
    m_spCharacterRoot->SetRotate(kDesiredRot);

    // Set velocity and find collisions -- this results in the callback
    // setting the intersection record values of anticipated collisions...
    pkCD->SetLocalVelocity(kLocVelocity);
    pkCM->FindCharacterCollisions(fDelta);

    // FindCharacterCollisions calls NiCollisionData::UpdateWorldData -- so
    // the world velocity is now known to be coherent and useable for 
    // actual character transformation updates.  Note that 
    // FindCharacterCollisions (which calls NiCollisionGroup::FindCollisions)
    // is used here solely for future expansion of this sample.  Unlike
    // TestCharacterCollisions (which calls NiCollisionGroup::TestCollisions)
    // FindCharacterCollisions fills in the data of m_kIntersectionRecord
    // to include information such as point of intersection and normal. In
    // the event that different collision response behavior (sliding perhaps)
    // was desired that data would be available in m_kIntersectionRecord.
    // As used currently for a binary test -- TestCharacterCollisions could
    // just as easily be used.
    NiPoint3 kWorldVelocity = pkCD->GetWorldVelocity();
    NiPoint3 kNewTrans = kOldTrans;
    if (!m_kIntersectionRecord.m_bInCollision)
    {
        kNewTrans += (fDelta * kWorldVelocity); 
    }

    // Compensate for terrain height -- note that this slight offset can be
    // sometimes be enough to drive the character into a collision -- 
    // if a height can't be found, the walkable limits are observed by 
    // restoring the old translation.
    if (!WorldManager::GetTerrainManager()->GetHeight(
        kNewTrans.x, kNewTrans.y, kNewTrans.z))
    {
        kNewTrans = kOldTrans;
    }

    m_spCharacterRoot->SetTranslate(kNewTrans);

    // Do NOT allow function to exit in a collision.  Barring rotation
    // having put the character into a collision (or the application having
    // been initialized with the character IN a collision) -- this function 
    // will NOT exit with the character in an already collided state.
    m_spCharacterRoot->Update(0.0f, false);
    pkCD->SetLocalVelocity(NiPoint3::ZERO);
    if (pkCM->TestCharacterCollisions(0.0f))
    {
        m_spCharacterRoot->SetTranslate(kOldTrans);
    }
}
//---------------------------------------------------------------------------
void Soldier::InterpretInput(float fTime)
{
    // Interpret input determines a desired forward and left/right "direction"
    // for the character based on user input.  It also sets the correct
    // animation code to be used by the NiActorManager.
	NiActorManager::EventCode eMove;
    m_kDesiredDir = NiPoint2::ZERO;

    NiInputKeyboard* pkKB = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();
    if (!pkKB)
        return;

    // Check for shift
    bool bShift = (pkKB->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
        pkKB->KeyIsDown(NiInputKeyboard::KEY_RSHIFT));

    // FPS-style controls
    if (pkKB->KeyIsDown(NiInputKeyboard::KEY_W))
    {
        m_kDesiredDir.x = 1.0f;
        eMove = bShift ? STSOLDIER_Anim::RUN : STSOLDIER_Anim::WALK;
        m_bIsIdling = false;
    }
    else if (pkKB->KeyIsDown(NiInputKeyboard::KEY_S))
    {
        m_kDesiredDir.x = -1.0f;
        eMove = STSOLDIER_Anim::WALKBACK;
        m_bIsIdling = false;
    }
    else if (pkKB->KeyIsDown(NiInputKeyboard::KEY_A))
    {
        m_kDesiredDir.y = -1.0f;
        eMove = STSOLDIER_Anim::SIDESTEP_LEFT;
        m_bIsIdling = false;
    }
    else if (pkKB->KeyIsDown(NiInputKeyboard::KEY_D))
    {
        m_kDesiredDir.y = 1.0f;
        eMove = STSOLDIER_Anim::SIDESTEP_RIGHT;
        m_bIsIdling = false;
    }
    else
    {
        // No significant movement occurred -- so determine if it is
        // time to reset the idle animation with a new random choice.
        float fEndTime = m_spActorManager->GetNextEventTime(
            NiActorManager::TEXT_KEY_EVENT,
            m_spActorManager->GetTargetAnimation(), "end");
        if (fEndTime < fTime || !m_bIsIdling)
        {
            // Done with current idle loop, or not yet idling at all
            eMove = GenerateRandomIdleCode();
        }
        else
        {
            // Already idling, but not yet done with current loop
            eMove = m_spActorManager->GetTargetAnimation();
        }

        m_bIsIdling = true;
    }

    SetTargetAnimation(eMove);
}
//---------------------------------------------------------------------------
bool Soldier::CheckForBlockedCameraView(NiCamera* pkCamera)
{
    // CheckForBlockedCameraView fires a ray from the camera location to
    // NUM_PICKS spots evenly divided in height along the vertical centerline 
    // of the character.  If ALL rays are blocked by the same scene object 
    // then it is assumed to be blocking view of the character -- and the 
    // building is marked to be rendered the next time it is used with a 
    // unique property state (x-ray mode).
    //
    // The code works by creating an array of IDs (addresses) for all 
    // buildings that are hit by an intersection ray fired with the 
    // NiPick system.  The pick system is set to return ALL intersections 
    // along a ray as well as those from front and back faces (important if the
    // camera ends up inside a building).  A count is maintained for each 
    // building.  If the final count is greater than or equal to the number 
    // of picks that were fired, then the building is marked.  Because some 
    // rays (in theory) may go through several different object pieces
    // of a building and the array "mapping" code stores the ID of the 
    // **parent container node**, the condition of "greater-equal NUM_PICKS" 
    // representing a building that should be drawn in x-ray mode is not 
    // guaranteed to be sufficient for identifying that the building blocks
    // all rays in all cases.  In practice it works fine, however.
    //
    // NOTE: Because the buildings are made up of several pieces, they 
    // have been arranged by the artist to guarantee that each building
    // has all its pieces underneath a common parent node.  The ID that is
    // stored for a building is actually the pointer address of this parent
    // node -- this allows the blocked rendering state to be set for all
    // children to ensure that all building pieces are drawn with the altered
    // rendering state.
    
    NiPoint3 kPickStart = pkCamera->GetWorldTranslate();
    NiPoint3 kSoldier = GetCharacterRoot()->GetTranslate();

    const unsigned int NUM_PICKS = 5;
    const unsigned int MAX_BUILDINGS = 10;
    const float HEIGHT_STEP = (GetHeight() / (float)NUM_PICKS);
    // A 2D mapping array of building IDs (parent pointer addresses) to
    // the count of ray hits
    unsigned int aauiBuildingMap[MAX_BUILDINGS][2];
    unsigned int uiNumBuildings = 0;
    unsigned int i;
    bool bReturn = false;

    // Clear the array of building IDs and counts.
    memset(aauiBuildingMap, 0, sizeof(unsigned int) * MAX_BUILDINGS * 2);

    for (i = 0; i < NUM_PICKS; i++)
    {
        NiPoint3 kPickDir = 
            NiPoint3(kSoldier.x, kSoldier.y, kSoldier.z + i * HEIGHT_STEP) - 
            kPickStart;
        float fLength = kPickDir.Unitize();

        // Pick into scene returning ALL results with both front and back
        // faces and NOT returning normals.
        if (WorldManager::GetCollisionManager()->
            PickScene(kPickStart, kPickDir, false, false, false))
        {
            NiPick::Results& kResults = WorldManager::GetCollisionManager()->
                GetPickResults();

            // Iterate over all the intersection results along a given ray
            for (unsigned int j = 0; j < kResults.GetSize(); j++)
            {
                NiPick::Record* pkPR = kResults.GetAt(j);

                if (pkPR)
                {
                    if (pkPR->GetDistance() <= fLength)
                    {              
                        bool bFound = false;
                        // Use the parent object so that all children (see
                        // NOTE above) can be marked properly
                        NiAVObject* pkParent = pkPR->GetAVObject()->
                            GetParent();
                        assert(pkParent);

                        // Linear search over a small number of buildings --
                        // to see if the building has already been hit by
                        // a ray -- if this building has already been seen
                        // simply increment the hit count
                        for (unsigned int k = 0; k < uiNumBuildings; k++)
                        {
                            if (aauiBuildingMap[k][0] == 
                                (unsigned int)pkParent)
                            {
                                aauiBuildingMap[k][1]++;
                                bFound = true;
                                break;
                            }
                        }

                        // If the building parent has not been seen,
                        // add it to the map array.
                        if (!bFound)
                        {
                            aauiBuildingMap[uiNumBuildings][0] = 
                                (unsigned int)pkParent;
                            aauiBuildingMap[uiNumBuildings++][1]++;
                            assert(uiNumBuildings <= MAX_BUILDINGS);
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < uiNumBuildings; i++)
    {
        // Hit count can be greater than NUM_PICKS because of ID tracking
        // at the parent node.  For this reason, the "greater or equal 
        // NUM_PICKS" condition is not complete for correctness for determining
        // if a building is a blocker for ALL NUM_PICKS rays -- but in
        // practice it works fine.
        if (aauiBuildingMap[i][1] >= NUM_PICKS)
        {
            WorldManager::Get()->
                SetAsSoldierBlocker(((NiAVObject*)aauiBuildingMap[i][0]));

            // If character is blocked by any building, return true --
            // the return value is not currently used but is available 
            // if something unique needed to be done with the character
            bReturn = true;
        }
    }

    return bReturn;
}
//---------------------------------------------------------------------------
