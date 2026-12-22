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

#include "NiPixelData.h"

class NiPS2VramTxfr;

class IPUMovie
{
public:
    IPUMovie();
    ~IPUMovie();
    bool Create(const char* pcFileName);
    void NextFrame(NiPS2VramTxfr* pkTxfr);
    NiPixelData* GetPixelData() const;

protected:
    enum
    {
        MAX_QWC = 0xffff
    };

    static unsigned int GetFlags();
    bool ReadFile(const char* pcFileName);
    void MakeToIpuTags();

    NiPixelDataPtr m_spRaw;
    u_long128* m_puqToIpuTags;
    unsigned char* m_pucIpuData;
    unsigned int m_uiBytes;
    unsigned int m_uiFrames;
    unsigned int m_uiCurrentFrame;
};

//---------------------------------------------------------------------------
inline NiPixelData* IPUMovie::GetPixelData() const
{
    return m_spRaw;
}