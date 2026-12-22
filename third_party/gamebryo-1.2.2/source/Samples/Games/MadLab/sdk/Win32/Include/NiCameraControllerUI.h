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

#ifndef NICAMERACONTROLLERUI_H
#define NICAMERACONTROLLERUI_H

//---------------------------------------------------------------------------
//                  COMMENTARY
//---------------------------------------------------------------------------
/*

    The NiCameraControllerUI is an abstract class for handling User Input 
and a camera controller. It contains information about controller being 
manipulated as well as the translational and angular speed of the controller. 
The association with the different user input devices is defined in 
subclasses. It is possible to control the operation of the UI by enabling and
disabling the UI. This UI makes a number of assumptions (listed below) and 
it's basic functionality is sufficient for our demo needs. It is important to 
understand, in the design of this user interface map we are balancing 
functionality and clarity. It is easily possible to create a much more feature 
rich UI but the overriding concerns in any demo are clarity, simplicity, and 
ease of use. For this reason only the barest minimum of access function has 
been provided and the assumptions have been hard coded.

    The design for controlling the user camera consists of two objects; the 
camera controller and the UI associated with it. The camera controller is the 
object that creates and maintains the scene graph structure necessary for 
controlling the camera as well as the camera manipulation it self. The camera
controller reads it's command structure to determine how to manipulate the 
camera. The camera controller UI is responsible for interfacing between the 
user and the camera controller. The UI understands how the user input will be 
collected; keyboard, mouse, game pad. Further, the UI understands the effects 
of time it considers the camera translational and rotational velocities.

Assumptions:
-   Translational and rotational speed is constant.
-   It is not expected to change the associated camera controller.
-   The camera controller UI will always execute it's "Update" even if it is
        not enabled or expected to do anything.

*/
//---------------------------------------------------------------------------

#include <NiPoint3.h>
#include <NiInputGamePad.h>
#include <NiINputKeyboard.h>

class NiCameraController;

class NiCameraControllerUI
{
public:

    class InitStruct
    {
    public:
        NiCameraController* m_pkCameraController;
        NiPoint3 m_kTranslateSpeed;
        float m_fYawSpeed;
        float m_fPitchSpeed;

        int m_iGamePadPort;
        int m_iGamePadSlot;
        NiInputGamePad::Button m_eUpButton;
        NiInputGamePad::Button m_eDownButton;
        NiInputGamePad::Button m_eResetButton;
        NiInputGamePad::Button m_eRunButton;
        float m_fRotateDeadZone;
        float m_fTranslateDeadZone;
        float m_fRunScale;

        NiInputKeyboard::KeyCode m_eResetKey;
        NiInputKeyboard::KeyCode m_eForwardKey;
        NiInputKeyboard::KeyCode m_eBackKey;
        NiInputKeyboard::KeyCode m_eShuffleLeftKey;
        NiInputKeyboard::KeyCode m_eShuffleRightKey;
        NiInputKeyboard::KeyCode m_eUpKey;
        NiInputKeyboard::KeyCode m_eDownKey;
        NiInputKeyboard::KeyCode m_ePitchUpKey;
        NiInputKeyboard::KeyCode m_ePitchDownKey;
        NiInputKeyboard::KeyCode m_eYawLeftKey;
        NiInputKeyboard::KeyCode m_eYawRightKey;
        NiInputKeyboard::KeyCode m_eRunKey;
    };

    NiCameraControllerUI();
    NiCameraControllerUI(InitStruct kInitStruct);
    ~NiCameraControllerUI();

    void Initialize(InitStruct kInitStruct);
    InitStruct& GetInitStruct();

    // purely virtual function for reading the user input
    // and updating the associated camera controller
    void Update(float fTime);
    void ResetTime();

    // Enable and Disable user input for the controller
    bool GetEnabled();
    void SetEnabled(bool bNew);

    // Accessor functions
    NiPoint3& GetTranslateSpeed();
    float GetYawSpeed();
    float GetPitchSpeed();
    NiCameraController* GetCameraController();

protected:

    bool HandleKeyboard(float fDeltaTime);
    void HandleGamePad(float fDeltaTime);
    void HandleMouse();

    InitStruct m_kInitStruct;

    bool m_bEnabled;
    int m_iPauseInput;
    NiCameraController* m_pkCameraController;
    NiPoint3 m_kTranslateSpeed;
    float m_fYawSpeed;
    float m_fPitchSpeed;
    float m_fLastUpdateTime;
};


#include "NiCameraControllerUI.inl"

#endif