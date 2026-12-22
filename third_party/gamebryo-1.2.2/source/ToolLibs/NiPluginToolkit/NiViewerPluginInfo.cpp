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

#include "NiViewerPluginInfo.h"

NiImplementRTTI(NiViewerPluginInfo, NiPluginInfo);

//---------------------------------------------------------------------------
NiViewerPluginInfo::NiViewerPluginInfo()
{
    SetType("VIEWER");
    SetRenderer(RENDER_DX8);
}

//---------------------------------------------------------------------------
NiViewerPluginInfo::NiViewerPluginInfo(NiPluginToolkitRenderer eRenderer)
{
    SetType("VIEWER");
    SetRenderer(eRenderer);
}
//---------------------------------------------------------------------------
NiPluginInfo* NiViewerPluginInfo::Clone(NiPluginInfo* pkClone)
{
    if (!pkClone)
    {
        pkClone = new NiViewerPluginInfo;
    }

    assert(NiIsKindOf(NiViewerPluginInfo, pkClone));

    NiPluginInfo::Clone(pkClone);

    NiViewerPluginInfo* pkViewerClone = (NiViewerPluginInfo*) pkClone;
    return pkClone;
}
//---------------------------------------------------------------------------
bool NiViewerPluginInfo::Equals(NiPluginInfo* pkInfo)
{
    if (!NiIsKindOf(NiViewerPluginInfo, pkInfo))
    {
        return false;
    }

    if (!NiPluginInfo::Equals(pkInfo))
    {
        return false;
    }

    NiViewerPluginInfo* pkViewerInfo = (NiViewerPluginInfo*) pkInfo;

    if (pkViewerInfo->GetRenderer() != GetRenderer())
    {
        return false;
    }
    return true;
}
//---------------------------------------------------------------------------
NiPluginToolkitRenderer NiViewerPluginInfo::GetRenderer() const
{ 
    return (NiPluginToolkitRenderer) GetInt(VIEWER_PLUGIN_TYPE);
}
//---------------------------------------------------------------------------
void NiViewerPluginInfo::SetRenderer(NiPluginToolkitRenderer eRenderer)
{ 
    SetInt(VIEWER_PLUGIN_TYPE, (int)eRenderer);
}
//---------------------------------------------------------------------------
