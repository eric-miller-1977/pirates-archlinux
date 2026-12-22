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
#include "NiConfigurableUIConstants.h"
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
NiConfigurableUIConstants::NiConfigurableUIConstants()
{
    char* pcStr = "[CONFIGURABLE USER-INTERFACE MAP]";
    m_pcHeader = new char[strlen(pcStr) + 1];
    strcpy(m_pcHeader, pcStr);
    m_pcUserInterfaceTypeStrings = new char*[3];
    m_pcUserInterfaceTypeStrings[0] = "[MOUSE]";
    m_pcUserInterfaceTypeStrings[1] = "[KEYBOARD]";
    m_pcUserInterfaceTypeStrings[2] = "[GAMEPAD]";

    m_pcUserInterfaceSensitivityStrings = new char*[5];
    m_pcUserInterfaceSensitivityStrings[0] = "NOT_PRESSED";
    m_pcUserInterfaceSensitivityStrings[1] = "SINGLE";
    m_pcUserInterfaceSensitivityStrings[2] = "CONTINUOUS";
    m_pcUserInterfaceSensitivityStrings[3] = "RELEASED";
    m_pcUserInterfaceSensitivityStrings[4] = "DOUBLE-CLICK";

    m_pcMouseMovementTypeStrings = new char*[2] ; 
    m_pcMouseMovementTypeStrings[0] = "F/B";    
    m_pcMouseMovementTypeStrings[1] = "L/R";    
    
    m_pcGamePadButtonStrings = 0;
    m_pcGamePadAnalogStickStrings = 0;
    m_pcGamePadAnalogDirectionStrings = 0;
    m_pcGamePadModifiersStrings = 0;
    m_peGamePadModifierCodes=0;

    m_pcVirtualKeyTableStrings = 0;
    m_pcVirtualKeyModifierStrings =0;
    m_pcMouseModifierStrings =0;
    m_peVirtualKeyModifierCodes = 0;
    m_peMouseModifierCodes = 0;

    m_uiUserInterfaceSensitivityStringsSize = 5;
    m_uiUserInterfaceTypeStringsSize = 3;
    m_uiMouseMovementTypeStringsSize = 2;

    m_uiGamePadButtonStringsSize = 0;
    m_uiGamePadAnalogStickStringsSize = 0;
    m_uiGamePadAnalogDirectionStringsSize = 0;
    m_uiGamePadModifiersStringsSize = 0;
    m_uiGamePadModifierCodesSize = 0;

    m_uiVirtualKeyTableStringsSize = 0;
    m_uiVirtualKeyModifierStringsSize = 0;
    m_uiMouseModifierStringsSize = 0;
    m_uiVirtualKeyModifierCodesSize = 0;
    m_uiMouseModifierCodesSize = 0;

    if (m_pcVirtualKeyTableStrings == 0)
    {
        m_uiVirtualKeyTableStringsSize = 256;
        m_pcVirtualKeyTableStrings = new char*[256];
        memset(m_pcVirtualKeyTableStrings, 0, 256 * sizeof(char*));
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NOKEY]         = 
            "NONE\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_BACK_SPACE]    = 
            "BS\0"; // VK_BACK
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_TAB]           = 
            "TAB\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_RETURN]        = 
            "RET\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_ESCAPE]        = 
            "ESC\0"; // VK_ESCAPE = 0x1B
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_CAPS_LOCK]     = 
            "CAP\0"; // VK_CAPITAL

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SHIFT]         = 
            "SHIFT\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_CONTROL]       = 
            "CTL\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_MENU]          = 
            "ALT\0"; 
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_LWIN]          = 
            "LWIN\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_RWIN]          = 
            "RWIN\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_APPS]          = 
            "META\0"; // Meta key
        // Windows 2000 only
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SEMICOLON]     = 
            ";"; // VK_OEM_1 = 0xBA
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_EQUALS]        = 
            "="; // VK_OEM_PLUS = 0xBB
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_COMMA]         = 
            ","; // VK_OEM_COMMA = 0xBC
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_MINUS]         = 
            "-"; // VK_OEM_MINUS = 0xBD
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_PERIOD]        = 
            "."; // VK_OEM_PERIOD = 0xBE
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SLASH]         = 
            "/"; // VK_OEM_2 = 0xBF
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_BACK_QUOTE]    = 
            "'"; // VK_OEM_3 = 0xC0
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_OPEN_BRACKET]  = 
            "["; // VK_OEM_4 = 0xDB
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_BACK_SLASH]    = 
            "\\"; // VK_OEM_5 = 0xDC
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_CLOSE_BRACKET] = 
            "]"; // VK_OEM_6 = 0xDD
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_QUOTE]         = 
            "\""; // VK_OEM_7 = 0xDE
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SPACE]         = 
            "SPACE\0";

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_PAGE_UP]       = 
            "PGUP\0"; // VK_PRIOR
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_PAGE_DOWN]     = 
            "PGDOWN\0"; // VK_NEXT
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_END]           = 
            "END\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_HOME]          = 
            "HOME\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_LEFT]          = 
            "LEFT\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_UP]            = 
            "UP\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_RIGHT ]        = 
            "RIGHT\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_DOWN]          = 
            "DOWN\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_INSERT]        = 
            "INS\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_DELETE ]       = 
            "DEL\0";

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_0]             = 
            "0\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_1]             = 
            "1\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_2]             = 
            "2\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_3]             = 
            "3\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_4]             = 
            "4\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_5]             = 
            "5\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_6]             = 
            "6\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_7]             = 
            "7\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_8]             = 
            "8\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_9]             = 
            "9\0";

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_A]             = 
            "A\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_B]             = 
            "B\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_C]             = 
            "C\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_D]             = 
            "D\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_E]             = 
            "E\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F]             = 
            "F\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_G]             = 
            "G\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_H]             = 
            "H\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_I]             = 
            "I\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_J]             = 
            "J\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_K]             = 
            "K\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_L]             = 
            "L\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_M]             = 
            "M\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_N]             = 
            "N\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_O]             = 
            "O\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_P]             = 
            "P\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_Q]             = 
            "Q\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_R]             = 
            "R\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_S]             = 
            "S\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_T]             = 
            "T\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_U]             = 
            "U\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_V]             = 
            "V\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_W]             = 
            "W\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_X]             = 
            "X\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_Y]             = 
            "Y\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_Z]             = 
            "Z\0";
        
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMLOCK]       = 
            "NUM\0"; // VK_NUMLOCK = 0x90
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD0]       = 
            "NP0\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD1]       = 
            "NP1\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD2]       = 
            "NP2\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD3]       = 
            "NP3\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD4]       = 
            "NP4\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD5]       = 
            "NP5\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD6]       = 
            "NP6\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD7]       = 
            "NP7\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD8]       = 
            "NP8\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_NUMPAD9]       = 
            "NP9\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_MULTIPLY]      = 
            "MUL\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_ADD]           = 
            "PLS\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SUBTRACT]      = 
            "SUB\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_DECIMAL]       = 
            "DEC\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_DIVIDE]        = 
            "DIV\0";

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F1]            = 
            "F1\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F2]            = 
            "F2\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F3]            = 
            "F3\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F4]            = 
            "F4\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F5]            = 
            "F5\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F6]            = 
            "F6\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F7]            = 
            "F7\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F8]            = 
            "F8\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F9]            = 
            "F9\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F10]           = 
            "F10\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F11]           = 
            "F11\0";
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_F12]           = 
            "F12\0";

        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_PRINTSCREEN]   = 
            "PRNT\0"; // VK_SNAPSHOT
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_SCROLL_LOCK]   = 
            "SCROLL\0"; // VK_OEM_SCROLL = 0x91
        m_pcVirtualKeyTableStrings[NiSceneKeyboard::KEY_PAUSE]         = 
            "PAUSE\0";
    }


    if (m_pcVirtualKeyModifierStrings == 0)
    {
        m_uiVirtualKeyModifierStringsSize = 6;
        m_pcVirtualKeyModifierStrings = new char*[8];
        memset(m_pcVirtualKeyModifierStrings, 0, 8 * sizeof(char*));
        m_pcVirtualKeyModifierStrings[0] = "\0";
        m_pcVirtualKeyModifierStrings[1] = "CTL\0";
        m_pcVirtualKeyModifierStrings[2] = "ALT\0";
        m_pcVirtualKeyModifierStrings[3] = "WIN\0";
        m_pcVirtualKeyModifierStrings[4] = "SHIFT\0";
        m_pcVirtualKeyModifierStrings[5] = "CAP\0";
    }

    if (m_peVirtualKeyModifierCodes == 0)
    {
        m_uiVirtualKeyModifierCodesSize = 6;
        m_peVirtualKeyModifierCodes = new NiSceneKeyboard::Modifiers[8];
        memset(m_peVirtualKeyModifierCodes, 0, 8 * sizeof(char*));
        m_peVirtualKeyModifierCodes[0] = NiSceneKeyboard::KMOD_NONE;
        m_peVirtualKeyModifierCodes[1] = NiSceneKeyboard::KMOD_CONTROL;
        m_peVirtualKeyModifierCodes[2] = NiSceneKeyboard::KMOD_MENU;
        m_peVirtualKeyModifierCodes[3] = NiSceneKeyboard::KMOD_WIN;
        m_peVirtualKeyModifierCodes[4] = NiSceneKeyboard::KMOD_SHIFT;
        m_peVirtualKeyModifierCodes[5] = NiSceneKeyboard::KMOD_CAPS_LOCK;
    }

    if (m_pcMouseModifierStrings==0)
    {      
        m_uiMouseModifierStringsSize = 9;
        m_pcMouseModifierStrings = new char* [9];
        memset(m_pcMouseModifierStrings, 0, 9 * sizeof(char*));
        m_pcMouseModifierStrings[0]     = "NONE\0";
        m_pcMouseModifierStrings[1]     = "CTL\0";
        m_pcMouseModifierStrings[2]     = "ALT\0";
        m_pcMouseModifierStrings[3]     = "WIN\0"; 
        m_pcMouseModifierStrings[4]     = "SHIFT\0";
        m_pcMouseModifierStrings[5]     = "L_BUTTON\0";
        m_pcMouseModifierStrings[6]     = "R_BUTTON\0";
        m_pcMouseModifierStrings[7]     = "M_BUTTON\0";
        m_pcMouseModifierStrings[8]     = "WHEEL\0";
    }


    if (m_peMouseModifierCodes == 0)
    {
        m_uiMouseModifierCodesSize = 9;
        m_peMouseModifierCodes = new NiSceneMouse::Modifiers[9];
        memset(m_peMouseModifierCodes, 0, 9 * sizeof(char*));

        m_peMouseModifierCodes[0] = NiSceneMouse::MMOD_NONE;
        m_peMouseModifierCodes[1] = NiSceneMouse::MMOD_CONTROL;
        m_peMouseModifierCodes[2] = NiSceneMouse::MMOD_MENU;
        m_peMouseModifierCodes[3] = NiSceneMouse::MMOD_WIN;
        m_peMouseModifierCodes[4] = NiSceneMouse::MMOD_SHIFT;
        m_peMouseModifierCodes[5] = NiSceneMouse::MMOD_LEFT;
        m_peMouseModifierCodes[6] = NiSceneMouse::MMOD_RIGHT;
        m_peMouseModifierCodes[7] = NiSceneMouse::MMOD_MIDDLE;
        m_peMouseModifierCodes[8] = NiSceneMouse::MMOD_WHEEL;

    }

    if (m_pcGamePadButtonStrings == 0)
    {
        const unsigned int uiSize = NiSceneGamePad::GPAD_BUTTON_ENDOFLIST;
        m_uiGamePadButtonStringsSize = uiSize;
        m_pcGamePadButtonStrings = 
            new char* [uiSize];
        memset(m_pcGamePadButtonStrings, 0, uiSize * sizeof(char*));
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_LUP]     = 
            "LUP\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_LDOWN]   = 
            "LDOWN\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_LLEFT]   = 
            "LLEFT\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_LRIGHT]  = 
            "LRIGHT\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_L1]      = 
            "L1\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_L2]      = 
            "L2\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_R1]      = 
            "R1\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_R2]      = 
            "R2\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_RUP]     = 
            "RUP\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_RDOWN]   = 
            "RDOWN\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_RLEFT]   = 
            "RLEFT\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_RRIGHT]  = 
            "RRIGHT\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_A]       = 
            "A\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_B]       = 
            "B\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_START]   = 
            "START\0"; 
        m_pcGamePadButtonStrings[NiSceneGamePad::GPAD_BUTTON_SELECT]  = 
            "SELECT\0"; 
    }

    if (m_pcGamePadAnalogStickStrings == 0)
    {
        const unsigned int uiSize = NiSceneGamePad::GPAD_ANALOG_ALL;
        m_uiGamePadAnalogStickStringsSize = uiSize;
        m_pcGamePadAnalogStickStrings = 
            new char* [uiSize];
        memset(m_pcGamePadAnalogStickStrings, 0, uiSize * sizeof(char*));
        m_pcGamePadAnalogStickStrings[NiSceneGamePad::GPAD_ANALOG_ONE] = 
            "ANALOG1\0"; 
        m_pcGamePadAnalogStickStrings[NiSceneGamePad::GPAD_ANALOG_TWO] = 
            "ANALOG2\0"; 
        m_pcGamePadAnalogStickStrings[NiSceneGamePad::GPAD_ANALOG_THREE] = 
            "ANALOG3\0"; 
        m_pcGamePadAnalogStickStrings[NiSceneGamePad::GPAD_ANALOG_FOUR] = 
            "ANALOG4\0"; 
     }

    if (m_pcGamePadAnalogDirectionStrings == 0)
    {
        const unsigned int uiSize = NiSceneGamePad::GPAD_ANALOG_DIR_BOTH + 1;
        m_uiGamePadAnalogDirectionStringsSize = uiSize;
        m_pcGamePadAnalogDirectionStrings = 
            new char* [uiSize];
        memset(m_pcGamePadAnalogDirectionStrings, 0, uiSize * sizeof(char*));
        m_pcGamePadAnalogDirectionStrings[NiSceneGamePad::GPAD_ANALOG_DIR_NONE]
            = "\0"; 
        m_pcGamePadAnalogDirectionStrings[NiSceneGamePad::GPAD_ANALOG_DIR_HORZ]
            = "DIR_HORZ\0";
        m_pcGamePadAnalogDirectionStrings[NiSceneGamePad::GPAD_ANALOG_DIR_VERT]
            = "DIR_VERT\0";
        m_pcGamePadAnalogDirectionStrings[NiSceneGamePad::GPAD_ANALOG_DIR_BOTH]
            = "DIR_BOTH\0";
    }

    if (m_pcGamePadModifiersStrings == 0)
    {
        const unsigned int uiSize = 17;
        m_uiGamePadModifiersStringsSize = uiSize;
        m_pcGamePadModifiersStrings = 
            new char* [uiSize];
        memset(m_pcGamePadModifiersStrings, 0, uiSize * sizeof(char*));

        m_pcGamePadModifiersStrings[ 0] = "NONE\0";
        m_pcGamePadModifiersStrings[ 1] = "LUP\0";
        m_pcGamePadModifiersStrings[ 2] = "LDOWN\0";
        m_pcGamePadModifiersStrings[ 3] = "LLEFT\0";
        m_pcGamePadModifiersStrings[ 4] = "LRIGHT\0";
        m_pcGamePadModifiersStrings[ 5] = "L1\0";
        m_pcGamePadModifiersStrings[ 6] = "L2\0";
        m_pcGamePadModifiersStrings[ 7] = "R1\0";
        m_pcGamePadModifiersStrings[ 8] = "R2\0";
        m_pcGamePadModifiersStrings[ 9] = "RUP\0";
        m_pcGamePadModifiersStrings[10] = "RDOWN\0";
        m_pcGamePadModifiersStrings[11] = "RLEFT\0";
        m_pcGamePadModifiersStrings[12] = "RRIGHT\0";
        m_pcGamePadModifiersStrings[13] = "A\0";
        m_pcGamePadModifiersStrings[14] = "B\0";
        m_pcGamePadModifiersStrings[15] = "START\0";
        m_pcGamePadModifiersStrings[16] = "SELECT\0";
    }

    if (m_peGamePadModifierCodes == 0)
    {
        m_peGamePadModifierCodes = new NiSceneGamePad::Modifiers[17];
        m_uiGamePadModifierCodesSize = 17;
        memset(m_peGamePadModifierCodes, 0, 17 * 
                                        sizeof(NiSceneGamePad::Modifiers));
        m_peGamePadModifierCodes[0]  = NiSceneGamePad::GMOD_NONE; 
        m_peGamePadModifierCodes[1]  = NiSceneGamePad::GMOD_LUP;
        m_peGamePadModifierCodes[2]  = NiSceneGamePad::GMOD_LDOWN; 
        m_peGamePadModifierCodes[3]  = NiSceneGamePad::GMOD_LLEFT;
        m_peGamePadModifierCodes[4]  = NiSceneGamePad::GMOD_LRIGHT; 
        m_peGamePadModifierCodes[5]  = NiSceneGamePad::GMOD_L1;
        m_peGamePadModifierCodes[6]  = NiSceneGamePad::GMOD_L2; 
        m_peGamePadModifierCodes[7]  = NiSceneGamePad::GMOD_R1; 
        m_peGamePadModifierCodes[8]  = NiSceneGamePad::GMOD_R2; 
        m_peGamePadModifierCodes[9]  = NiSceneGamePad::GMOD_RUP;
        m_peGamePadModifierCodes[10] = NiSceneGamePad::GMOD_RDOWN;
        m_peGamePadModifierCodes[11] = NiSceneGamePad::GMOD_RLEFT; 
        m_peGamePadModifierCodes[12] = NiSceneGamePad::GMOD_RRIGHT;
        m_peGamePadModifierCodes[13] = NiSceneGamePad::GMOD_A; 
        m_peGamePadModifierCodes[14] = NiSceneGamePad::GMOD_B;
        m_peGamePadModifierCodes[15] = NiSceneGamePad::GMOD_START;
        m_peGamePadModifierCodes[16] = NiSceneGamePad::GMOD_SELECT;
    }
}
//---------------------------------------------------------------------------
NiConfigurableUIConstants::~NiConfigurableUIConstants()
{
    delete [] m_pcMouseModifierStrings;
    m_pcMouseModifierStrings = NULL;
    delete [] m_pcVirtualKeyModifierStrings;
    m_pcVirtualKeyModifierStrings = NULL;
    delete [] m_pcVirtualKeyTableStrings;
    m_pcVirtualKeyTableStrings = NULL;
    delete m_peVirtualKeyModifierCodes;
    m_peVirtualKeyModifierCodes = NULL;
    delete m_peMouseModifierCodes;
    m_peMouseModifierCodes = NULL;
    delete [] m_pcGamePadAnalogDirectionStrings;
    m_pcGamePadAnalogDirectionStrings = NULL;
    delete [] m_pcGamePadAnalogStickStrings;
    m_pcGamePadAnalogStickStrings = NULL;
    delete [] m_pcGamePadButtonStrings;
    m_pcGamePadButtonStrings = NULL;
    delete [] m_pcGamePadModifiersStrings;
    m_pcGamePadModifiersStrings = NULL;
    delete m_peGamePadModifierCodes;
    m_peGamePadModifierCodes = NULL;
    delete m_pcHeader;
    delete [] m_pcUserInterfaceTypeStrings;
    delete [] m_pcUserInterfaceSensitivityStrings;
    delete [] m_pcMouseMovementTypeStrings; 
}
//---------------------------------------------------------------------------
// Sensitivity Enumeration Tools
const char* NiConfigurableUIConstants::GetSensitivityString(unsigned int ui)
{
    if (GetSensitivityCount() <= ui)
        return NULL;
    else
        return m_pcUserInterfaceSensitivityStrings[ui];
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetSensitivityString(
    NiDevice::DeviceState eType)
{
    if (eType != NiDevice::DEVICE_ERROR)
        return GetSensitivityString((unsigned int)eType);
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiDevice::DeviceState NiConfigurableUIConstants::GetSensitivity(
    char* pcString)
{
    for (int i = 0; i < (int)GetSensitivityCount(); i++)
    {
        if (NiStricmp(GetSensitivityString(i), pcString) == 0)
            return (NiDevice::DeviceState)i;
    }

    return NiDevice::DEVICE_ERROR;
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetSensitivityCount()
{
    return m_uiUserInterfaceSensitivityStringsSize;
}
//---------------------------------------------------------------------------
// User Interface Enumeration Tools
const char* NiConfigurableUIConstants::GetUITypeString(unsigned int ui)
{
    if (GetMouseModifierCount() <= ui)
        return NULL;
    else
        return m_pcUserInterfaceTypeStrings[ui];   
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetUITypeString(
    NiSceneCommandInfo::UserInterfaceType eType)
{
    if (eType != NiSceneCommandInfo::UI_TYPE_NONE)
        return GetUITypeString((unsigned int)eType);
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiSceneCommandInfo::UserInterfaceType NiConfigurableUIConstants::GetUIType(
    char* pcString)
{
    for (int i = 0; i < (int) GetUITypeCount(); i++)
    {
        if (NiStricmp(GetUITypeString(i), pcString) == 0)
            return (NiSceneCommandInfo::UserInterfaceType)i;
    }

    return NiSceneCommandInfo::UI_TYPE_NONE;
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetUITypeCount()
{
    return m_uiUserInterfaceTypeStringsSize;
}
//---------------------------------------------------------------------------
// Virtual KeyTable Enumeration Tools
const char* NiConfigurableUIConstants::GetKeyTableString(unsigned int ui)
{
    if (GetKeyTableCount() <= ui)
        return NULL;
    else
        return m_pcVirtualKeyTableStrings[ui];
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetKeyTableString(
    NiSceneKeyboard::KeyCode eType)
{
    NiSceneKeyboard::KeyCode* pkKeyTable = 
        NiSceneKeyboard::GetVirtualKeyTable();
    unsigned int ui = pkKeyTable[(int)eType];
    return GetKeyTableString(ui);
}
//---------------------------------------------------------------------------
NiSceneKeyboard::KeyCode NiConfigurableUIConstants::GetKey(char* pcString)
{
    NiSceneKeyboard::KeyCode* pkKeyTable = 
        NiSceneKeyboard::GetVirtualKeyTable();
    for (unsigned int ui = 0; ui < GetKeyTableCount(); ui++)
    {
        const char* pcKey = GetKeyTableString(ui);
        if (pcKey != NULL && NiStricmp(pcKey, pcString) == 0)
            return pkKeyTable[ui];
    }
    return pkKeyTable[0];
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetKeyTableCount()
{
    return m_uiVirtualKeyTableStringsSize;
}
//---------------------------------------------------------------------------
// Virtual Key Modifiers Enumeration Tools
const char* NiConfigurableUIConstants::GetKeyModifierString(unsigned int ui)
{
    if (GetKeyModifierCount() <= ui)
        return NULL;
    else
        return m_pcVirtualKeyModifierStrings[ui];    
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetKeyModifierString(
    NiSceneKeyboard::Modifiers eType)
{
    unsigned int ui = 0;
    switch(eType)
    {
    default:
    case NiSceneKeyboard::KMOD_NONE:
        ui = 0;
        break;
    case NiSceneKeyboard::KMOD_CONTROL:
        ui = 1;
        break;
    case NiSceneKeyboard::KMOD_MENU:   
        ui = 2;
        break;
    case NiSceneKeyboard::KMOD_WIN:    
        ui = 3;
        break;
    case NiSceneKeyboard::KMOD_SHIFT:  
        ui = 4;
        break;
    case NiSceneKeyboard::KMOD_CAPS_LOCK:
        ui = 5;
        break;
    }
    return GetKeyModifierString(ui);
}
//---------------------------------------------------------------------------
NiSceneKeyboard::Modifiers NiConfigurableUIConstants::GetKeyModifier(
    char* pcString)
{
    for (int i = 0; i < (int) GetKeyModifierCount(); i++)
    {
        if (NiStricmp(GetKeyModifierString(i), pcString) == 0)
            return m_peVirtualKeyModifierCodes[i];
    }

    return NiSceneKeyboard::KMOD_NONE;
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetKeyModifierCount()
{
    return m_uiVirtualKeyModifierCodesSize;
}
//---------------------------------------------------------------------------
// Mouse Movement Type Enumeration Tools
const char* NiConfigurableUIConstants::GetMouseMovementTypeString(
    unsigned int ui)
{ 
    if (GetMouseMovementTypeCount() <= ui)
        return NULL;
    else
        return m_pcMouseMovementTypeStrings[ui];    
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetMouseMovementTypeString(
    NiSceneMouseCommandInfo::MouseMovementType eType)
{ 
    if (eType != NiSceneMouseCommandInfo::MOUSE_MOVEMENT_NONE)
        return GetMouseMovementTypeString((int)eType);
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiSceneMouseCommandInfo::MouseMovementType 
    NiConfigurableUIConstants::GetMouseMovementType(char* pcString)
{ 
    for (int i = 0; i < (int) GetMouseMovementTypeCount(); i++)
    {
        if (NiStricmp(GetMouseMovementTypeString(i), pcString) == 0)
            return (NiSceneMouseCommandInfo::MouseMovementType)i;
    }
    
    return NiSceneMouseCommandInfo::MOUSE_MOVEMENT_NONE;
}
//---------------------------------------------------------------------------    
unsigned int NiConfigurableUIConstants::GetMouseMovementTypeCount()
{ 
    return m_uiMouseMovementTypeStringsSize;
}
//---------------------------------------------------------------------------
// Mouse Modifiers Enumeration Tools
const char* NiConfigurableUIConstants::GetMouseModifierString(unsigned int ui)
{ 
    if (GetMouseModifierCount() <= ui)
        return NULL;
    else
        return m_pcMouseModifierStrings[ui];        
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetMouseModifierString(
    NiSceneMouse::Modifiers eType)
{ 
    unsigned int ui = 0;
    switch(eType)
    {
    default:
    case NiSceneMouse::MMOD_NONE:
        ui = 0;
        break;
    case NiSceneMouse::MMOD_CONTROL:
        ui = 1;
        break;
    case NiSceneMouse::MMOD_MENU:   
        ui = 2;
        break;
    case NiSceneMouse::MMOD_WIN:    
        ui = 3;
        break;
    case NiSceneMouse::MMOD_SHIFT:  
        ui = 4;
        break;
    case NiSceneMouse::MMOD_LEFT:
        ui = 5;
        break;
    case NiSceneMouse::MMOD_RIGHT:
        ui = 6;
        break;
    case NiSceneMouse::MMOD_MIDDLE:
        ui = 7;
        break;
    case NiSceneMouse::MMOD_WHEEL:
        ui = 8;
        break;
    }
    return GetMouseModifierString(ui);
}
//---------------------------------------------------------------------------
NiSceneMouse::Modifiers NiConfigurableUIConstants::GetMouseModifier(
    char* pcString)
{ 
    for (int i = 0; i < (int) GetMouseModifierCount(); i++)
    {
        if (NiStricmp(GetMouseModifierString(i), pcString) == 0)
            return m_peMouseModifierCodes[i];
    }

    return NiSceneMouse::MMOD_NONE;
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetMouseModifierCount()
{ 
    return m_uiMouseModifierStringsSize;
}
//---------------------------------------------------------------------------
// GamePad Modifiers Enumeration Tools
const char* NiConfigurableUIConstants::GetGamePadModifierString(
    unsigned int ui)
{ 
    if (GetGamePadModifierCount() <= ui)
        return NULL;
    else
        return m_pcGamePadModifiersStrings[ui]; 
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetGamePadModifierString(
    NiSceneGamePad::Modifiers eType)
{ 
    unsigned int ui = 0;
    switch(eType)
    {
    default:
    case NiSceneGamePad::GMOD_NONE:
        ui = 0;
        break;
    case NiSceneGamePad::GMOD_LUP:
        ui = 1;
        break;
    case NiSceneGamePad::GMOD_LDOWN:
        ui = 2;
        break;
    case NiSceneGamePad::GMOD_LLEFT:
        ui = 3;
        break;
    case NiSceneGamePad::GMOD_LRIGHT: 
        ui = 4;
        break;
    case NiSceneGamePad::GMOD_L1: 
        ui = 5;
        break;
    case NiSceneGamePad::GMOD_L2: 
        ui = 6;
        break;
    case NiSceneGamePad::GMOD_R1: 
        ui = 7;
        break;
    case NiSceneGamePad::GMOD_R2: 
        ui = 8;
        break;
    case NiSceneGamePad::GMOD_RUP: 
        ui = 9;
        break;
    case NiSceneGamePad::GMOD_RDOWN: 
        ui = 10;
        break;
    case NiSceneGamePad::GMOD_RLEFT: 
        ui = 11;
        break;
    case NiSceneGamePad::GMOD_RRIGHT: 
        ui = 12;
        break;
    case NiSceneGamePad::GMOD_A: 
        ui = 13;
        break;
    case NiSceneGamePad::GMOD_B: 
        ui = 14;
        break;
    case NiSceneGamePad::GMOD_START: 
        ui = 15;
        break;
    case NiSceneGamePad::GMOD_SELECT:
        ui = 16;
        break;
    }
    return GetGamePadModifierString(ui);
}
//---------------------------------------------------------------------------
NiSceneGamePad::Modifiers NiConfigurableUIConstants::GetGamePadModifier(
    char* pcString)
{ 
    for (int i = 0; i < (int) GetGamePadModifierCount(); i++)
    {
        if (NiStricmp(GetGamePadModifierString(i), pcString) == 0)
            return m_peGamePadModifierCodes[i];
    }

    return NiSceneGamePad::GMOD_NONE;
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetGamePadModifierCount()
{ 
    return m_uiGamePadModifiersStringsSize;
}
//---------------------------------------------------------------------------
// GamePad Analog Stick Enumeration Tools
const char* NiConfigurableUIConstants::GetGamePadStickString(unsigned int ui)
{
    if (GetGamePadStickCount() <= ui)
        return NULL;
    else
        return m_pcGamePadAnalogStickStrings[ui]; 
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetGamePadStickString(
    NiSceneGamePad::AnalogStick eType)
{ 
    if (eType == NiSceneGamePad::GPAD_ANALOG_NONE)
        return "\0";
    else
        return GetGamePadStickString((unsigned int) eType);
}
//---------------------------------------------------------------------------
NiSceneGamePad::AnalogStick NiConfigurableUIConstants::GetGamePadStick(
    char* pcString)
{ 
    if (pcString == NULL)
        return NiSceneGamePad::GPAD_ANALOG_NONE;
    if (NiStricmp(pcString, "\0") == 0)
        return NiSceneGamePad::GPAD_ANALOG_NONE;

    for (int i = 0; i < (int) GetGamePadStickCount(); i++)
    {
        if (NiStricmp(GetGamePadStickString(i), pcString) == 0)
            return (NiSceneGamePad::AnalogStick )i;
    }
    
    return NiSceneGamePad::GPAD_ANALOG_NONE;    
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetGamePadStickCount()
{ 
    return m_uiGamePadAnalogStickStringsSize;
}
//---------------------------------------------------------------------------
// GamePad Analog Stick Direction Enumeration Tools
const char* NiConfigurableUIConstants::GetGamePadStickDirectionString(
    unsigned int ui)
{ 
    if (GetGamePadStickDirectionCount() <= ui)
        return NULL;
    else
        return m_pcGamePadAnalogDirectionStrings[ui]; 
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetGamePadStickDirectionString(
    NiSceneGamePad::AnalogDirection eType)
{ 
    return GetGamePadStickDirectionString((unsigned int) eType);
}
//---------------------------------------------------------------------------
NiSceneGamePad::AnalogDirection 
    NiConfigurableUIConstants::GetGamePadStickDirection(char* pcString)
{ 
    if (NiStricmp(pcString, "\0") == 0)
        return NiSceneGamePad::GPAD_ANALOG_DIR_BOTH;

    for (int i = 0; i < (int) GetGamePadStickDirectionCount(); i++)
    {
        if (NiStricmp(GetGamePadStickDirectionString(i), pcString) == 0)
            return (NiSceneGamePad::AnalogDirection )i;
    }
    
    return NiSceneGamePad::GPAD_ANALOG_DIR_NONE;    
}
//---------------------------------------------------------------------------
unsigned int NiConfigurableUIConstants::GetGamePadStickDirectionCount()
{ 
    return m_uiGamePadAnalogDirectionStringsSize;
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIConstants::GetHeader()
{
    return m_pcHeader;
}
//---------------------------------------------------------------------------
