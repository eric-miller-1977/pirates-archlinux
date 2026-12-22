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

#include "MaxImmerse.h"
#include "MiUtils.h"
#include "NiMAXConverter.h"
#include "MiResource.h"
#include "MiViewerPlugin.h"

//---------------------------------------------------------------------------
void MessageBox(int iString1, int iString2) 
{
    TSTR str1(GetString(iString1));
    TSTR str2(GetString(iString2));
    MessageBox(GetActiveWindow(), str1.data(), str2.data(), MB_OK);
}

//---------------------------------------------------------------------------
TCHAR* GetString(int iID)
{
    static TCHAR buf[256];

    if (hInstance)
        return LoadString(hInstance, iID, buf, sizeof(buf)) ? buf : NULL;

    return NULL;
}
//---------------------------------------------------------------------------
void HandleError(int iStatus)
{
#if 0
IDS_NI_ERROR_FCLOSE
IDS_NI_ERROR_WRITE
IDS_NI_ERROR_CANT_CREATE
IDS_NI_ERROR_INVALID_FILE
IDS_NI_ERROR_READ
IDS_NI_ERROR_OPENING_FILE
IDS_NI_ERROR_NOT_IN_PATH
IDS_NI_ERROR_NO_RENDERER
#endif

    switch (iStatus)
    {
    case W3D_STAT_MISSING_DEMO:
        MessageBox(IDS_NI_ERROR_MISSING_DEMO, IDS_NI_UTIL_ERR_TITLE);
        break;
    case W3D_STAT_NO_MEMORY:
        MessageBox(IDS_NI_ERROR_MEM_FAIL, IDS_NI_UTIL_ERR_TITLE);
        break;
    case W3D_STAT_NO_RENDERER:
        MessageBox(IDS_NI_ERROR_NO_RENDERER, IDS_NI_UTIL_ERR_TITLE);
        break;
    case W3D_STAT_FAILED:
    default:
        MessageBox(IDS_NI_ERROR_GENERIC, IDS_NI_UTIL_ERR_TITLE);
        break;
    }
}
#define NI_CONFIG_NAME _T("mimmerse.ini")
//---------------------------------------------------------------------------
void GetCfgFilename(Interface* pIntf, TCHAR* pFileName)
{
    _tcscpy(pFileName, pIntf->GetDir(APP_PLUGCFG_DIR));
    int iLen = _tcslen(pFileName);
    if (iLen)
    {
        if (_tcscmp(&pFileName[iLen-1], _T("\\")))
            _tcscat(pFileName, _T("\\"));
    }
    _tcscat(pFileName, NI_CONFIG_NAME);
}

//---------------------------------------------------------------------------
bool ToBool(int i)
{
    if(i == 0)
        return false;
    else
        return true;
}
//---------------------------------------------------------------------------
Control * GetControlFromAnimatableName(Animatable *anim, char *name)
{
    int w;
    Control *c1, *c2;

    if (!anim) 
        return(NULL);

    for (w=0; w < anim->NumSubs(); w++)
    {
        if (strcmp(anim->SubAnimName(w), name) == 0)
        {
            c1=GetControlInterface(anim->SubAnim(w));
            return(c1);
        }
    
        c2=GetControlFromAnimatableName(anim->SubAnim(w), name);
        if (c2) 
            return(c2);
    }
    return(NULL);
}
//---------------------------------------------------------------------------
