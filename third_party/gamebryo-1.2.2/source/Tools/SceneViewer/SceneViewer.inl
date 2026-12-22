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

// SceneViewer.inl

//---------------------------------------------------------------------------
inline int CSceneViewerApp::GetSettingsParamInt(CString strParam)
{
    return GetProfileInt("Settings", strParam, g_iParamNotFound);
}
//---------------------------------------------------------------------------
inline void CSceneViewerApp::SetSettingsParamInt(CString strParam, int iValue)
{
    WriteProfileInt("Settings", strParam, iValue);
}
//---------------------------------------------------------------------------
inline CString CSceneViewerApp::GetSettingsParamString(CString strParam)
{
    return GetProfileString("Settings", strParam, g_strParamNotFound);
}
//---------------------------------------------------------------------------
inline void CSceneViewerApp::SetSettingsParamString(CString strParam,
    CString strValue)
{
    WriteProfileString("Settings", strParam, strValue);
}
//---------------------------------------------------------------------------
inline float CSceneViewerApp::GetSettingsParamFloat(CString strParam)
{
    float fValue;
    CString strValue = GetProfileString("Settings", strParam,
        g_strParamNotFound);
    if (strValue == g_strParamNotFound)
    {
        fValue = g_fParamNotFound;
    }
    else
    {
        fValue = (float) atof(strValue);
    }

    return fValue;
}
//---------------------------------------------------------------------------
inline void CSceneViewerApp::SetSettingsParamFloat(CString strParam,
    float fValue)
{
    CString strValue;
    strValue.Format("%f", fValue);
    WriteProfileString("Settings", strParam, strValue);
}
//---------------------------------------------------------------------------
inline CString CSceneViewerApp::GetApplicationDirectory()
{
    return m_kApplicationDirectory;
}
//---------------------------------------------------------------------------
