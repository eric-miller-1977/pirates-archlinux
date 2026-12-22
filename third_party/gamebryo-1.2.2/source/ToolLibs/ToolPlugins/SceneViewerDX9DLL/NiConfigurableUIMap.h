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

#ifndef NICONFIGURABLEUIMAP_H
#define NICONFIGURABLEUIMAP_H

#include "NiUIMap.h"
#include <NiMain.h>
#include "NiSceneCommandInfo.h"
#include "NiSceneCommandList.h"
#include "NiSceneCommandFactory.h"

class NiConfigurableUIMap : public NiUIMap
{
public:
    NiConfigurableUIMap();
    ~NiConfigurableUIMap();

    NiTQueue<NiSceneCommand*>* CreateMouseCommands();
    NiTQueue<NiSceneCommand*>* CreateGamePadCommands();
    NiTQueue<NiSceneCommand*>* CreateKeyboardCommands();
    NiTQueue<NiSceneCommand*>* CreateExternalCommands();

    void SendCommand(NiSceneCommand* pkCommand);

    NiSceneCommandList* GetKeyboardList();
    NiSceneCommandList* GetMouseList();
    NiSceneCommandList* GetGamePadList();

    void SetName(const char* pcName);
    const char* GetName();
    
    NiSceneCommandFactoryPtr GetCommandFactory();
    void SetCommandFactory(NiSceneCommandFactoryPtr spFactory);

    void SetGamePad(NiSceneGamePad* pkGamepad);
    void SetKeyboard(NiSceneKeyboard* pkKeyboard);
    void SetMouse(NiSceneMouse* pkMouse);

    void SetDeadzone(float fDeadZonePercentage);
    float GetDeadzone();

protected:       
    bool MouseButtonsMatchStates(unsigned int uiMouseButtons, 
        NiDevice::DeviceState eState);
    int  GetMaxLevelForMouseButtons(unsigned int uiMouseButtons);
    void SetLevelForMouseButtons(unsigned int uiMouseButtons, int iLevel);
                
    bool GamePadButtonsMatchStates(unsigned int uiGamePadButtons, 
        NiDevice::DeviceState eState);
    int  GetMaxLevelForGamePadButtons(unsigned int uiGamePadButtons);
    void SetLevelForGamePadButtons(unsigned int uiGamePadButtons, 
        int iLevel);

    int  GetMaxLevelForStick(NiSceneGamePad::AnalogStick m_eStick);
    void SetLevelForGamePadStick(NiSceneGamePad::AnalogStick m_eStick,
        int iLevel);
    char* m_pcName;
    int* m_aiLastPriorityLevelKeyboard;
    int* m_aiLastPriorityLevelMouse;
    int* m_aiLastPriorityLevelGamePadButtons;
    int* m_aiLastPriorityLevelGamePadStick;

    unsigned int m_uiPriorityListSizeKeyboard;
    unsigned int m_uiPriorityListSizeMouse;
    unsigned int m_uiPriorityListSizeGamePad;

    int* m_apiGamePadStickMovementX;
    int* m_apiGamePadStickMovementY;

    float m_fDeadZonePercentage;

    int m_iLowestPriorityValue;

    NiSceneCommandFactoryPtr m_pkCommandFactory;
    
    NiSceneCommandList* m_pkKeyboardMap;
    NiSceneCommandList* m_pkMouseMap;
    NiSceneCommandList* m_pkGamePadMap;
    NiTQueue<NiSceneCommand*>* m_pkExternalMap;
};
NiSmartPointer(NiConfigurableUIMap);
#endif