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
#include "NiWireframeCommand.h"
#include "NiMain.h"

#if defined (WIN32)
#include "windows.h"
#endif

NiWindowRef NiWireframeCommand::ms_kWnd = 0;
int NiWireframeCommand::ms_iMsgID = 0;
NiCommandID NiWireframeCommand::ms_kID = 0;
//---------------------------------------------------------------------------
NiWireframeCommand::NiWireframeCommand()
{
}
//---------------------------------------------------------------------------
bool NiWireframeCommand::Apply(NiSceneViewer* pkViewer)
{
    NiNode* pkRoot = pkViewer->GetScene();
    NiWireframeProperty* pkWireframe = GetWireframeProperty(pkRoot);
    if (pkWireframe == NULL)
    {
        pkWireframe = new NiWireframeProperty();
        pkRoot->AttachProperty(pkWireframe);
    }

    pkWireframe->SetWireframe(!pkWireframe->GetWireframe());

#if defined (WIN32)
    if (ms_kWnd != 0)
    {
        SendMessage(ms_kWnd, (UINT) ms_iMsgID, pkWireframe->GetWireframe(), 0);
    }
#endif
    
    return true;
}
//---------------------------------------------------------------------------
NiCommandID NiWireframeCommand::GetClassID()
{
    return ms_kID;
}
//---------------------------------------------------------------------------
NiWireframeCommand::~NiWireframeCommand()
{

}
//---------------------------------------------------------------------------
NiWireframeProperty* NiWireframeCommand::GetWireframeProperty(NiNode* scene)
{
    // properties
    NiProperty* pkProp;
    NiPropertyList* pkPropList;

    pkPropList = &scene->GetPropertyList();
    NiTListIterator kIter = pkPropList->GetHeadPos();
    while (kIter)
    {
        pkProp = pkPropList->GetNext(kIter);
        if (NiIsKindOf(NiWireframeProperty, pkProp))
            return (NiWireframeProperty*)pkProp;
    }
    return NULL;
}
//---------------------------------------------------------------------------
NiSceneCommand* NiWireframeCommand::Create(NiSceneCommandInfo* pkInfo)
{
    return new NiWireframeCommand();
}
//---------------------------------------------------------------------------
NiTArray<NiSceneCommandInfo*>* 
    NiWireframeCommand::GetDefaultCommandParamaterizations()
{
    NiSceneCommandInfo* pkCommandInfo = new NiSceneCommandInfo();
    pkCommandInfo->m_uiClassID = GetClassID();
    pkCommandInfo->m_eDeviceState = NiDevice::PRESSED;
    pkCommandInfo->m_iPriority = 0;
    pkCommandInfo->SetName("Toggle Wireframe Mode");
    
    NiTArray<NiSceneCommandInfo*>* pkArray = 
        new NiTArray<NiSceneCommandInfo*>();
    pkArray->Add(pkCommandInfo);
    return pkArray;
}
//---------------------------------------------------------------------------
void NiWireframeCommand::Register()
{
    ms_kID = NiSceneCommandRegistry::RegisterCommand("WIREFRAME",
        NiWireframeCommand::Create);
}
//---------------------------------------------------------------------------
void NiWireframeCommand::RegisterListener(NiWindowRef kWnd, int iMsgID)
{
    ms_kWnd = kWnd;
    ms_iMsgID = iMsgID;
}
//---------------------------------------------------------------------------
