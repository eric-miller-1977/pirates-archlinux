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
//  CAMERA CONTROLER COMMAND FUNCTIONS
//---------------------------------------------------------------------------
inline NiCameraController::Command::Command()
{
    Clear();
}
//---------------------------------------------------------------------------
inline void NiCameraController::Command::Clear()
{
    m_bReset = false;
    m_kDeltaTranslate = NiPoint3::ZERO;
    m_fDeltaPitch = 0.0f;
    m_fDeltaYaw = 0.0f;
}
//---------------------------------------------------------------------------
//  CAMERA CONTROLER COMMAND FUNCTIONS
//---------------------------------------------------------------------------
inline NiCameraController::InitStruct::InitStruct()
{
    Clear();
}
//---------------------------------------------------------------------------
inline void NiCameraController::InitStruct::Clear()
{
    m_pkCamera = NULL;
    m_pkAttachPoint = NULL;
    m_kTranslate = NiPoint3::ZERO;
    m_fPitch = 0.0f;
    m_fYaw = 0.0f;

    m_bBoundTranslate = false;
    m_kMinTranslate = NiPoint3::ZERO;
    m_kMaxTranslate = NiPoint3::ZERO;

    m_bBoundYaw = false;
    m_fMinYaw = 0.0f;
    m_fMaxYaw = 0.0f;

    m_bBoundPitch = false;
    m_fMinPitch = 0.0f;
    m_fMaxPitch = 0.0f;
    
    m_bUseLookAt = false;
    m_kLookAtTranslate = NiPoint3::ZERO;
    m_pkLookAt = NULL;

    m_bUseCollision = false;
}
//---------------------------------------------------------------------------
inline NiCameraController::Command& NiCameraController::GetCommand()
{
    return m_kCommand;
}
//---------------------------------------------------------------------------
inline void NiCameraController::SetCommand(NiCameraController::Command& kCommand)
{
    m_kCommand = kCommand;
}
//---------------------------------------------------------------------------
inline NiPoint3& NiCameraController::GetTranslate()
{
    return m_kTranslate;
}
//---------------------------------------------------------------------------
inline float NiCameraController::GetPitch()
{
    return m_fPitch;
}
//---------------------------------------------------------------------------
inline float NiCameraController::GetYaw()
{
    return m_fYaw;
}
//---------------------------------------------------------------------------
inline NiCameraController::InitStruct& NiCameraController::GetInitStruct()
{
    return m_kInitStruct;
}
//---------------------------------------------------------------------------
inline NiNode* NiCameraController::GetTranslateNode()
{
    return m_spTranslateNode;
}
//---------------------------------------------------------------------------
inline NiNode* NiCameraController::GetRotateNode()
{
    return m_spRotationNode;
}
//---------------------------------------------------------------------------
inline NiNode* NiCameraController::GetLookAtNode()
{
    return m_spLookAtNode;
}
//---------------------------------------------------------------------------
inline NiNode* NiCameraController::GetParentNode(void)
{
    return m_spParentNode;
}
//---------------------------------------------------------------------------
