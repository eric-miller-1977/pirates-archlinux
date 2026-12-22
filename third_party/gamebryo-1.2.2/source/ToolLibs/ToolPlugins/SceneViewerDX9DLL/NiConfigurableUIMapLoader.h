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

#ifndef  NICONFIGURABLEUIMAPLOADER_H
#define  NICONFIGURABLEUIMAPLOADER_H

#include "NiConfigurableUIMap.h"
#include <NiMain.h>
#include "NiConfigurableUIConstants.h"

class NiConfigurableUIMapLoader
{
public:
    static void SetConstantsLookup(NiConfigurableUIConstantsPtr kConstants);
    static void Cleanup();
    static NiConfigurableUIMap* LoadConfigurableUIMapFromFile(
        char* pcFilename, NiSceneKeyboard* pkKeyboard, NiSceneMouse* pkMouse, 
        NiSceneGamePad* pkGamePad);
    static NiConfigurableUIMap* LoadConfigurableUIMapFromString(
        char* pcFilename, NiSceneKeyboard* pkKeyboard, NiSceneMouse* pkMouse, 
        NiSceneGamePad* pkGamePad);
    static bool ParseKeyboardLine(char acLine[], NiConfigurableUIMap* pkUIMap);
    static bool ParseMouseLine(char acLine[], NiConfigurableUIMap* pkUIMap);
    static bool ParseGamePadLine(char acLine[], NiConfigurableUIMap* pkUIMap);
    static void ShowDebugOutputStrings(bool b);
    static bool IsShowingDebugOutputStrings();

protected:
    static NiConfigurableUIConstantsPtr ms_spConstants;
    // Side-Effect: Returns the analog stick & analog stick direction strings
    // Primary return: the next position in the string after the strings above
    static char* GetAnalogStrings(char* pcRHS, char*& pcAnalogStick,
        char*& pcAnalogStickDirection);
    static NiConfigurableUIMap* LoadConfigurableUIMap(NiBinaryStream& kFile,
        NiSceneKeyboard* pkKeyboard, NiSceneMouse* pkMouse, 
        NiSceneGamePad* pkGamePad);
    static bool InitializeKeyboard(NiBinaryStream& kFile, 
        NiConfigurableUIMap* pkUIMap);
    static bool InitializeMouse(NiBinaryStream& kFile, 
        NiConfigurableUIMap* pkUIMap);
    static bool InitializeGamePad(NiBinaryStream& kFile, 
        NiConfigurableUIMap* pkUIMap);

    static const unsigned int ms_uiBufferSize;
    static char* ms_acDelimiters;

    static bool GetBinaryKeyboardModifier(char* pcModifier, long& lModifier);
    static bool GetBinaryKeyboardCode(char* pcKeycode, 
        NiSceneKeyboard::KeyCode& kKeycode);
    static bool GetCommandID(char* pcRHS, unsigned int& uiClassID);
    static bool GetParameters(char* pcParams, NiSceneCommandInfo* pkInfo);
    static bool GetSensitivity(char* pcSensitivity, 
        NiDevice::DeviceState& m_eDeviceState);
    static bool GetBinaryMouseModifier(char* pcModifier, long& m_lModifiers);

    static bool GetBinaryGamePadModifier(char* pcModifier, long& m_lModifiers);
    static bool GetAnalogStick(char* pcStick, 
        NiSceneGamePad::AnalogStick& m_eStick);
    static bool GetAnalogDirection(char* pcDir, 
        NiSceneGamePad::AnalogDirection& eDir);

    static bool HandleRHS(char* pcRHS, NiSceneCommandInfo* pkInfo);
    static void PrintCommandInfo(NiSceneCommandInfo* pkCommandInfo, long lKey);
    static void PrintDebug(char* pcDebug);
    static void PrintError(char* pcError);
    static bool ms_bDebugOutput;
};

#endif