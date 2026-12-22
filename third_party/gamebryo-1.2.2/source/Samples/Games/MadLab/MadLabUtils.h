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
#ifndef MADLABUTILS_H
#define MADLABUTILS_H

#include <NiApplication.h>

#if defined(NGC) || defined(PS2) || defined(_XBOX)
#define NO_SOUND
#endif

#if defined(PS2) || (defined(NGC) && !defined(__MWERKS__))
#define _MAX_PATH 260
#endif

class MadLabUtils
{
public:
    MadLabUtils();
    ~MadLabUtils();

    static float DegToRad(float fDeg);
    static float RadToDeg(float fRad);

    static void ResetAnimation(NiObjectNET *pObject, bool bAppTime, 
        bool bClamp = false);
    static void PrecacheGeometryRecursive(NiAVObject* pkAVObject);
    static void RemoveLights(NiAVObject* pkObj);
    static void CalculateGeometryTotalsForObject(NiAVObject* pkObj,
        int& iNumVerts, int& iNumTris, int& iNumBones);

#if defined(_DEBUG)
#define _ENABLE_LOG_MESSAGE_
#endif  //#if defined(_DEBUG)

#if defined(_ENABLE_LOG_MESSAGE_)
    static char ms_szMessage[2048];
#endif  //#if defined(_ENABLE_LOG_MESSAGE_)

    static void LogMessage(char* pszFmt, ...);
};

#include "MadLabUtils.inl"

#endif  //MADLABUTILS_H
