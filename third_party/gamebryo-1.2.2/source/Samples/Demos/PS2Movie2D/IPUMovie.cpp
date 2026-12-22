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

#include "IPUMovie.h"

#include "NiPS2Dma.h"
#include "NiPS2DmaTag.h"
#include "NiPS2VramTxfr.h"
#include "NiMath.h"
#include "NiSystem.h"
#include <libipu.h>

// All the IPU-related code in this file comes from Sony's "ezmovie" sample.

//---------------------------------------------------------------------------
IPUMovie::IPUMovie()
{
    m_pucIpuData = NULL;
    m_puqToIpuTags = NULL;
}

//---------------------------------------------------------------------------
IPUMovie::~IPUMovie()
{
    free(m_pucIpuData);
    delete[] m_puqToIpuTags;
}

//---------------------------------------------------------------------------
bool IPUMovie::Create(const char* pcFileName)
{
    if (!ReadFile(pcFileName))
        return false;

    MakeToIpuTags();
    sceIpuInit();
    m_uiCurrentFrame = m_uiFrames;
    return true;
}

//---------------------------------------------------------------------------
bool IPUMovie::ReadFile(const char* pcFileName)
{
    m_uiBytes = NiGetFileSize(pcFileName);
    m_pucIpuData = (unsigned char*) memalign(64, m_uiBytes);
    if (m_pucIpuData == NULL)
        return false;

    NiFile kFile(pcFileName, NiFile::READ_ONLY, 0);

    if (!kFile)
        return false;

    if (kFile.Read(m_pucIpuData, m_uiBytes) != m_uiBytes)
        return false;

    unsigned int uiWidth = *((unsigned short *) &m_pucIpuData[8]);
    unsigned int uiHeight = *((unsigned short *) &m_pucIpuData[10]);
    m_uiFrames = *((unsigned int *) &m_pucIpuData[12]);

    m_spRaw = new NiPixelData(uiWidth, uiHeight, NiPixelFormat::RGBA32);
    return true;
}

//---------------------------------------------------------------------------
void IPUMovie::MakeToIpuTags()
{
    unsigned int uiQWC = (m_uiBytes + 15) / 16;
    unsigned int uiTags = (uiQWC + MAX_QWC - 1) / MAX_QWC;
    u_long128* puqTag = m_puqToIpuTags = new u_long128[uiTags];
    unsigned char* pucIpuData = &m_pucIpuData[16];
     
    while (uiQWC != 0)
    {
        unsigned int uiTagQWC = NiMin(MAX_QWC, uiQWC);
        uiQWC -= uiTagQWC;
        NiPS2DmaTag::TagId eId =
            (uiQWC == 0) ? NiPS2DmaTag::REFE : NiPS2DmaTag::REF;
        *puqTag++ = NiPS2DmaTag(uiTagQWC, eId, pucIpuData);
        pucIpuData += 16 * MAX_QWC;
    }

    FlushCache(WRITEBACK_DCACHE);
}

//---------------------------------------------------------------------------
unsigned int IPUMovie::GetFlags()
{
    sceIpuFDEC(0);
    sceIpuSync(0,0);
    unsigned int uiRet = sceIpuGetFVdecResult();
    uiRet = (uiRet >> 24) & 0xff;
    sceIpuSync(0,0);
    sceIpuFDEC(8);
    sceIpuSync(0,0);
    return uiRet;
}

//---------------------------------------------------------------------------
void IPUMovie::NextFrame(NiPS2VramTxfr* pkTxfr)
{
    if (++m_uiCurrentFrame >= m_uiFrames)
    {
        m_uiCurrentFrame = 0;
        sceIpuReset();
        sceIpuSync(0, 0);
        sceIpuBCLR(0);
        sceIpuSync(0, 0);

        NiPS2Dma::ChainSend4(m_puqToIpuTags);
    }

    unsigned int uiFlags = GetFlags();
    unsigned int uiCtrl = (uiFlags & ~4) << 16;
    DPUT_IPU_CTRL(uiCtrl);
    unsigned int uiDTD = (uiFlags >> 2) & 1;
    sceIpuIDEC(0, 0, 0, uiDTD, 1, 0);

    unsigned int uiQWC = 4 * m_spRaw->GetWidth() * m_spRaw->GetHeight() / 16;
    unsigned char* pucPixels = m_spRaw->GetPixels();

    // Before stomping on the pixel data, make sure transfer for previous
    // frame has completed:
    pkTxfr->Wait();

    while (uiQWC != 0)
    {
        unsigned int uiPacketQWC = NiMin(MAX_QWC, uiQWC);
        NiPS2Dma::NormalSend3(uiPacketQWC, pucPixels);
        NiPS2Dma::Wait3();
        uiQWC -= uiPacketQWC;
        pucPixels += 16 * uiPacketQWC;
    }

    m_spRaw->MarkAsChanged();

    sceIpuSync(0, 0);
    sceIpuFDEC(32);
    sceIpuSync(0, 0);
}
