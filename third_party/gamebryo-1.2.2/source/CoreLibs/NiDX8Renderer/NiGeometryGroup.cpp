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
#include "NiD3DRendererPCH.h"

#include "NiGeometryGroup.h"
#include "NiGeometryBufferData.h"
#include "NiVBSet.h"

//---------------------------------------------------------------------------
#if !defined(WIN32) && !defined(_XBOX)
NiCriticalSection NiGeometryGroup::ms_kCritSec;
#endif
//---------------------------------------------------------------------------
NiGeometryGroup::NiGeometryGroup() 
{ 
#if !defined(WIN32) && !defined(_XBOX)
    ms_kCritSec.Lock();
    m_uiRefCount = 0;
    ms_kCritSec.Unlock();
#else
    InterlockedExchange((LONG*)&m_uiRefCount, 0);
#endif
    m_uiDefaultFlags = 0;

    m_pkD3DDevice = NULL;
}
//---------------------------------------------------------------------------
NiGeometryGroup::~NiGeometryGroup() 
{
    // Failing this assertion is almost _always_ caused by leaving objects
    // (that contain references to DX data) around when trying to destroy
    // the NiD3DRenderer.  If you are hitting this assertion, make sure
    // the entire scene, all NiGeometry objects, all NiScreenTexture objects,
    // all NiScreenPolygon objects, and any other objects with references to
    // DX data are destroyed before attempting to delete the NiD3DRenderer.
    assert (m_uiRefCount == 0);

    if (m_pkD3DDevice)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    }
}
//---------------------------------------------------------------------------
void NiGeometryGroup::AddObject(NiGeometryBufferData* pkBuffData, unsigned int)
{
#if !defined(WIN32) && !defined(_XBOX)
    ms_kCritSec.Lock();
    m_uiRefCount++;
    ms_kCritSec.Unlock();
#else
    InterlockedIncrement((LONG*)&m_uiRefCount);
#endif
    pkBuffData->SetGeometryGroup(this);
}
//---------------------------------------------------------------------------
void NiGeometryGroup::RemoveObject(NiGeometryBufferData* pkBuffData)
{
    assert(pkBuffData);
    assert (m_uiRefCount > 0);
#if !defined(WIN32) && !defined(_XBOX)
    ms_kCritSec.Lock();
    m_uiRefCount--;
    ms_kCritSec.Unlock();
#else
    InterlockedDecrement((LONG*)&m_uiRefCount);
#endif
    pkBuffData->SetGeometryGroup(NULL);

    unsigned int uiStreamCount = pkBuffData->GetStreamCount();
    for (unsigned int i = 0; i < uiStreamCount; i++)
    {
        ReleaseChip(pkBuffData, i);
    }

    pkBuffData->RemoveIB();

#if defined(_XBOX)
    // Kill the push buffer, if there is one
    void* pvPBData = pkBuffData->GetPBData();
    if (pvPBData)
        NiFreeContiguous(pvPBData);
    delete pkBuffData->GetPB();
    pkBuffData->SetPB(0);
    pkBuffData->SetPBData(0);
#endif  //#if defined(_XBOX)
}
//---------------------------------------------------------------------------

