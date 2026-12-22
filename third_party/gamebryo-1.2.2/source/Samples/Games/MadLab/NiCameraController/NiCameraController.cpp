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

#include "NiCameraController.h"
#include "NiCameraCollisionManager.h"
#include <NiCollisionData.h>
#include <NiLookAtInterpolator.h>
#include <NiTransformController.h>
#include <NiMatrix3.h>
#include <NiCamera.h>
#include <NiSphereBV.h>

// In inches for the Mad Lab
const float NiCameraController::ms_fCameraBoundRadius = 18.0f;

//---------------------------------------------------------------------------
NiCameraController::NiCameraController()
{
    m_spTranslateNode = NULL;
    m_spRotationNode = NULL;
    m_spLookAtNode = NULL;
    m_pkCollisionMgr = NULL;
}
//---------------------------------------------------------------------------
NiCameraController::NiCameraController(InitStruct& kInitStruct)
{
    m_spTranslateNode = NULL;
    m_spRotationNode = NULL;
    m_spLookAtNode = NULL;
    m_pkCollisionMgr = NULL;

    Initialize(kInitStruct);
}
//---------------------------------------------------------------------------
NiCameraController::~NiCameraController()
{
    m_spTranslateNode = NULL;
    m_spRotationNode = NULL;
    m_spLookAtNode = NULL;

    delete m_pkCollisionMgr;
}
//---------------------------------------------------------------------------
void NiCameraController::Initialize(InitStruct& kInitStruct)
{
    assert(kInitStruct.m_pkAttachPoint != NULL);
    assert(kInitStruct.m_pkCamera != NULL);

    // Verify Bounds
    assert(!kInitStruct.m_bBoundTranslate || 
        (kInitStruct.m_kMinTranslate.x <= kInitStruct.m_kMaxTranslate.x) );

    assert(!kInitStruct.m_bBoundTranslate || 
        (kInitStruct.m_kMinTranslate.y <= kInitStruct.m_kMaxTranslate.y) );

    assert(!kInitStruct.m_bBoundTranslate || 
        (kInitStruct.m_kMinTranslate.z <= kInitStruct.m_kMaxTranslate.z) );

    assert(!kInitStruct.m_bBoundPitch || 
        (kInitStruct.m_fMinPitch <= kInitStruct.m_fMaxPitch) );

    assert(!kInitStruct.m_bBoundYaw || 
        (kInitStruct.m_fMinYaw <= kInitStruct.m_fMaxYaw) );


    if (m_spTranslateNode == NULL)
        m_spTranslateNode = new NiNode;

    if (m_spRotationNode == NULL)
        m_spRotationNode = new NiNode;


    // Don't render the Camera
    m_spTranslateNode->SetAppCulled(true);

    // Only update the Transforms for the Camera Nodes
    m_spTranslateNode->SetSelectiveUpdate(true);
    m_spTranslateNode->SetSelectiveUpdateTransforms(true);
    m_spTranslateNode->SetSelectiveUpdatePropertyControllers(false);
    m_spTranslateNode->SetSelectiveUpdateRigid(true);

    m_spRotationNode->SetSelectiveUpdate(true);
    m_spRotationNode->SetSelectiveUpdateTransforms(true);
    m_spRotationNode->SetSelectiveUpdatePropertyControllers(false);
    m_spRotationNode->SetSelectiveUpdateRigid(true);


    // Build the scene graph structure
    kInitStruct.m_pkAttachPoint->AttachChild(m_spTranslateNode);
    m_spTranslateNode->AttachChild(m_spRotationNode);
    m_spRotationNode->AttachChild((NiAVObject*)kInitStruct.m_pkCamera);


    // Clean up the Look At it isn't needed
    if (m_spLookAtNode != NULL)
        m_spLookAtNode->GetParent()->DetachChild(m_spLookAtNode);
    m_spLookAtNode = NULL;

    // Setup the Look At
    if (kInitStruct.m_bUseLookAt)
    {
        // Create the LookAt node if one wasn't provided
        if (kInitStruct.m_pkLookAt == NULL)
        {
            m_spLookAtNode = new NiNode;
            m_spLookAtNode->SetTranslate(kInitStruct.m_kLookAtTranslate);
            kInitStruct.m_pkAttachPoint->AttachChild(m_spLookAtNode);

            // Since we created the look at node we know it doensn't need to 
            // be drawn or updated besides it's transform
            m_spLookAtNode->SetAppCulled(true);
            m_spLookAtNode->SetSelectiveUpdate(true);
            m_spLookAtNode->SetSelectiveUpdateTransforms(true);
            m_spLookAtNode->SetSelectiveUpdatePropertyControllers(false);
            m_spLookAtNode->SetSelectiveUpdateRigid(true);

            m_spLookAtNode->Update(0.0f);
        }
        else
        {
            m_spLookAtNode = kInitStruct.m_pkLookAt;
        }

        // Create the Controller
        NiLookAtInterpolator* pkInterpolator = new NiLookAtInterpolator(
            m_spLookAtNode, NiLookAtInterpolator::X, true);
        NiTransformController* pkController = new NiTransformController;
        pkController->SetInterpolator(pkInterpolator);
        pkController->SetTarget(m_spRotationNode);

    }
    else
    {
        // Rotate the Camera to get it as Z up
        NiMatrix3 kMatrix;
        kMatrix.MakeXRotation(-90.0f * 0.0174532925199433f);
        kInitStruct.m_pkCamera->SetRotate(kMatrix);
    }


    // Save the Init Struct;
    m_kInitStruct = kInitStruct;

    // Initialize the collision manager
    if (!m_pkCollisionMgr)
    { 
        m_pkCollisionMgr = new NiCameraCollisionManager;
        assert(m_pkCollisionMgr);

        // enable dynamic collision system
        NiCollisionData::SetEnableVelocity(true);
    }
    else
    {
        m_pkCollisionMgr->ClearAll();
    }

    // Attempt to use NiNode parent of camera -- this should be
    // m_spRotationNode
    NiNode* pkParent = kInitStruct.m_pkCamera->GetParent();
    assert(pkParent);
    NiCollisionData* pkCollisionData =
        NiSmartPointerCast(NiCollisionData, pkParent->GetCollisionObject());
    if (!pkCollisionData)
    {
        pkCollisionData = new NiCollisionData(pkParent);
        pkParent->SetCollisionObject(pkCollisionData);
    }

    if (!pkCollisionData->GetModelSpaceABV())
    {
        if (!pkParent->GetName())
            pkParent->SetName("ColCam");

        NiSphereBV* pBV = 
            new NiSphereBV(ms_fCameraBoundRadius, NiPoint3::ZERO);
        assert(pBV);
        pkCollisionData->SetModelSpaceABV(pBV);
        pkParent->Update(0.0f);

        pkCollisionData->SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);
        pkCollisionData->SetCollisionMode(NiCollisionData::USE_ABV);
    }

    m_pkCollisionMgr->SetCollider(pkParent);

    // Reset back to the initial position
    m_kCommand.m_bReset = true;
    Update(0.0f);
}
//---------------------------------------------------------------------------
void NiCameraController::Update(float fAccumTime)
{
    // Check for no changes
    if ((m_kCommand.m_bReset == false) &&
        (m_kCommand.m_kDeltaTranslate == NiPoint3::ZERO) &&
        (m_kCommand.m_fDeltaPitch == 0.0f) &&
        (m_kCommand.m_fDeltaYaw == 0.0f))
    {
        return;
    }

    // Check for Resetting
    if (m_kCommand.m_bReset)
    {
        m_kTranslate = m_kInitStruct.m_kTranslate;
        m_fPitch = m_kInitStruct.m_fPitch;
        m_fYaw = m_kInitStruct.m_fYaw;
    }
    else
    {    
        // Incorporate Changes
        m_fPitch += m_kCommand.m_fDeltaPitch;
        m_fYaw += m_kCommand.m_fDeltaYaw;

        NiPoint3 ptx = NiPoint3(m_kCommand.m_kDeltaTranslate.x, 0.0f, 0.0f);
        NiPoint3 kTransNodeDeltaTrans = NiPoint3::ZERO;

        if (m_kInitStruct.m_bUseLookAt)
        {
            NiPoint3 pty = NiPoint3(0.0f, 0.0f, 
                -m_kCommand.m_kDeltaTranslate.y);
            kTransNodeDeltaTrans += CreateRotatedCameraVector(ptx);
            kTransNodeDeltaTrans += CreateRotatedCameraVector(pty);
            kTransNodeDeltaTrans.z += m_kCommand.m_kDeltaTranslate.z;

        }
        else
        {
            NiPoint3 pty = 
                NiPoint3(0.0f, m_kCommand.m_kDeltaTranslate.y, 0.0f);
            kTransNodeDeltaTrans += CreateRotatedCameraVector(ptx);
            kTransNodeDeltaTrans += CreateRotatedCameraVector(pty);
            kTransNodeDeltaTrans.z += m_kCommand.m_kDeltaTranslate.z;
        }

        if (m_kInitStruct.m_bUseCollision)
        {
            m_pkCollisionMgr->UpdateCollisions(kTransNodeDeltaTrans, 
                m_spTranslateNode);
        }
        else
        {
            m_spTranslateNode->SetTranslate(kTransNodeDeltaTrans + m_kTranslate);
        }
    }

    m_kTranslate = m_spTranslateNode->GetTranslate();

    LimitToBounds();

    // Move the Changes into the Nodes
    m_spTranslateNode->SetTranslate(m_kTranslate);

    // Only update the rotations if we are not using a Look At
    if (!m_kInitStruct.m_bUseLookAt)
    {
        NiMatrix3 kYawMatrix = NiMatrix3::IDENTITY;
        kYawMatrix.MakeZRotation(m_fYaw);

        NiMatrix3 kPitchMatrix = NiMatrix3::IDENTITY;
        kPitchMatrix.MakeYRotation(m_fPitch);
        m_spRotationNode->SetRotate(kYawMatrix * kPitchMatrix);
    }

    m_spTranslateNode->Update(fAccumTime);

    // Clear the Command
    m_kCommand.Clear();
}
//---------------------------------------------------------------------------
void NiCameraController::AddCollisionCollidee(NiAVObject* pkObj)
{
    if (m_pkCollisionMgr && pkObj)
        m_pkCollisionMgr->AddCollidee(pkObj);
}
//---------------------------------------------------------------------------
void NiCameraController::ResetCollisionCollidees()
{
    if (m_pkCollisionMgr)
        m_pkCollisionMgr->ClearCollidees();
}
//---------------------------------------------------------------------------
void NiCameraController::AttachToNode(NiNode* pkNode)
{
    if (m_spParentNode)
        m_spParentNode->DetachChild(m_spTranslateNode);

    m_spParentNode = pkNode;
    
    if (pkNode)
        pkNode->AttachChild(m_spTranslateNode);
}
//---------------------------------------------------------------------------
void NiCameraController::LimitToBounds()
{
    // Check the Translate Bounds
    if (m_kInitStruct.m_bBoundTranslate)
    {
        m_kTranslate.x = NiMax(m_kInitStruct.m_kMinTranslate.x, m_kTranslate.x);
        m_kTranslate.x = NiMin(m_kInitStruct.m_kMaxTranslate.x, m_kTranslate.x);

        m_kTranslate.y = NiMax(m_kInitStruct.m_kMinTranslate.y, m_kTranslate.y);
        m_kTranslate.y = NiMin(m_kInitStruct.m_kMaxTranslate.y, m_kTranslate.y);

        m_kTranslate.z = NiMax(m_kInitStruct.m_kMinTranslate.z, m_kTranslate.z);
        m_kTranslate.z = NiMin(m_kInitStruct.m_kMaxTranslate.z, m_kTranslate.z);
    }

    // Check the Yaw Bounds
    if (m_kInitStruct.m_bBoundYaw)
    {
        m_fYaw = NiMax(m_kInitStruct.m_fMinYaw, m_fYaw);
        m_fYaw = NiMin(m_kInitStruct.m_fMaxYaw, m_fYaw);
    }

    // Check the Pitch Bounds
    if (m_kInitStruct.m_bBoundPitch)
    {
        m_fPitch = NiMax(m_kInitStruct.m_fMinPitch, m_fPitch);
        m_fPitch = NiMin(m_kInitStruct.m_fMaxPitch, m_fPitch);
    }

}
//---------------------------------------------------------------------------
NiPoint3 NiCameraController::CreateRotatedCameraVector(NiPoint3& kAxis)
{
    NiPoint3 kResult;
    NiMatrix3 kRotate = m_spRotationNode->GetRotate();
    NiMatrix3 kInverse = kRotate.Inverse();

    // Transform by the Pitch Node
//    NiMatrix3::TransformNormals(m_spRotationNode->GetRotate().Inverse(), 1, &kAxis, &kResult);
    NiMatrix3::TransformNormals(kInverse, 1, &kAxis, &kResult);

    return kResult;
}
//---------------------------------------------------------------------------
void NiCameraController::MoveTo(const NiPoint3& kWorldPoint)
{
    // Find the new World Translation
    NiPoint3 kWorldOffset = kWorldPoint - m_spTranslateNode->GetParent()->GetWorldTranslate();

    // Rotate the World offset to get it into the local coordinates of the translate node
    m_kTranslate = kWorldOffset * m_spTranslateNode->GetParent()->GetWorldRotate();

    // Make sure we haven't moved beyond our limits
    LimitToBounds();

    m_spTranslateNode->SetTranslate(m_kTranslate);
    m_spTranslateNode->Update(0.0f);
}
//---------------------------------------------------------------------------
void NiCameraController::TurnTo(const NiPoint3& kWorldPoint)
{

    // Find the new World Translation
    NiPoint3 kWorldOffset = kWorldPoint - m_spTranslateNode->GetWorldTranslate();

    // Rotate the World offset to get it into the local coordinates of the translate node
    NiPoint3 kLocal = kWorldOffset * m_spTranslateNode->GetWorldRotate();
    NiPoint3 kLocalPlanar = kLocal;

    // Remove the Z Component
    kLocalPlanar.z = 0;

        // Make Sure the direction vector isn't to short
    if ( kLocalPlanar.SqrLength() < 0.001f )
    {
        return;
    }


    // ******* COMPUTE THE YAW ********

    // Unitize the Local Direction Vector
    kLocalPlanar.Unitize();

    NiPoint3 kCross = kLocalPlanar.Cross(NiPoint3::UNIT_X);

    m_fYaw = NiASin(kCross.z);

    // Check the direction of the vector
    if(kLocalPlanar.x < 0.0f)
    {
        if(kCross.z < 0.0f)
        {
            m_fYaw = NI_PI - m_fYaw;
        }
        else
        {
            m_fYaw = -NI_PI - m_fYaw;
        }

    }

    // ****** COMPUTE THE PITCH *********
    kLocal.Unitize();
    m_fPitch = NiASin(kLocal.z);

    // Rebuild Rotation based on the Pitch and Yaw
    NiMatrix3 kYawMatrix = NiMatrix3::IDENTITY;
    kYawMatrix.MakeZRotation(m_fYaw);
    
    NiMatrix3 kPitchMatrix = NiMatrix3::IDENTITY;
    kPitchMatrix.MakeYRotation(m_fPitch);
    m_spRotationNode->SetRotate(kYawMatrix * kPitchMatrix);
    m_spRotationNode->Update(0.0f);
}
//---------------------------------------------------------------------------
