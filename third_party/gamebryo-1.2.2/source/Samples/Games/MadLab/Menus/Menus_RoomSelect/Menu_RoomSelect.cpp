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
#include "MadLabUtils.h"
#include "Menu_RoomSelect.h"
#include "MadLab.h"
#include "NiMenuDefs.h"
#include "Rooms_Hub/Room_Hub.h"

#if defined(WIN32) && !defined(_XBOX)
#include "Rooms_SnailCave/Room_SnailCave.h"
#endif
#include <NiSystem.h>

//---------------------------------------------------------------------------
MadLab* Menu_RoomSelect::ms_pkMadLab = 0;
//---------------------------------------------------------------------------
int Menu_RoomSelect::Update(float fAccumTime)
{
    NiMenuItem* pkItem = 0;

    int iRet = NiMenu::Update(fAccumTime, pkItem);
    if (iRet == RETURN_ITEM_SELECTED)
    {
        MadLabUtils::LogMessage("Menu_RoomSelect:: Update> Selected %s\n", 
            pkItem->GetText());

        switch (pkItem->GetIdentifier())
        {
#if (defined(WIN32) || defined(_XBOX))
        case MENUROOMSELECT_SNAILCAVE:
            MadLabUtils::LogMessage("SNAILCAVE\n");
            SetJumpRoom(Room::ROOM_TYPE_SNAILCAVE);
            return MENUCMD_ROOMJUMP;
#endif  //#if defined(WIN32) || defined(_XBOX)
        case MENUROOMSELECT_CEMETERY:
            MadLabUtils::LogMessage("CEMETERY\n");
            SetJumpRoom(Room::ROOM_TYPE_CEMETERY);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_PARTICLES:
            MadLabUtils::LogMessage("PARTICLES\n");
            SetJumpRoom(Room::ROOM_TYPE_PARTICLES);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_MAXPOLY:
            MadLabUtils::LogMessage("MAXPOLY\n");
            SetJumpRoom(Room::ROOM_TYPE_MAXPOLY);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_SOUND:
            MadLabUtils::LogMessage("SOUND\n");
            SetJumpRoom(Room::ROOM_TYPE_SOUND);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_MIRROR:
            MadLabUtils::LogMessage("MIRROR\n");
            SetJumpRoom(Room::ROOM_TYPE_MIRROR);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_BALCONY:
            MadLabUtils::LogMessage("BALCONY\n");
            SetJumpRoom(Room::ROOM_TYPE_BALCONY);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_FIREICE:
            MadLabUtils::LogMessage("FIREICE\n");
            SetJumpRoom(Room::ROOM_TYPE_FIREICE);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_CLONE:
            MadLabUtils::LogMessage("CLONE\n");
            SetJumpRoom(Room::ROOM_TYPE_CLONE);
            return MENUCMD_ROOMJUMP;
        case MENUROOMSELECT_CLOSE:
            return MENUCMD_CLOSE;
        };
    }

    return MENUCMD_CONTINUE;
}
//---------------------------------------------------------------------------
unsigned int Menu_RoomSelect::GetJumpRoom()
{
    return m_uiJumpRoom;
}
//---------------------------------------------------------------------------
void Menu_RoomSelect::SetJumpRoom(unsigned int uiRoom)
{
    m_uiJumpRoom = uiRoom;
}
//---------------------------------------------------------------------------
bool Menu_RoomSelect::FillMenuItems(void)
{
#if (defined(WIN32) && defined(_XBOX))
    AddMenuItemAtEnd(MENUROOMSELECT_SNAILCAVE, true, 0, 0, "SnailCave");
#elif defined(WIN32) && !defined(_XBOX)
    if (CardMatchesShaderVersion())
        AddMenuItemAtEnd(MENUROOMSELECT_SNAILCAVE, true, 0, 0, "SnailCave");
#endif  //#if defined(WIN32) || defined(_XBOX)

    AddMenuItemAtEnd(MENUROOMSELECT_CEMETERY, true, 0, 0, "Cemetery");
    AddMenuItemAtEnd(MENUROOMSELECT_PARTICLES, true, 0, 0, "Particles");
    AddMenuItemAtEnd(MENUROOMSELECT_MAXPOLY, true, 0, 0, "MaxPoly");
    AddMenuItemAtEnd(MENUROOMSELECT_SOUND, true, 0, 0, "Sound");
    AddMenuItemAtEnd(MENUROOMSELECT_MIRROR, true, 0, 0, "Mirror");
    AddMenuItemAtEnd(MENUROOMSELECT_BALCONY, true, 0, 0, "Balcony");
    AddMenuItemAtEnd(MENUROOMSELECT_FIREICE, true, 0, 0, "Fire & Ice");
    AddMenuItemAtEnd(MENUROOMSELECT_CLONE, true, 0, 0, "Clone");
    AddMenuItemAtEnd(MENUROOMSELECT_SEPARATOR, false, 0, 0, "----------");
    AddMenuItemAtEnd(MENUROOMSELECT_CLOSE, true, 0, 0, "Close Menu");

    return true;
}
//---------------------------------------------------------------------------
