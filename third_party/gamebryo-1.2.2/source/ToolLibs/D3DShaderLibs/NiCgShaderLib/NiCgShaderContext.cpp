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
#include "NiCgShaderLibPCH.h"

#include "NiCgShaderContext.h"

CGcontext NiCgShaderContext::ms_kContext = NULL;
unsigned int NiCgShaderContext::ms_uiRefCount = 0;

//---------------------------------------------------------------------------
CGcontext NiCgShaderContext::GetCgContext()
{
    return ms_kContext;
}
//---------------------------------------------------------------------------
void NiCgShaderContext::_SDMInit()
{
    if (ms_kContext == NULL)
        ms_kContext = cgCreateContext();
    ms_uiRefCount++;
}
//---------------------------------------------------------------------------
void NiCgShaderContext::_SDMShutdown()
{
    if (ms_kContext)
    {
        assert (ms_uiRefCount > 0);
        if (--ms_uiRefCount == 0)
        {
            cgDestroyContext(ms_kContext);
            ms_kContext = NULL;
        }
    }
}
//---------------------------------------------------------------------------
