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

#include "CameraController.h"
#include "CollisionManager.h"
#include "Soldier.h"
#include "TerrainManager.h"
#include "WorldManager.h"

#include <NiApplication.h>

//---------------------------------------------------------------------------
CameraController::CameraController() :
    m_pkFrameRate(0),
    m_bFrameRateEnabled(false),
    m_fLastUpdateTime(0.0f)
{
    // The camera system must be able to support a near plane of 0.01 and
    // a far plane of 10,000
    NiCamera::SetMinNearPlaneDist(0.01f);
    NiCamera::SetMaxFarNearRatio(1000000.0f);
}
//---------------------------------------------------------------------------
CameraController::~CameraController()
{
    m_spMap = 0;
    delete m_pkFrameRate;
}
//---------------------------------------------------------------------------
bool CameraController::Initialize(NiNode* pkCharacterAttachPt)
{
    // The OrientNode will be the parent of the camera, and will be used to
    // set the orientation of the camera to match the desired defaults (which
    // in this case differ from the GB defaults)
    m_kCamera.m_spCamera = new NiCamera;
    m_kCamera.m_spOrientNode = new NiNode;
    
    if (!pkCharacterAttachPt || !m_kCamera.m_spCamera || 
        !m_kCamera.m_spOrientNode)
    {
        WorldManager::Log("CameraController::Initialize Failure\n");
        return false;
    }

    // Set the renderer (which is a singleton and can be grabbed from static 
    // interfaces)
    m_kCamera.m_spCamera->SetRenderer(NiRenderer::GetRenderer());

    // The orient node is used to make Z up -- which is inconsistent
    // with the Gamebryo camera model standard but consistent with
    // most of the assets coming out of the exporters
    pkCharacterAttachPt->AttachChild(m_kCamera.m_spOrientNode);
    m_kCamera.m_spOrientNode->AttachChild(m_kCamera.m_spCamera);
    NiMatrix3 kRotX;
    NiMatrix3 kRotZ;
    kRotX.MakeXRotation(-NI_HALF_PI);
    kRotZ.MakeZRotation(NI_HALF_PI);
    m_kCamera.m_spOrientNode->SetRotate(kRotZ * kRotX);
    pkCharacterAttachPt->Update(0.0f);

    // Set the base camera values
    Reset();

    // Create the UI elements
    InitializeScreenSpaceElements();

    return true;
}
//---------------------------------------------------------------------------
void CameraController::Reset()
{
    // Default distance of the camera from the back of the soldier is 12ft
    m_kCamera.m_fCamDist = 12.0f;

    // The camera height is based on information in the soldier, since the
    // soldier class knows best the height of the character's eyes
    m_kCamera.m_fCamHeight = 
        WorldManager::GetSoldier()->GetHeightOffset();

    // Default camera is flat
    m_kCamera.m_fCamPitch = 0.0f;

    // 1x zooming by default
    m_kCamera.m_fZoomLevel = 1.0f;

    // Zooming takes about 1 second to go from 1x to 4x
    m_kCamera.m_fZoomSpeed = 4.0f;

    // Min and max zoom are 1x and 4x
    m_kCamera.m_fMinZoomLevel = 1.0f;
    m_kCamera.m_fMaxZoomLevel = 4.0f;

    // The initial heading is specified by the soldier class, which parses it
    // from the data file.
    m_kCamera.m_fHeading = WorldManager::GetSoldier()->
        GetSpawnHeadingZ();

    // These are computed variables and will be given useful values in Update
    m_kCamera.m_fFrameYaw = 0.0f;
    m_kCamera.m_fFramePitch = 0.0f;
    m_kCamera.m_fLastWorldHeight = 0.0f;
}
//---------------------------------------------------------------------------
void CameraController::UpdateAllCameras(float fTime)
{
    // Mouselook update code
    NiInputMouse* pkMouse = NiApplication::ms_pkApplication->
        GetInputSystem()->GetMouse();

    // We require the mouse for any input parsing
    if (!pkMouse)
        return;

	float fDelta = fTime - m_fLastUpdateTime;

    int iX, iY, iZ;
    if (pkMouse->GetPositionDelta(iX, iY, iZ))
    {
        // Compute the change to the heading of the character, based on the
        // horizontal mouse motion - we must factor in the size of the screen
        // in pixels to avoid the sensitivity changing with screen resolution
        float fHeadingDelta = NI_PI * 0.5f * (float)(iX) 
			/ (float)NiApplication::ms_pkApplication->
			GetAppWindow()->GetWidth();
        m_kCamera.m_fHeading += fHeadingDelta;

        // Avoid making the frame heading go nuts if, for any reason, the
        // framerate is very high.  Otherwise (normal framerate), the frame
        // heading (which is used by external classes to render effects such
        // as head turning) is based on the change in heading induced by the 
        // controller this frame
        if (fDelta > 0.005f)
            m_kCamera.m_fFrameYaw = -fHeadingDelta / (NI_PI * fDelta);
        else
            m_kCamera.m_fFrameYaw = 0.0f;

        float fPitchDelta = NI_PI * 0.375f * (float)(iY)
            / (float)NiApplication::ms_pkApplication->
			GetAppWindow()->GetHeight();
        m_kCamera.m_fCamPitch += fPitchDelta;

        // Avoid making the frame pitch go nuts if the framerate is very high
        // for any reason.  Otherwise (normal framerate), the frame pitch
        // (which is used by external classes to render effects such as head
        // tilting) is based on the change in pitch induced by the controller
        // this frame
        if (fDelta > 0.005f)
            m_kCamera.m_fFramePitch = -fPitchDelta / (NI_PI * fDelta);
        else
            m_kCamera.m_fFramePitch = 0.0f;

        // Scaled for the large-scale movements that tend to be generated by
        // the Z-axis - namely, the mouse wheel.  Each tick tends to be 
        // hundreds of units
        float fDistChange = -iZ / 120.0f;

        const float fMinCamDist = 1.5f; // closest 3rd-person view distance
        const float fMaxCamDist = 20.0f; // greatest 3rd-person view distance
        const float fFirstPersonDist = -1.0f; // set as negative to avoid 
                                              // seeing parts of the GI's
                                              // head inside the 1st person

        if ((m_kCamera.m_fCamDist >= fMinCamDist) 
            && ((m_kCamera.m_fCamDist + fDistChange) < fMinCamDist))
        {
            // If the current camera change would move us closer than 
            // the min 3rd person distance, pop to 1st person cam
            m_kCamera.m_fCamDist = fFirstPersonDist;
        }
        else if (m_kCamera.m_fCamDist < fMinCamDist) 
        {
            // If we are in 1st person camera and the input indicates
            // an outward movement, then pop to the minimum 3rd
            // person distance.  Otherwise, stay in 1st person view
            if (fDistChange > 0)
                m_kCamera.m_fCamDist = fMinCamDist;
        }
        else
        {
            // We are in the normal 3rd person range - just zoom in
            // or out as indicated.
            m_kCamera.m_fCamDist += fDistChange;

            if (m_kCamera.m_fCamDist > fMaxCamDist)
                m_kCamera.m_fCamDist = fMaxCamDist;
        }
    }

    
    float fPitchMax = NI_PI * 0.25f;

    // Compute an upward-looking pitch angle clamp.  Upward-looking clamp is
    // adjusted to be more restrictive as the camera zooms away.  This is 
    // adjusted to be <45deg, but quickly falls off to ensure that the camera
    // never goes below the ground height _at_the_character_ (may be 
    // different than the height at the camera).  We also check the camera
    // distance to be positive, so that the division in the asin doesn't give
    // NaN.  If the distance could cause asin to NaN then we return the fixed
    // 45 degree limit
    float fPitchMin = (m_kCamera.m_fCamDist > 1e-5f) ? 
        -NiASin(m_kCamera.m_fCamHeight 
        / (m_kCamera.m_fCamHeight + m_kCamera.m_fCamDist)) :
        -fPitchMax;

    // clamp the camera pitch angle
    // Downward-looking clamp is constant: 45deg
    if (m_kCamera.m_fCamPitch < fPitchMin)
        m_kCamera.m_fCamPitch = fPitchMin;
    else if (m_kCamera.m_fCamPitch > fPitchMax)
        m_kCamera.m_fCamPitch = fPitchMax;

    UpdateCameraTransforms();

    // Compute zoom - left mouse button causes a smooth zoom from 1x (the
    // initial camera FOV) to 4x, holding at 4x until the mouse button is
    // lifted, at which point it smoothly zooms back to 1x.  The zoom speed
    // controls how quickly the zooming progresses, and is dependent upon
    // the min and max values (in other words, if the max value is changed
    // without changing the speed, then it will take a different amount of
    // time to reach full zoom)
    if (pkMouse->ButtonIsDown(NiInputMouse::NIM_LEFT))
    {
        m_kCamera.m_fZoomLevel += fDelta * m_kCamera.m_fZoomSpeed;
        if (m_kCamera.m_fZoomLevel > m_kCamera.m_fMaxZoomLevel)
            m_kCamera.m_fZoomLevel = m_kCamera.m_fMaxZoomLevel;
    }
    else
    {
        m_kCamera.m_fZoomLevel -= fDelta * m_kCamera.m_fZoomSpeed;
        if (m_kCamera.m_fZoomLevel < m_kCamera.m_fMinZoomLevel)
            m_kCamera.m_fZoomLevel = m_kCamera.m_fMinZoomLevel;
    }

    // Compute a frustum based on the zoom level.
    float fInvZoom = 1.0f / m_kCamera.m_fZoomLevel;
    float fAspect = (float)NiRenderer::GetRenderer()->GetBackbufferHeight() /
        (float)NiRenderer::GetRenderer()->GetBackbufferWidth();

    // Apply the frustum, being sure to include the aspect ratio
    NiFrustum kFrustum(-1.0f * fInvZoom, 1.0f * fInvZoom, 
        fAspect * fInvZoom, -fAspect * fInvZoom, 0.1f, 10000.0f);
    m_kCamera.m_spCamera->SetViewFrustum(kFrustum);

    m_kCamera.m_spCamera->Update(fTime);

    // Check if camera transforms need to be backed out due to ground 
    // collision -- this could be done earlier to avoid duplicate
    // Updates, but given that only the camera itself is Update'd, it
    // is relatively cheap (although not free)
    //
    // Clamp "up" translation via world space pick with terrain -- note
    // the camera's local up vector is Y here because orient node is parent
    // GB is TRS transforms
    NiPoint3 kWorldTrans = m_kCamera.m_spCamera->GetWorldTranslate();
    float fHeight;
    if (!WorldManager::GetTerrainManager()->
        GetHeight(kWorldTrans.x, kWorldTrans.y, fHeight))
    {
        fHeight = m_kCamera.m_fLastWorldHeight;
    }
    else
    {
        m_kCamera.m_fLastWorldHeight = fHeight;
    }

    const float cfMinHeight = 0.3f;
    float fMinCamHeight = cfMinHeight + fHeight;

    if (kWorldTrans.z < fMinCamHeight)
    {
        // compute the correct angle to avoid having the camera poke down
        // through the ground plane at the camera's current position

        // Height of camera "swing arm" pivot
        float fPivotHeight = m_kCamera.m_fCamHeight +
            m_kCamera.m_spCamera->GetParent()->GetWorldTranslate().z;

        // the (signed) difference between the pivot-point height and the
        // desired minimum camera height
        float fHeightDiff = fMinCamHeight - fPivotHeight;

        // Assuming that the angle is relatively close to horizontal, this
        // trick should work - we compute the angle based on the given
        // hypotenuse of the triangle (the swing arm length) and the opposite
        // leg of the triangle, the height difference.  The angle we get back
        // should sit the camera close to the ground.

        // TO DO: there is _no_ need to compute the asin here - all we do
        // with this is compute a rotation matrix, which consists of sins
        // and cosines.  Given the right triangle (and we do have it), we
        // can compute sin and cos with a single divison per.  This would
        // be cheaper than just computing asin, only to compute sin and
        // cos from it.  However, the method below works and is clear, so
        // for now we'll keep it as-is - this is not a stable-state piece of
        // code, anyway.  It is only needed when camera collision happens.
        m_kCamera.m_fCamPitch = NiASin(fHeightDiff / m_kCamera.m_fCamDist);

        UpdateCameraTransforms();
    }

    // Update any screen space elements...
    UpdateScreenSpaceElements();

    m_fLastUpdateTime = fTime;
}
//---------------------------------------------------------------------------
void CameraController::UpdateCameraTransforms()
{
    // The method used to position the camera is refered to as "camera on a
    // stick".  In other words, the camera is assumed to be attached to a 
    // long stick that comes out of the back of the character.  The length of
    // the stick and the angle of elevation of the stick as it comes out of
    // a fixed point on the back of the character may be adjusted.  As a
    // result, while the heading is implicit from the fact that the camera is
    // a child of the character's root node, we must add in the rotation of
    // the camera in pitch, and must also append that rotation to the "stick"
    // translation - thus, the stick rotation is applied to the camera's 
    // local transforms, and the rotation is also manually applied to the
    // stick's translation. 
    NiMatrix3 kV;
    kV.MakeZRotation(m_kCamera.m_fCamPitch);
    m_kCamera.m_spCamera->SetRotate(kV);
	NiPoint3 kNewTrans = (kV * NiPoint3(-m_kCamera.m_fCamDist, 0.0f, 0.0f)
        + NiPoint3(0.0f, m_kCamera.m_fCamHeight, 0.0f));
    m_kCamera.m_spCamera->SetTranslate(kNewTrans);
}
//---------------------------------------------------------------------------
void CameraController::DrawAllCameras()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    // Clear the entire buffer
    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    pkRenderer->ClearBuffer(&kPort, NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    // We use "breakout rendering" in this demo - rather than call Click to
    // render a scene graph in one pass, this method allows the application
    // the ability to render multiple scene graphs (or parts of scenes) in
    // a single frame, compositing the results into the framebuffer and depth
    // buffer.  While it requires some setup and finalizing code, the method
    // is extremely flexible

    // Begin the scene rendering
    pkRenderer->BeginPaint();

    NiCamera* pkCamera = m_kCamera.m_spCamera;
    // Set camera port and orientation values to the renderer
    pkRenderer->SetCameraData(pkCamera->GetWorldTranslate(),
        pkCamera->GetWorldDirection(), pkCamera->GetWorldUpVector(),
        pkCamera->GetWorldRightVector(), pkCamera->GetViewFrustum(),
        pkCamera->GetViewPort());

    // Call the world manager to draw most of the scene
    WorldManager::Get()->DrawWorld(pkCamera);

    // Draw screen space stuff
    pkRenderer->SetCameraData(m_spScreenSpaceCamera->GetWorldTranslate(),
        m_spScreenSpaceCamera->GetWorldDirection(), 
        m_spScreenSpaceCamera->GetWorldUpVector(),
        m_spScreenSpaceCamera->GetWorldRightVector(), 
        m_spScreenSpaceCamera->GetViewFrustum(),
        m_spScreenSpaceCamera->GetViewPort());

    m_spScreenSpaceCamera->DrawScreenPolys();
    m_spScreenSpaceCamera->DrawScreenTextures();
    m_spScreenSpaceCamera->DrawScreenGeometry();

    // Close the frame
    pkRenderer->EndPaint();

    // Make the frame visible
    pkRenderer->SwapBuffers();
}
//---------------------------------------------------------------------------
void CameraController::InitializeScreenSpaceElements()
{
    // Create a special camera that will only hold the 2D interface and
    // effect elements
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(NiRenderer::GetRenderer());
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    // Create the lens flare elements
    NiAlphaPropertyPtr spAlpha = new NiAlphaProperty;
    spAlpha->SetAlphaBlending(true);
    spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ONE);
    spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);

    NiVertexColorPropertyPtr spVC = new NiVertexColorProperty;
    spVC->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    spVC->SetLightingMode(NiVertexColorProperty::LIGHTING_E);

    // This shared material will be used to dim the lens flare
    m_spFlareMat = new NiMaterialProperty;
    m_spFlareMat->SetEmittance(NiColor(0.5f, 0.5f, 0.5f));

    const unsigned int NUM_FLARE_IMAGES = 3;
    NiTexturingPropertyPtr aspFlareTex[NUM_FLARE_IMAGES];

    unsigned int i;
    for (i = 0; i < NUM_FLARE_IMAGES; i++)
    {
        char acStr[256];
        sprintf(acStr, "Flare%d.tga", i);
        aspFlareTex[i] = new NiTexturingProperty(
            NiApplication::ConvertMediaFilename(acStr));
        assert(aspFlareTex[i]);
        aspFlareTex[i]->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    }

    // Create individual objects for the lens flare elements
    for (i = 0; i < NUM_LENS_FLARES; i++)
    {
        NiPoint2* pkTexCoords = new NiPoint2[4];
        pkTexCoords[0] = NiPoint2(0.0f, 0.0f);
        pkTexCoords[1] = NiPoint2(0.0f, 1.0f);
        pkTexCoords[2] = NiPoint2(1.0f, 1.0f);
        pkTexCoords[3] = NiPoint2(1.0f, 0.0f);

        NiScreenGeometryData* pkFlareData = new NiScreenGeometryData;
        pkFlareData->AddScreenElementRect(-0.1f, -0.1f, 
            0.2f, 0.2f, NULL, pkTexCoords, 1);

        m_aspFlares[i] = new NiScreenGeometry(pkFlareData);
        m_aspFlares[i]->SetPixelAccurate(false);
        m_aspFlares[i]->UpdateGeometryData();

        m_aspFlares[i]->SetTranslate(100.5f, 100.5f, 0.3f);
        m_aspFlares[i]->Update(0.0f);
        m_aspFlares[i]->UpdateProperties();
        m_aspFlares[i]->UpdateEffects();

        // Select between three different lens flare element images
        int iElement = 2;
        if (i == 0)
            iElement = 0;
        else if (i & 0x1)
            iElement = 1;
        m_aspFlares[i]->AttachProperty(aspFlareTex[iElement]);

        m_aspFlares[i]->AttachProperty(spAlpha);
        m_aspFlares[i]->AttachProperty(spVC);
        m_aspFlares[i]->AttachProperty(m_spFlareMat);

        m_spScreenSpaceCamera->AttachScreenGeometry(m_aspFlares[i]);
    }

    // Create an n-sided regular polygon to make the circular automap
    m_uiMapPointCount = 40;

    m_pkTexCoords = new NiPoint2[m_uiMapPointCount];
    NiPoint2* pkTempCoords = new NiPoint2[m_uiMapPointCount];
    NiPoint2* pkVerts = new NiPoint2[m_uiMapPointCount];

    float fRendererWidth 
        = (float)NiRenderer::GetRenderer()->GetBackbufferWidth();
    float fRendererHeight 
        = (float)NiRenderer::GetRenderer()->GetBackbufferHeight();
    float fAspect = fRendererWidth / fRendererHeight;

    // The vertex positions create a regular n-gon, designed to appear to be
    // a circle.  The positions center around 0,0, with a radius of 1.0.
    // However, we must change the Y coordinates to correct for the aspect
    // ratio of the screen.  The screen aspect ratio is unlikely to be
    // square, but the screen-space coordinates are specified 0-1 in both
    // dimensions
    // The cached texture coordinates are assuming that the soldier has a
    // heading of 0 - they will be copied, scaled, rotated and translated
    // every frame to represent the position of the soldier
    for (i = 0; i < m_uiMapPointCount; i++)
    {
        float fAngle = (float)i * NI_PI * 2.0f / m_uiMapPointCount;
        pkTempCoords[i] = m_pkTexCoords[i] 
            = NiPoint2(NiCos(fAngle), -NiSin(fAngle));
        pkVerts[i] = m_pkTexCoords[i];
        pkVerts[i].y *= fAspect;
    }

    NiScreenGeometryData* pkMapData = new NiScreenGeometryData;
    pkMapData->AddScreenElement(m_uiMapPointCount, pkVerts, NULL, 
        pkTempCoords, 1);

    m_spMap = new NiScreenGeometry(pkMapData);
    m_spMap->SetPixelAccurate(false);
    m_spMap->UpdateGeometryData();

    NiTexturingPropertyPtr spMapTex = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("DesertTown/map.bmp"));
    spMapTex->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    spMapTex->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spMap->AttachProperty(spMapTex);

    // position the map in the upper-left hand corner of the screen.  The
    // position of the map is parameterized with the size, so that it
    // always touches the upper and left edges.
    float fMapSize = 0.2f;
    m_spMap->SetTranslate(fMapSize * 0.5f * fRendererWidth, 
        fMapSize * fAspect * 0.5f * fRendererHeight, 0.3f);
    m_spMap->SetScale(fMapSize * 0.5f);
    m_spMap->Update(0.0f);
    m_spMap->UpdateProperties();
    m_spMap->UpdateEffects();

    m_spScreenSpaceCamera->AttachScreenGeometry(m_spMap);

    // Create a simple, square screen polygon to serve as the indicator in
    // center of the automap.  It is alpha-blended and does not move - the
    // map will move under it.
    NiPoint2* pkTexCoords = new NiPoint2[4];
    pkTexCoords[0] = NiPoint2(0.0f, 0.0f);
    pkTexCoords[1] = NiPoint2(0.0f, 1.0f);
    pkTexCoords[2] = NiPoint2(1.0f, 1.0f);
    pkTexCoords[3] = NiPoint2(1.0f, 0.0f);

    // Position the arrow based on the size and position of the map itself
    const float fArrowSize = 0.025f;
    NiScreenGeometryData* pkArrowData = new NiScreenGeometryData;
    pkArrowData->AddScreenElementRect(0.5f * (fMapSize - fArrowSize), 
        0.5f * (fMapSize * fAspect - fArrowSize), 
        0.025f, 0.025f, NULL, pkTexCoords, 1);

    NiScreenGeometry* pkArrow = new NiScreenGeometry(pkArrowData);
    pkArrow->SetPixelAccurate(false);
    pkArrow->UpdateGeometryData();

    NiTexturingPropertyPtr spArrowTex = new NiTexturingProperty(
        NiApplication::ConvertMediaFilename("Arrow.tga"));
    spArrowTex->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkArrow->AttachProperty(spArrowTex);

    spAlpha = new NiAlphaProperty;
    spAlpha->SetAlphaBlending(true);
    spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);

    pkArrow->AttachProperty(spAlpha);

    pkArrow->SetTranslate(0.0f, 0.0f, 0.3f);
    pkArrow->Update(0.0f);
    pkArrow->UpdateProperties();
    pkArrow->UpdateEffects();

    m_spScreenSpaceCamera->AttachScreenGeometry(pkArrow);

    // Update the screen space bound to guarantee a non-zero radius,
    // otherwise screen geometry never gets drawn
    m_spScreenSpaceCamera->GetScene()->Update(0.0f);

    // Create screen textures for NDL logo - we do not mipmap logos
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;

    NiTexture* pkTexture = NiSourceTexture::Create(
        NiApplication::ConvertMediaFilename("NDLSmall.TGA"), kPrefs);

    NiScreenTexture* pkLogo = new NiScreenTexture(pkTexture);

    unsigned int uiTexWidth = pkTexture->GetWidth();
    unsigned int uiTexHeight = pkTexture->GetHeight();

    // Position logo in the lower-right corner
    pkLogo->AddNewScreenRect(- (int)uiTexHeight - 10, - (int)uiTexWidth - 10, 
        uiTexWidth, uiTexHeight, 0, 0);
    m_spScreenSpaceCamera->AttachScreenTexture(pkLogo);

    m_pkFrameRate = new NiFrameRate;
    m_pkFrameRate->Init(true);
}
//---------------------------------------------------------------------------
void CameraController::UpdateScreenSpaceElements()
{
    // Update any screen space elements as necessary
    NiInputKeyboard* pkKB = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // The "f" key toggles the frame rate display
    if (pkKB && pkKB->KeyWasPressed(NiInputKeyboard::KEY_F))
        EnableFrameRate(!m_bFrameRateEnabled);

    // Update the frame rate counter each frame
    if (m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample( );
        m_pkFrameRate->Update( );
    }

    // Update the automap in the upper-left corner of the screen
    UpdateMap();

    // Update the lens flare effect
    UpdateLensFlare();
}
//---------------------------------------------------------------------------
void CameraController::UpdateMap()
{    
    const NiPoint3& kSoldierPos = WorldManager::Get()->GetSoldier()->
        GetBoneRoot()->GetWorldTranslate();
    NiPoint2 kCenter(kSoldierPos.x, kSoldierPos.y);

    // This map scaling is based on surveyed points on the map and a few
    // known facts:
    // 1) Mapping from world to map space is affine m = Aw + T
    // 2) Mapping is isotropic (uniform scaling)
    // 3) Mapping preserves X and Y directions (but may scale them)
    // As a result, the mapping is of the form m = (w - T1) * s + T2
    // The lack of rotation and the uniform scale means the entire mapping
    // can be determined by two points (actually, one dimension of the second
    // point is redundant)
    //
    // We use the following surveyed points:
    // World (X, Y) : Map (U,V)
    // (-144.0, 39.0)   : (0.113, 0.523)
    // (35.25, -137.25) : (0.533, 0.107)
    
    // Difference in map U over difference in world X
    const float fScaling = (0.533f - 0.113f) / (144.0f + 35.25f);

    // Compute difference from first sample point in world space
    kCenter -= NiPoint2(-144.0f, 39.0f);

    // Scale into map space
    kCenter *= fScaling;

    // Translate to matching sample point in map space.
    kCenter += NiPoint2(0.113f, 0.523f);

    // The radius of the map in texture coords
    const float fMapZoom = 0.2f;

    float fSin = NiSin(m_kCamera.m_fHeading);
    float fCos = NiCos(m_kCamera.m_fHeading);

    // Update map coords
    NiScreenGeometryData::ScreenElement* pkMapData 
        = m_spMap->GetScreenElement(0);

    // Assign rotated and translated texture coordinates.  The translation is
    // set above, based on the character's position, while the rotation is
    // set based on the rotation of the camera (sin and cos computed above)
    unsigned int i;
    for (i = 0; i < m_uiMapPointCount; i++)
    {
        NiPoint2 kVec(-m_pkTexCoords[i].x * fCos + m_pkTexCoords[i].y * fSin,
            m_pkTexCoords[i].x * fSin + m_pkTexCoords[i].y * fCos);
        NiPoint2 kUV = kCenter + fMapZoom * kVec;

        pkMapData->SetTextureCoord(0, i, kUV);
    }

    m_spMap->UpdateGeometryData();
}
//---------------------------------------------------------------------------
void CameraController::UpdateLensFlare()
{    
    // Get the light transform specified by the world manager - the direction
    // of the lens flare is pointing towards the _source_ of the light, which
    // is the model-space negative X axis of the light's space.  Thus, we
    // transform -X by this matrix
    const NiPoint3 kFlareDir = WorldManager::Get()->
        GetLightTransform().m_Rotate * (-NiPoint3::UNIT_X);

    const NiPoint3& kCamLoc = m_kCamera.m_spCamera->GetWorldLocation();

    // Initially, we assume that the lens flare is not visible (i.e. it is
    // a brightness of 0)
    float fBrightness = 0.0f;

    // compute a point that falls along the ray from camera location through
    // the center of projection, so we can project it onto the camera's 
    // screen.  If this point is not in view, then the flare is assumed not
    // to be on screen.
    NiPoint3 kFlare = kCamLoc + kFlareDir;
    float fBx, fBy;
    if (m_kCamera.m_spCamera->WorldPtToScreenPt(kFlare, fBx, fBy))
    {
        // flare is in view - now, check occlusion of the flare with the 
        // scene objects, to compute brightness
        NiPoint3 kOcclusionDir = 
            m_kCamera.m_spCamera->GetWorldDirection() + kFlareDir;
        kOcclusionDir.Unitize();

        const NiPoint3& kCamUp = m_kCamera.m_spCamera->GetWorldUpVector();
        const NiPoint3& kCamRight = 
            m_kCamera.m_spCamera->GetWorldRightVector();

        // pick in the direction of the light starting from 5 points in an 
        // "X" shape based around the camera center.  Each of the failed
        // picks represents a partially-visible lens flare, and adds 
        // fractional brightness to the flare.
        for (unsigned int i = 0; i < 5; i++)
        {
            NiPoint3 kPos = kCamLoc;

            // offset the pick ray base point to one of the four directions,
            // or else leave it in the center (i==0)
            const float SAMPLE_SPACING = 0.05f;
            if (i)
            {
                NiPoint3 kOffset = NiPoint3::ZERO;
                if (i & 0x1)
                    kOffset += kCamUp;
                else
                    kOffset -= kCamUp;

                if (i & 0x2)
                    kOffset += kCamRight;
                else
                    kOffset -= kCamRight;

                kPos += kOffset * SAMPLE_SPACING;
            }

			if (!WorldManager::GetCollisionManager()->
                PickScene(kPos, kOcclusionDir))
            {
                fBrightness += 0.2f;
            }
        }
    }

    // Test if the lens flare is on-screen and unoccluded
    if (fBrightness > 0.0f)
    {
        // Lens flare is on-screen and at most partially occluded - compute
        // the brightness, based on how close the view direction (center of
        // the screen) is to the light direction.
        float fVecX = fBx - 0.5f;
        float fVecY = fBy - 0.5f;

        // Brightness falls off with the square of the distance to the max
        float fFlareColor = fBrightness * (0.5f 
            - 2.0f * (fVecX * fVecX + fVecY * fVecY));
        if (fFlareColor < 0.0f)
            fFlareColor = 0.0f;

        // Set the brightness of the flare, using the emissive material
        m_spFlareMat->SetEmittance(
            NiColor(fFlareColor, fFlareColor, fFlareColor));

        // These arrays define the placement and size of the lens flare
        // elements along the lens flare line on screen.
        static const float afLength[] 
            = { 1.0f, 0.5f, 0.33f, 0.125f, -0.175f, -0.25f, -0.5f };
        static const float afScale[] 
            = { 1.5f, 0.5f, 0.25f, 1.0f, 0.5f, 0.25f, 0.25f };

        // Uncull, scale, and position the elements along the flare line
        unsigned int uiWidth = 
            NiRenderer::GetRenderer()->GetBackbufferWidth();
        unsigned int uiHeight = 
            NiRenderer::GetRenderer()->GetBackbufferHeight();
        for (int i = 0; i < NUM_LENS_FLARES; i++)
        {
            m_aspFlares[i]->SetScale(afScale[i]);
            m_aspFlares[i]->SetAppCulled(false);
            m_aspFlares[i]->SetTranslate(
                (fVecX * 0.5f * afLength[i] + 0.5f) * uiWidth, 
                (fVecY * -0.5f * afLength[i] + 0.5f) * uiHeight,
                0.3f);
            m_aspFlares[i]->Update(0.0f);
        }
    }
    else
    {
        // Flare not visible - set as culled.
        for (unsigned int i = 0; i < NUM_LENS_FLARES; i++)
            m_aspFlares[i]->SetAppCulled(true);
    }
}
//---------------------------------------------------------------------------
void CameraController::EnableFrameRate(bool bEnable)
{
    // Set the visibility of the frame rate indicator on the screen

    assert(m_spScreenSpaceCamera);

    if (m_pkFrameRate)
    {
        if (m_bFrameRateEnabled != bEnable)
        {
            if (bEnable)
                m_pkFrameRate->AddToCamera(m_spScreenSpaceCamera);
            else
                m_pkFrameRate->RemoveFromCamera(m_spScreenSpaceCamera);
        }
    }

    m_bFrameRateEnabled = bEnable;
}
//---------------------------------------------------------------------------
