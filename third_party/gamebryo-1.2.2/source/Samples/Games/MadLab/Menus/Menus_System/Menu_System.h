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
#ifndef MENU_SYSTEM_H
#define MENU_SYSTEM_H

#include "NiMenu.h"

class MadLab;


class Menu_System : public NiMenu
{
protected:
    enum ItemIDs
    {
        MENUSYS_FLOOR1      = 0,
        MENUSYS_FLOOR2,
        MENUSYS_FLOOR3,
        MENUSYS_ROOMMENU,
        MENUSYS_SHOWFPS,
        MENUSYS_CLOSE,
        MENUSYS_SEPARATOR0,
        MENUSYS_EXIT,
        // Put new entries before this!
        MENUSYS_ITEMCOUT
    };
    
    Menu_System();

public:
    virtual ~Menu_System();

    static Menu_System* Create(NiRenderer* pkRenderer, 
        NiScreenSpaceCamera* pkCamera);

    //
    int Update(float fAccumTime);

    virtual bool FillMenuItems();

    static void SetMadLab(MadLab* pkMadLab);

protected:
    static MadLab* ms_pkMadLab;
};

#include "Menu_System.inl"

#endif  //MENU_SYSTEM_H
