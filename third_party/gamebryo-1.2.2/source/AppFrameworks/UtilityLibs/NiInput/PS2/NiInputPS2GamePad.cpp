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

#include "NiInputPS2GamePad.h"

NiImplementRTTI(NiInputPS2GamePad, NiInputGamePad);

u_long128 NiInputPS2GamePad::ms_aauqPadDmaBuf[
    NiInputSystem::MAX_GAMEPADS][scePadDmaBufferMax]
    __attribute__((aligned(64)));

//---------------------------------------------------------------------------
NiInputPS2GamePad::NiInputPS2GamePad(
    NiInputDevice::Description* pkDescription, int iStickRangeLow,
    int iStickRangeHigh) :
    NiInputGamePad(pkDescription, iStickRangeLow, iStickRangeHigh)
{
    unsigned int uiPort = pkDescription->GetPort();
    assert(uiPort < 2);

    int iOpen = scePadPortOpen(uiPort, 0, ms_aauqPadDmaBuf[uiPort]);
    assert(iOpen == 1);

    // m_eStatus is exposed to the application.
    // m_eBusyState is not exposed, and provides more detailed state
    // information, needed for implementation purposes, about what is going on
    // when m_eStatus is not READY.

    m_eStatus = BUSY;
    m_eBusyState = OPENED;
    m_bAsync = false;
}

//---------------------------------------------------------------------------
NiInputPS2GamePad::~NiInputPS2GamePad()
{
    int iClose = scePadPortClose(GetPort(), GetSlot());
    assert(iClose == 1);
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::SetErrorState()
{
    m_eStatus = REMOVED;
    m_eBusyState = OPENED;
    m_bAsync = false;
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::HandleDigitalButton(unsigned int uiState,
    unsigned int uiMask, Button eButton)
{
    if (uiState & uiMask)
    {
        RecordButtonPress(eButton, 255);
    }
    else
    {
        RecordButtonRelease(eButton);
    }
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::HandleAnalogButton(unsigned char ucValue,
    Button eButton)
{
    if (ucValue > 0)
    {
        RecordButtonPress(eButton, ucValue);
    }
    else
    {
        RecordButtonRelease(eButton);
    }
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::UpdateStatus()
{
    unsigned int uiPort = GetPort();

    if (m_eStatus == READY)
    {
        int iState = scePadGetState(uiPort, 0);
        
        if (iState != scePadStateFindCTP1 && iState != scePadStateStable)
        {
            SetErrorState();
        }
    }
    else
    {
        if (m_bAsync)
        {
            int iReqState = scePadGetReqState(uiPort, 0);

            if (iReqState == scePadReqStateComplete)
            {
                m_bAsync = false;
            }
            else if (iReqState == scePadReqStateFailed)
            {
                SetErrorState();
            }
        }
        else
        {
            UpdateBusyState();
        }
    }
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::UpdateBusyState()
{
    int iRet;
    unsigned int uiPort = GetPort();

    switch (m_eBusyState)
    {
    case  OPENED:
        iRet = scePadGetState(uiPort, 0);
        
        if (iRet == scePadStateFindCTP1 || iRet == scePadStateStable)
        {
            m_eBusyState = REQUEST_MODE;
        }
        else if (iRet == scePadStateDiscon || iRet == scePadStateError)
        {
            SetErrorState();
        }
        break;
        
    case REQUEST_MODE:
        // Enable analog mode

        iRet = scePadInfoMode(uiPort, 0, InfoModeIdTable, -1);
        m_bAnalog = (iRet != 0);

        if (m_bAnalog)
        {
            iRet = scePadSetMainMode(uiPort, 0, 1, 0);
            
            if (iRet == 1)
            {
                m_bAsync = true;
                m_eBusyState = REQUEST_PRESSURE_SENSITIVE;
            }
            else
            {
                SetErrorState();
            }
        }
        else
        {
            m_bPressureSensitive = false;
            m_uiActuators = 0;
            m_eStatus = READY;
        }
        break;
        
    case REQUEST_PRESSURE_SENSITIVE:
        // Determine whether device supports pressure sensitive buttons. If so,
        // enable them.

        m_bPressureSensitive = (scePadInfoPressMode(uiPort, 0) == 1);
        
        if (m_bPressureSensitive)
        {
            iRet = scePadEnterPressMode(uiPort, 0);
            
            if (iRet == 1)
            {
                m_bAsync = true;
                m_eBusyState = REQUEST_ACTUATOR;
            }
            else
            {
                SetErrorState();
            }
        }
        else
        {
            m_eBusyState = REQUEST_ACTUATOR;
        }
        break;

    case REQUEST_ACTUATOR:
        InitActuatorData();
        iRet = scePadSetActAlign(uiPort, 0, m_aucActuatorData);

        if (iRet == 1)
        {
            m_bAsync = true;
            m_eBusyState = DONE_INIT;
        }
        else
        {
            SetErrorState();
        }
        break;

    default:
        assert(m_eBusyState == DONE_INIT);
        m_eStatus = READY;
        break;
    }
}

//---------------------------------------------------------------------------
NiInputErr NiInputPS2GamePad::UpdateDevice()
{
    NiInputGamePad::UpdateDevice();

    if (m_eStatus == READY)
    {
        unsigned int uiPort = GetPort();
        unsigned char aucRData[32];

        int iRead = scePadRead(uiPort, 0, aucRData);
        
        if (iRead == 0)
        {
            SetErrorState();
        }
        else
        {
            unsigned int uiDigitalState =
                0xffff ^ ((aucRData[2] << 8) | aucRData[3]);

            HandleDigitalButton(uiDigitalState, SCE_PADi, NIGP_A); // left stick
            HandleDigitalButton(uiDigitalState, SCE_PADj, NIGP_B); // right stick
            HandleDigitalButton(uiDigitalState, SCE_PADstart, NIGP_START);
            HandleDigitalButton(uiDigitalState, SCE_PADselect, NIGP_SELECT);

            if (m_bPressureSensitive)
            {
                HandleAnalogButton(aucRData[10], NIGP_LUP);
                HandleAnalogButton(aucRData[11], NIGP_LDOWN);
                HandleAnalogButton(aucRData[ 9], NIGP_LLEFT);
                HandleAnalogButton(aucRData[ 8], NIGP_LRIGHT);
                HandleAnalogButton(aucRData[16], NIGP_L1);
                HandleAnalogButton(aucRData[18], NIGP_L2);
                HandleAnalogButton(aucRData[17], NIGP_R1);
                HandleAnalogButton(aucRData[19], NIGP_R2);
                HandleAnalogButton(aucRData[12], NIGP_RUP);
                HandleAnalogButton(aucRData[14], NIGP_RDOWN);
                HandleAnalogButton(aucRData[15], NIGP_RLEFT);
                HandleAnalogButton(aucRData[13], NIGP_RRIGHT);
            }
            else
            {
                HandleDigitalButton(uiDigitalState, SCE_PADLup, NIGP_LUP);
                HandleDigitalButton(uiDigitalState, SCE_PADLdown, NIGP_LDOWN);
                HandleDigitalButton(uiDigitalState, SCE_PADLleft, NIGP_LLEFT);
                HandleDigitalButton(uiDigitalState, SCE_PADLright, NIGP_LRIGHT);
                HandleDigitalButton(uiDigitalState, SCE_PADL1, NIGP_L1);
                HandleDigitalButton(uiDigitalState, SCE_PADL2, NIGP_L2);
                HandleDigitalButton(uiDigitalState, SCE_PADR1, NIGP_R1);
                HandleDigitalButton(uiDigitalState, SCE_PADR2, NIGP_R2);
                HandleDigitalButton(uiDigitalState, SCE_PADRup, NIGP_RUP);
                HandleDigitalButton(uiDigitalState, SCE_PADRdown, NIGP_RDOWN);
                HandleDigitalButton(uiDigitalState, SCE_PADRleft, NIGP_RLEFT);
                HandleDigitalButton(uiDigitalState, SCE_PADRright, NIGP_RRIGHT);
            }

            if (m_bAnalog)
            {
                SetRawAxisValue(NIGP_DEFAULT_RIGHT_HORZ, aucRData[4]);
                SetRawAxisValue(NIGP_DEFAULT_RIGHT_VERT, aucRData[5]);
                SetRawAxisValue(NIGP_DEFAULT_LEFT_HORZ, aucRData[6]);
                SetRawAxisValue(NIGP_DEFAULT_LEFT_VERT, aucRData[7]);
            }
        }
    }
    else
    {
        UpdateStatus();
    }

    return NIIERR_OK;
}

//---------------------------------------------------------------------------
// rumble
//---------------------------------------------------------------------------
void NiInputPS2GamePad::InitActuatorData()
{
    unsigned int uiPort = GetPort();
    
    m_uiActuators = scePadInfoAct(uiPort, 0, -1, 0);
    assert(m_uiActuators <= MAX_ACTUATORS);

    unsigned int a;

    for (a = 0; a < m_uiActuators; a++)
    {
        int iAct = scePadInfoAct(uiPort, 0, a, InfoActSize);

        assert(iAct == 0 || iAct == 1);

        m_aucActuatorMax[a] = (iAct == 0) ? 1 : 255;
        m_aucActuatorData[a] = a;
    }

    for ( ; a < MAX_ACTUATORS; a++)
    {
        m_aucActuatorMax[a] = 0;
        m_aucActuatorData[a] = 0xff;
    }
}

//---------------------------------------------------------------------------
unsigned int NiInputPS2GamePad::GetMotorCount() const
{
    return m_uiActuators;
}

//---------------------------------------------------------------------------
unsigned int NiInputPS2GamePad::GetRumbleRange(unsigned int uiMotor) const
{
    if (uiMotor >= m_uiActuators)
        return 0;

    return m_aucActuatorMax[uiMotor];
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::SetRumbleValue(unsigned int uiMotor,
    unsigned int uiValue, bool bCommit)
{
    if (uiMotor >= m_uiActuators)
        return;

    m_aucActuatorData[uiMotor] = uiValue;

    if (bCommit)
    {
        StartRumble();
    }
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::GetRumbleValue(unsigned int uiMotor,
    unsigned int &uiValue) const
{
    uiValue = (uiMotor >= m_uiActuators) ? 0 : m_aucActuatorData[uiMotor];
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::StartRumble()
{
    if (m_uiActuators > 0)
    {
        unsigned int uiPort = GetPort();
        
        scePadSetActDirect(uiPort, 0, m_aucActuatorData);
    }
}

//---------------------------------------------------------------------------
void NiInputPS2GamePad::StopRumble(bool bQuickStop)
{
    if (m_uiActuators > 0)
    {
        unsigned long ulZero = 0;
        unsigned int uiPort = GetPort();
        
        scePadSetActDirect(uiPort, 0, (unsigned char*) &ulZero);
    }
}
