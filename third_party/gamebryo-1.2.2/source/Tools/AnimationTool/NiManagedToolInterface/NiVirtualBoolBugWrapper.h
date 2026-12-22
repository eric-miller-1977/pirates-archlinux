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

#pragma once

namespace NiManagedToolInterface
{
#pragma unmanaged
    class NiVirtualBoolBugWrapper
    {
    public:
        static int NiStream_Load(NiStream& kStream, const char* pcFilename)
        {
            return (int) kStream.Load(pcFilename);
        }

        static int NiStream_Save(NiStream& kStream, const char* pcFilename)
        {
            return (int) kStream.Save(pcFilename);
        }

        static int NiAccumulator_StartAccumulating(NiAccumulator* pkAccum, 
            NiCamera* pkCam)
        {
            return (int) pkAccum->StartAccumulating(pkCam); 
        }

        static int NiKeyBasedInterpolator_GetChannelPosed(NiKeyBasedInterpolator* pkInterp,
            unsigned short usChannel)
        {
            return (int) pkInterp->GetChannelPosed(usChannel);

        }
        static int NiBSplineInterpolator_GetChannelPosed(
            NiBSplineInterpolator* pkInterp, unsigned short usChannel)
        {
            return (int) pkInterp->GetChannelPosed(usChannel);
        }

    };
#pragma managed
}
