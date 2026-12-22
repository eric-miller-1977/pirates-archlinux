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

#ifndef NIUIMAP_H
#define NIUIMAP_H

#include "NiSceneGamePad.h"
#include "NiSceneKeyboard.h"
#include "NiSceneMouse.h"
#include "NiSceneCommand.h"
#include "NiCameraRotateCommand.h"
#include "NiCameraTranslateCommand.h"
#include "NiCameraTumbleCommand.h"
#include "NiCameraResetCommand.h"
#include "NiCameraSwitchCommand.h"
#include "NiCameraCutToCommand.h"
#include "NiCameraZoomExtentsCommand.h"
#include "NiScaleDeviceDeltaCommand.h"
#include "NiWireframeCommand.h"
#include "NiAllStatsCommand.h"
#include "NiFrameRateCommand.h"
#include "NiScaleTimeCommand.h"
#include "NiAnimationFreezeCommand.h"
#include "NiAnimationLoopCommand.h"
#include "NiCameraAdjustFrustumCommand.h"
#include "NiGeometryStatsCommand.h"
#include "NiOverdrawIndicatorCommand.h"
#include "NiTextureStatsCommand.h"
#include "NiScreenConsoleCommand.h"
//#include <NiMain.h>
//#include "NiSceneCommandClasses.h"

class NiUIMap : public NiRefObject
{
public:
    virtual ~NiUIMap();
    virtual void SetGamePad(NiSceneGamePad* pkGamepad);
    virtual void SetKeyboard(NiSceneKeyboard* pkKeyboard);
    virtual void SetMouse(NiSceneMouse* pkMouse);

    virtual void SendCommand(NiSceneCommand* pkCommand);

    virtual bool UsesGamePad();
    virtual bool UsesMouse();
    virtual bool UsesKeyboard();
    void SetViewportCenter(unsigned int uiX, unsigned int uiY);

    virtual void Initialize();
    virtual void RegisterCommandSet();

    virtual NiTQueue<NiSceneCommand*>* CreateMouseCommands();
    virtual NiTQueue<NiSceneCommand*>* CreateGamePadCommands();
    virtual NiTQueue<NiSceneCommand*>* CreateKeyboardCommands();
    virtual NiTQueue<NiSceneCommand*>* CreateExternalCommands();

protected:
    NiSceneGamePad* m_pkGamePad;
    NiSceneKeyboard* m_pkKeyboard;
    NiSceneMouse* m_pkMouse;
    int m_iLastXPos;
    int m_iLastYPos;
    unsigned int m_uiViewportCenterX;
    unsigned int m_uiViewportCenterY;
};
NiSmartPointer(NiUIMap);
#include "NiUIMap.inl"
#endif