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

#ifndef NISCENEEVENTHANDLER_H
#define NISCENEEVENTHANDLER_H

#include "NiSceneViewer.h"
#include "NiUIMap.h"
//#include "NiSceneGamePad.h"
//#include "NiSceneKeyboard.h"
//#include "NiSceneMouse.h"

class NiSceneEventHandler
{
public:
    NiSceneEventHandler();
    ~NiSceneEventHandler();
    void SetSceneViewer(NiSceneViewer* pkViewer);
    NiSceneViewer* GetSceneViewer();
    void InvalidateUI();
    bool HasValidUIMap();
    void SetupUI(NiUIMap* pkMap);
    NiUIMap* GetUI();
    bool IsValid();
    void GenerateIdleCommands();

    bool IsKeyboardActive();
    bool IsMouseActive();
    bool IsGamePadActive();

    void SetKeyboard(NiSceneKeyboard* pkKeyboard);
    void SetMouse(NiSceneMouse* pkMouse);
    void SetGamePad(NiSceneGamePad* pkGamepad);

protected:
    NiSceneViewer* m_pkViewer;
    NiUIMap* m_pkUIMap;
    NiSceneGamePad* m_pkGamePad;
    NiSceneKeyboard* m_pkKeyboard;
    NiSceneMouse* m_pkMouse;
    bool m_bUseGamePad;
    bool m_bUseKeyboard;
    bool m_bUseMouse;
    long m_lLastMouseModifiers;
    long m_lLastKeyboardModifiers;
    long m_lLastGamePadModifiers;
    int  m_iLastXPos;
    int  m_iLastYPos;       
};

#endif //NISCENEEVENTHANDLER_H