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
#include "MFramework.h"
#include "MSharedData.h"

using namespace NiManagedToolInterface;

//---------------------------------------------------------------------------
MFramework::MFramework() 
{
    m_pkMessageManager = new MMessageManager();

    m_pkSceneGraph = new MSceneGraph;
    m_pkRenderer = new MRenderer;
    m_pkTimeManager = new MTimeManager();
    m_pkAnimation = new MAnimation(m_pkTimeManager);
    m_pkStatManager = new MStatisticsManager();
    m_pkUIManager = new MUIManager();
    m_pkUIManager->SetCamera(m_pkRenderer->ActiveCamera);
    m_strAppStartupPath = NULL;
}
//---------------------------------------------------------------------------
void MFramework::Init(String* strAppStartupPath)
{
    if (!ms_pkThis)
    {
        MSharedData::Init();
        ms_pkThis = new MFramework;
        ms_pkThis->m_strAppStartupPath = strAppStartupPath;
        
        NiInit();
        
        // Seed the start time of the application
        MUtility::GetCurrentTimeInSec();
        NiImageConverter::SetImageConverter(new NiDevImageConverter);
        ms_pkThis->m_pkRenderer->Init(strAppStartupPath, 
            ms_pkThis->m_pkStatManager);
        ms_pkThis->m_pkUIManager->Init();
    }
}
//---------------------------------------------------------------------------
void MFramework::Shutdown()
{
    if (ms_pkThis)
    {
        ms_pkThis->m_pkUIManager->Shutdown();
        ms_pkThis->m_pkStatManager->ResetRoots();
        ms_pkThis->m_pkRenderer->Shutdown();
        ms_pkThis->m_pkAnimation->Shutdown();
        ms_pkThis->DeleteContents();

        MSharedData::Shutdown();
        NiShutdown();
        ms_pkThis = NULL;
    }
}
//---------------------------------------------------------------------------
bool MFramework::InstanceIsValid()
{
    return (ms_pkThis != NULL);
}
//---------------------------------------------------------------------------
void MFramework::DeleteContents()
{
    m_pkUIManager->DeleteContents();
    MSharedData* pkData = MSharedData::Instance;
    pkData->Lock();
    pkData->DeleteContents();
    pkData->Unlock();
    m_pkUIManager->DeleteContents();
    m_pkTimeManager = NULL;
    m_pkRenderer->DeleteContents();

}
//---------------------------------------------------------------------------
void MFramework::Update()
{
    m_pkTimeManager->UpdateTime();
    float fTime = m_pkTimeManager->CurrentTime;
    m_pkAnimation->Update(fTime);
    m_pkUIManager->Update();
    m_pkRenderer->ClearClickSwap();
}
//---------------------------------------------------------------------------
// Properties
//---------------------------------------------------------------------------
MFramework* MFramework::get_Instance()
{
    assert(ms_pkThis != NULL);
    return ms_pkThis;
}
//---------------------------------------------------------------------------
MSceneGraph* MFramework::get_SceneGraph()
{
    return m_pkSceneGraph;
}
//---------------------------------------------------------------------------
MAnimation* MFramework::get_Animation()
{
    return m_pkAnimation;
}
//---------------------------------------------------------------------------
MRenderer* MFramework::get_Renderer()
{
    return m_pkRenderer;
}
//---------------------------------------------------------------------------
MTimeManager* MFramework::get_Clock()
{
    return m_pkTimeManager;
}
//---------------------------------------------------------------------------
MMessageManager* MFramework::get_Output()
{
    return m_pkMessageManager;
}
//---------------------------------------------------------------------------
MUIManager* MFramework::get_Input()
{
    return m_pkUIManager;
}
//---------------------------------------------------------------------------
String* MFramework::get_AppStartupPath()
{
    return m_strAppStartupPath;
}
//---------------------------------------------------------------------------
