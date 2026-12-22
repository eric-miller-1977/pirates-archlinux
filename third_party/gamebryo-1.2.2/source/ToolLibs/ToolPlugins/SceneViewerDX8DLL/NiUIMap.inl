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
//---------------------------------------------------------------------------

inline NiUIMap::~NiUIMap()
{
}
//---------------------------------------------------------------------------
inline  void NiUIMap::SetGamePad(NiSceneGamePad* pkGamepad)
{
    m_pkGamePad = pkGamepad;
}
//---------------------------------------------------------------------------
inline void NiUIMap::SetKeyboard(NiSceneKeyboard* pkKeyboard)
{
    m_pkKeyboard = pkKeyboard;
}
//---------------------------------------------------------------------------
inline void NiUIMap::SetMouse(NiSceneMouse* pkMouse)
{
    m_pkMouse = pkMouse;
}
//---------------------------------------------------------------------------
inline void NiUIMap::Initialize()
{
    RegisterCommandSet();
}
//---------------------------------------------------------------------------
inline void NiUIMap::RegisterCommandSet()
{
    NiCameraRotateCommand::Register();
    NiCameraTranslateCommand::Register();
    NiCameraTumbleCommand::Register();
    NiCameraResetCommand::Register();
    NiCameraSwitchCommand::Register();
    NiCameraCutToCommand::Register();
    NiCameraZoomExtentsCommand::Register();
    NiScaleDeviceDeltaCommand::Register();
    NiWireframeCommand::Register();
    NiAllStatsCommand::Register();
    NiFrameRateCommand::Register();
    NiScaleTimeCommand::Register();
    NiAnimationFreezeCommand::Register();
    NiAnimationLoopCommand::Register();
    NiCameraAdjustFrustumCommand::Register();
    NiGeometryStatsCommand::Register();
    NiOverdrawIndicatorCommand::Register();
    NiTextureStatsCommand::Register();
    NiScreenConsoleCommand::Register();

}
//---------------------------------------------------------------------------
inline void NiUIMap::SetViewportCenter(unsigned int uiX, unsigned int uiY)
{
    m_uiViewportCenterX = uiX;
    m_uiViewportCenterY = uiY;
}
//---------------------------------------------------------------------------
inline NiTQueue<NiSceneCommand*>* NiUIMap::CreateMouseCommands()
{
    return NULL;
}
//---------------------------------------------------------------------------
inline NiTQueue<NiSceneCommand*>* NiUIMap::CreateGamePadCommands()
{
    return NULL;
}
//---------------------------------------------------------------------------
inline NiTQueue<NiSceneCommand*>* NiUIMap::CreateKeyboardCommands()
{
    return NULL;
}
//---------------------------------------------------------------------------
inline bool NiUIMap::UsesGamePad()
{
    return m_pkGamePad != NULL;
}
//---------------------------------------------------------------------------
inline bool NiUIMap::UsesMouse()
{
    return m_pkMouse != NULL;
}
//---------------------------------------------------------------------------
inline bool NiUIMap::UsesKeyboard()
{
    return m_pkKeyboard != NULL;
}
//---------------------------------------------------------------------------
inline void NiUIMap::SendCommand(NiSceneCommand* pkCommand)
{
}
//---------------------------------------------------------------------------

inline NiTQueue<NiSceneCommand*>* NiUIMap::CreateExternalCommands()
{
    return NULL;
}
//---------------------------------------------------------------------------
