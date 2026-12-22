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

#ifndef NICOMPUTILITY_H
#define NICOMPUTILITY_H

#include "NiMainLibType.h"

class NIMAIN_ENTRY NiCompUtility
{
    public:
        class NiCompArray
        {
            public:
                short* m_asArray; // The array of compressed values
                float m_fOffset; // Used to recenter the compressed value
                float m_fHalfRange; // Used to rescale the compressed value
                unsigned int m_uiNumValues; // The number of compressed values.
        };

        static NiCompArray CompressFloatArray(
            const float* pfSrcArray, unsigned int uiSrcCount);

        static void DecompressFloatArray(const short* psSrcArray,
            unsigned int uiSrcCount, float fOffset, float fHalfRange,
            float* pfDestArray, unsigned int uiDestCount);

    protected:
        static void GetMinMax(const float* pfArray, 
            unsigned int uiCount, float& fMin, float& fMax);
};
#endif