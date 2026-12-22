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

#include "NiPS2RendererSDM.h"
#include "NiPS2GeometryStreamer.h"
#include <NiStream.h>

NiImplementSDMConstructor(NiPS2Renderer);

//---------------------------------------------------------------------------
void NiPS2RendererSDM::Init()
{
    NiImplementSDMInitCheck();

    NiPS2GeometryStreamer::_SDMInit();
    NiRegisterStream(NiPS2GeometryStreamer);
}

//---------------------------------------------------------------------------
void NiPS2RendererSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiUnregisterStream(NiPS2GeometryStreamer);
    NiPS2GeometryStreamer::_SDMShutdown();
}