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
    public __gc class MUtility
    {
    public:
        static float GetCurrentTimeInSec();
        static String* GetGamebryoVersion();
        static int GetVersionFromString(String* strVersion);
        static void ScaleToFit(NiAVObject* pkObjToScale, NiAVObject* pkObjToMatch,
            float fPercentage, bool bAllowHiddenBoundsForToScale,
            bool bAllowHiddenBoundsForToMatch);

        static void SetImageSubFolder(String* strPath);

        static void GetWorldBounds(NiAVObject* pkObj, NiBound& kBound, bool bAllowHiddenBounds);
    private:
        static void GetWorldBoundsNode(NiNode* pkObj, NiBound& kBound, bool bAllowHiddenBounds);
    };
}