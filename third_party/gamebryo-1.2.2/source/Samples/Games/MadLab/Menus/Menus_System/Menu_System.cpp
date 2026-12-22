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
#include "Menu_System.h"
#include "MadLab.h"
#include "NiMenuDefs.h"
#include "RoomManager.h"
#include "Rooms_Hub/Room_Hub.h"

#include <NiSystem.h>

//---------------------------------------------------------------------------
MadLab* Menu_System::ms_pkMadLab = 0;
//---------------------------------------------------------------------------
int Menu_System::Update(float fAccumTime)
{
    NiMenuItem* pkItem = 0;

    int iRet = NiMenu::Update(fAccumTime, pkItem);
    if (iRet == RETURN_ITEM_SELECTED)
    {
        MadLabUtils::LogMessage("Menu_System:: Update> Selected %s\n", 
            pkItem->GetText());

        RoomManager* pkRoomManager = ms_pkMadLab->GetRoomManager();
        assert(pkRoomManager);

        switch (pkItem->GetIdentifier())
        {
        case MENUSYS_FLOOR1:
            {
            NiOutputDebugString("FLOOR1 MENU CHOICE\n");
            pkRoomManager->SetPendingLevel(Room_Hub::HUB_LEVEL_ONE, 
                ms_pkMadLab->GetAccumTime());
            return MENUCMD_CLOSE;
            }
        case MENUSYS_FLOOR2:
            {
            NiOutputDebugString("FLOOR2 MENU CHOICE\n");
            pkRoomManager->SetPendingLevel(Room_Hub::HUB_LEVEL_TWO, 
                ms_pkMadLab->GetAccumTime());
            return MENUCMD_CLOSE;
            }
        case MENUSYS_FLOOR3:
            {
            NiOutputDebugString("FLOOR3 MENU CHOICE\n");
            pkRoomManager->SetPendingLevel(Room_Hub::HUB_LEVEL_THREE, 
                ms_pkMadLab->GetAccumTime());
            return MENUCMD_CLOSE;
            }
        case MENUSYS_ROOMMENU:
            return MENUCMD_OPENROOMMENU;
        case MENUSYS_SHOWFPS:
            return MENUCMD_TOGGLEFPS;
        case MENUSYS_CLOSE:
            return MENUCMD_CLOSE;
        case MENUSYS_EXIT:
            return MENUCMD_EXITAPP;
        }
    }

    return MENUCMD_CONTINUE;
}
//---------------------------------------------------------------------------
bool Menu_System::FillMenuItems(void)
{
#if defined(WIN32) || defined(_XBOX)
    AddMenuItemAtEnd(MENUSYS_FLOOR1, true, 0, 0, "1st Floor");
    AddMenuItemAtEnd(MENUSYS_FLOOR2, true, 0, 0, "2nd Floor");
    AddMenuItemAtEnd(MENUSYS_FLOOR3, true, 0, 0, "3rd Floor");
#else
    AddMenuItemAtEnd(MENUSYS_FLOOR2, true, 0, 0, "1st Floor");
    AddMenuItemAtEnd(MENUSYS_FLOOR3, true, 0, 0, "2nd Floor");
#endif
    AddMenuItemAtEnd(MENUSYS_SEPARATOR0, false, 0, 0, "----------");
    AddMenuItemAtEnd(MENUSYS_ROOMMENU, true, 0, 0, "Room Menu");
    AddMenuItemAtEnd(MENUSYS_SEPARATOR0, false, 0, 0, "----------");
    AddMenuItemAtEnd(MENUSYS_SHOWFPS, true, 0, 0, "Toggle FPS");
    AddMenuItemAtEnd(MENUSYS_SEPARATOR0, false, 0, 0, "----------");
    AddMenuItemAtEnd(MENUSYS_CLOSE, true, 0, 0, "Close Menu");
    AddMenuItemAtEnd(MENUSYS_SEPARATOR0, false, 0, 0, "----------");
    AddMenuItemAtEnd(MENUSYS_EXIT, true, 0, 0, "Exit");

    return true;
}
//---------------------------------------------------------------------------
