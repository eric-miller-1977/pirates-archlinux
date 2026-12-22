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

#pragma once

using namespace System;

namespace NiManagedToolInterface
{
    public __gc class MLogger
    {
    public:
        static void LogDebug(System::String* pMessage);
        static void LogGeneral(System::String* pMessage);
        static void LogWarning(System::String* pMessage);
        static void LogEvent(System::String* pMessage);
    };
}