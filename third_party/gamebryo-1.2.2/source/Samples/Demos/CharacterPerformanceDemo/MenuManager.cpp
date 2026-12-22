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

#include "CharacterPerformanceDemo.h"
#include "PerformanceOptimizing.h"
#include "MenuManager.h"
#include "NiMenuItemFloatData.h"
#include "NiMenuItemIntData.h"
#include "NiMenuItemBooleanData.h"
#include "NiApplication.h"

//---------------------------------------------------------------------------
MenuManager* MenuManager::ms_pkTheMenuManager = 0;
//---------------------------------------------------------------------------
bool MenuManager::Create(NiScreenSpaceCamera* pkCamera)
{
    if (!ms_pkTheMenuManager)
    {
        ms_pkTheMenuManager = new MenuManager;

        NiMenu::InitStruct kMenuInit;    
        kMenuInit.m_pkCamera = pkCamera;
        kMenuInit.m_ePreviousButton = NiInputGamePad::NIGP_LUP;
        kMenuInit.m_eNextButton = NiInputGamePad::NIGP_LDOWN;
        kMenuInit.m_eSelectButton = NiInputGamePad::NIGP_RDOWN;
        kMenuInit.m_eOpenCloseButton = NiInputGamePad::NIGP_NONE;
        kMenuInit.m_ePreviousKey = NiInputKeyboard::KEY_UP;
        kMenuInit.m_eNextKey = NiInputKeyboard::KEY_DOWN;
        kMenuInit.m_eSelectKey = NiInputKeyboard::KEY_RETURN;
        kMenuInit.m_eOpenCloseKey = NiInputKeyboard::KEY_NOKEY;
        kMenuInit.m_kBackgroundColor = NiColorA(0.25f, 0.25f, 0.25f, 0.25f);
        kMenuInit.m_iMaxItemsShown = 15;
        kMenuInit.m_sLocationX = 
            (short)((float)NiRenderer::GetRenderer()->GetBackbufferWidth() * 0.60f);
#if defined(NGC) || defined(_XBOX)
        kMenuInit.m_sLocationY = 20;
#else
        kMenuInit.m_sLocationY = 0;
#endif
        kMenuInit.m_sBackBufferHeight = 
            NiRenderer::GetRenderer()->GetBackbufferHeight();
        kMenuInit.m_sBackBufferWidth = 
            NiRenderer::GetRenderer()->GetBackbufferWidth();

        ms_pkTheMenuManager->m_pkMenu = NiMenu::Create(kMenuInit);
        if (!ms_pkTheMenuManager->m_pkMenu)
        {
            NiOutputDebugString("MenuManager::Create -- "
                "Menu Initialization Failed\n");
            Destroy();
            return false;
        }

        ms_pkTheMenuManager->m_pkMenu->
            AddMenuItemAtEnd(MENUID_QUIT, true, 0, 0, "Quit");
        ms_pkTheMenuManager->m_pkMenu->InsertItem_Int(MENUID_NUMCHARS, 0,
            0, "Objects", GetApp()->m_kDemo.m_uiNumMeshes, 0, 500, 1, 10);
        ms_pkTheMenuManager->m_pkMenu->
            AddMenuItemAtEnd(MENUID_NEXTMODEL, true, 0, 0, "Next Model");
        ms_pkTheMenuManager->m_pkMenu->InsertItem_Bool(MENUID_UPDATESELECTED,
            0, 0, "UpdateSelected", 
            GetApp()->m_bUseUpdateSelected);


#if 0   // Batch rendering not currently implemented
        ms_pkTheMenuManager->m_pkMenu->InsertItem_Bool(MENUID_BATCHRENDER,
            0, 0, "Batch Render", 
            GetApp()->m_bBatch);
#endif

        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(MENUID_BONELOD, true,
            0, 0, "Toggle Bone LOD");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_ADDLIGHT_DIR, true, 0, 0, "Add Dir Light");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_ADDLIGHT_SPOT, true, 0, 0, "Add Spot Light");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_ADDLIGHT_POINT, true, 0, 0, "Add Point Light");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_REMOVELIGHT, true, 0, 0, "Remove Light");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_WIREFRAME, true, 0, 0, "Toggle Wireframe");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_BACKGROUND, true, 0, 0, "Toggle Background");
        ms_pkTheMenuManager->m_pkMenu->AddMenuItemAtEnd(
            MENUID_CONSOLE, true, 0, 0, "Toggle Console");

        ms_pkTheMenuManager->m_pkMenu->SetVisible(false);

    }
    return true;
}
//---------------------------------------------------------------------------
void MenuManager::Destroy()
{
    delete ms_pkTheMenuManager;
    ms_pkTheMenuManager = 0;
}
//---------------------------------------------------------------------------
MenuManager::MenuManager() : m_pkMenu(0), m_fLastUpdateTime(0.0f),
    m_fMinUpdateDelta(0.1f) 
{
}
//---------------------------------------------------------------------------
MenuManager::~MenuManager()
{
    delete m_pkMenu;
}
//---------------------------------------------------------------------------
void MenuManager::UpdateMenu(float fTime)
{
    NiInputKeyboard* pkKeyboard = NiApplication::ms_pkApplication->
        GetInputSystem()->GetKeyboard();

    // Check for the keyboard exists
    if (pkKeyboard)
    {
        if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
        {
            m_pkMenu->SetVisible(!m_pkMenu->GetVisible());
        }
    }

    NiInputGamePad* pkGamePad = NiApplication::ms_pkApplication->
        GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (pkGamePad)
    {
        if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_START))
        {
            m_pkMenu->SetVisible(!m_pkMenu->GetVisible());
        }
    }

    // Don't do anything if not visible
    if (!m_pkMenu->GetVisible())
    {
        return;
    }

    NiMenuItem* pkItem;
    if (m_pkMenu->Update(fTime, pkItem) != NiMenu::RETURN_NONE)
    {
        switch(pkItem->GetIdentifier())
        {
        case MENUID_QUIT: 
            NiApplication::ms_pkApplication->QuitApplication();
            break;
        case MENUID_NUMCHARS:
            GetApp()->AddRemoveModels(
                ((NiMenuItemIntData*)pkItem)->GetIntData() -
                GetApp()->m_kDemo.m_uiNumMeshes);
            break;
        case MENUID_NEXTMODEL:
            GetApp()->NextModel();
            break;
        case MENUID_UPDATESELECTED:
            GetApp()->m_bUseUpdateSelected = 
                ((NiMenuItemBooleanData*)pkItem)->GetBooleanData();
            break;
        case MENUID_BATCHRENDER:
            GetApp()->ToggleBatchRender();
            break;
        case MENUID_BONELOD: 
            GetApp()->ToggleBoneLOD();
            break;
        case MENUID_ADDLIGHT_DIR:
            GetApp()->AddRemoveLights(1, &NiDirectionalLight::m_RTTI);
            break;
        case MENUID_ADDLIGHT_SPOT:
            GetApp()->AddRemoveLights(1, &NiSpotLight::m_RTTI);
            break;
        case MENUID_ADDLIGHT_POINT:
            GetApp()->AddRemoveLights(1, &NiPointLight::m_RTTI);
            break;
        case MENUID_REMOVELIGHT:
            GetApp()->AddRemoveLights(-1);
            break;
        case MENUID_WIREFRAME:
            GetApp()->ToggleWireframe();
            break;
        case MENUID_BACKGROUND:
            GetApp()->ToggleBackground();
            break;
        case MENUID_CONSOLE:
            GetApp()->m_spScreenConsole->Enable(
                !GetApp()->m_spScreenConsole->IsEnabled());
            break;
        }

        GetApp()->m_bForceScreenConsoleUpdate = true;
    }

    m_fLastUpdateTime = fTime;
}
//---------------------------------------------------------------------------
