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

#ifndef MIUTILS_H
#define MIUTILS_H

#include "NiMAX.h"

void MessageBox(int iString1, int iString2);
TCHAR* GetString(int iID);
void HandleError(int iStatus); 

void GetCfgFilename(Interface *pIntf, TCHAR *pFileName);
bool ToBool(int i);

Control * GetControlFromAnimatableName(Animatable *anim, char *name);

#endif
