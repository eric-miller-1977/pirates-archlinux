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

#include "Eturnum.h"
#include "CameraManager.h"

#include <NiFrameRate.h>
#include <NiTextureEffect.h>

//---------------------------------------------------------------------------
CameraManager::CameraManager()
{
    m_iCurrentCameraID = -1;
    m_spClonedCamera = 0;
    m_spCameraControlNode = new NiNode;
    m_fCloneStartTime = 0.0f;
    m_pkParentApp = 0;
    m_fPitch = 0.0f;
    m_fYaw = 0.0f;
    m_fTranslateSpeed = 200.0f;
    m_fRotateSpeed = 0.78553f;
    m_pkFrameRate = new NiFrameRate();
    m_bFrameRateEnabled = false;
    m_bFrameRateAttached = false;
    if (m_pkFrameRate)
    {
        m_pkFrameRate->SetColor(NiColor(1.0f, 1.0f, 1.0f));
        m_pkFrameRate->Init(true);
        m_pkFrameRate->SetLocation(32.0f, 32.0f);
    }

    SetupScreenPolygons();
}
//---------------------------------------------------------------------------
CameraManager::~CameraManager()
{
    m_kCameras.RemoveAll();
    m_iCurrentCameraID = -1;
    delete m_pkFrameRate;

    m_spNDLLogo = 0;
    m_spGamebryoLogo = 0;

    if (m_spSGCopyCamera != 0)
    {
        m_spSGCopyCamera->SetScene(0);
        m_spSGCopyCamera->SetRenderer(0);
    }
}
//---------------------------------------------------------------------------
//Add a camera to the cameras array.  If the camera already exists, it is
//not added and false is returned.  
bool CameraManager::AddCamera(NiCamera* pkCamera)
{
    //Scan the list and return false if found.
    int iNumberOfCameras = m_kCameras.GetSize();
    for (int i = 0; i < iNumberOfCameras; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkCamera == pkLocal)
        {
            return false;
        }
    }

    //Not in the list.  Add and return true.
    m_kCameras.Add(pkCamera);
    return true;
}
//---------------------------------------------------------------------------
//Remove the camera specified.  Returns false if the camera is not found
//in the list.
bool CameraManager::RemoveCamera(NiCamera* pkCamera)
{
    int iNumberOfCameras = m_kCameras.GetSize();
    int iCameraID = -1;
    for (int i = 0; i < iNumberOfCameras; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkCamera == pkLocal)
        {
            iCameraID = i;
            break;
        }
    }
    if (iCameraID >= 0)
    {
        m_kCameras.RemoveAt(iCameraID);
        //Invalidate current camera ID if we remove it.
        if (iCameraID == m_iCurrentCameraID)
            m_iCurrentCameraID = -1;
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
//Get the previous camera in the camera list from m_iCurrentCameraID.
//The camera passed in has its scene and renderer pointers cleared
//regardless of whether there is another camera in the list, so the 
//application must reinitialize those when the camera is returned.
void CameraManager::PrevCamera(NiCameraPtr& spCamera)
{
    assert(m_spClonedCamera == 0);
    //Clear pointers for safety.
    spCamera->SetScene(0);
    spCamera->SetRenderer(0);

    if (m_iCurrentCameraID == -1)
    {
        spCamera = GetCameraAt();
        return;
    }

    int iNumberOfCameras = m_kCameras.GetSize();
    int i = m_iCurrentCameraID - 1;
    for (; i >=0; i--)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkLocal)
        {
            spCamera = pkLocal;
            m_iCurrentCameraID = i;
            return;
        }
    }

    //We hit the front of the list and nothing, so we loop from the back 
    //end to the current camera ID.
    for (i = iNumberOfCameras - 1; i > m_iCurrentCameraID; i--)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkLocal)
        {
            spCamera = pkLocal;
            m_iCurrentCameraID = i;
            return;
        }
    }
}
//---------------------------------------------------------------------------
//Get the next camera in the camera list from m_iCurrentCameraID.
//The camera passed in has its scene and renderer pointers cleared
//regardless of whether there is another camera in the list, so the 
//application must reinitialize those when the camera is returned.
void CameraManager::NextCamera(NiCameraPtr& spCamera)
{
    assert(m_spClonedCamera == 0);
    //Clear pointers for safety.
    spCamera->SetScene(0);
    spCamera->SetRenderer(0);

    if (m_iCurrentCameraID == -1)
    {
        spCamera = GetCameraAt();
        return;
    }

    int iNumberOfCameras = m_kCameras.GetSize();
    int i = m_iCurrentCameraID + 1;
    for (; i < iNumberOfCameras; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkLocal)
        {
            spCamera = pkLocal;
            m_iCurrentCameraID = i;
            return;
        }
    }
    //We hit the end of the list and nothing, so we loop from the front
    //to the current camera ID.
    for (i = 0; i < m_iCurrentCameraID; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);
        if (pkLocal)
        {
            spCamera = pkLocal;
            m_iCurrentCameraID = i;
            return;
        }
    }
}
//---------------------------------------------------------------------------
void CameraManager::SetScreenSpaceCamera(NiScreenSpaceCamera* pkSSCamera)
{
    if (m_spSSCamera == pkSSCamera)
        return;

    if (m_spSSCamera)
    {
        if (m_bFrameRateAttached)
            m_pkFrameRate->RemoveFromCamera(m_spSSCamera);

        m_spSSCamera->DetachScreenPoly(m_spNDLLogo);
        m_spSSCamera->DetachScreenPoly(m_spGamebryoLogo);
    }

    m_spSSCamera = pkSSCamera;

    if (m_spSSCamera)
    {
        if (m_bFrameRateAttached)
        {
            m_pkFrameRate->AddToCamera(m_spSSCamera);
            m_spSSCamera->GetScene()->Update(0.0f);
        }

        m_spSSCamera->AttachScreenPoly(m_spNDLLogo);
        m_spSSCamera->AttachScreenPoly(m_spGamebryoLogo);
    }
}
//---------------------------------------------------------------------------
void CameraManager::Update(NiCameraPtr& spCamera, float fTime)
{
    //Determine if a cloned camera exists.
    if (m_spClonedCamera != 0)
    {
        //Camera should be the clone, so let's set it up.
        if (spCamera != m_spClonedCamera)
        {
            m_spClonedCamera->SetRenderer(m_pkParentApp->GetRenderer());
            m_spClonedCamera->SetScene(m_pkParentApp->GetScene());
            spCamera = m_spClonedCamera;

            //All movement occurs through the control node.
            m_spCameraControlNode->AttachChild(spCamera);
        }

        //Reset cloned camera if necessary.
        float fCurrentTime = m_pkParentApp->GetSystemTime();
        if ((fCurrentTime - m_fCloneStartTime) > m_fCameraResetDelay)
        {
            RestoreClonedCamera(spCamera);
            Update(spCamera, fTime);
        }
        m_spCameraControlNode->Update(m_fCloneStartTime);
    }
    else
    {
        //We've switched cameras and we need to set things up.
        if (spCamera != m_spSGCopyCamera)
        {
            if (m_spSGCopyCamera != 0)
            {
                m_spSGCopyCamera->SetScene(0);
                m_spSGCopyCamera->SetRenderer(0);
                m_spCameraControlNode->DetachChild(m_spSGCopyCamera);
            }

            //m_spSGCopyCamera is a copy of a camera in the scene graph that is
            //animated.  We copy it since all movement is added to the node
            //above it.
            m_spSGCopyCamera = (NiCamera*)spCamera->Clone();
            m_spSGCopyCamera->SetRotate(NiMatrix3::IDENTITY);
            m_spSGCopyCamera->SetTranslate(NiPoint3::ZERO);
            m_spSGCopyCamera->SetScene(m_pkParentApp->GetScene());
            m_spSGCopyCamera->SetRenderer(m_pkParentApp->GetRenderer());
            spCamera->SetScene(0);
            spCamera = m_spSGCopyCamera;
            m_spCameraControlNode->AttachChild(m_spSGCopyCamera);
        }

        //Grab the actual camera from the scene graph and copy it's transform
        //information up to the control node.
        NiCamera* pkTemp = m_kCameras.GetAt(m_iCurrentCameraID);
        NiMatrix3 kWorldRotation;
        kWorldRotation.SetCol(0, pkTemp->GetWorldDirection());
        kWorldRotation.SetCol(1, pkTemp->GetWorldUpVector());
        kWorldRotation.SetCol(2, pkTemp->GetWorldRightVector());
        m_spCameraControlNode->SetRotate(kWorldRotation);
        m_spCameraControlNode->SetTranslate(pkTemp->GetWorldLocation());

        m_spCameraControlNode->Update(fTime);
    }

    //The texture effect for the floor is camera relative, so we take care of
    //it here.
    if (m_spTextureEffect)
    {
        NiFrustum kFrustum = spCamera->GetViewFrustum();
        NiMatrix3 kProjection;
        kProjection.SetRow(0, 0.5f, 0.0f, 0.5f / kFrustum.m_fRight);
        kProjection.SetRow(1, 0.5f, 0.5f / kFrustum.m_fTop, 0.0f);
        kProjection.SetRow(2, 1.0f, 0.0f, 0.0f);
        m_spTextureEffect->SetModelProjectionMatrix(kProjection);
    }
    m_pkFrameRate->TakeSample();
    m_pkFrameRate->Update();
}
//---------------------------------------------------------------------------
//A behemoth method that handles camera movement.  Camera state is
//maintained and moved through a series of transforms which are documented
//inline.  
bool CameraManager::MoveCamera(float fForward, float fStrafe, float fPitch,
    float fYaw)
{
    //If the camera has to be moved from the path, we must clone it to 
    //preserve the original.
    if (m_spClonedCamera == 0)
    {
        SetupClonedCamera();
    }
    m_fCloneStartTime = m_pkParentApp->GetSystemTime();

    //Keep yaw wrapped within 2 * PI
    m_fYaw += m_fRotateSpeed * fYaw;
    if (m_fYaw > NI_PI)
        m_fYaw -= 2.0f * NI_PI;
    else if (m_fYaw < -1.0f * NI_PI)
        m_fYaw += 2.0f * NI_PI;

    //Keep pitch within about 60 degrees.  1 radian is about 57 degrees, so
    //that works well.
    m_fPitch += m_fRotateSpeed * fPitch;
    if (m_fPitch > 1.0f)
        m_fPitch = 1.0f;
    else if (m_fPitch < -1.0f)
        m_fPitch = -1.0f;

    //Build the current pitch and yaw matrix.  Values are stored as pitch and
    //yaw to mesh well with the mirrored floor effect and match the input
    //paradigm.
    NiMatrix3 kCameraRotation = MakeCameraMatrix(m_fPitch, m_fYaw);
    NiMatrix3 kInverse = kCameraRotation.Inverse();
    NiPoint3 kCameraSpaceTranslate = kInverse * 
        m_spCameraControlNode->GetTranslate();

    kCameraSpaceTranslate += m_fTranslateSpeed * 
        NiPoint3(1.0f, 0.0f, 0.0f) * fForward;

    kCameraSpaceTranslate += m_fTranslateSpeed * 
            NiPoint3(0.0f, 0.0f, 1.0f) * fStrafe;

    //Update camera's local translation here.
    m_spCameraControlNode->SetTranslate(kCameraRotation * kCameraSpaceTranslate);
    m_spCameraControlNode->SetRotate(kCameraRotation);

    return true;
}
//---------------------------------------------------------------------------
void CameraManager::RestoreClonedCamera(NiCameraPtr& spCamera)
{
    NiNode* pkParent = 0;

    //Prepare the cloned camera for deletion.
    if (m_spClonedCamera != 0)
    {
        pkParent = m_spClonedCamera->GetParent();
        m_spClonedCamera->SetScene(0);
        m_spClonedCamera->SetRenderer(0);
    }

    //Detach any children if necessary.
    if (pkParent)
        pkParent->DetachChild(spCamera);

    m_spClonedCamera = 0;
    if (m_iCurrentCameraID > -1)
        spCamera = m_kCameras.GetAt(m_iCurrentCameraID);
}
//---------------------------------------------------------------------------
void CameraManager::SetupClonedCamera()
{
    //Clone the camera from the scene graph.
    NiCamera* pkTemp = m_kCameras.GetAt(m_iCurrentCameraID);
    NiObject* pkObject = pkTemp->Clone();
    m_spClonedCamera = (NiCamera*)pkObject;

    //Extract the pitch and yaw information so that we can move correctly
    //and handle the floor reflection.
    CalculatePitchAndYaw(m_spClonedCamera);

    //Calculate the new matrix so there isn't any jitter on the first two
    //frames.
    NiMatrix3 kCameraRotation = MakeCameraMatrix(m_fPitch, m_fYaw);

    //Set up the control node and identity out the transform on the camera.
    m_spCameraControlNode->AttachChild(m_spClonedCamera);
    m_spCameraControlNode->SetRotate(kCameraRotation);
    m_spCameraControlNode->SetTranslate(m_spClonedCamera->GetWorldLocation());
    m_spClonedCamera->SetRotate(NiMatrix3::IDENTITY);
    m_spClonedCamera->SetTranslate(NiPoint3::ZERO);
}
//---------------------------------------------------------------------------
NiMatrix3 CameraManager::MakeCameraMatrix(float fPitch, float fYaw)
{
    NiMatrix3 kCameraRotation, kTemp;
    //Rotate and orient the camera so that Z is up.
    kCameraRotation.MakeXRotation(-1.0f * NI_HALF_PI);
    //Pitch around Y which is the current right vector.
    kTemp.MakeYRotation(fPitch);
    kCameraRotation = kTemp * kCameraRotation;

    //Make the Z rotation here around world Z since we've defined world Z
    //as up for our application.
    kTemp.MakeZRotation(fYaw);
    kCameraRotation = kTemp * kCameraRotation;
    return kCameraRotation;
}
//--------------------------------------------------------------------------
void CameraManager::CalculatePitchAndYaw(NiCamera* pkCamera)
{
    //Extract the camera's pitch and yaw from the view direction of the
    //camera.
    NiPoint3 kViewDirection = pkCamera->GetWorldDirection();

    m_fPitch = NiASin(kViewDirection.z);

    kViewDirection.z = 0;
    kViewDirection.Unitize();
    m_fYaw = NiATan2(kViewDirection.y, kViewDirection.x);
    m_fYaw *= -1.0f;
}
//---------------------------------------------------------------------------
void CameraManager::AttachTextureEffect(NiTextureEffect* pkEffect)
{
    if (m_spTextureEffect != 0)
        m_spCameraControlNode->DetachChild(m_spTextureEffect);
    m_spCameraControlNode->AttachChild(pkEffect);
    m_spTextureEffect = pkEffect;
}
//---------------------------------------------------------------------------
void CameraManager::ToggleFrameRate()
{
    if (m_bFrameRateEnabled && m_bFrameRateAttached)
    {
        if (m_spSSCamera != 0)
        {
            m_pkFrameRate->RemoveFromCamera(m_spSSCamera);
            m_bFrameRateAttached = false;
        }
        else
        {
            //We shouldn't hit this assert, and I don't think it will crash,
            //but it is here for debugging purposes.
            assert(false);
        }
    }
    else if (!m_bFrameRateEnabled)
    {
        if (m_spSSCamera != 0)
        {
            m_pkFrameRate->AddToCamera(m_spSSCamera);
            m_spSSCamera->GetScene()->Update(0.0f);
            m_bFrameRateAttached = true;
        }
    }
    m_bFrameRateEnabled = !m_bFrameRateEnabled;
}
//---------------------------------------------------------------------------
NiCamera* CameraManager::GetCameraByName(const char* pcName)
{
    int iNumberOfCameras = m_kCameras.GetSize();
    for (int i = 0; i < iNumberOfCameras; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);

        //Remember that strcmp returns 0 if the names match
        const char* pcCameraName = pkLocal->GetName();
        if (pcCameraName == NULL)
            continue;

        if (pkLocal && !strcmp(pcCameraName, pcName))
        {
            m_iCurrentCameraID = i;
            return pkLocal;
        }
    }

    NiCamera* pkCamera = GetCameraAt();
    return pkCamera;
}
//---------------------------------------------------------------------------
void CameraManager::SetCameraNames()
{
    //Set the names on the cameras since the exporter places the names on
    //the node above the camera.
    int iNumberOfCameras = m_kCameras.GetSize();
    for (int i = 0; i < iNumberOfCameras; i++)
    {
        NiCamera* pkLocal = m_kCameras.GetAt(i);

        const char* pcCameraName = pkLocal->GetName();
        if (pcCameraName == NULL)
        {
            const char* pcName = FindNearestName(pkLocal);
            pkLocal->SetName(pcName);
        }
    }
}
//---------------------------------------------------------------------------
//Recurse up the scene graph to find the nearest parent with a name.
const char* CameraManager::FindNearestName(NiAVObject* pkObject)
{
    NiNode* pkParent = pkObject->GetParent();
    if (pkParent)
    {
        if (pkParent->GetName() != NULL)
            return pkParent->GetName();
        else
            return FindNearestName(pkParent);
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------
//Place logos on the screen.  Positions determined empirically.
void CameraManager::SetupScreenPolygons()
{
    NiPoint3 kVerts[4];
    kVerts[0] = NiPoint3(0.89f, 0.02f, 0.01f);
    kVerts[1] = NiPoint3(0.99f, 0.02f, 0.01f);
    kVerts[2] = NiPoint3(0.99f, 0.0866f, 0.01f);
    kVerts[3] = NiPoint3(0.89f, 0.0866f, 0.01f);

    NiPoint2 kTexCoords[4];
    kTexCoords[0] = NiPoint2(0.0f, 1.0f);
    kTexCoords[1] = NiPoint2(1.0f, 1.0f);
    kTexCoords[2] = NiPoint2(1.0f, 0.0f);
    kTexCoords[3] = NiPoint2(0.0f, 0.0f);

    NiColorA kColors[4];
    for (int i = 0; i < 4; kColors[i++] = NiColorA::WHITE){};

    m_spNDLLogo = new NiScreenPolygon(4, kVerts, kTexCoords, kColors);

    NiTexturingProperty* pkProp = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("NDL.TGA"));

    NiAlphaProperty* pkAlpha = new NiAlphaProperty();
    pkAlpha->SetAlphaBlending(true);
    
    // use vertex colors
    NiVertexColorProperty* pkVertex = new NiVertexColorProperty;
    pkVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pkVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);

    // don't test the z-buffer for screen polygons
    NiZBufferProperty* pkZProp = new NiZBufferProperty;
    pkZProp->SetZBufferTest(false);
    pkZProp->SetZBufferWrite(false);

    m_spNDLLogo->AttachProperty(pkVertex);
    m_spNDLLogo->AttachProperty(pkZProp);
    m_spNDLLogo->AttachProperty(pkProp);
    m_spNDLLogo->AttachProperty(pkAlpha);

    kVerts[0] = NiPoint3(0.02f, 0.01f, 0.01f);
    kVerts[1] = NiPoint3(0.07f, 0.01f, 0.01f);
    kVerts[2] = NiPoint3(0.07f, 0.1433f, 0.01f);
    kVerts[3] = NiPoint3(0.02f, 0.1433f, 0.01f);

    m_spGamebryoLogo = new NiScreenPolygon(4, kVerts, kTexCoords, kColors);

    pkProp = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("GAMEBRYO.TGA"));

    m_spGamebryoLogo->AttachProperty(pkProp);
    m_spGamebryoLogo->AttachProperty(pkAlpha);
    m_spGamebryoLogo->AttachProperty(pkZProp);
    m_spGamebryoLogo->AttachProperty(pkVertex);
}
//---------------------------------------------------------------------------