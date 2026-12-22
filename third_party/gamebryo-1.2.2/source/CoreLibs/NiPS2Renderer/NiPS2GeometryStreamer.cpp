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

#include "NiPS2GeometryStreamer.h"

#include "NiPS2Dvpasm.h"
#include "NiPS2PrePackedBuffers.h"
#include "NiPS2Renderer.h"

#include <NiBool.h>
#include <NiGeometryData.h>
#include <NiSkinPartition.h>
#include <NiStream.h>

NiImplementRTTI(NiPS2GeometryStreamer, NiObject);

NiPS2GeometryStreamerPtr NiPS2GeometryStreamer::ms_spLoader;

//---------------------------------------------------------------------------
NiPS2GeometryStreamer::NiPS2GeometryStreamer()
{
}

//---------------------------------------------------------------------------
NiObject* NiPS2GeometryStreamer::CreateObject()
{
    return ms_spLoader;
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiObjects;

    NiStreamLoadBinary(kStream, uiObjects);

    for (unsigned int i = 0; i < uiObjects; i++)
    {
        NiObject* pkObject = kStream.ResolveLinkID();
        NiPS2PrePackedBuffers* pkBuffers;
        NiSkinPartition* pkSkinPartition;
        unsigned int uiBase = NiPS2Renderer::DEFAULT_RENDERDATA_QUADS;

        if (NiIsKindOf(NiSkinPartition, pkObject))
        {
            pkSkinPartition = (NiSkinPartition*) pkObject;
            assert(NiIsKindOf(NiSkinPartition, pkSkinPartition));

            // Order of registration guarantees that LoadBinary had already 
            // been called for pkSkinPartition, so we can dereference its
            // partition count.

            unsigned int uiPartitions = pkSkinPartition->GetPartitionCount();
            pkBuffers = new NiPS2PrePackedBuffers[uiPartitions];

            for (unsigned int p = 0; p < uiPartitions; p++)
            {
                pkBuffers[p].LoadBinary(kStream);
            }
            
            uiBase += NiPS2Renderer::VU1_BONE_MATRIX_QUADS;
            assert(pkSkinPartition->GetRendererIndex() == 0);
            pkSkinPartition->SetRendererData(pkBuffers, 0);
        }
        else
        {
            pkSkinPartition = NULL;
            assert(NiIsKindOf(NiGeometryData, pkObject));
            NiGeometryData* pkGeometryData = (NiGeometryData*) pkObject;

            pkBuffers = new NiPS2PrePackedBuffers[1];
            pkBuffers->LoadBinary(kStream);
            assert(pkGeometryData->GetRendererIndex() == 0);
            pkGeometryData->SetRendererData(pkBuffers, 0);
        }

        NiPS2TransferArgs kArgs;

        NiPS2Renderer::AllocatePasses(kArgs, pkBuffers, false,
            uiBase, pkSkinPartition);
        NiPS2Renderer::AllocatePasses(kArgs, pkBuffers, true,
            uiBase + CLIP_BUFFER_SIZE, pkSkinPartition);
    }
}

//---------------------------------------------------------------------------
bool NiPS2GeometryStreamer::RegisterStreamables(NiStream& kStream)
{
    assert(!"Illegal operation");
    return false;
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::_SDMInit()
{
    assert(ms_spLoader == NULL);
    ms_spLoader = new NiPS2GeometryStreamer;
}

//---------------------------------------------------------------------------
void NiPS2GeometryStreamer::_SDMShutdown()
{
    assert(ms_spLoader->GetRefCount() == 1);
    ms_spLoader = NULL;
}
