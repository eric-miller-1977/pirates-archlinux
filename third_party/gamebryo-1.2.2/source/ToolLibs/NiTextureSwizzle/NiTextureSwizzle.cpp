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

#include "NiTextureSwizzle.h"
#include "PS2Textures.h"

#include <NiFlipController.h>
#include <NiMath.h>
#include <NiPixelData.h>
#include <NiNode.h>
#include <NiSourceTexture.h>
#include <NiTextureEffect.h>
#include <NiTexturingProperty.h>

// Presently, the function pointer that is passed around isn't really 
// necessary since we're only swizzling for one platform, PS2. The pointer is
// used so that additional platforms can be added without having to duplicate
// code like the scene graph traversal code.

//---------------------------------------------------------------------------
void NiTextureSwizzle::SwizzlePS2(NiPixelData* pkPixelData)
{
    const NiPixelFormat& kFormat = pkPixelData->GetPixelFormat();
    if (kFormat.GetSwizzleType() != NiPixelFormat::SWIZZLE_NONE)
        return;

    NiPixelFormat::Format eFormat = kFormat.GetFormat();
    if (eFormat != NiPixelFormat::PAL && eFormat != NiPixelFormat::PALALPHA)
        return;

    unsigned int uiLevels = pkPixelData->GetNumMipmapLevels();
    unsigned int uiBitsPerPixel = kFormat.GetBitsPerPixel();

    for (unsigned int i = 0; i < uiLevels; i++)
    {
        // Although it would be absurd to try to export a texture whose size
        // is larger than 4MB, we need to check. A texture larger than 4MB
        // would cause the swizzling code to crash, since it uses a 4MB buffer
        // for swizzling.

        if (pkPixelData->GetSizeInBytes(i) > 4 * 1024 * 1024)
            continue;

        unsigned int uiWidth = pkPixelData->GetWidth(i);
        unsigned int uiHeight = pkPixelData->GetHeight(i);
        unsigned char* pucPixels = pkPixelData->GetPixels(i);

        // Unlike the DBW value that gets used when using palette textures on
        // the PS2, the DBW value that is passed to the swizzle code should
        // not be clamped up to 2.

        const unsigned int uiDBP = 0;
        unsigned int uiDBW = (uiWidth + 63) / 64;
        const unsigned int uiDSAX = 0;
        const unsigned int uiDSAY = 0;

        // Only swizzle if image is larger than one GS block in each dimension.

        if (uiBitsPerPixel == 8)
        {
            // A PSMT8 block is 16x4.

            if (uiWidth >= 16 && uiHeight >= 4)
            {
                writeTexPSMT8(uiDBP, uiDBW, uiDSAX, uiDSAY,
                    uiWidth, uiHeight, pucPixels);

                readTexPSMCT32(uiDBP, NiMax(uiDBW / 2, 1), uiDSAX, uiDSAY,
                    uiWidth / 2, uiHeight / 2, pucPixels);
            }
        }
        else
        {
            assert(uiBitsPerPixel == 4);

            // A PSMT4 block is 32x4.

            if (uiWidth >= 32 && uiHeight >= 4)
            {
                writeTexPSMT4(uiDBP, uiDBW, uiDSAX, uiDSAY,
                    uiWidth, uiHeight, pucPixels);

                readTexPSMCT16(uiDBP, NiMax(uiDBW / 2, 1), uiDSAX, uiDSAY,
                    uiWidth / 2, uiHeight / 2, pucPixels);
            }
        }
    }

    pkPixelData->MarkAsSwizzled(NiPixelFormat::SWIZZLE_PS2);
}
//---------------------------------------------------------------------------
void NiTextureSwizzle::Swizzle(NiTexture* pkTexture, SwizzleFunc pfnSwizzle)
{
    if (!NiIsKindOf(NiSourceTexture, pkTexture))
        return;

    NiSourceTexture* pkSrcTex = (NiSourceTexture*) pkTexture;
    NiPixelData* pkPixelData = pkSrcTex->GetSourcePixelData();

    if (pkPixelData != NULL)
    {
        pfnSwizzle(pkPixelData);
    }
}
//---------------------------------------------------------------------------
void NiTextureSwizzle::SwizzlePS2(NiAVObject* pkScene)
{
    Swizzle(pkScene, SwizzlePS2);
}
//---------------------------------------------------------------------------
void NiTextureSwizzle::Swizzle(NiAVObject* pkScene, SwizzleFunc pfnSwizzle)
{
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*) 
        pkScene->GetProperty(NiProperty::TEXTURING);

    if (pkTexProp != NULL)
    {
        const NiTArray<NiTexturingProperty::Map*>& kMaps =
            pkTexProp->GetMaps();

        for (unsigned int i = 0; i < kMaps.GetSize(); i++)
        {
            NiTexturingProperty::Map* pkMap = kMaps.GetAt(i);

            if (pkMap != NULL)
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                assert(pkTexture != NULL);
                Swizzle(pkTexture, pfnSwizzle);
            }
        }
    }

    // Check for NiFlipController objects.

    const NiPropertyList& kPropList = pkScene->GetPropertyList();
    NiTListIterator kPos = kPropList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = kPropList.GetNext(kPos);
        if (pkProperty != NULL)
        {
            Swizzle(pkProperty->GetControllers(), pfnSwizzle);
        }
    }

    Swizzle(pkScene->GetControllers(), pfnSwizzle);

    if (NiIsKindOf(NiNode, pkScene))
    {
        NiNode* pkNode = (NiNode*) pkScene;

        // Iterate over dynamic effects.

        const NiDynamicEffectList& kEffectList = pkNode->GetEffectList();
        NiTListIterator kPos = kEffectList.GetHeadPos();
        while (kPos)
        {
            NiDynamicEffect* pkEffect = kEffectList.GetNext(kPos);

            if (NiIsKindOf(NiTextureEffect, pkEffect))
            {
                NiTextureEffect* pkTexEffect = (NiTextureEffect*) pkEffect;
                NiTexture* pkTexture = pkTexEffect->GetEffectTexture();
                Swizzle(pkTexture, pfnSwizzle);
            }
        }

        // Iterate over children.

        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            Swizzle(pkChild, pfnSwizzle);
        }
    }
}
//---------------------------------------------------------------------------
// Iterate through list of time controllers. If any NiFlipController is found,
// swizzle all textures referred to by the NiFlipController.
void NiTextureSwizzle::Swizzle(NiTimeController* pkControl,
    SwizzleFunc pfnSwizzle)
{
    for (/**/; pkControl != NULL; pkControl = pkControl->GetNext())
    {
        if (NiIsKindOf(NiFlipController, pkControl))
        {
            NiFlipController* pkFlip = (NiFlipController*) pkControl;

            unsigned int uiTextures = pkFlip->GetTextureArraySize();
            for (unsigned int i = 0; i < uiTextures; i++)
            {
                NiTexture* pkTexture = pkFlip->GetTextureAt(i);
                assert(pkTexture != NULL);
                Swizzle(pkTexture, pfnSwizzle);
            }
        }
    }
}