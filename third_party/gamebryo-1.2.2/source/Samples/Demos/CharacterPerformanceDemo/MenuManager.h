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

#ifndef MENUMANAGER_H
#define MENUMANAGER_H

class NiMenu;
class NiScreenSpaceCamera;

class MenuManager
{
public:

    enum MenuID {
        MENUID_QUIT,
        MENUID_NEXTMODEL,
        MENUID_BATCHRENDER,
        MENUID_UPDATESELECTED,
        MENUID_BONELOD,
        MENUID_NUMCHARS,
        MENUID_ADDLIGHT_SPOT,
        MENUID_ADDLIGHT_DIR,
        MENUID_ADDLIGHT_POINT,
        MENUID_REMOVELIGHT,
        MENUID_WIREFRAME,
        MENUID_BACKGROUND,
        MENUID_CONSOLE
    };

    static bool Create(NiScreenSpaceCamera* pkCamera);
    static void Destroy();

    static MenuManager* Get();

    void UpdateMenu(float fTime);

    bool GetVisible() const;
    
    void SetMinUpdateDelta(float fDelta);
    float GetMinUpdateDelta() const;

    static PerformanceOptimizing* GetApp();

private:
    MenuManager();
    ~MenuManager();

    NiMenu* m_pkMenu;
    float m_fLastUpdateTime;
    float m_fMinUpdateDelta;

    static MenuManager* ms_pkTheMenuManager;
};

#include "MenuManager.inl"

#endif // #ifndef MENUMANAGER_H
