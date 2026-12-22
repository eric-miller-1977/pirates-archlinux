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

#include "stdafx.h"  
#include "NiConfigurableUIMap.h"

//---------------------------------------------------------------------------
NiConfigurableUIMap::NiConfigurableUIMap()
{
    m_pcName = new char[256];
    strcpy(m_pcName, "New Map");
    m_pkKeyboardMap = new NiSceneCommandList();
    m_pkMouseMap= new NiSceneCommandList();
    m_pkGamePadMap= new NiSceneCommandList();
    m_pkExternalMap = new NiTQueue<NiSceneCommand*>(50);
    m_uiPriorityListSizeKeyboard = 0;
    m_uiPriorityListSizeMouse = 0;
    m_uiPriorityListSizeGamePad = 0;
    m_iLowestPriorityValue = -99999;
    m_pkCommandFactory = new NiSceneCommandFactory(this);
    m_aiLastPriorityLevelKeyboard = NULL;
    m_aiLastPriorityLevelMouse = NULL;
    m_aiLastPriorityLevelGamePadStick = NULL;
    m_aiLastPriorityLevelGamePadButtons = NULL;
    m_apiGamePadStickMovementX = 0;
    m_apiGamePadStickMovementY = 0;
    m_pkGamePad = NULL;
    m_pkKeyboard = NULL;
    m_pkMouse = NULL;
    m_fDeadZonePercentage = 0.25f;
}
//---------------------------------------------------------------------------
NiConfigurableUIMap::~NiConfigurableUIMap()
{
    delete m_pkKeyboardMap;
    delete m_pkMouseMap;
    delete m_pkGamePadMap;
    delete m_pkExternalMap;
    delete m_aiLastPriorityLevelGamePadButtons;
    delete m_aiLastPriorityLevelGamePadStick;
    delete m_aiLastPriorityLevelKeyboard;
    delete m_aiLastPriorityLevelMouse;
    delete m_apiGamePadStickMovementX;
    delete m_apiGamePadStickMovementY;
    delete[] m_pcName;
}
//---------------------------------------------------------------------------
NiSceneCommandList* NiConfigurableUIMap::GetKeyboardList()
{
    return m_pkKeyboardMap;
}
//---------------------------------------------------------------------------
NiSceneCommandList* NiConfigurableUIMap::GetMouseList()
{
    return m_pkMouseMap;
}
//---------------------------------------------------------------------------
NiSceneCommandList* NiConfigurableUIMap::GetGamePadList()
{
    return m_pkGamePadMap;
}
//---------------------------------------------------------------------------
NiTQueue<NiSceneCommand*>* NiConfigurableUIMap::CreateMouseCommands()
{
    if (m_pkMouse == NULL)
        return NULL;

    int iX = 0;
    int iY = 0;
    m_pkMouse->GetCurrentMouseLocation(iX,iY);
    int iPrevX = 0;
    int iPrevY = 0;
    m_pkMouse->GetPreviousMouseLocation(iPrevX, iPrevY);
    if (iPrevX == -1 || iPrevY == 0)
        iPrevX = iX;
    if (iPrevY == -1 || iPrevY == 0)
        iPrevY = iY;
    
    int iDx = iX - iPrevX;
    int iDy = iY - iPrevY;

    m_pkMouse->UpdatePreviousMousePosition(iX, iY);

    short sWheelDelta = m_pkMouse->GetWheelDelta();
    long lModifiers = m_pkMouse->GetModifiers();

    for (unsigned int ui = 0; ui <  m_uiPriorityListSizeMouse; ui++)
        m_aiLastPriorityLevelMouse[ui] = m_iLowestPriorityValue;

    NiTList<NiSceneCommandInfo*>* pkList = m_pkMouseMap->GetList();
    NiTListIterator pkIterator = pkList->GetHeadPos();
    NiSceneMouseCommandInfo* pkCommandInfo = NULL;
    NiSceneCommand* pkCommand = NULL;
    //bool bAddedCommands = false;

    NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(25);
    while (pkIterator != NULL)
    {
        pkCommandInfo = (NiSceneMouseCommandInfo*)(NiSceneCommandInfo*)
            (pkList->Get(pkIterator));
        if (pkCommandInfo != NULL)
        {
            unsigned int uiMouseButtons = pkCommandInfo->m_lModifiers;// >> 4;
            bool bModifiersAreASubset = 
                ((lModifiers & pkCommandInfo->m_lModifiers) == 
                pkCommandInfo->m_lModifiers);
            if (MouseButtonsMatchStates(uiMouseButtons,
                pkCommandInfo->m_eDeviceState) && 
                (bModifiersAreASubset || 
                (pkCommandInfo->m_eDeviceState == NiDevice::DOUBLE_CLICKED)))
            {
                if ( GetMaxLevelForMouseButtons(uiMouseButtons) <= 
                    pkCommandInfo->m_iPriority)
                {
                    //NiOutputDebugString("MOUSE MATCH FOUND!\n");
                    SetLevelForMouseButtons(uiMouseButtons, 
                        pkCommandInfo->m_iPriority);
                    pkCommand = m_pkCommandFactory->CreateSceneMouseCommand(
                        pkCommandInfo, iDx, iDy, iX, iY, sWheelDelta);
                    if (pkCommand != NULL)
                        pkQueue->Add(pkCommand);
                    //bAddedCommands = true;

                }
            }
            
        }
        pkIterator = pkList->GetNextPos(pkIterator);
    }

    if (pkQueue->IsEmpty())
    {
        delete pkQueue;
        return NULL;
    }
    else
    {
        return pkQueue;
    }
}
//---------------------------------------------------------------------------
NiTQueue<NiSceneCommand*>* NiConfigurableUIMap::CreateGamePadCommands()
{
    if (m_pkGamePad == NULL)
        return NULL;
    long lModifiers = m_pkGamePad->GetModifiers();

    unsigned char ucX;
    unsigned char ucY;
    unsigned char ucDx;
    unsigned char ucDy;
    int iDx = 0;
    int iDy = 0;
    for (int i = 0; i < (int) m_pkGamePad->GetAnalogStickCount(); i++)
    {
        m_pkGamePad->PollAnalogStick((NiSceneGamePad::AnalogStick)i, 
            ucX, ucY);
        m_pkGamePad->GetPreviousStickValue((NiSceneGamePad::AnalogStick)i,
                ucDx, ucDy);
        iDx = ucX - ucDx - NiSceneGamePad::ANALOG_VALUE_NONE;
        iDy = ucY - ucDy - NiSceneGamePad::ANALOG_VALUE_NONE;
        m_apiGamePadStickMovementX[i] = ucX - /*m_fDeadZonePercentage *
            NiSceneGamePad::ANALOG_VALUE_NONE/2 - */
            NiSceneGamePad::ANALOG_VALUE_NONE;
        m_apiGamePadStickMovementY[i] = ucY - /*m_fDeadZonePercentage *
            NiSceneGamePad::ANALOG_VALUE_NONE/2 -*/ 
            NiSceneGamePad::ANALOG_VALUE_NONE;

        m_aiLastPriorityLevelGamePadStick[i] = m_iLowestPriorityValue;
    }

    for (unsigned int ui = 0; ui <  m_uiPriorityListSizeGamePad; ui++)
        m_aiLastPriorityLevelGamePadButtons[ui] = m_iLowestPriorityValue;

    NiTList<NiSceneCommandInfo*>* pkList = m_pkGamePadMap->GetList();
    NiTListIterator pkIterator = pkList->GetHeadPos();
    NiSceneGamePadCommandInfo* pkCommandInfo = NULL;
    NiSceneCommand* pkCommand = NULL;
    //bool bAddedCommands = false;

    NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(25);
    while (pkIterator != NULL)
    {
        pkCommandInfo = (NiSceneGamePadCommandInfo*)(NiSceneCommandInfo*)
            (pkList->Get(pkIterator));
        if (pkCommandInfo != NULL)
        {
            bool bAnalogStickStatesMatch = true;

            if (pkCommandInfo->m_eStick != NiSceneGamePad::GPAD_ANALOG_NONE)
            {
                bAnalogStickStatesMatch = 
                    (m_pkGamePad->GetDeviceStateForStick(
                    pkCommandInfo->m_eStick) == 
                    pkCommandInfo->m_eDeviceState);
            }
            
            unsigned int uiGamePadButtons = pkCommandInfo->m_lModifiers;
            bool bModifiersAreASubset = 
                ((lModifiers & pkCommandInfo->m_lModifiers) == 
                pkCommandInfo->m_lModifiers);
            if (bAnalogStickStatesMatch &&
                GamePadButtonsMatchStates(uiGamePadButtons,
                pkCommandInfo->m_eDeviceState) && 
                (bModifiersAreASubset || 
                (pkCommandInfo->m_eDeviceState == NiDevice::DOUBLE_CLICKED))) 
            {
                if (GetMaxLevelForStick(pkCommandInfo->m_eStick) <= 
                    pkCommandInfo->m_iPriority && 
                    GetMaxLevelForGamePadButtons(uiGamePadButtons) <= 
                    pkCommandInfo->m_iPriority)
                {
                    //NiOutputDebugString("GamePad MATCH FOUND!\n");
                    SetLevelForGamePadButtons(uiGamePadButtons, 
                        pkCommandInfo->m_iPriority);
                    SetLevelForGamePadStick(pkCommandInfo->m_eStick,
                        pkCommandInfo->m_iPriority);
                            
                    int iMovementX, iMovementY;
                    if (pkCommandInfo->m_eStick != 
                        NiSceneGamePad::GPAD_ANALOG_NONE)
                    {
                        iMovementX = m_apiGamePadStickMovementX[
                            pkCommandInfo->m_eStick];
                        iMovementY = m_apiGamePadStickMovementY[
                            pkCommandInfo->m_eStick];
                    }
                    else
                    {
                        iMovementX = 0;
                        iMovementY = 0;
                    }
                    
                    pkCommand = m_pkCommandFactory->CreateSceneGamePadCommand(
                        pkCommandInfo, iDx, iDy, iMovementX, iMovementY,
                        m_fDeadZonePercentage);
                    if (pkCommand != NULL)
                        pkQueue->Add(pkCommand);
                    //bAddedCommands = true;

                }
            }
            
        }
        pkIterator = pkList->GetNextPos(pkIterator);
    }

    if (pkQueue->IsEmpty())
    {
        delete pkQueue;
        return NULL;
    }
    else
    {
        return pkQueue;
    }
}
//---------------------------------------------------------------------------
NiTQueue<NiSceneCommand*>* NiConfigurableUIMap::CreateKeyboardCommands()
{
    if (m_pkKeyboard == NULL)
        return NULL;

    long lModifiers = m_pkKeyboard->GetModifiers();

    for (unsigned int ui = 0; ui <  m_uiPriorityListSizeKeyboard; ui++)
        m_aiLastPriorityLevelKeyboard[ui] = m_iLowestPriorityValue;

    NiTList<NiSceneCommandInfo*>* pkList = m_pkKeyboardMap->GetList();
    NiTListIterator pkIterator = pkList->GetHeadPos();
    NiSceneKeyboardCommandInfo* pkCommandInfo = NULL;
    NiSceneCommand* pkCommand = NULL;
    bool bAddedCommands = false;

    NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(25);
    while (pkIterator != NULL)
    {
        pkCommandInfo = (NiSceneKeyboardCommandInfo*)(NiSceneCommandInfo*)
            (pkList->Get(pkIterator));
        if (pkCommandInfo != NULL)
        {
            bool bModifiersAreASubset = 
                ((lModifiers & pkCommandInfo->m_lModifiers) == 
                pkCommandInfo->m_lModifiers);
            if (m_pkKeyboard->StatesMatch(pkCommandInfo->m_eKey, 
                    pkCommandInfo->m_eDeviceState) && bModifiersAreASubset) 
            {
                if (m_aiLastPriorityLevelKeyboard[pkCommandInfo->m_eKey] <= 
                    pkCommandInfo->m_iPriority)
                {
                    m_aiLastPriorityLevelKeyboard[pkCommandInfo->m_eKey] =
                        pkCommandInfo->m_iPriority;
                    pkCommand = m_pkCommandFactory->CreateSceneKeyboardCommand(
                        pkCommandInfo);
                    if (pkCommand != NULL)
                        pkQueue->Add(pkCommand);
                    bAddedCommands = true;
                }
            }
        }
        pkIterator = pkList->GetNextPos(pkIterator);
    }

    if (pkQueue->IsEmpty())
    {
        delete pkQueue;
        return NULL;
    }
    else
    {
        return pkQueue;
    }
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetGamePad(NiSceneGamePad* pkGamepad)
{
    if (pkGamepad == NULL)
        return;
    NiUIMap::SetGamePad(pkGamepad);
    m_uiPriorityListSizeGamePad = pkGamepad->GetDeviceStateArraySize();
    //delete m_aiLastPriorityLevelGamePadButtons;
    m_aiLastPriorityLevelGamePadButtons = new int[m_uiPriorityListSizeGamePad];
    m_aiLastPriorityLevelGamePadStick = new 
        int[NiSceneGamePad::GPAD_ANALOG_ALL];
    m_apiGamePadStickMovementX = new int[pkGamepad->GetAnalogStickCount()];
    m_apiGamePadStickMovementY = new int[pkGamepad->GetAnalogStickCount()];

    for (int i = 0; i < (int) pkGamepad->GetAnalogStickCount(); i++)
    {
        m_apiGamePadStickMovementX[i] = 0;
        m_apiGamePadStickMovementY[i] = 0;
    }
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetKeyboard(NiSceneKeyboard* pkKeyboard)
{
    if (pkKeyboard == NULL)
        return;
    NiUIMap::SetKeyboard(pkKeyboard);
    m_uiPriorityListSizeKeyboard = pkKeyboard->GetDeviceStateArraySize();
    delete m_aiLastPriorityLevelKeyboard;
    m_aiLastPriorityLevelKeyboard = new int [m_uiPriorityListSizeKeyboard];
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetMouse(NiSceneMouse* pkMouse)
{
    if (pkMouse == NULL)
        return;
    
    NiUIMap::SetMouse(pkMouse);
    m_uiPriorityListSizeMouse = pkMouse->GetDeviceStateArraySize();
    delete m_aiLastPriorityLevelMouse;
    m_aiLastPriorityLevelMouse = new int [m_uiPriorityListSizeMouse];
}
//---------------------------------------------------------------------------
NiSceneCommandFactoryPtr NiConfigurableUIMap::GetCommandFactory()
{
    return m_pkCommandFactory;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetCommandFactory(
    NiSceneCommandFactoryPtr spFactory)
{
    if (spFactory != NULL)
    {
        m_pkCommandFactory = spFactory;
        m_pkCommandFactory->SetParent(this);
    }
}
//---------------------------------------------------------------------------
bool NiConfigurableUIMap::MouseButtonsMatchStates(unsigned int uiMouseButtons,
    NiDevice::DeviceState eState)
{
    bool bAllDown = true;

    if (uiMouseButtons == NiSceneMouse::MMOD_NONE)
    {
        bAllDown = m_pkMouse->StatesMatch(NiSceneMouse::SCENEMOUSE_NOBUTTON,
            eState);
    }
    
    if ((uiMouseButtons & NiSceneMouse::MMOD_LEFT) == 
        NiSceneMouse::MMOD_LEFT)
    {
        bAllDown = bAllDown && 
            m_pkMouse->StatesMatch(NiSceneMouse::SCENEMOUSE_LBUTTON, eState);
    }
    
    if ((uiMouseButtons & NiSceneMouse::MMOD_MIDDLE) == 
        NiSceneMouse::MMOD_MIDDLE)
    {
        bAllDown = bAllDown && 
            m_pkMouse->StatesMatch(NiSceneMouse::SCENEMOUSE_MBUTTON, eState);
    }

    if ((uiMouseButtons & NiSceneMouse::MMOD_RIGHT) == 
        NiSceneMouse::MMOD_RIGHT)
    {
        bAllDown = bAllDown && 
            m_pkMouse->StatesMatch(NiSceneMouse::SCENEMOUSE_RBUTTON, eState);
    }

    if ((uiMouseButtons & NiSceneMouse::MMOD_WHEEL) == 
        NiSceneMouse::MMOD_WHEEL)
    {
        bAllDown = bAllDown && 
            m_pkMouse->StatesMatch(NiSceneMouse::SCENEMOUSE_WHEEL, eState);
    }
    return bAllDown;
}
//---------------------------------------------------------------------------
int NiConfigurableUIMap::GetMaxLevelForMouseButtons(
    unsigned int uiMouseButtons)
{
    int iMax = m_iLowestPriorityValue;
    
    if (uiMouseButtons == NiSceneMouse::MMOD_NONE)
    {
        iMax = NiMax(iMax, 
            m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_NOBUTTON]);
    }
    
    if ((uiMouseButtons & NiSceneMouse::MMOD_LEFT) == 
        NiSceneMouse::MMOD_LEFT)
    {
        iMax = NiMax(iMax, 
            m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_LBUTTON]);
    }
    
    if ((uiMouseButtons & NiSceneMouse::MMOD_MIDDLE) == 
        NiSceneMouse::MMOD_MIDDLE)
    {
        iMax = NiMax(iMax, 
            m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_MBUTTON]);
    }

    if ((uiMouseButtons & NiSceneMouse::MMOD_RIGHT) == 
        NiSceneMouse::MMOD_RIGHT)
    {
        iMax = NiMax(iMax, 
            m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_RBUTTON]);
    }

    if ((uiMouseButtons & NiSceneMouse::MMOD_WHEEL) == 
        NiSceneMouse::MMOD_WHEEL)
    {
        iMax = NiMax(iMax, 
            m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_WHEEL]);
    }    

    return iMax;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetLevelForMouseButtons(unsigned int uiMouseButtons, 
    int iLevel)
{
    if (uiMouseButtons == NiSceneMouse::MMOD_NONE)
        m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_NOBUTTON] = iLevel;
        
    if ((uiMouseButtons & NiSceneMouse::MMOD_LEFT) == 
        NiSceneMouse::MMOD_LEFT)
        m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_LBUTTON] = iLevel;
    
    if ((uiMouseButtons & NiSceneMouse::MMOD_MIDDLE) == 
        NiSceneMouse::MMOD_MIDDLE)
        m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_MBUTTON] = iLevel;

    if ((uiMouseButtons & NiSceneMouse::MMOD_RIGHT) == 
        NiSceneMouse::MMOD_RIGHT)
        m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_RBUTTON] = iLevel;

    if ((uiMouseButtons & NiSceneMouse::MMOD_WHEEL) == 
        NiSceneMouse::MMOD_WHEEL)
        m_aiLastPriorityLevelMouse[NiSceneMouse::SCENEMOUSE_WHEEL] = iLevel;
}
//---------------------------------------------------------------------------
bool NiConfigurableUIMap::GamePadButtonsMatchStates(
    unsigned int uiGamePadButtons, NiDevice::DeviceState eState)
{
    bool bAllDown = false;
  
    for (unsigned int ui = 0; ui < NiSceneGamePad::GPAD_BUTTON_ENDOFLIST; ui++)
    {
        unsigned int uiComparison = (unsigned int)NiPow(2, (float)ui);
        if ((uiGamePadButtons & uiComparison) == uiComparison)
        {
            bAllDown = bAllDown || m_pkGamePad->StatesMatch(ui, eState);
        }
    }

    if (uiGamePadButtons == NiSceneGamePad::GMOD_NONE && !bAllDown)
    {
        bAllDown = true;
    }

    return bAllDown;
}
//---------------------------------------------------------------------------
int  NiConfigurableUIMap::GetMaxLevelForGamePadButtons(
    unsigned int uiGamePadButtons)
{
    int iNiMax = m_iLowestPriorityValue;
    
    if (uiGamePadButtons == NiSceneGamePad::GMOD_NONE)
    {
        iNiMax = NiMax(iNiMax, 
            m_aiLastPriorityLevelGamePadButtons[NiSceneGamePad::GMOD_NONE]);
    }
    
    for (unsigned int ui = 1; ui < NiSceneGamePad::GPAD_BUTTON_ENDOFLIST; ui++)
    {
        unsigned int uiComparison = (unsigned int)NiPow(2,(float)ui);
        if ((uiGamePadButtons & uiComparison) == uiComparison)
            iNiMax = NiMax(iNiMax, m_aiLastPriorityLevelGamePadButtons[ui]);
    }
    
    return iNiMax;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetLevelForGamePadButtons(
    unsigned int uiGamePadButtons, int iLevel)
{
    if (uiGamePadButtons == NiSceneGamePad::GMOD_NONE)
        m_aiLastPriorityLevelGamePadButtons[NiSceneGamePad::GMOD_NONE] = iLevel;
        
    for (unsigned int ui = 1; ui < NiSceneGamePad::GPAD_BUTTON_ENDOFLIST; ui++)
    {
        unsigned int uiComparison = (unsigned int)NiPow(2, (float)ui);
        if ((uiGamePadButtons & uiComparison) == uiComparison)
            m_aiLastPriorityLevelGamePadButtons[ui] = iLevel;
    }    

}
//---------------------------------------------------------------------------
int NiConfigurableUIMap::GetMaxLevelForStick(
    NiSceneGamePad::AnalogStick eStick)
{
    if (eStick == NiSceneGamePad::GPAD_ANALOG_NONE)
        return m_iLowestPriorityValue;
    else
        return m_aiLastPriorityLevelGamePadStick[eStick];
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetLevelForGamePadStick(
    NiSceneGamePad::AnalogStick eStick, int iLevel)
{
    if (eStick == NiSceneGamePad::GPAD_ANALOG_NONE)
        return;
    else
        m_aiLastPriorityLevelGamePadStick[eStick] = iLevel;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetDeadzone(float fDeadZonePercentage)
{
    if (fDeadZonePercentage > 0 && fDeadZonePercentage < 1)
        m_fDeadZonePercentage = fDeadZonePercentage;
}
//---------------------------------------------------------------------------
float NiConfigurableUIMap::GetDeadzone()
{
    return m_fDeadZonePercentage;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SetName(const char* pcName)
{
    if (pcName != NULL)
    {
        delete m_pcName;
        int iLength = strlen(pcName)+1;
        m_pcName = new char[iLength];
        m_pcName = strcpy(m_pcName, pcName);
    }
}
//---------------------------------------------------------------------------
const char* NiConfigurableUIMap::GetName()
{
    return m_pcName;
}
//---------------------------------------------------------------------------
NiTQueue<NiSceneCommand*>* NiConfigurableUIMap::CreateExternalCommands()
{
    if (m_pkExternalMap != NULL)
    {
        NiTQueue<NiSceneCommand*>* pkQueue = new NiTQueue<NiSceneCommand*>(5);
        NiSceneCommand* pkCommand = NULL;
        if (m_pkExternalMap->GetSize() != 0)
        {
            while (m_pkExternalMap->GetSize() != 0)
            {
                pkQueue->Add(m_pkExternalMap->Remove());
            }
        }
        return pkQueue;
    }
    return NULL;
}
//---------------------------------------------------------------------------
void NiConfigurableUIMap::SendCommand(NiSceneCommand* pkCommand)
{
    if (m_pkExternalMap != NULL)
    {
        m_pkExternalMap->Add(pkCommand);
    }
}
//---------------------------------------------------------------------------
        