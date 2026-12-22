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
#include "MayaPluginPCH.h"
#include "NiScreenSpaceCamera.h"


#define szM 4

//---------------------------------------------------------------------------
MyiCamera::MyiCamera()
{
    m_spCamera = new NiCamera;
    if (m_spCamera == NULL)
        return;

    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "(MyImmerse)Default Camera";

#ifdef SHOW_OBJECT_TYPE_IN_NAME             // *** DREW
    sprintf( szName, "Camera ID %d: ", iCameraID );
#endif

    m_spCamera->SetName( szName);

    NiPoint3 Trans = NiPoint3(-30.0f, 0.0f, 0.0f);

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        Trans.x *= gExport.m_fLinearUnitMultiplier;
        Trans.y *= gExport.m_fLinearUnitMultiplier;
        Trans.z *= gExport.m_fLinearUnitMultiplier;
    }

    m_spCamera->SetTranslate( Trans );

    m_iCameraID = -1;
    m_spCamera->Update(0.0f);


    // Set the view frustum for the default camera

    float fNear = 0.1f ;
    float fFar = 1000.0f;

    // Check for the current working units
    if(gExport.m_bUseCurrentWorkingUnits)
    {
        fNear *= gExport.m_fLinearUnitMultiplier;
        fFar *= gExport.m_fLinearUnitMultiplier;
    }
    float fAspect = 1.5f;
    float fFOVY = 54.432f;
    float fHalfFOVYRadians;
    NiFrustum frustum;


    float fDeg2Rad = .01745329252f;
    fHalfFOVYRadians = fDeg2Rad * 0.5f * fFOVY;

    // This assumes the default view plane location in Gamebryo is (2, 0, 0)
    // and that the view plane is x = 2.

    frustum.m_fNear = fNear;
    frustum.m_fFar = fFar;
    frustum.m_fTop = (float)(tan(fHalfFOVYRadians));
    frustum.m_fBottom = (float)(-frustum.m_fTop);
    frustum.m_fRight = fAspect * (float)tan(fHalfFOVYRadians);
    frustum.m_fLeft = -frustum.m_fRight;

    // NiCamera::SetViewFrustum clamps the near value. For the time being,
    // it is more convenient to have the far value clamped, so do it before
    // calling NiCamera::SetViewFrustum.

    float fClampFar;
    fClampFar = frustum.m_fNear * 1e4f;
    if (fClampFar < frustum.m_fFar)
        frustum.m_fFar = fClampFar;

    m_spCamera->SetViewFrustum(frustum);
}
//---------------------------------------------------------------------------
MyiCamera::MyiCamera(int iCameraID)
{
    // Check for the Screen Space Camera
    MObject MTransform;
    DtExt_CameraGetTransform(iCameraID, MTransform);

    // Look for the extra attribute
    bool bScreenSpaceCamera = false;
    MFnDependencyNode kCameraTransform(MTransform);
    GetExtraAttribute(kCameraTransform, "Ni_ScreenSpaceCamera", false, bScreenSpaceCamera);

    // Create the correct kind of camera.
    if (bScreenSpaceCamera)
    {
        m_spCamera = (NiCamera*)new NiScreenSpaceCamera;
    }
    else
    {
        m_spCamera = new NiCamera;
    }

    if (m_spCamera == NULL)
        return;

    char szName[NI_MAX_MAYA_OBJECT_NAME_LENGTH] = "";
    char *pCameraName;

        // GET THE CAMERAS NAME
    DtCameraGetName( iCameraID, &pCameraName );

#ifdef SHOW_OBJECT_TYPE_IN_NAME             // *** DREW
    sprintf( szName, "Camera ID %d: ", iCameraID );
#endif

    // ADD IN THE CAMERA NAME
    strcat( szName, pCameraName );

    m_spCamera->SetName( szName);

    m_iCameraID = iCameraID;
    SetTransformation();
    SetProjection();
    m_spCamera->Update(0.0f);
}
//---------------------------------------------------------------------------
MyiCamera::MyiCamera(NiCameraPtr pNiCamera)
{
    // For construction of a Ni Camera (default) that doesn't
    // have an associated maya camera.

    m_spCamera = pNiCamera;

    if (m_spCamera == NULL)
        return;


    m_iCameraID = -1;
    m_spCamera->Update(0.0f);
}
//---------------------------------------------------------------------------
MyiCamera::~MyiCamera()
{
    m_spCamera = 0;
}
//---------------------------------------------------------------------------
void MyiCamera::SetProjection()
{
    float fNear, fFar, fAspect, fFOVY;
    float fHalfFOVYRadians;
    NiFrustum frustum;

    DtCameraGetNearClip( m_iCameraID, &fNear );
    DtCameraGetFarClip( m_iCameraID, &fFar );
    DtCameraGetAspect( m_iCameraID, &fAspect );
    DtCameraGetHeightAngle( m_iCameraID, &fFOVY );

    float fOrthoWidth;

    frustum.m_bOrtho = DtCameraGetHeight(m_iCameraID, &fOrthoWidth) == 1;


    if (frustum.m_bOrtho)
    {
        fOrthoWidth = (fOrthoWidth / 2.0f) * gExport.m_fLinearUnitMultiplier;

        frustum.m_fNear = fNear * gExport.m_fLinearUnitMultiplier;
        frustum.m_fFar = fFar * gExport.m_fLinearUnitMultiplier;
        frustum.m_fTop = fOrthoWidth;
        frustum.m_fBottom = -fOrthoWidth;
        frustum.m_fRight = fOrthoWidth;
        frustum.m_fLeft = -fOrthoWidth;
    }
    else
    {
        float fDeg2Rad = .01745329252f;
        fHalfFOVYRadians = fDeg2Rad * 0.5f * fFOVY;
        
        // This assumes the default view plane location in Gamebryo is (2, 0, 0)
        // and that the view plane is x = 2.
        
        frustum.m_fNear = fNear * gExport.m_fLinearUnitMultiplier;
        frustum.m_fFar = fFar * gExport.m_fLinearUnitMultiplier;
        frustum.m_fTop = (float)(tan(fHalfFOVYRadians));
        frustum.m_fBottom = (float)(-frustum.m_fTop);
        frustum.m_fRight = fAspect * (float)tan(fHalfFOVYRadians);
        frustum.m_fLeft = -frustum.m_fRight;
    }

    m_spCamera->SetViewFrustum(frustum);
}
//---------------------------------------------------------------------------
void MyiCamera::SetTransformation()
{
    m_spCamera->SetTranslate(NiPoint3::ZERO);

   // Apply a special roll for the camera to convert from Maya to Gamebry Cameras
    NiMatrix3 ToNi;
    ToNi.MakeYRotation(-NI_HALF_PI);
    m_spCamera->SetRotate(ToNi);

    // Screen Space Camera have extra work
    if (NiIsKindOf(NiScreenSpaceCamera, m_spCamera))
    {
        // Apply a special rotation to the camera
        NiMatrix3 ToNiY;
        ToNiY.MakeYRotation(-NI_PI);

        NiMatrix3 ToNiZ;
        ToNiZ.MakeZRotation(NI_PI);
        m_spCamera->SetRotate(ToNiZ * ToNiY);
    }
}
//---------------------------------------------------------------------------
