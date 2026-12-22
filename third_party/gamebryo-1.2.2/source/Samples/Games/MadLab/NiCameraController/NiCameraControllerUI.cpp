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


#include <NiCameraControllerUI.h>
#include <NiCameraController.h>
#include <NiApplication.h>

//---------------------------------------------------------------------------
NiCameraControllerUI::NiCameraControllerUI()
{
    m_bEnabled = true;
    m_kTranslateSpeed = NiPoint3::ZERO;
    m_fYawSpeed = 0.0f;
    m_fPitchSpeed = 0.0f;
    m_fLastUpdateTime = 0.0f;
    m_pkCameraController = NULL;
    m_iPauseInput = 0;
}
//---------------------------------------------------------------------------
NiCameraControllerUI::NiCameraControllerUI(
    NiCameraControllerUI::InitStruct kInitStruct)
{
    m_bEnabled = true;
    m_kTranslateSpeed = NiPoint3::ZERO;
    m_fYawSpeed = 0.0f;
    m_fPitchSpeed = 0.0f;
    m_fLastUpdateTime = 0.0f;
    m_pkCameraController = NULL;
    m_iPauseInput = 0;

    Initialize(kInitStruct);
}
//---------------------------------------------------------------------------
NiCameraControllerUI::~NiCameraControllerUI()
{
    m_pkCameraController = NULL;
}
//---------------------------------------------------------------------------
void NiCameraControllerUI::Initialize(
        NiCameraControllerUI::InitStruct kInitStruct)
{
    assert(kInitStruct.m_fRotateDeadZone >= 0.0f);
    assert(kInitStruct.m_fRotateDeadZone <= 1.0f);
    assert(kInitStruct.m_fTranslateDeadZone >= 0.0f);
    assert(kInitStruct.m_fTranslateDeadZone <= 1.0f);

    m_kTranslateSpeed = kInitStruct.m_kTranslateSpeed;
    m_fYawSpeed = kInitStruct.m_fYawSpeed;
    m_fPitchSpeed = kInitStruct.m_fPitchSpeed;
    m_pkCameraController = kInitStruct.m_pkCameraController;
    m_fLastUpdateTime = 0.0f;

    m_kInitStruct = kInitStruct;
}
//---------------------------------------------------------------------------
void NiCameraControllerUI::Update(float fTime)
{
    if (m_fLastUpdateTime >= fTime)
    {
        return;
    }

    if(m_iPauseInput != 0)
    {
        m_iPauseInput--;
        m_fLastUpdateTime = fTime;
        return;
    }

    // Compute the Delta Time since update was last called
    float fDeltaTime = fTime - m_fLastUpdateTime;
    m_fLastUpdateTime = fTime;


    // Short circuit if the UI has been disabled
    if (!m_bEnabled)
        return;


    // Make sure you handle the keyboard second. It will overwrite
    // the game pad Command if a key is down.
    if (!HandleKeyboard(fDeltaTime))
    {
        HandleGamePad(fDeltaTime);
    }

    HandleMouse();

    // Update the command structure for the camera controller
    m_pkCameraController->Update(fTime);
}
//---------------------------------------------------------------------------
void NiCameraControllerUI::HandleGamePad(float fDeltaTime)
{

    NiCameraController::Command kCommand;

    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(m_kInitStruct.m_iGamePadPort, 
            m_kInitStruct.m_iGamePadSlot);

    if (!pkGamePad)
        return;


    // Check for Reset
    if (pkGamePad->ButtonIsDown(m_kInitStruct.m_eResetButton))
        kCommand.m_bReset = true;
    
    if (pkGamePad->ButtonIsDown(m_kInitStruct.m_eRunButton))
        fDeltaTime *= m_kInitStruct.m_fRunScale;
    
    // Check for translations with the Up and Down Buttons
    if (pkGamePad->ButtonIsDown(m_kInitStruct.m_eUpButton))
        kCommand.m_kDeltaTranslate.z = m_kTranslateSpeed.x * fDeltaTime;
    
    if (pkGamePad->ButtonIsDown(m_kInitStruct.m_eDownButton))
        kCommand.m_kDeltaTranslate.z = -m_kTranslateSpeed.x * fDeltaTime;
    
    
    int iHorizontal = 0;
    int iVertical = 0;
    unsigned int uiRange = 200;
    unsigned char ucDeadZone = (unsigned char)((float)(uiRange / 2) * 
        m_kInitStruct.m_fRotateDeadZone);
    
    // Look at the Right Stick for Rotation
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_RIGHT,
        iHorizontal, iVertical);
    
    // Check for the dead Zone
    if ( abs(iHorizontal) > ucDeadZone)
    {
        
        // Map the area out of the dead zone from -1 to 1
        kCommand.m_fDeltaYaw = (float)(abs(iHorizontal) - ucDeadZone) / 
            (float)((uiRange / 2) - ucDeadZone);
        
        // Set the sign properly
        if (iHorizontal < 0)
            kCommand.m_fDeltaYaw *= -1.0f;
    }
    
    // Check for the dead Zone
    if ( abs(iVertical) > ucDeadZone)
    {
        
        // Map the area out of the dead zone from -1 to 1
        kCommand.m_fDeltaPitch = (float)(abs(iVertical) - ucDeadZone) / 
            (float)((uiRange / 2) - ucDeadZone);
        
        // Set the sign properly
        if (iVertical < 0)
            kCommand.m_fDeltaPitch *= -1.0f;
    }
    
    // Adjust for Speed and Time
    kCommand.m_fDeltaYaw *= m_fYawSpeed * fDeltaTime;
    
    // Use the negative pitch speed to reverse the pitch control
    kCommand.m_fDeltaPitch *= -m_fPitchSpeed * fDeltaTime;
    
    ucDeadZone = (unsigned char)((float)(uiRange / 2) * 
        m_kInitStruct.m_fTranslateDeadZone);
    
    // Look at the Left Stick for Translation
    pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT,
        iHorizontal, iVertical);
    
    // Check for the dead Zone
    if ( abs(iHorizontal) > ucDeadZone)
    {
        
        // Map the area out of the dead zone from -1 to 1
        kCommand.m_kDeltaTranslate.y = (float)(abs(iHorizontal) - ucDeadZone) / 
            (float)((uiRange / 2) - ucDeadZone);
        
        // Set the sign properly
        if (iHorizontal < 0)
            kCommand.m_kDeltaTranslate.y *= -1.0f;
    }
    
    // Check for the dead Zone
    if ( abs(iVertical) > ucDeadZone)
    {
        
        // Map the area out of the dead zone from -1 to 1
        kCommand.m_kDeltaTranslate.x = (float)(abs(iVertical) - ucDeadZone) / 
            (float)((uiRange / 2) - ucDeadZone);
        
        // Set the sign properly
        if (iVertical < 0)
            kCommand.m_kDeltaTranslate.x *= -1.0f;
    }
    
    // Adjust for Speed and Time also reverse the translation controls
    kCommand.m_kDeltaTranslate.x *= -m_kTranslateSpeed.x * fDeltaTime;
    kCommand.m_kDeltaTranslate.y *= -m_kTranslateSpeed.y * fDeltaTime;

    // Update the command structure for the camera controller
    m_pkCameraController->SetCommand(kCommand);
}
//---------------------------------------------------------------------------
void NiCameraControllerUI::HandleMouse()
{

    NiInputMouse* pkMouse = NiApplication::ms_pkApplication->
        GetInputSystem()->GetMouse();

    if (!pkMouse)
        return;


    int iX = 0;
    int iY = 0;
    int iZ = 0;
    pkMouse->GetPositionDelta(iX, iY, iZ);

    // Only update the command if the mouse has moved
    if ((iX == 0) && (iY == 0))
        return;

    // Get the old command so we can keep anything already computed with the
    // keyboard or game pad
    NiCameraController::Command kCommand = m_pkCameraController->GetCommand();

    // Determine a Pitch and Yaw since the Mouse has Moved
    float fScale = 0.25f;
    kCommand.m_fDeltaYaw =  m_fYawSpeed * (float)iX * (NI_PI / 180.0f) * fScale;
    kCommand.m_fDeltaPitch = -m_fPitchSpeed * (float)iY * (NI_PI / 180.0f) * fScale;
   
    // Update the command structure for the camera controller
    m_pkCameraController->SetCommand(kCommand);
}
//---------------------------------------------------------------------------
bool NiCameraControllerUI::HandleKeyboard(float fDeltaTime)
{

    NiCameraController::Command kCommand;

    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    if (!pkKeyboard)
        return false;

    bool bPressed = false;

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eResetKey))
    {
        kCommand.m_bReset = true;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eRunKey))
    {
        fDeltaTime *= m_kInitStruct.m_fRunScale;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eForwardKey))
    {
        kCommand.m_kDeltaTranslate.x = 1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eBackKey))
    {
        kCommand.m_kDeltaTranslate.x = -1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eShuffleLeftKey))
    {
        kCommand.m_kDeltaTranslate.y = 1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eShuffleRightKey))
    {
        kCommand.m_kDeltaTranslate.y = -1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eUpKey))
    {
        kCommand.m_kDeltaTranslate.z = 1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eDownKey))
    {
        kCommand.m_kDeltaTranslate.z = -1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_ePitchUpKey))
    {
        kCommand.m_fDeltaPitch = 1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_ePitchDownKey))
    {
        kCommand.m_fDeltaPitch = -1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eYawLeftKey))
    {
        kCommand.m_fDeltaYaw = -1.0f;
        bPressed = true;
    }

    if (pkKeyboard->KeyIsDown(m_kInitStruct.m_eYawRightKey))
    {
        kCommand.m_fDeltaYaw = 1.0f;
        bPressed = true;
    }


    if (!bPressed)
    {
        return false;
    }


    // Adjust for Speed and Time
    kCommand.m_fDeltaYaw *= m_fYawSpeed * fDeltaTime;
    
    // Use the negative pitch speed to reverse the pitch control
    kCommand.m_fDeltaPitch *= m_fPitchSpeed * fDeltaTime;

    // Adjust for Speed and Time also reverse the translation controls
    kCommand.m_kDeltaTranslate.x *= m_kTranslateSpeed.x * fDeltaTime;
    kCommand.m_kDeltaTranslate.y *= m_kTranslateSpeed.y * fDeltaTime;
    kCommand.m_kDeltaTranslate.z *= m_kTranslateSpeed.z * fDeltaTime;
    
    // Update the command structure for the camera controller
    m_pkCameraController->SetCommand(kCommand);

    return true;
}
//---------------------------------------------------------------------------

