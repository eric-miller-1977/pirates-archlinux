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

#include "NiPS2PackStrips.h"

#include "NiPS2PrePackedBuffers.h"
#include <NiPoint4_PS2.h>
#include <NiPoint3.h>
#include <NiPoint2.h>
#include <NiColor.h>
#include <NiPS2Renderer.h>

#if !defined(_WIN32)

const unsigned short NiPS2PackStrips::ms_usShapeStripLength = 3;

extern "C"
{
    void PackNothing(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVert(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertNorm(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertColor(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertColorNorm(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertTex(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertTexNorm(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertTexColor(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
    void PackVertTexColorNorm(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);

    // The only commonly needed packing function which does not pack vertices
    // is the one which only packs texture coordinates. So that is the only
    // one that is written. In all other cases, the version that also packs
    // vertices is used.
    void PackTex(NiPS2PackStrips* pkPackStrips, 
        unsigned int uiVerts);
}

const NiPS2PackStrips::PackFunc
NiPS2PackStrips::ms_aaaapfnPackFunc[2][2][2][2] =
{
    {
        {
            {
                &PackNothing,
                &PackVertNorm
            },
            {
                &PackVertColor,
                &PackVertColorNorm
            }
        },
        {
            {
                &PackTex,
                &PackVertTexNorm
            },
            {
                &PackVertTexColor,
                &PackVertTexColorNorm
            }
        }
    },
    {
        {
            {
                &PackVert,
                &PackVertNorm
            },
            {
                &PackVertColor,
                &PackVertColorNorm
            }
        },
        {
            {
                &PackVertTex,
                &PackVertTexNorm
            },
            {
                &PackVertTexColor,
                &PackVertTexColorNorm
            }
        }
    }
};

//---------------------------------------------------------------------------
// Pad words starting at pvMem up to next quadword boundary with vifnops.
static void PadVifnop(void *pvMem)
{
    assert(((unsigned int) pvMem & 3) == 0);
    unsigned int* puiMem = (unsigned int*) pvMem;

    while (((unsigned int) puiMem & 0xf) != 0)
    {
        *puiMem++ = 0;
    }
}

//---------------------------------------------------------------------------
void NiPS2PackStrips::PackVertexBuffers(const NiPS2SourceVertexParams& kSource,
    unsigned int uiTextures, unsigned int uiVertices,
    NiPS2PrePackedBuffers* pkBuffer, unsigned int uiRevID,
    unsigned int uiWrapFlags)
{
    bool bPackVert = (m_pkSourceVert = kSource.m_pkVert) != NULL;
    bool bPackTex = (m_pkSourceTex = kSource.m_pkTex) != NULL;
    bool bPackNorm = (m_pkSourceNorm = kSource.m_pkNorm) != NULL;
    bool bPackColor = (m_pkSourceColor = kSource.m_pkColor) != NULL;
    m_puqSourceWeight = (const u_long128*) kSource.m_pfWeight;
    m_pusVertexMap = kSource.m_pusVertexMap;

    if ((uiRevID & NiTriBasedGeomData::TRIANGLE_INDEX_MASK) == 0)
    {
        bPackVert &= ((uiRevID & NiGeometryData::VERTEX_MASK) != 0);        
        bPackTex &= ((uiRevID & NiGeometryData::TEXTURE_MASK) != 0);        
        bPackNorm &= ((uiRevID & NiGeometryData::NORMAL_MASK) != 0);        
        bPackColor &= ((uiRevID & NiGeometryData::COLOR_MASK) != 0);
    }

    NiPS2PackedVertexParams kPacked;
    pkBuffer->GetPackedArrays(kPacked, 0);

    const NiPS2VertexFormat &kFormat = pkBuffer->GetVertexFormat();
    
    kPacked.SetUncached();
    SetPackedArrays(kPacked);

    bool bPackGeneral =
        m_puqSourceWeight != NULL ||
        kFormat.HasCompressedAny() ||
        (uiWrapFlags & NiRenderer::VERTEX_FLAG_WRAP_ALL) != 0;

    if (bPackGeneral)
    {
        PackGeneral(kPacked, uiTextures, uiVertices, uiWrapFlags);
    }
    else
    {
        ms_aaaapfnPackFunc[bPackVert][bPackTex][bPackColor][bPackNorm](
            this, m_uiStripLengthSum);

        if (uiTextures > 0)
        {
            assert(kPacked.m_pkTex != NULL);
            
            for (unsigned int i = 1; i < uiTextures; i++)
            {
                pkBuffer->GetPackedTexture(kPacked.m_pkTex, i);
                kPacked.m_pkTex = Uncached(kPacked.m_pkTex);
                SetPackedTexture(kPacked.m_pkTex);
                NextSourceTexture(uiVertices);
                PackTex(this, m_uiStripLengthSum);
            }
        }
    }

    // We have to repack vifnops into the end of each non-quadword-multiple
    // vertex array every time we pack. It is not enought to simply intialize
    // the arrays to 0 (vifnop) when they are allocated. If an object is
    // dynamic, bytes that were packed with vertices on one frame could be
    // interpreted as vifcodes on another frame.

    if (bPackTex)
    {
        for (unsigned int i = 0; i < uiTextures; i++)
        {
            union
            {
                unsigned int* m_puiTex;
                NiPoint2* m_pkTex;
            } u;
            pkBuffer->GetPackedTexture(u.m_pkTex, i);
            u.m_pkTex = Uncached(u.m_pkTex);

            if (kFormat.HasCompressedTextureCoords())
            {
                u.m_puiTex = &u.m_puiTex[m_uiStripLengthSum];
            }
            else
            {
                u.m_pkTex = &u.m_pkTex[m_uiStripLengthSum];
            }
            
            PadVifnop(u.m_pkTex);
        }
    }

    // If we had implemented all packing function in NiPackStrips.s, the
    // following condition would just be "bPackVert", but the only function
    // that does not pack vertices is the one that only packs texture
    // coordinates, so we have to pack the ADC bit if anything other than
    // texture coordinates are packed, because all the functions that pack
    // vertices set the 32-bit w element to 0.

    if (bPackVert || bPackColor || bPackNorm || bPackGeneral)
    {
        const unsigned short *pusStripLength = m_pusStripLengths;
        
        for (unsigned int s = 0; s < m_usStripCount; s++)
        {
            ((unsigned int *) &m_pkPackedVert[0])[3] = 0x8000;
            ((unsigned int *) &m_pkPackedVert[1])[3] = 0x8000;
            m_pkPackedVert += *pusStripLength;
            pusStripLength += GetStripLengthIncrement();
        }

        if (m_puqSourceWeight != NULL && kFormat.HasCompressedWeights())
        {
            PadVifnop(&kPacked.m_puiWeight[m_uiStripLengthSum]);
        }

        if (bPackNorm)
        {
            void* pvNorm;

            if (kFormat.HasCompressedNormals())
            {
                pvNorm = &kPacked.m_puiNorm[m_uiStripLengthSum];
            }
            else
            {
                pvNorm = &kPacked.m_pkNorm[m_uiStripLengthSum];
            }

            PadVifnop(pvNorm);
        }

        if (bPackColor && kFormat.HasCompressedColors())
        {
            PadVifnop(&kPacked.m_puiColor[m_uiStripLengthSum]);
        }
    }
}

//---------------------------------------------------------------------------
void PackNothing(NiPS2PackStrips* /*pkPackStrips*/, unsigned int /*uiVerts*/)
{
}

//---------------------------------------------------------------------------
void NiPS2PackStrips::PackGeneral(const NiPS2PackedVertexParams& kPacked,
    unsigned int uiTextures, unsigned int uiVertices,
    unsigned int uiWrapFlags)
{
    unsigned int i = 0;
    const u_long128* puqSourceColor = (u_long128*) m_pkSourceColor;

    // Set VU0's I register to 255.0f:
    asm __volatile__("ctc2 %0, $vi21" : : "r" (255.0f));

    const NiPS2VertexFormat &kFormat = kPacked.m_kFormat;
    unsigned int uiTextureBytesPerSet;

    if (kFormat.HasTextureCoords())
    {
        uiTextureBytesPerSet = 128 * kFormat.GetTextureSlices(
            m_uiStripLengthSum);
    }

    const unsigned short *pusStripLength = m_pusStripLengths;
    unsigned int uiRemainingStripVerts = 0;
    NiPoint2 akMin[8], akMax[8], akBias[8];

    do
    {
        // Bias the texture coordinates for each strip so they are centered as
        // closely as possible to 0. This reduces texture swimming.

        if (uiRemainingStripVerts == 0)
        {
            uiRemainingStripVerts = *pusStripLength;
            pusStripLength += GetStripLengthIncrement();

            for (unsigned int t = 0; t < uiTextures; t++)
            {
                akMin[t] = NiPoint2(FLT_MAX, FLT_MAX);
                akMax[t] = NiPoint2(-FLT_MAX, -FLT_MAX);
            }

            for (unsigned int v = 0; v < uiRemainingStripVerts; v++)
            {
                unsigned int uiIndex = m_pusTriList[i + v];
                
                if (m_puqSourceWeight != NULL)
                {
                    uiIndex = m_pusVertexMap[uiIndex];
                }

                const NiPoint2* pkSrc = m_pkSourceTex;

                for (unsigned int t = 0; t < uiTextures; t++)
                {
                    akMin[t].x = NiMin(akMin[t].x, pkSrc[uiIndex].x);
                    akMin[t].y = NiMin(akMin[t].y, pkSrc[uiIndex].y);
                    akMax[t].x = NiMax(akMax[t].x, pkSrc[uiIndex].x);
                    akMax[t].y = NiMax(akMax[t].y, pkSrc[uiIndex].y);
                    pkSrc += uiVertices;
                }
            }

            unsigned int uiMask = NiRenderer::VERTEX_FLAG_WRAP_TEXTURE0;

            for (unsigned int t = 0; t < uiTextures; t++)
            {
                if (uiMask & uiWrapFlags)
                {
                    akBias[t].x = (int) (0.5f * (akMin[t].x + akMax[t].x));
                    akBias[t].y = (int) (0.5f * (akMin[t].y + akMax[t].y));
                }
                else
                {
                    akBias[t] = NiPoint2::ZERO;
                }
                
                uiMask <<= 1;
            }
        }

        // pack vertex

        uiRemainingStripVerts--;

        unsigned int uiIndex = m_pusTriList[i];
        unsigned int uiMaxBone;

        if (m_puqSourceWeight != NULL)
        {
            const float* pfWeight =
                (float *) &m_puqSourceWeight[uiIndex];
            float fMax = pfWeight[0];
            uiMaxBone = 0;
            
            for (unsigned int b = 1; b < 4; b++)
            {
                if (pfWeight[b] > fMax)
                {
                    uiMaxBone = b;
                    fMax = pfWeight[b];
                }
            }

            if (kFormat.HasCompressedWeights())
            {
                asm("
                    VMULi.xyzw %1, %1, I
                    VFTOI0.xyzw %1, %1
                    QMFC2 %0, %1
                    PPACH %0, $0, %0
                    PPACB %0, $0, %0
                    ": "=r" (kPacked.m_puiWeight[i])
                     : "j" (m_puqSourceWeight[uiIndex])
                 );
            }
            else
            {
                m_puqPackedWeight[i] = m_puqSourceWeight[uiIndex];
            }

            uiIndex = m_pusVertexMap[uiIndex];
        }

        m_pkPackedVert[i] = 
            NiPoint4(m_pkSourceVert[uiIndex], 0.0f);

        if (m_pkSourceTex != NULL)
        {
            const NiPoint2* pkSrc = m_pkSourceTex;

            union
            {
                NiPoint2* m_pkSet;
                unsigned int* m_puiSet;
            } uPacked;

            uPacked.m_pkSet = kPacked.m_pkTex;

            for (unsigned int t = 0; t < uiTextures; t++)
            {
                NiPoint2 kTex = pkSrc[uiIndex] - akBias[t];

                if (kFormat.HasCompressedTextureCoords())
                {
                    u_long128 uqDummy;

                    union
                    {
                        const NiPoint2* m_pkTex;
                        const unsigned long* m_pulTex;
                    } uSrc;
                    
                    uSrc.m_pkTex = &kTex;

                    asm("
                        QMTC2 %2, %1
                        VFTOI12 %1, %1
                        QMFC2 %0, %1
                        PPACH %0, $0, %0
                        ": "=r" (uPacked.m_puiSet[i]), "=j" (uqDummy)
                        : "r" (uSrc.m_pulTex[0])
                    );
                }
                else
                {
                    uPacked.m_pkSet[i] = kTex;
                }

                pkSrc += uiVertices;
                uPacked.m_pkSet = (NiPoint2*)
                    ((unsigned char*) uPacked.m_pkSet + uiTextureBytesPerSet);
            }
        }

        if (m_pkSourceNorm != NULL)
        {
            if (kFormat.HasCompressedNormals())
            {
                union
                {
                    char m_acNorm[4];
                    unsigned int m_uiInt;
                } u;
                const NiPoint3* pkSource = &m_pkSourceNorm[uiIndex];

                u.m_acNorm[0] = (char) (127.0f * pkSource->x);
                u.m_acNorm[1] = (char) (127.0f * pkSource->y);
                u.m_acNorm[2] = (char) (127.0f * pkSource->z);

                // Pack matrix offset into unused w component of 32-bit normal.
                u.m_acNorm[3] = 4 * uiMaxBone;

                kPacked.m_puiNorm[i] = u.m_uiInt;
            }
            else
            {
                m_pkPackedNorm[i] = m_pkSourceNorm[uiIndex];
                
                if (m_puqSourceWeight != NULL)
                {
                    union
                    {
                        float* m_pfNormal;
                        unsigned int* m_puiNormal;
                    } u;
                    
                    // Pack matrix offset into least significant 4 bits of x
                    // component of normal.

                    u.m_pfNormal = &m_pkPackedNorm[i].x;
                    *u.m_puiNormal = (*u.m_puiNormal & ~0xf) | (4 * uiMaxBone);
                }
            }
        }

        if (m_pkSourceColor != NULL)
        {
            if (kFormat.HasCompressedColors())
            {
                asm("
                    VMULi.xyzw %1, %1, I
                    VFTOI0 %1, %1
                    QMFC2 %0, %1
                    PPACH %0, $0, %0
                    PPACB %0, $0, %0
                    ": "=r" (kPacked.m_puiColor[i])
                     : "j" (puqSourceColor[uiIndex])
                );
            }
            else
            {
                m_pkPackedColor[i] = m_pkSourceColor[uiIndex];
            }
        }
    } while (++i < m_uiStripLengthSum);
}

#endif // !defined(_WIN32)
