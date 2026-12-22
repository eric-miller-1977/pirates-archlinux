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

#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <NiCamera.h>
#include <NiSmartPointer.h>

class NiFrameRate;
class NiNode;
NiSmartPointer(NiMaterialProperty);
NiSmartPointer(NiScreenSpaceCamera);
NiSmartPointer(NiScreenGeometry);

class CameraController
{
public:
    CameraController();
    ~CameraController();

    NiCamera* GetCamera() const; // The main, "3D" camera
    NiScreenSpaceCamera* GetScreenCamera() const; // The UI, "2D" camera

    // Pass in the top-level character node; it will be used as the camera
    // attachment point, and should be locked to the root of the character
    bool Initialize(NiNode* pkCharacterAttachPt);

    void Reset();
    
    void UpdateAllCameras(float fTime);
    void DrawAllCameras();
    void EnableFrameRate(bool bEnable);

    // Retrieves the heading (yaw angle) of the camera from the previous frame
    float GetCameraHeading() const;

    // Returns yaw and pitch values that are related to the current rotational
    // velocities - these can be used to make the character turn his head or
    // pivot his shoulders when the camera is moved quickly.
    float GetCameraFrameYaw() const;
    float GetCameraFramePitch() const;

protected:
    void InitializeScreenSpaceElements();
    void UpdateScreenSpaceElements();
    void UpdateCameraTransforms();
    void UpdateMap();
	void UpdateLensFlare();

    // Per-camera data, designed for expansion to a multi-camera application
    class CameraData
    {
    public:
        NiCameraPtr m_spCamera;
        NiNodePtr m_spOrientNode; // a fixed-transform node to convert camera
                                  // orentation to Z-up

        float m_fCamDist;  // follow-distance of the camera from the soldier
        float m_fCamHeight; // height of camera look-at point
        float m_fCamPitch; // pitch of the camera mounting
        float m_fZoomLevel; // zooming parameters
        float m_fZoomSpeed;
        float m_fMinZoomLevel;
        float m_fMaxZoomLevel;
        float m_fHeading; // current absolute yaw angle
        float m_fFrameYaw; // angular velocity-related outputs
        float m_fFramePitch;
        float m_fLastWorldHeight; // cached terrain height
    };

    CameraData m_kCamera; // currently, the app has a single camera

    unsigned int m_uiMapPointCount; // automap data
    NiPoint2* m_pkTexCoords;
    NiScreenGeometryPtr m_spMap;

    // Screen space camera elements
    NiScreenSpaceCameraPtr m_spScreenSpaceCamera;
    
    // Lens flare data
    enum { NUM_LENS_FLARES = 7 };
    NiScreenGeometryPtr m_aspFlares[NUM_LENS_FLARES];
    NiMaterialPropertyPtr m_spFlareMat;

    // Frame rate display
    NiFrameRate* m_pkFrameRate;
    bool m_bFrameRateEnabled;

    // Cached time to compute frame-to-frame deltas
    float m_fLastUpdateTime;
};

#include "CameraController.inl"

#endif // CAMERACONTROLLER_H
