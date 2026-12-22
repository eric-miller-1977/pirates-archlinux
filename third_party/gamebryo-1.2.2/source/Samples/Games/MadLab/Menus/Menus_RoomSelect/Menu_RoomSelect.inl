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
inline Menu_RoomSelect::Menu_RoomSelect() : NiMenu()
{
}
//---------------------------------------------------------------------------
inline Menu_RoomSelect::~Menu_RoomSelect()
{
}
//---------------------------------------------------------------------------
inline Menu_RoomSelect* Menu_RoomSelect::Create(NiRenderer* pkRenderer, 
    NiScreenSpaceCamera* pkCamera, bool bUseGamePad)
{
    assert(pkRenderer);

    unsigned int uiBBWidth = pkRenderer->GetBackbufferWidth();
    unsigned int uiBBHeight = pkRenderer->GetBackbufferHeight();

    NiMenu::InitStruct kInit;
        
    kInit.m_sLocationX = uiBBWidth - 140;
    kInit.m_sLocationY = 16;
    kInit.m_sBorderWidth = 4;
    kInit.m_sBackBufferWidth = uiBBWidth;
    kInit.m_sBackBufferHeight = uiBBHeight;
    kInit.m_pkCamera = pkCamera; 
    // Need to include space for current and separator
    kInit.m_iMaxItemsShown = MENUROOMSELECT_COUNT;
    kInit.m_kTextColor = NiColorA(1.0f, 1.0f, 1.0f, 1.0f); 
    kInit.m_kSelectedColor = NiColorA(1.0f, 0.0f, 0.0f, 1.0f); 
    kInit.m_kBackgroundColor = NiColorA(1.0f, 1.0f, 1.0f, 0.5f); 
    kInit.m_pcMorePreviousIconFileName = "";
    kInit.m_pcMoreNextIconFileName = "";
#if defined(_XBOX) || defined(NGC) || defined(PS2)
    kInit.m_pcBackgroundFileName = "BACKGRND.TGA";
#else
    kInit.m_pcBackgroundFileName = "";
#endif

    kInit.m_ePreviousKey = NiInputKeyboard::KEY_UP;
    kInit.m_eNextKey = NiInputKeyboard::KEY_DOWN;
    kInit.m_eOpenCloseKey = NiInputKeyboard::KEY_ESCAPE;
    kInit.m_eSelectKey = NiInputKeyboard::KEY_RETURN;

    kInit.m_ePreviousButton = NiInputGamePad::NIGP_LUP; 
    kInit.m_eNextButton = NiInputGamePad::NIGP_LDOWN; 
    kInit.m_eSelectButton = NiInputGamePad::NIGP_RDOWN; 
    kInit.m_eOpenCloseButton = NiInputGamePad::NIGP_NONE;
        
    Menu_RoomSelect* pkMenu = new Menu_RoomSelect();
    if (!pkMenu)
        return 0;

    if (!pkMenu->Initialize(kInit))
    {
        delete pkMenu;
        return 0;
    }
    else
    {
        pkMenu->FillMenuItems();
    }

    return pkMenu;
}
//---------------------------------------------------------------------------
inline void Menu_RoomSelect::SetMadLab(MadLab* pkMadLab)
{
    ms_pkMadLab = pkMadLab;
}
//---------------------------------------------------------------------------
