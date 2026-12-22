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
#ifndef MENU_ROOMSELECT_H
#define MENU_ROOMSELECT_H

#include "NiMenu.h"

class MadLab;

class Menu_RoomSelect : public NiMenu
{
protected:
    enum ItemIDs
    {
#if defined(WIN32) || defined(_XBOX)
        MENUROOMSELECT_SNAILCAVE = 0,
        MENUROOMSELECT_CEMETERY,
#else   //#if defined(WIN32) || defined(_XBOX)
        MENUROOMSELECT_CEMETERY = 0,
#endif  //#if defined(WIN32) || defined(_XBOX)
        MENUROOMSELECT_PARTICLES,
        MENUROOMSELECT_MAXPOLY,
        MENUROOMSELECT_SOUND,
        MENUROOMSELECT_MIRROR,
        MENUROOMSELECT_BALCONY,
        MENUROOMSELECT_FIREICE,
        MENUROOMSELECT_CLONE,
        MENUROOMSELECT_SEPARATOR,
        MENUROOMSELECT_CLOSE,
        // Put new items prior to here
        MENUROOMSELECT_COUNT
    };

    Menu_RoomSelect();

public:
    virtual ~Menu_RoomSelect();

    static Menu_RoomSelect* Create(NiRenderer* pkRenderer, 
        NiScreenSpaceCamera* pkCamera, bool bUseGamePad);

    //
    int Update(float fAccumTime);

    virtual bool FillMenuItems(void);

    unsigned int GetJumpRoom();
    void SetJumpRoom(unsigned int uiRoom);

    static void SetMadLab(MadLab* pkMadLab);

protected:
    unsigned int m_uiJumpRoom;
    static MadLab* ms_pkMadLab;
};

#include "Menu_RoomSelect.inl"

#endif  //MENU_ROOMSELECT_H
