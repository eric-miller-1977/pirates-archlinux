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

#include "NiExporterOptionsSharedData.h"
#include "NiScriptInfo.h"
NiImplementRTTI(NiExporterOptionsSharedData, NiSharedData);

//---------------------------------------------------------------------------
NiExporterOptionsSharedData::NiExporterOptionsSharedData()
{
    m_spCurrentScript = NULL;
    m_eTargetRenderer = RENDER_UNKNOWN;
    m_bViewerRun = false;
    m_bViewerStripify = false;
}
//---------------------------------------------------------------------------
NiExporterOptionsSharedData::~NiExporterOptionsSharedData()
{
}
//---------------------------------------------------------------------------
NiScriptInfo* NiExporterOptionsSharedData::GetCurrentScript()
{
    return m_spCurrentScript;
}
//---------------------------------------------------------------------------
void NiExporterOptionsSharedData::SetCurrentScript(NiScriptInfo* pkInfo)
{
    if (pkInfo != NULL)
        m_spCurrentScript = pkInfo;
}
//---------------------------------------------------------------------------
NiPluginToolkitRenderer NiExporterOptionsSharedData::GetTargetPlatform()
{
    return m_eTargetRenderer;
}
//---------------------------------------------------------------------------
void NiExporterOptionsSharedData::SetTargetPlatform(
    NiPluginToolkitRenderer eTargetRenderer)
{
    m_eTargetRenderer = eTargetRenderer;
}
//---------------------------------------------------------------------------
bool NiExporterOptionsSharedData::GetViewerRun()
{
    return m_bViewerRun;
}
//---------------------------------------------------------------------------
void NiExporterOptionsSharedData::SetViewerRun(bool bViewerRun)
{
    m_bViewerRun = bViewerRun;
}
//---------------------------------------------------------------------------
bool NiExporterOptionsSharedData::GetStripifyForViewer()
{
    return m_bViewerStripify;
}
//---------------------------------------------------------------------------
void NiExporterOptionsSharedData::SetStripifyForViewer(bool bViewerStrip)
{
    m_bViewerStripify = bViewerStrip;
}
//---------------------------------------------------------------------------
