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

// Precompiled Header
#include "NiPortalPCH.h"

#include "NiPortal.h"
#include "NiPortalSDM.h"
#include "NiRoom.h"
#include "NiRoomGroup.h"

NiImplementSDMConstructor(NiPortal);

#ifdef NIPORTAL_EXPORT
NiImplementDllMain(NiPortal);
#endif

//---------------------------------------------------------------------------
void NiPortalSDM::Init()
{
    NiImplementSDMInitCheck();

    NiRegisterStream(NiPortal);
    NiRegisterStream(NiRoom);
    NiRegisterStream(NiRoomGroup);
    NiStream::RegisterLoader("NiWall", NiRoom::CreateOldWallObject);
}
//---------------------------------------------------------------------------
void NiPortalSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiPortal);
    NiUnregisterStream(NiRoom);
    NiUnregisterStream(NiRoomGroup);
    NiUnregisterStream(NiWall);

}
//---------------------------------------------------------------------------
