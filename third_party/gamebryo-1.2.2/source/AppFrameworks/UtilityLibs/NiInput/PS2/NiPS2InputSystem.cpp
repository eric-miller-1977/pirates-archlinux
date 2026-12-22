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

#include "NiPS2InputSystem.h"
#include "NiInputPS2GamePad.h"

NiImplementRTTI(NiPS2InputSystem, NiInputSystem);
NiImplementRTTI(NiPS2InputSystem::PS2CreateParams, 
                NiInputSystem::CreateParams);

//---------------------------------------------------------------------------
NiInputSystem* NiInputSystem::Create(CreateParams* pkParams)
{
    assert(NiIsKindOf(NiPS2InputSystem::PS2CreateParams, pkParams));

    NiPS2InputSystem* pkIS = new NiPS2InputSystem;
    if (pkIS)
    {
        if (pkIS->Initialize(pkParams) != NIIERR_OK)
        {
            delete pkIS;
            return NULL;
        }
    }

    return pkIS;
}
//---------------------------------------------------------------------------
NiPS2InputSystem::NiPS2InputSystem() : NiInputSystem()
{
}
//---------------------------------------------------------------------------
NiPS2InputSystem::~NiPS2InputSystem()
{
}
//---------------------------------------------------------------------------
NiInputGamePad* NiPS2InputSystem::OpenGamePad(unsigned int uiPort, 
    unsigned int uiSlot)
{
    return m_aspGamePads[uiPort];
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::HandleDeviceChanges()
{
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::HandleRemovals()
{
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::HandleInsertions()
{
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::Initialize(CreateParams* pkParams)
{
    assert(pkParams != NULL);
    NiInputSystem::Initialize(pkParams);

    int iInit = scePadInit(0);
    assert(iInit == 1);

    for (unsigned int p = 0; p < MAX_GAMEPADS; p++)
    {
        NiInputDevice::Description* pkDesc = new NiInputDevice::Description(
            NiInputDevice::NIID_GAMEPAD, p, 0, NULL);
        AddAvailableDevice(pkDesc);

        m_aspGamePads[p] = new NiInputPS2GamePad(pkDesc, m_iAxisRangeLow,
            m_iAxisRangeHigh);
    }

    EnumerateDevices();

    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::Shutdown()
{
    for (unsigned int p = 0; p < MAX_GAMEPADS; p++)
    {
        m_aspGamePads[p] = NULL;
    }

    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::EnumerateDevices()
{
    assert(!m_bEnumerating);

    m_bEnumerating = true;
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::CheckEnumerationStatus()
{
    assert(m_bEnumerating);

    bool bComplete = true;

    for (unsigned int p = 0; p < MAX_GAMEPADS; p++)
    {
        NiInputPS2GamePad* pkGamePad = NiSmartPointerCast(NiInputPS2GamePad,
            m_aspGamePads[p]);
        assert(NiIsKindOf(NiInputPS2GamePad, pkGamePad));

        pkGamePad->UpdateStatus();
        
        if (pkGamePad->GetStatus() == NiInputDevice::BUSY)
        {
            bComplete = false;
        }
    }

    if (bComplete)
    {
        m_bEnumerating = false;
        return NIIERR_ENUM_COMPLETE;
    }

    return NIIERR_ENUM_NOTCOMPLETE;
}
//---------------------------------------------------------------------------
bool NiPS2InputSystem::PS2DeviceInstanceToNiInputDescription(
    NiInputDevice::Description* pkNiDesc)
{
    return true;
}
//---------------------------------------------------------------------------
NiInputErr NiPS2InputSystem::ConfigureDevices()
{
    return NIIERR_OK;
}
//---------------------------------------------------------------------------
