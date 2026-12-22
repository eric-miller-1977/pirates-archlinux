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
#include "NiOldParticleConversionPCH.h"

#include "NiOldParticleConversionSDM.h"
#include "NiOldParticleConversion.h"

NiImplementSDMConstructor(NiOldParticleConversion);

#ifdef NIOLDPARTICLECONVERSION_EXPORT
NiImplementDllMain(NiOldParticleConversion);
#endif

//---------------------------------------------------------------------------
void NiOldParticleConversionSDM::Init()
{
    NiImplementSDMInitCheck();

    NiStream::RegisterPostProcessFunction(NiOldParticleConverter::Convert);
}
//---------------------------------------------------------------------------
void NiOldParticleConversionSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiStream::UnregisterPostProcessFunction(NiOldParticleConverter::Convert);
}
//---------------------------------------------------------------------------
