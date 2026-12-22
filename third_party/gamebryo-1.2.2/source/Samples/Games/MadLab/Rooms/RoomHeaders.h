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
#ifndef ROOMHEADERS_H
#define ROOMHEADERS_H

#include "Rooms_Hub/Room_Hub.h"
#include "Rooms_Clone/Room_Clone.h"
#include "Rooms_Particles/Room_Particles.h"
#include "Rooms_MaxPoly/Room_MaxPoly.h"
#include "Rooms_Balcony/Room_Balcony.h"
#include "Rooms_Cemetery/Room_Cemetery.h"
#include "Rooms_Mirror/Room_Mirror.h"
#include "Rooms_Sound/Room_Sound.h"
#include "Rooms_FireAndIce/Room_FireAndIce.h"
#if defined(WIN32) || defined(_XBOX)
#include "Rooms_SnailCave/Room_SnailCave.h"
#endif  //#if defined(WIN32) || defined(_XBOX)

#endif  //ROOMHEADERS_H
