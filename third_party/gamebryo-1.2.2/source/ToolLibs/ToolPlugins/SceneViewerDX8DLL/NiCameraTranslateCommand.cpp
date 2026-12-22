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
#include "NiCameraTranslateCommand.h"
#include "NiSceneMouseCommandInfo.h"
#include "NiSceneGamePadCommandInfo.h"
#include "NiSceneMouse.h"

NiCommandID NiCameraTranslateCommand::ms_kID = 0;
                  
//---------------------------------------------------------------------------
NiCameraTranslateCommand::NiCameraTranslateCommand(NiPoint3 kTranslateVector, 
    bool bAbsolute)
{
    m_kTranslateVector = kTranslateVector;
    m_bAbsolute = bAbsolute;
}
//---------------------------------------------------------------------------
bool NiCameraTranslateCommand::Apply(NiSceneViewer* pkViewer)
{

    unsigned int uiCameraID = pkViewer->GetCurrentCameraID();
    NiCamera* pkCamera = pkViewer->GetCamera(uiCameraID, true);
 
    NiViewerCamera* pkViewerCam = pkViewer->GetCurrentCameraOrientation();
    if (m_bAbsolute)
        pkViewerCam->SetTranslate(m_kTranslateVector);
    else
    {
        float fWorldSizeScale = pkViewer->GetWorldRadius()/100.0f;
        m_kTranslateVector = m_kTranslateVector*fWorldSizeScale;
        pkViewerCam->IncrementTranslate(m_kTranslateVector);
    }
    pkViewerCam->UpdateCamera();

    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiCameraTranslateCommand::GetClassID()
{
     return ms_kID;
}
//---------------------------------------------------------------------------
NiCameraTranslateCommand::~NiCameraTranslateCommand()
{

}
//---------------------------------------------------------------------------
bool NiCameraTranslateCommand::HasAnimationController(NiAVObject* pkObject)
{
    if (pkObject == NULL)
        return false;
    else if (NiGetController(NiTransformController, pkObject) != NULL )
        return true;
    else
        return HasAnimationController(pkObject->GetParent());
}
//---------------------------------------------------------------------------
NiPoint3 NiCameraTranslateCommand::GetXAxis(NiCamera* pkCamera)
{
    return pkCamera->GetRotate()*NiPoint3::UNIT_X;
}
//---------------------------------------------------------------------------
NiPoint3 NiCameraTranslateCommand::GetYAxis(NiCamera* pkCamera)
{
    return pkCamera->GetRotate()*NiPoint3::UNIT_Y;
}
//---------------------------------------------------------------------------
NiPoint3 NiCameraTranslateCommand::GetZAxis(NiCamera* pkCamera)
{
    return pkCamera->GetRotate()*NiPoint3::UNIT_Z;
}
//---------------------------------------------------------------------------
NiSceneCommand* NiCameraTranslateCommand::Create(NiSceneCommandInfo* pkInfo)
{
    if (pkInfo == NULL)
    {
        return new NiCameraTranslateCommand(NiPoint3::ZERO, false);
    }
    if (pkInfo->m_kParamList.GetSize() != 4)
    {
        NiOutputDebugString("Invalid Number of Arguments for "
            "CameraTranslate\n");
        return NULL;
    }
    float fScale = pkInfo->m_fSystemDependentScaleFactor;
    // Parameter 0: Forward/Backward maps to Y in our internal coordinate 
    //   system
    // Parameter 1: Left/Right maps to X in our internal coordinate system
    // Parameter 2: Up/Down maps to Z in our internal coordinate system

    NiPoint3 kTranslateVector(pkInfo->m_kParamList.GetAt(0)*fScale,
        pkInfo->m_kParamList.GetAt(1)*fScale,
        pkInfo->m_kParamList.GetAt(2)*fScale);
    bool bAbsolute = ToBoolean(pkInfo->m_kParamList.GetAt(3));

    return new NiCameraTranslateCommand(kTranslateVector, bAbsolute);
}
//---------------------------------------------------------------------------
unsigned int NiCameraTranslateCommand::GetParameterCount()
{
    return 4;
}
//---------------------------------------------------------------------------
char* NiCameraTranslateCommand::GetParameterName(unsigned int uiWhichParam) 
{
    char* pcString = new char[256];
    switch(uiWhichParam)
    {
        case 0:
            strcpy(pcString, "Forward/Back");
            break;
        case 1:
            strcpy(pcString, "Up/Down");
            break;
        case 2:
            strcpy(pcString, "Left/Right");
            break;
        case 3:
            strcpy(pcString, "Use Absolute Mode");
            break;
        default:
            delete[] pcString;
            return NULL;
            break;
    }
    return pcString;
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiCameraTranslateCommand::GetDefaultCommandParamaterizations()
{
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();

    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Forward");
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Backward");
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);

    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Down");
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Up");
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);

    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Right");
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);
    
    pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkCommandInfo->m_iPriority = 1;
    pkCommandInfo->SetName("Move Left");
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkCommandInfo->m_kParamList.Add(-1.0f);
    pkCommandInfo->m_kParamList.Add(0.0f);
    pkArray->Add(pkCommandInfo);

    NiSceneMouseCommandInfo* pkMouseCommandInfo = 
        new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Mouse-Translate");
    pkMouseCommandInfo->m_kParamList.Add(1.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(1.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iDxAffectedParameterIndex = 0;
    pkMouseCommandInfo->m_iDyAffectedParameterIndex = 2;
    pkArray->Add(pkMouseCommandInfo);

    pkMouseCommandInfo = new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Mouse Move(L/R)");
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(1.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iDxAffectedParameterIndex = 2;
    pkArray->Add(pkMouseCommandInfo);

    pkMouseCommandInfo = new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Mouse Move(F/B)");
    pkMouseCommandInfo->m_kParamList.Add(1.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iDyAffectedParameterIndex = 0;
    pkArray->Add(pkMouseCommandInfo);

    pkMouseCommandInfo = new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Mouse Move(U/D)");
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(1.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iDyAffectedParameterIndex = 1;
    pkArray->Add(pkMouseCommandInfo);

    pkMouseCommandInfo = new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Wheel Move(U/D)");
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.01f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iWheelDeltaAffectedParameterIndex = 1;
    pkMouseCommandInfo->m_lModifiers = NiSceneMouse::MMOD_WHEEL;
    pkArray->Add(pkMouseCommandInfo);

    pkMouseCommandInfo = new NiSceneMouseCommandInfo();
    pkMouseCommandInfo->m_uiClassID = GetClassID();
    pkMouseCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkMouseCommandInfo->m_iPriority = 0;
    pkMouseCommandInfo->SetName("Wheel Move(L/R)");
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_kParamList.Add(0.01f);
    pkMouseCommandInfo->m_kParamList.Add(0.0f);
    pkMouseCommandInfo->m_iWheelDeltaAffectedParameterIndex = 2;
    pkMouseCommandInfo->m_lModifiers = NiSceneMouse::MMOD_WHEEL;
    pkArray->Add(pkMouseCommandInfo);

    NiSceneGamePadCommandInfo* pkGamePadCommandInfo = 
        new NiSceneGamePadCommandInfo();
    pkGamePadCommandInfo->m_uiClassID = GetClassID();
    pkGamePadCommandInfo->m_eDeviceState = NiDevice::CONTINUOUS_PRESSED;
    pkGamePadCommandInfo->m_iPriority = 0;
    pkGamePadCommandInfo->SetName("GamePad-Move");
    pkGamePadCommandInfo->m_kParamList.Add(5.0f);
    pkGamePadCommandInfo->m_kParamList.Add(0.0f);
    pkGamePadCommandInfo->m_kParamList.Add(5.0f);
    pkGamePadCommandInfo->m_kParamList.Add(0.0f);
    pkGamePadCommandInfo->m_iXAffectedParameterIndex = 0;
    pkGamePadCommandInfo->m_iYAffectedParameterIndex = 2;
    pkArray->Add(pkGamePadCommandInfo);

    return pkArray;
}
//---------------------------------------------------------------------------
void NiCameraTranslateCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("CAMERA_TRANSLATE",
        NiCameraTranslateCommand::Create);
}
//---------------------------------------------------------------------------
