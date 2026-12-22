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
#include "stdafx.h"  

#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>
#include "NiSceneGamePad.h"
#include <NiOS.h>
#include <NiSystem.h>
#include "NiSceneViewerWindow.h"

static bool gs_bUseDirectInput;
unsigned char NiSceneGamePad::ms_ucAxisMin = 0;
unsigned char NiSceneGamePad::ms_ucAxisMax = 0;
unsigned char NiSceneGamePad::ms_ucDeadzone = 0;
unsigned char NiSceneGamePad::ms_ucPercentageDeadzone= 0;

#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dinput.lib")
 
//---------------------------------------------------------------------------
//  BEGIN DirectInput-specific data and code
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Function prototypes and global variables
//---------------------------------------------------------------------------
LPDIRECTINPUT7          g_pkDI              = NULL;         
LPDIRECTINPUTDEVICE2    g_pkJoystick        = NULL;     
DIDEVCAPS               g_kDIDevCaps;
HMODULE                 g_hDInputDLL       = NULL;
DIJOYSTATE              g_kJS;

//---------------------------------------------------------------------------
//  DirectInput-specific functions
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// Name: UpdateInputState()
// Desc: Get the input device's state
//---------------------------------------------------------------------------
bool UpdateGamepadInputState()
{
    HRESULT hr;

    if (g_pkJoystick)
    {
        do
        {
            // Poll the device to read the current state
            hr = g_pkJoystick->Poll();
            if (hr == DIERR_INPUTLOST || hr == DIERR_NOTACQUIRED)
            {
                // DInput is telling us that the input stream has been
                // interrupted. We aren't tracking any state between polls, so
                // we don't have any special reset that needs to be done. We
                // just re-acquire and try again.
                hr = g_pkJoystick->Acquire();
                if ( FAILED(hr) ) 
                {
                    switch(hr)
                    {
                    case DIERR_INVALIDPARAM:
                        {
                        NiOutputDebugString("DirectInput: Poll FAILED, "
                            "thenAcquire() FAILED: DIERR_INVALIDPARAM\n");
                        break;
                        }
                    case DIERR_NOTACQUIRED:
                        {
                        NiOutputDebugString("DirectInput: Poll FAILED, "
                            "thenAcquire() FAILED: DIERR_NOTACQUIRED\n");
                        break;
                        }
                    case DIERR_OTHERAPPHASPRIO:
                        // Commented out because this error swamps the 
                        // output window when debugging and we switch apps
                        //{
                        //NiOutputDebugString("DirectInput:  Poll FAILED, "
                        //"thenAcquire() FAILED: DIERR_OTHERAPPHASPRIO\n");
                        //}
                        break;
                    default:
                        {
                        NiOutputDebugString("DirectInput:  Poll FAILED, "
                            "thenAcquire() FAILED: Unknown DIERR\n");
                        }
                        break;
                    }
                    // Switching apps will cause a non-fatal 
                    // DIERR_OTHERAPPHASPRIO 
                    // this hr OK since we get the device back when we 
                    // switch back
                    return true;
                }
            }
            else if (FAILED(hr))
            {
                switch(hr)
                {
                case DIERR_NOTINITIALIZED:
                    {
                    NiOutputDebugString("DirectInput: Poll() FAILED: "
                        "DIERR_NOTINITIALIZED\n");
                    }
                    break;
                default:
                    {
                    NiOutputDebugString("DirectInput: Poll() FAILED: "
                        "DIERR Unknown\n");
                    }
                    break;
                }
                return false;
            }                

            // Get the input's device state
            hr = g_pkJoystick->GetDeviceState(sizeof(DIJOYSTATE), &g_kJS);

            if (hr == DIERR_INPUTLOST)
            {
                // DInput is telling us that the input stream has been
                // interrupted. We aren't tracking any state between polls, so
                // we don't have any special reset that needs to be done. We
                // just re-acquire and try again.
                hr = g_pkJoystick->Acquire();
                if ( FAILED(hr) ) 
                {
                    switch(hr)
                    {
                    case DIERR_INVALIDPARAM:
                        {
                        NiOutputDebugString("DirectInput: Acquire() FAILED: "
                            "DIERR_INVALIDPARAM\n");
                        }
                        break;
                    case DIERR_NOTACQUIRED:
                        {
                        NiOutputDebugString("DirectInput: Acquire() FAILED: "
                            "DIERR_NOTACQUIRED\n");
                        }
                        break;
                    case DIERR_OTHERAPPHASPRIO:
                        //{
                        //NiOutputDebugString("DirectInput:  Acquire() FAILED: "
                        //"DIERR_OTHERAPPHASPRIO\n");
                        //}
                        break;
                    default:
                        {
                        NiOutputDebugString("DirectInput:  Acquire() FAILED: "
                            "Unknown DIERR\n");
                        }
                        break;
                    }
                    return false;
                }
            }
        }
        while (DIERR_INPUTLOST == hr);

        if (FAILED(hr))
            return false;

        // Button and joystick info is now in: DIJOYSTATE g_kJS;

    }
    return true;
}
//---------------------------------------------------------------------------
// Name: EnumJoysticksCallback()
// Desc: Called once for each enumerated joystick. If we find one, create a
//       device interface on it so we can play with it.
//---------------------------------------------------------------------------
BOOL CALLBACK EnumJoysticksCallback(const DIDEVICEINSTANCE* pkDIDInstance,
    VOID* pvContext)
{
    HRESULT hr;

    // Obtain an interface to the enumerated joystick.
    hr = g_pkDI->CreateDeviceEx(pkDIDInstance->guidInstance, 
        IID_IDirectInputDevice2, (VOID**)&g_pkJoystick, NULL);

    // If it failed, then we can't use this joystick. (Maybe the user unplugged
    // it while we were in the middle of enumerating it.)
    if (FAILED(hr)) 
        return DIENUM_CONTINUE;

    // Stop enumeration. Note: we're just taking the first joystick we get. You
    // could store all the enumerated joysticks and let the user pick.
    NiOutputDebugString("DirectInput: EnumJoysticksCallback() has found "
        "a joystick\n");
    return DIENUM_STOP;
}
//---------------------------------------------------------------------------
// Name: EnumAxesCallback()
// Desc: Callback function for enumerating the axes on a joystick
//---------------------------------------------------------------------------
BOOL CALLBACK EnumAxesCallback(const DIDEVICEOBJECTINSTANCE* pkDIDOI, 
    VOID* pvContext )
{
    HWND hDlg = (HWND)pvContext;

    // Set the range for the axis
    DIPROPRANGE kDIPRG; 
    kDIPRG.diph.dwSize       = sizeof(DIPROPRANGE); 
    kDIPRG.diph.dwHeaderSize = sizeof(DIPROPHEADER); 
    kDIPRG.diph.dwHow        = DIPH_BYOFFSET; 
    kDIPRG.diph.dwObj        = pkDIDOI->dwOfs; // Specify the enumerated axis
    kDIPRG.lMin              = NiSceneGamePad::GetAxisMinimum(); 
    kDIPRG.lMax              = NiSceneGamePad::GetAxisMaximum(); 
    if (FAILED(g_pkJoystick->SetProperty(DIPROP_RANGE, &kDIPRG.diph)))
    {
        NiOutputDebugString("DirectInput: EnumAxesCallback(), "
            "SetProperty(DIPROP_RANGE) SetFAILED\n");
        return DIENUM_STOP;
    }

    // Set the deadzone
    DIPROPDWORD kDIPDW;
    kDIPDW.diph.dwSize       = sizeof(DIPROPDWORD);
    kDIPDW.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    kDIPDW.diph.dwHow        = DIPH_BYOFFSET; 
    kDIPDW.diph.dwObj        = pkDIDOI->dwOfs; // Specify the enumerated axis
    kDIPDW.dwData            = unsigned long(10000.0f * 
        float(NiSceneGamePad::GetDeadZonePercentage()) / 100.0f);
                            //range (based on a 10,000 range)
    // Set the range for the axis
    if (FAILED(g_pkJoystick->SetProperty(DIPROP_DEADZONE, &kDIPDW.diph)))
    {
        NiOutputDebugString("DirectInput: EnumAxesCallback(), "
            "SetProperty(DIPROP_DEADZONE) FAILED\n");
    }

    return DIENUM_CONTINUE;
}
//---------------------------------------------------------------------------
// Name: InitDirectInput()
// Desc: Initialize the DirectInput variables.
//---------------------------------------------------------------------------
bool InitDirectInput(NiInstanceRef kInstanceRef, NiWindowRef kWindowRef)
{
    HRESULT hr;

    NiOutputDebugString("Entered InitDirectInput()\n");

    if (g_pkDI)
    {
        NiOutputDebugString("DirectInput: DirectInput previously allocated\n");
        return true;
    }

    // Register with the DirectInput subsystem and get a pointer
    // to a IDirectInput interface we can use.
    typedef HRESULT (WINAPI * NILPDIRECTINPUTCREATEEXA)
        ( HINSTANCE, DWORD, REFIID, LPVOID *, LPUNKNOWN);

    NILPDIRECTINPUTCREATEEXA pDirectInputCreateEx = NULL;

    g_hDInputDLL = LoadLibrary("Dinput.dll");
    if (g_hDInputDLL)
    {
        // Find the DDraw enumeration function, and call it
        // This function is statically linked into DX6 and above, but
        // not on NT4.0.  So, we need to query it
        pDirectInputCreateEx = (NILPDIRECTINPUTCREATEEXA)
            GetProcAddress( g_hDInputDLL, "DirectInputCreateEx" );

        if (!pDirectInputCreateEx)
        {
            NiOutputDebugString("DirectInput: Could not find "
                "DirectInputCreateEx\n");
            return false;
        }
    }
    else
    {
        NiOutputDebugString("DirectInput: Could not find DInput.dll\n");
        return false;
    }

    // Register with the DirectInput subsystem and get a pointer
    // to a IDirectInput interface we can use.
    if (hr = (*pDirectInputCreateEx)( kInstanceRef, 
        DIRECTINPUT_VERSION, IID_IDirectInput7, (LPVOID*)&g_pkDI, NULL ))
    {
        NiOutputDebugString("DirectInput: DirectInputCreateEx FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: DirectInputCreateEx PASSED\n");

    // Look for a simple joystick we can use for this sample program.
    hr = g_pkDI->EnumDevices( DIDEVTYPE_JOYSTICK, EnumJoysticksCallback,
                             NULL, DIEDFL_ATTACHEDONLY );
    if ( FAILED(hr) )
    {
        NiOutputDebugString("DirectInput: EnumDevices FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: EnumDevices PASSED\n");

    // Make sure we got a joystick
    if (g_pkJoystick == NULL)
    {
        //MessageBox( NULL, "Joystick not found", "DInput Sample", 
        //           MB_ICONERROR | MB_OK );
        NiOutputDebugString("DirectInput: Joystick NOT found; "
            "EnumJoysticksCallback() FAILED\n");
        return false;
    }

    // Set the data format to "simple joystick" - a predefined data format 
    //
    // A data format specifies which controls on a device we are interested in,
    // and how they should be reported. This tells DInput that we will be
    // passing a DIJOYSTATE structure to IDirectInputDevice::GetDeviceState().
    hr = g_pkJoystick->SetDataFormat( &c_dfDIJoystick );
    if ( FAILED(hr) ) 
    {
        NiOutputDebugString("DirectInput: Joystick SetDataFormat FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: Joystick SetDataFormat PASSED\n");

    // Set the cooperative level to let DInput know how this device should
    // interact with the system and with other DInput applications.
    NiWindowRef pkWnd;
    pkWnd = kWindowRef;

    hr = g_pkJoystick->SetCooperativeLevel( pkWnd, 
        DISCL_NONEXCLUSIVE|DISCL_FOREGROUND );
    if ( FAILED(hr) )
    {
        NiOutputDebugString("DirectInput: Joystick SetCooperativeLevel "
            "FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: Joystick SetCooperativeLevel PASSED\n");

    // Determine how many axis the joystick has (so we don't error out setting
    // properties for unavailable axis)
    g_kDIDevCaps.dwSize = sizeof(DIDEVCAPS);
    hr = g_pkJoystick->GetCapabilities(&g_kDIDevCaps);
    if ( FAILED(hr) )
    {
        NiOutputDebugString("DirectInput: Joystick GetCapabilities FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: Joystick GetCapabilities PASSED\n");

    // Enumerate the axes of the joyctick and set the range of each axis. Note:
    // we could just use the defaults, but we're just trying to show an example
    // of enumerating device objects (axes, buttons, etc.).

    hr = g_pkJoystick->EnumObjects( EnumAxesCallback, (VOID*)pkWnd, 
        DIDFT_AXIS );
    if ( FAILED(hr) )
    {
        NiOutputDebugString("DirectInput: Joystick EnumObjects(EnumAxes) "
            "FAILED\n");
        return false;
    }
    NiOutputDebugString("DirectInput: Joystick EnumObjects(EnumAxes) "
        "PASSED\n");

    // Initial acquire
    hr = g_pkJoystick->Acquire();
    if (FAILED(hr))
    {
        switch(hr)
        {
        case DIERR_INVALIDPARAM:
            {
            NiOutputDebugString("DirectInput: Initial Acquire() FAILED: "
                "DIERR_INVALIDPARAM\n");
            }
            break;
        case DIERR_NOTACQUIRED:
            {
            NiOutputDebugString("DirectInput: Initial Acquire() FAILED: "
                "DIERR_NOTACQUIRED\n");
            }
            break;
        case DIERR_OTHERAPPHASPRIO:
            {
            NiOutputDebugString("DirectInput: Initial Acquire() FAILED: "
                "DIERR_OTHERAPPHASPRIO\n");
            }
            break;
        default:
            {
            NiOutputDebugString("DirectInput: Initial Acquire() FAILED: "
                "Unknown DIERR\n");
            }
            break;
        }
        return false;
    }

    // Initial poll
    hr = g_pkJoystick->Poll();
    if (FAILED(hr))
    {
        switch(hr)
        {
        case DIERR_INPUTLOST:
            {
            NiOutputDebugString("DirectInput: Initial Poll() FAILED: "
                "DIERR_INPUTLOST\n");
            break;
            }
        case DIERR_NOTACQUIRED:
            {
            NiOutputDebugString("DirectInput: Initial Poll() FAILED: "
                "DIERR_NOTACQUIRED\n");
            break;
            }
        case DIERR_NOTINITIALIZED:
            {
            NiOutputDebugString("DirectInput: Initial Poll() FAILED: "
                "DIERR_NOTINITIALIZED\n");
            break;
            }
        default:
            {
            NiOutputDebugString("DirectInput: Initial Poll() FAILED: "
                "DIERR Unknown\n");
            }
            break;
        }
        return false;
    }
    NiOutputDebugString("DirectInput: Initial Poll() PASSED\n");

    return true;
}
//---------------------------------------------------------------------------
// Name: FreeDirectInput()
// Desc: Initialize the DirectInput variables.
//---------------------------------------------------------------------------
bool FreeDirectInput()
{
    NiOutputDebugString("\nEntered FreeDirectInput()\n");

    // Unacquire and release any DirectInputDevice objects.
    if ( g_pkJoystick != NULL ) 
    {
        // Unacquire the device one last time just in case 
        // the app tried to exit while the device is still acquired.
        g_pkJoystick->Unacquire();
        g_pkJoystick->Release();
        g_pkJoystick = NULL;
        NiOutputDebugString("DirectInput: Joystick released\n");
    }

    // Release any DirectInput objects.
    if ( g_pkDI ) 
    {
        g_pkDI->Release();
        g_pkDI = NULL;
        NiOutputDebugString("DirectInput: Interface released\n");
    }

    if (g_hDInputDLL)
    {
        FreeLibrary(g_hDInputDLL);
        g_hDInputDLL = NULL;
    }

    NiOutputDebugString("Exited FreeDirectInput()\n");
    return true;
}
//---------------------------------------------------------------------------
//  END DirectInput-specific data and code
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
NiSceneGamePad::NiSceneGamePad(NiInstanceRef kInstanceRef, 
    NiWindowRef kWindowRef, unsigned int uiPort, unsigned int uiSlot,
    bool bUseDirectInput, unsigned int uiNumButtons, 
    unsigned int uiNumAnalog) : NiDevice(uiNumButtons, false)
{
    m_bIsOpen = false;
    m_uiNumButtons = uiNumButtons;
    m_uiNumAnalog = uiNumAnalog;
    gs_bUseDirectInput = bUseDirectInput;

    m_ppkNiPadButton = new PadButton*[m_uiNumButtons];
    m_ppkNiPadAnalog = new PadAnalog*[m_uiNumAnalog];
    
    unsigned int ui;
    unsigned int uiMask;
    for (ui = 0; ui < m_uiNumButtons; ui++)
    {
        uiMask = 1 << ui;
        
        m_ppkNiPadButton[ui] = new PadButton(uiMask);
        assert(m_ppkNiPadButton[ui]);
    }

    for (ui = 0; ui < m_uiNumAnalog; ui++)
    {
        m_ppkNiPadAnalog[ui] = new PadAnalog();
        assert(m_ppkNiPadAnalog[ui]);
    }
    
    m_lModifier = GMOD_NONE;
    m_uiButton = 0;
    m_fLastUpdate = 0.0f;

    // If using DirectInput, the app itself must Open() the gamepad.
    // DirectInput needs a pWnd, and it is not available at this point
    // in the startup.
    if (!gs_bUseDirectInput)
    {
        m_bIsOpen = Open(kInstanceRef, kWindowRef );
    }

    for (int i = 0; i < GPAD_ANALOG_ALL; i++)
    {
        m_aucPrevX[i] = ANALOG_VALUE_NONE;
        m_aucPrevY[i] = ANALOG_VALUE_NONE;
        m_aeStickDeviceState[i] = NiDevice::NOT_PRESSED;
    }
    
}
//---------------------------------------------------------------------------
NiSceneGamePad::~NiSceneGamePad()
{
    Close();
 
    if (m_ppkNiPadButton)
    {
        for (unsigned int ui = 0; ui < m_uiNumButtons; ui++)
            delete m_ppkNiPadButton[ui];
        
        delete [] m_ppkNiPadButton;
    }

    if (m_ppkNiPadAnalog)
    {
        for (unsigned int i = 0; i < m_uiNumAnalog; i++)
            delete m_ppkNiPadAnalog[i];
        
        delete [] m_ppkNiPadAnalog;
    }
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::Open(NiInstanceRef kInstanceRef, NiWindowRef kWindowRef,
    unsigned char ucMinValue, unsigned char ucMaxValue,
    unsigned char ucPercentDeadzone, unsigned int& uiButtonCount, 
    unsigned int& uiJoyStickCount, unsigned int& uiAxisCount)
{
    if (!gs_bUseDirectInput)
    {
        m_bIsOpen = false;
        return false;
    }

    bool bSuccess;

    assert(ucPercentDeadzone >= 0 && ucPercentDeadzone <= 100);

    ms_ucAxisMin = ucMinValue;
    ms_ucAxisMax = ucMaxValue;
    ms_ucPercentageDeadzone = ucPercentDeadzone;
    ms_ucDeadzone = unsigned char((float(ucMaxValue) - float(ucMinValue)) *
        float(ucPercentDeadzone)/100.0f);

    NiOutputDebugString("\nEntered NiSceneGamePad::Open()\n");
    bSuccess = InitDirectInput( kInstanceRef, kWindowRef );
    if (bSuccess)
    {
        // Fill in values
        uiButtonCount = g_kDIDevCaps.dwButtons;
        uiJoyStickCount = (g_kDIDevCaps.dwAxes)/2; // Assumed 2 axes per stick. Bogus? Sometimes.
        uiAxisCount = g_kDIDevCaps.dwAxes;
        m_uiNumAnalog = uiJoyStickCount;
        NiOutputDebugString("Exited InitDirectInput(): PASSED\n");
    }
    else
    {
        NiOutputDebugString("Exited InitDirectInput(): FAILED\n");
        FreeDirectInput();
    }
    NiOutputDebugString("Exited NiSceneGamePad::Open()\n\n");
    m_bIsOpen = bSuccess;
    return bSuccess;
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::Open(NiInstanceRef kInstanceRef, NiWindowRef kWindowRef)
{
    if (!gs_bUseDirectInput)
    {
        m_bIsOpen = false;
        return false;
    }

    unsigned int uiButtonCount, uiJoyStickCount, uiAxisCount;

    return Open(kInstanceRef, kWindowRef , 0, 255, 10, uiButtonCount, 
        uiJoyStickCount, uiAxisCount);
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::Close()
{
    if (!gs_bUseDirectInput)
    {
        m_bIsOpen = false;
        return false;
    }

    bool bErr;

    NiOutputDebugString("\nEntered NiSceneGamePad::Close()\n");
    bErr = FreeDirectInput();
    NiOutputDebugString("\nExited NiSceneGamePad::Close()\n\n");
    m_bIsOpen = bErr;
    return bErr;
}
//---------------------------------------------------------------------------
unsigned int NiSceneGamePad::NiTranslateButtonCode(unsigned int uiInput)
{
    unsigned int uiNiButton  = GMOD_NONE;

    if (gs_bUseDirectInput)
    {
        long lPOVvalue;

        // Translate button codes and Hammerhead hat to button codes
        lPOVvalue = g_kJS.rgdwPOV[0];   // Hammerhead has 1
        switch(lPOVvalue)
        {
            case 0:
                uiNiButton |= GMOD_LUP;
                break;
            case 4500:
                uiNiButton |= GMOD_LUP;
                uiNiButton |= GMOD_LRIGHT;
                break;
            case 9000:
                uiNiButton |= GMOD_LRIGHT;
                break;
            case 13500:
                uiNiButton |= GMOD_LRIGHT;
                uiNiButton |= GMOD_LDOWN;
                break;
            case 18000:
                uiNiButton |= GMOD_LDOWN;
                break;
            case 22500:
                uiNiButton |= GMOD_LDOWN;
                uiNiButton |= GMOD_LLEFT;
                break;
            case 27000:
                uiNiButton |= GMOD_LLEFT;
                break;
            case 31500:
                uiNiButton |= GMOD_LLEFT;
                uiNiButton |= GMOD_LUP;
                break;
            default:
                break;
        }

        if (g_kJS.rgbButtons[1])
        {
            uiNiButton |= GMOD_RUP;
        }

        if (g_kJS.rgbButtons[0])
        {
            uiNiButton |= GMOD_RLEFT;
        }

        if (g_kJS.rgbButtons[4])
        {
            uiNiButton |= GMOD_RRIGHT;
        }

        if (g_kJS.rgbButtons[3])
        {
            uiNiButton |= GMOD_RDOWN;
        }

        if (g_kJS.rgbButtons[6])
        {
            uiNiButton |= GMOD_L1;
        }

        if (g_kJS.rgbButtons[8])
        {
            uiNiButton |= GMOD_L2;
        }

        if (g_kJS.rgbButtons[7])
        {
            uiNiButton |= GMOD_R1;
        }

        if (g_kJS.rgbButtons[9])
        {
            uiNiButton |= GMOD_R2;
        }

        if (g_kJS.rgbButtons[2])
        {
            uiNiButton |= GMOD_SELECT;
        }

        if (g_kJS.rgbButtons[5])
        {
            uiNiButton |= GMOD_START;
        }
    }

    return uiNiButton;
}
//---------------------------------------------------------------------------
inline NiSceneGamePad::PadButton* NiSceneGamePad::GrabPadButton(Button eButton)
{
    PadButton* pkButton = NULL;
    
    if ((eButton >= GPAD_BUTTON_LUP) &&
        (eButton <= GPAD_BUTTON_SELECT))
    {
        pkButton = m_ppkNiPadButton[eButton];
    }
        
    return pkButton;
}
//---------------------------------------------------------------------------
NiSceneGamePad::PadAnalog* NiSceneGamePad::GrabPadAnalog(AnalogStick eAnalog)
{
    PadAnalog* pkAnalog = NULL;
    
    if ((eAnalog > GPAD_ANALOG_NONE) &&
        (eAnalog < GPAD_ANALOG_ALL))
    {
        pkAnalog = m_ppkNiPadAnalog[eAnalog];
    }
        
    return pkAnalog;
}
//---------------------------------------------------------------------------
long NiSceneGamePad::GetModifiers()
{
    if (gs_bUseDirectInput)
    {
        return m_uiButton;  // Return current state of buttons
    }
    else
    {
        return GMOD_NONE;
    }
}
//---------------------------------------------------------------------------
NiSceneGamePad::PressType NiSceneGamePad::SetButtonPressType(Button eButton, 
    PressType m_eType)
{
    PressType eRet = GPAD_BPRESS_SINGLESHOT;
    
    //  Find the button
    PadButton* pkButton = GrabPadButton(eButton);
    
    if (pkButton)
    {
        eRet = pkButton->GetPressType();
        pkButton->SetPressType(m_eType);
    }
    
    return eRet;
}
//---------------------------------------------------------------------------
void NiSceneGamePad::SetButtonPressType(PressType m_eType, Button eButtonStart, 
    unsigned int uiNumButtons)
{
    PadButton* pkButton;
    unsigned int uiIndex = 0;
    
    for (unsigned int ui = (unsigned int)eButtonStart; 
        ui < (unsigned int)eButtonStart + uiNumButtons; ui++)
    {
        pkButton = GrabPadButton((Button)ui);
        if (pkButton)
            pkButton->SetPressType(m_eType);
        uiIndex++;
    }
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::ButtonIsDown(Button eButton, long* plModifiers)
{
    bool bPressed = false;
    PadButton* pkButton;
    
    pkButton = GrabPadButton(eButton);
    if (pkButton)
    {
        if (plModifiers)
        {
            bPressed = pkButton->IsPressed(*plModifiers);
        }
        else
        {
            long m_lModifiers = 0;
            bPressed = pkButton->IsPressed(m_lModifiers);
        }
    }        

    return bPressed;
}
//---------------------------------------------------------------------------
void NiSceneGamePad::RecordButtonPress(Button eButton)
{
    DeviceStateChange(NiDevice::PRESSED_EVENT, eButton);
}
//---------------------------------------------------------------------------
void NiSceneGamePad::RecordButtonRelease(Button eButton)
{
    DeviceStateChange(NiDevice::RELEASED_EVENT, eButton);
}
//---------------------------------------------------------------------------
void NiSceneGamePad::Process(NiInstanceRef kInstanceRef, 
    NiWindowRef kWindowRef, float fTime)
{
    if (gs_bUseDirectInput)
    {
        bool bErr;
        unsigned int uiButtons;

        // Poll the stick/pad here
        // Fill in the Ni info
        // Call each time through game loop in target app
        if (g_pkDI)   // Need an interface!
        {
            bErr = UpdateGamepadInputState(); // Info now in: DIJOYSTATE g_kJS
            if (bErr == false)
            {
                FreeDirectInput(); // Bad mojo, maybe controller was unplugged
                return;
            }
        }

        // Construct current state
        uiButtons = NiTranslateButtonCode(0);

        //  Compare and setup press info
        PadButton*   pkButton;
        Button       eBtnVal;
        unsigned int uiMask;
        unsigned int uiOldVal;
        unsigned int uiNewVal;
        bool         bCheck = true;
        unsigned int ui;

        for ( ui = 0; ui < m_uiNumButtons; ui++ )
        {
            uiMask  = ( 1 << ui );
            eBtnVal  = (Button)(ui);

            pkButton = GrabPadButton( eBtnVal );
            if (pkButton)
            {
                uiOldVal = m_uiButton & uiMask;
                uiNewVal = uiButtons & uiMask;
            
                if (pkButton->GetPressType( ) == GPAD_BPRESS_SINGLESHOT)
                {
                    if (uiOldVal != uiNewVal)
                        bCheck = true;
                    else
                        bCheck = false;
                }
                else
                {
                    bCheck = true;
                }

                if ( bCheck )
                {
                    if ( uiNewVal )
                    {
                        RecordButtonPress(eBtnVal);
                        pkButton->SetButtonPressed( m_lModifier );
                        m_lModifier |= uiMask;
                    }
                    else
                    {
                        //  This needs to be done for release!!
                        if ( uiOldVal != uiNewVal )
                        {   
                            m_lModifier &= (~(uiMask));
                            RecordButtonRelease(eBtnVal);
                            pkButton->SetButtonRelease( );
                        
                            //  Need to cycle through and do modifers release
                            PadButton* pkTempBtn = NULL;
                            for (unsigned int uj = 0; uj < m_uiNumButtons; 
                                uj++)
                            {
                                pkTempBtn = GrabPadButton( (Button)uj );
                                if ((pkTempBtn) && (pkTempBtn != pkButton))
                                {
                                    pkTempBtn->RemoveModifiers(uiMask);
                                }
                            }
                        }
                    }
                }
                else
                {
                    /* */
                }
            }            
        }
        m_uiButton  = uiButtons;

        for (ui = 0; ui < m_uiNumAnalog; ui++)
        {
            AnalogStick m_eStick = (AnalogStick)ui;
            PadAnalog* pkAnalog = GrabPadAnalog(m_eStick);

            if (pkAnalog)
            {
                if (m_eStick == GPAD_ANALOG_ONE)
                {
                    pkAnalog->SetHorValue(unsigned char(g_kJS.lX));
                    pkAnalog->SetVerValue(unsigned char(g_kJS.lY));
                }
                else // m_eStick == GPAD_ANALOG_TWO
                {
                    pkAnalog->SetHorValue(unsigned char(g_kJS.lZ));     
                    pkAnalog->SetVerValue(unsigned char(g_kJS.lRz));    
                }
            }
        }
    }

    m_fLastUpdate = fTime;
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::IsAnalog()
{
    if (!gs_bUseDirectInput)
    {
        return false;
    }

    // Assumes axes are always analog
    // This may not always be true
    if (g_kDIDevCaps.dwAxes > 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}    
//---------------------------------------------------------------------------
bool NiSceneGamePad::PollAnalogStick(AnalogStick m_eStick, 
    unsigned char& ucHorz, unsigned char& ucVert)
{
    if (!gs_bUseDirectInput)
    {
        return false;
    }

    if (m_eStick > GPAD_ANALOG_NONE && m_eStick < (int) m_uiNumAnalog)
    {
        PadAnalog* pStick = GrabPadAnalog(m_eStick);
        ucHorz = pStick->GetHorValue();
        ucVert = pStick->GetVerValue();
        return true;
    }
    else
    {
        ucHorz = ANALOG_VALUE_NONE;
        ucVert = ANALOG_VALUE_NONE;
        return false;
    }
}
//---------------------------------------------------------------------------
NiDevice::DeviceState NiSceneGamePad::GetDeviceStateForStick(
    AnalogStick m_eStick)
{
    if (m_eStick > GPAD_ANALOG_NONE && m_eStick < (int) m_uiNumAnalog)
    {
        return m_aeStickDeviceState[m_eStick];
    }
    else 
    {
        return NiDevice::NOT_PRESSED;
    }
}
//---------------------------------------------------------------------------
void NiSceneGamePad::UpdateDevice()
{
    unsigned char ucX;
    unsigned char ucY;
    for (int i = 0; i < (int) GetAnalogStickCount(); i++)
    {
        if (PollAnalogStick((AnalogStick)i, ucX, ucY))
        {
            if (ucX == ANALOG_VALUE_NONE &&
               ucY == ANALOG_VALUE_NONE)
            {
                m_aeStickDeviceState[i] = NOT_PRESSED;
            }
            else
                m_aeStickDeviceState[i] = CONTINUOUS_PRESSED;

            m_aucPrevX[i] = ucX;
            m_aucPrevY[i] = ucY;
        }
    }

    NiDevice::UpdateDevice();
}
//---------------------------------------------------------------------------
void NiSceneGamePad::GetPreviousStickValue(AnalogStick m_eStick, 
    unsigned char& ucHorz, unsigned char& ucVert)
{
    if (m_eStick > GPAD_ANALOG_NONE && m_eStick < (int) m_uiNumAnalog)
    {
        ucHorz = m_aucPrevX[m_eStick];
        ucVert = m_aucPrevY[m_eStick];
    }
    else 
    {
        ucHorz = ANALOG_VALUE_NONE;
        ucVert = ANALOG_VALUE_NONE;
    }
}
//---------------------------------------------------------------------------
bool NiSceneGamePad::IsOpen()
{
    return m_bIsOpen;
}
//---------------------------------------------------------------------------
