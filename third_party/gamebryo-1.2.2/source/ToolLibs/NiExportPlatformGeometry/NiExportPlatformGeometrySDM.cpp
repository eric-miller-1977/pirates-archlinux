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

#include "NiExportPlatformGeometrySDM.h"
#include "NiExportPlatformGeometry.h"
#include <NiStream.h>

NiImplementSDMConstructor(NiExportPlatformGeometry);

#ifdef NIEXPORTPLATFORMGEOMETRY_EXPORT
NiImplementDllMain(NiExportPlatformGeometry);
#endif

//---------------------------------------------------------------------------
void NiExportPlatformGeometrySDM::Init()
{
    NiImplementSDMInitCheck();

    NiRegisterStream(NiPS2GeometryStreamer);
}

//---------------------------------------------------------------------------
void NiExportPlatformGeometrySDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiPS2GeometryStreamer);
}