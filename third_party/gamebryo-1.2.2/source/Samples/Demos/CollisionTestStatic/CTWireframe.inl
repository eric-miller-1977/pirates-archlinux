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
inline unsigned int CTWireframe::GetNumModels()
{
    return m_uiNumModels;
}
//---------------------------------------------------------------------------
inline NiNode* CTWireframe::GetModel(unsigned int uiIndex)
{
    if (uiIndex >= m_uiNumModels)
        return 0;
    return m_pspModel[uiIndex];
}
//---------------------------------------------------------------------------
inline NiNode* CTWireframe::GetSelectedModel()
{
    return m_pspModel[m_uiCurrentModel];
}
//---------------------------------------------------------------------------
inline void CTWireframe::ToggleShowAnyWireFrames()
{
    m_bToggleSomething = true;
    m_bToggleShowAnyWireFrames = true;
}
//---------------------------------------------------------------------------
inline void CTWireframe::ToggleWireABVs()
{
    m_bToggleSomething = true;
    m_bToggleWireABVs = true;
}
//---------------------------------------------------------------------------
inline void CTWireframe::ToggleWireFlashes()
{
    m_bToggleSomething = true;
    m_bToggleWireFlashes = true;
}
//---------------------------------------------------------------------------
inline void CTWireframe::ToggleWireABVProxies()
{
    m_bToggleSomething = true;
    m_bToggleWireProxies = true;
}
//---------------------------------------------------------------------------
