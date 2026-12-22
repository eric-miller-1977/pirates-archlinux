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

#ifndef NICONFIGURABLEUICONSTANTS_H
#define NICONFIGURABLEUICONSTANTS_H
#include "NiSceneKeyboard.h"
#include "NiSceneMouse.h"
#include "NiSceneGamePad.h"
#include "NiSceneKeyboardCommandInfo.h"
#include "NiSceneMouseCommandInfo.h"
#include "NiSceneGamePadCommandInfo.h"
#include "NiSceneCommandClasses.h"
#include <NiRefObject.h>

// This class is meant to be a toolkit to aid in parsing ConfigurableUIMap
// files and strings. If you wish to override the default behavior of any of the
// arrays, override the class and the constructor
//

class NiConfigurableUIConstants : public NiRefObject
{
public:
    NiConfigurableUIConstants();
    ~NiConfigurableUIConstants();

    const char* GetHeader();

    // Sensitivity Enumeration Tools
    const char* GetSensitivityString(unsigned int ui);
    const char* GetSensitivityString(NiDevice::DeviceState m_eType);
    NiDevice::DeviceState GetSensitivity(char* pcString);
    unsigned int GetSensitivityCount();

    // User Interface Enumeration Tools
    const char* GetUITypeString(unsigned int ui);
    const char* GetUITypeString(NiSceneCommandInfo::UserInterfaceType m_eType);
    NiSceneCommandInfo::UserInterfaceType GetUIType(char* pcString);
    unsigned int GetUITypeCount();

    // Virtual KeyTable Enumeration Tools
    const char* GetKeyTableString(unsigned int ui);
    const char* GetKeyTableString(NiSceneKeyboard::KeyCode m_eType);
    NiSceneKeyboard::KeyCode GetKey(char* pcString);
    unsigned int GetKeyTableCount();

    // Virtual Key Modifiers Enumeration Tools
    const char* GetKeyModifierString(unsigned int ui);
    const char* GetKeyModifierString(NiSceneKeyboard::Modifiers m_eType);
    NiSceneKeyboard::Modifiers GetKeyModifier(char* pcString);
    unsigned int GetKeyModifierCount();

    // Mouse Movement Type Enumeration Tools
    const char* GetMouseMovementTypeString(unsigned int ui);
    const char* GetMouseMovementTypeString(
        NiSceneMouseCommandInfo::MouseMovementType m_eType);
    NiSceneMouseCommandInfo::MouseMovementType GetMouseMovementType(
        char* pcString);
    unsigned int GetMouseMovementTypeCount();
    
    // Mouse Modifiers Enumeration Tools
    const char* GetMouseModifierString(unsigned int ui);
    const char* GetMouseModifierString(NiSceneMouse::Modifiers m_eType);
    NiSceneMouse::Modifiers GetMouseModifier(char* pcString);
    unsigned int GetMouseModifierCount();

    // GamePad Modifiers Enumeration Tools
    const char* GetGamePadModifierString(unsigned int ui);
    const char* GetGamePadModifierString(NiSceneGamePad::Modifiers m_eType);
    NiSceneGamePad::Modifiers GetGamePadModifier(char* pcString);
    unsigned int GetGamePadModifierCount();

    // GamePad Analog Stick Enumeration Tools
    const char* GetGamePadStickString(unsigned int ui);
    const char* GetGamePadStickString(NiSceneGamePad::AnalogStick m_eType);
    NiSceneGamePad::AnalogStick GetGamePadStick(char* pcString);
    unsigned int GetGamePadStickCount();

    // GamePad Analog Stick Direction Enumeration Tools
    const char* GetGamePadStickDirectionString(unsigned int ui);
    const char* GetGamePadStickDirectionString(
        NiSceneGamePad::AnalogDirection m_eType);
    NiSceneGamePad::AnalogDirection GetGamePadStickDirection(char* pcString);
    unsigned int GetGamePadStickDirectionCount();

protected:
    char* m_pcHeader;
    char** m_pcUserInterfaceSensitivityStrings;
    unsigned int m_uiUserInterfaceSensitivityStringsSize;
    char** m_pcUserInterfaceTypeStrings;
    unsigned int m_uiUserInterfaceTypeStringsSize;
    char** m_pcMouseMovementTypeStrings; 
    unsigned int m_uiMouseMovementTypeStringsSize;
    
    char** m_pcGamePadButtonStrings;
    unsigned int m_uiGamePadButtonStringsSize;
    char** m_pcGamePadAnalogStickStrings;
    unsigned int m_uiGamePadAnalogStickStringsSize;
    char** m_pcGamePadAnalogDirectionStrings;
    unsigned int m_uiGamePadAnalogDirectionStringsSize;
    char** m_pcGamePadModifiersStrings;
    unsigned int m_uiGamePadModifiersStringsSize;
    NiSceneGamePad::Modifiers* m_peGamePadModifierCodes;
    unsigned int m_uiGamePadModifierCodesSize;
    
    char** m_pcVirtualKeyTableStrings;
    unsigned int m_uiVirtualKeyTableStringsSize;
    char** m_pcVirtualKeyModifierStrings;
    unsigned int m_uiVirtualKeyModifierStringsSize;
    char** m_pcMouseModifierStrings;
    unsigned int m_uiMouseModifierStringsSize;
    NiSceneKeyboard::Modifiers* m_peVirtualKeyModifierCodes;
    unsigned int m_uiVirtualKeyModifierCodesSize;
    NiSceneMouse::Modifiers* m_peMouseModifierCodes;
    unsigned int m_uiMouseModifierCodesSize;
};

NiSmartPointer(NiConfigurableUIConstants);

#endif