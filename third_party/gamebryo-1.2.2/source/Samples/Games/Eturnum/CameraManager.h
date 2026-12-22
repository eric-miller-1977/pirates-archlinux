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

#ifndef CAMERAMANAGER_H
#define CAMERAMANAGER_H

#include <NiCamera.h>
#include <NiFrameRate.h>
#include <NiNode.h>
#include <NiScreenPolygon.h>
#include <NiScreenSpaceCamera.h>

#include "Clock.h"

class Eturnum;
class NiFrameRate;

//Camera Manager is a class that manages all of the camera
//information for an NiApplication based application.  In this case the
//camera manager was designed for the Eturnum Demo.  The main 
//feature of the camera is the ability to cycle cameras and to clone
//an animated camera to allow movement with stopped animation.
//Additionally, rotation information is stored as a yaw and a pitch
//applied in that order.  This approach allows easy mapping to input.
class CameraManager
{
public:

    CameraManager();
    ~CameraManager();

    //Camera list methods
    bool AddCamera(NiCamera* pkCamera);
    bool RemoveCamera(NiCamera* pkCamera);
    void RemoveAllCameras();
    NiCamera* GetCameraAt(int iCameraID = 0);
    void PrevCamera(NiCameraPtr& spCamera);
    void NextCamera(NiCameraPtr& spCamera);
    NiCamera* GetCurrentCamera();

    void SetScreenSpaceCamera(NiScreenSpaceCamera* pkSSCamera);
    NiScreenSpaceCamera* GetScreenSpaceCamera() const;

    void SetCameraNames();
    NiCamera* GetCameraByName(const char * pcName);

    void Update(NiCameraPtr& spCamera, float fTime = 0.0f);

    //Camera movement methods.  The cloning methods are needed since we don't
    //actually move the cameras in the scene graph.
    bool MoveCamera(float fForward, float fStrafe, float fPtich, float fYaw);
    void ChangeTranslateSpeed(float fChange);
    NiMatrix3 MakeCameraMatrix(float fPitch, float fYaw);
    void CalculatePitchAndYaw(NiCamera* pkCamera);
    float GetPitch();
    float GetYaw();
    void SetupClonedCamera();
    void RestoreClonedCamera(NiCameraPtr& spCamera);
    bool IsCloned();

    void ToggleFrameRate();
    void AttachTextureEffect(NiTextureEffect* pkEffect);

    void SetCameraResetDelay(float fDelay);

    void SetParentApp(Eturnum* pkParent);

protected:

    const char* FindNearestName(NiAVObject* pkObject);

    void SetupScreenPolygons();

    //Array counter variables for camera looping.
    int m_iCurrentCameraID;
    
    //This node exists to dangle all cameras off of so we can attach a
    //camera space relative reflection map with an NiTextureEffect here.
    NiNodePtr m_spCameraControlNode;

    //A copy of a camera from the scene graph that has identity transforms.
    NiCameraPtr m_spSGCopyCamera;

    //Cloned controllable camera variables.
    NiCameraPtr m_spClonedCamera;
    float m_fCloneStartTime;
    float m_fCameraResetDelay;
    float m_fPitch;
    float m_fYaw;
    float m_fTranslateSpeed; //In units per key press.
    float m_fRotateSpeed; //In radians per key press.

    //ScreenSpaceCamera
    NiScreenSpaceCameraPtr m_spSSCamera;

    //Object Arrays
    NiTArray<NiCameraPtr> m_kCameras;

    //Frame Rate
    NiFrameRate* m_pkFrameRate;
    bool m_bFrameRateEnabled;
    bool m_bFrameRateAttached;

    NiScreenPolygonPtr m_spNDLLogo;
    NiScreenPolygonPtr m_spGamebryoLogo;

    NiTextureEffectPtr m_spTextureEffect;

    //Camera Manager must have a parent application to get time from.
    Eturnum* m_pkParentApp;
};

#include "CameraManager.inl"

#endif // CAMERAMANAGER_H
