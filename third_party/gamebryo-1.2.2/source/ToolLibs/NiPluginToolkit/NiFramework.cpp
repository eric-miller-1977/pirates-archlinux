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

#include "NiFramework.h"
#include <NiStaticDataManager.h>
#include "NiSharedDataList.h"
#include "NiPluginManager.h"
#include <NiVersion.h>
#include "NiScriptTemplateManager.h"
#include "NiDefaultScriptReader.h"
#include "NiDefaultScriptWriter.h"
#include "NiPluginToolkitSDM.h"

static NiPluginToolkitSDM NiPluginToolkitSDMObject;

NiImplementRootRTTI(NiFramework);

NiFramework* NiFramework::ms_pkThis = NULL;

//---------------------------------------------------------------------------
NiFramework& NiFramework::GetFramework()
{
    assert(ms_pkThis != NULL);
    return *ms_pkThis;
}
//---------------------------------------------------------------------------
void NiFramework::InitFramework(const char* pcAppPath, const char* pcAppName,
    const char* pcAppVersion)
{
    assert(ms_pkThis == NULL);

    NiInit();
    NiSharedDataList::CreateInstance();
    NiPluginManager::CreateInstance();
    NiScriptTemplateManager::CreateInstance();
    NiScriptTemplateManager* pkScriptManager = NiScriptTemplateManager::GetInstance();
    pkScriptManager->AddScriptReader(new NiDefaultScriptReader());
    pkScriptManager->AddScriptWriter(new NiDefaultScriptWriter());

    ms_pkThis = new NiFramework(pcAppPath, pcAppName, pcAppVersion);
}
//---------------------------------------------------------------------------
void NiFramework::ShutdownFramework()
{
    assert(ms_pkThis != NULL);

    delete ms_pkThis;
    ms_pkThis = NULL;

    NiScriptTemplateManager::DestroyInstance();
    NiSharedDataList::DestroyInstance();
    NiPluginManager::DestroyInstance();
    NiShutdown();
}
//---------------------------------------------------------------------------
NiFramework::NiFramework(const char* pcAppPath, const char* pcAppName,
    const char* pcAppVersion)
{
    m_strAppPath = pcAppPath;
    m_strAppName = pcAppName;
    m_strAppVersion = pcAppVersion;
}
//---------------------------------------------------------------------------
const NiString& NiFramework::GetAppPath()
{
    return m_strAppPath;
}
//---------------------------------------------------------------------------
const NiString& NiFramework::GetAppName()
{
    return m_strAppName;
}
//---------------------------------------------------------------------------
const NiString& NiFramework::GetAppVersion()
{
    return m_strAppVersion;
}
//---------------------------------------------------------------------------
const char* NiFramework::GetNiVersion()
{
    return GAMEBRYO_NIF_VERSION_STRING;
}
//---------------------------------------------------------------------------
NiSharedDataList& NiFramework::GetSharedDataList() const
{
    NiSharedDataList* pkSharedDataList = NiSharedDataList::GetInstance();
    assert(pkSharedDataList);
    return *pkSharedDataList;
}
//---------------------------------------------------------------------------
NiBatchExecutionResultPtr NiFramework::ExecuteScript(NiScriptInfo* pkScript)
{
    NiPluginManager* pkPluginManager = NiPluginManager::GetInstance();
    assert(pkPluginManager);
    return pkPluginManager->ExecuteScript(pkScript);
}
//---------------------------------------------------------------------------
