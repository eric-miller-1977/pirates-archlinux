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
#include "MFramework.h"

using namespace NiManagedToolInterface;
//---------------------------------------------------------------------------
void MLogger::LogDebug(System::String* pMessage)
{
#ifdef _DEBUG
    MMessageChannel* pkChannel = MFramework::Instance->Output->Channel[0];
    if (pkChannel)
    {
        pkChannel->Add(pMessage);
    }
#endif
}
//---------------------------------------------------------------------------
void MLogger::LogGeneral(System::String* pMessage)
{
    MMessageChannel* pkChannel = MFramework::Instance->Output->Channel[1];
    if (pkChannel)
    {
        pkChannel->Add(pMessage);
    }
}
//---------------------------------------------------------------------------
void MLogger::LogWarning(System::String* pMessage)
{
    MMessageChannel* pkChannel = MFramework::Instance->Output->Channel[2];
    if (pkChannel)
    {
        pkChannel->Add(pMessage);
    }
}
//---------------------------------------------------------------------------
void MLogger::LogEvent(System::String* pMessage)
{
#ifdef _DEBUG
    MMessageChannel* pkChannel = MFramework::Instance->Output->Channel[3];
    if (pkChannel)
    {
        pkChannel->Add(pMessage);
    }
#endif
}
//---------------------------------------------------------------------------
