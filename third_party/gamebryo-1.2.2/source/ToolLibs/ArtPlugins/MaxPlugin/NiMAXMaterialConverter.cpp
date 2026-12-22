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

#include "MaxImmerse.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXTextureConverter.h"
#include "NiMAXCustAttribConverter.h"
#include "NiNBTGeneration\\NiNBTCalculation.h"
#include "NiMAXPlatformMaterial.h"
#include "NiMAXHierConverter.h"
#include "NiMAXDynamicEffectConverter.h"

//---------------------------------------------------------------------------
// The NiMAXMaterialConverter's static data
bool NiMAXMaterialConverter::ms_bSceneIsTrans = false;

void *NiMAXMaterialConverter::ms_pUserData = NULL;

//---------------------------------------------------------------------------
// Create an NiMaterialColorController for "pMat" using the keyframes from
// "pCont". The "eType" field specifies which color field of "pMat" to 
// animate while "fSelfIllum" is only used for sill-illumination 
// animations.
void NiMAXMaterialConverter::CreateAnimator(
                                    Control *pCont, 
                                    NiMaterialProperty *pMat,
                                    NiMaterialColorController::Field eType)
{
    CHECK_MEMORY();
    NiMAXAnimationConverter anim(m_animStart, m_animEnd);
    
    NiInterpolatorPtr spInterp = anim.ConvertPoint3Anim(pCont);

    if (!spInterp)
        return;
    NiKeyBasedInterpolator* pkKeyInterp = NiDynamicCast(NiKeyBasedInterpolator,
        spInterp);

    if (pkKeyInterp && pkKeyInterp->GetKeyCount(0))
    {
        NiMaterialColorController *pColorControl;

        pColorControl = new NiMaterialColorController;
        assert(pColorControl);
    
        pkKeyInterp->FillDerivedValues(0);
        pColorControl->SetInterpolator(spInterp);
        pColorControl->ResetTimeExtrema();
        pColorControl->SetTarget(pMat);
        pColorControl->SetType(eType);

        NiMAXAnimationConverter::SetORT(pCont, pColorControl);
        
        if (NiMAXConverter::GetUseAppTime())
            pColorControl->SetAnimType(NiTimeController::APP_TIME);
        else
            pColorControl->SetAnimType(NiTimeController::APP_INIT);
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::CreateSelfIllumAnimator(
                                                    Control *pCont, 
                                                    NiMaterialProperty *pMat,
                                                    NiStdMat *pSM)
{
    CHECK_MEMORY();
    NiMAXAnimationConverter anim(m_animStart, m_animEnd);
    NiFloatKey *pKeys;
    NiFloatKey::KeyType eType;
    unsigned int uiNumKeys, i;
    
    NiInterpolatorPtr spInterp = anim.ConvertFloatAnim(pCont);
    NiFloatInterpolator* pkFloatInterp = NiDynamicCast(NiFloatInterpolator, 
        spInterp);
    
    if (pkFloatInterp && pkFloatInterp->GetKeyCount(0))
    {
        NiMaterialColorController *pColorControl;
        
        Color diff;
        NiPosKey* pPosKeys;

        eType = pkFloatInterp->GetKeyType(0);
        pKeys = (NiFloatKey*) pkFloatInterp->GetKeyArray(0);
        uiNumKeys = pkFloatInterp->GetKeyCount(0);
        unsigned char ucSize = pkFloatInterp->GetKeyStride(0);

        unsigned int uiPosKeySize = 0;
        NiPosKey::KeyType ePosKeyType;

        if (eType == NiFloatKey::TCBKEY)
        {
            pPosKeys = new NiTCBPosKey[uiNumKeys];
            uiPosKeySize = NiPosKey::GetKeySize(NiAnimationKey::TCBKEY);
            ePosKeyType = NiAnimationKey::TCBKEY;
        }
        else
        {
            pPosKeys = new NiLinPosKey[uiNumKeys];
            uiPosKeySize = NiPosKey::GetKeySize(NiAnimationKey::LINKEY);
            ePosKeyType = NiAnimationKey::LINKEY;
        }
        assert(pPosKeys);
        
        for (i = 0; i < uiNumKeys; i++)
        {
            diff = pSM->GetDiffuse(int(TICKSPERSECOND *
                pKeys->GetKeyAt(i, ucSize)->GetTime()));

            if (eType == NiFloatKey::TCBKEY)
            {
                NiTCBFloatKey *pTCB;

                pTCB = (NiTCBFloatKey *) pKeys->GetKeyAt(i, ucSize);

                NiTCBPosKey* pkTCBPosKey = (NiTCBPosKey*)
                    pPosKeys->GetKeyAt(i, uiPosKeySize);
                pkTCBPosKey->SetTime(pTCB->GetTime());
                pkTCBPosKey->SetPos(NiPoint3(
                    pTCB->GetValue() * diff.r,
                    pTCB->GetValue() * diff.g,
                    pTCB->GetValue() * diff.b));
                pkTCBPosKey->SetTension(pTCB->GetTension());
                pkTCBPosKey->SetContinuity(pTCB->GetContinuity());
                pkTCBPosKey->SetBias(pTCB->GetBias());
            }
            else
            {
                NiLinPosKey* pkLinPosKey = (NiLinPosKey*)
                    pPosKeys->GetKeyAt(i, uiPosKeySize);
                pkLinPosKey->SetTime(pKeys->GetKeyAt(i, ucSize)->GetTime());
                pkLinPosKey->SetPos(NiPoint3(
                    pKeys->GetKeyAt(i, ucSize)->GetValue() * diff.r,
                    pKeys->GetKeyAt(i, ucSize)->GetValue() * diff.g,
                    pKeys->GetKeyAt(i, ucSize)->GetValue() * diff.b));
            }
        }
        
        pColorControl = new NiMaterialColorController;
        assert(pColorControl);
        
        // precalulate values for the splines
        NiPosKey::FillDerivedValsFunction pDeriv;
    
        pDeriv = NiPosKey::GetFillDerivedFunction(ePosKeyType);
        assert(pDeriv);

        (*pDeriv)((NiAnimationKey*)pPosKeys, uiNumKeys, uiPosKeySize);

        NiPoint3Interpolator* pkInterp = new NiPoint3Interpolator;
        pkInterp->SetKeys(pPosKeys, uiNumKeys, ePosKeyType);
        pColorControl->SetInterpolator(pkInterp);
        pColorControl->ResetTimeExtrema();
        pColorControl->SetTarget(pMat);
        pColorControl->SetType(NiMaterialColorController::SELF_ILLUM);
        
        NiMAXAnimationConverter::SetORT(pCont, pColorControl);
        
        if (NiMAXConverter::GetUseAppTime())
            pColorControl->SetAnimType(NiTimeController::APP_TIME);
        else
            pColorControl->SetAnimType(NiTimeController::APP_INIT);        
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::ConvertAlphaAnim(
                                  Control *pCont, 
                                  NiMaterialProperty *pMat,
                                  NiAVObject *pTarget, 
                                  NiAlphaProperty::AlphaFunction srcBlend,
                                  NiAlphaProperty::AlphaFunction destBlend)
{
    CHECK_MEMORY();
    NiMAXAnimationConverter anim(m_animStart, m_animEnd);

    NiInterpolatorPtr spInterp = anim.ConvertFloatAnim(pCont);
    NiFloatInterpolator* pkFloatInterp = NiDynamicCast(NiFloatInterpolator,
        spInterp);

    if (pkFloatInterp && pkFloatInterp->GetKeyCount(0) != 0)
    {
        NiAlphaController *pAlphaControl;
        
        pAlphaControl = new NiAlphaController;
        assert(pAlphaControl);        

        pkFloatInterp->FillDerivedValues(0);
        
        pAlphaControl->SetInterpolator(pkFloatInterp);
        pAlphaControl->ResetTimeExtrema();
        pAlphaControl->SetTarget(pMat);
        
        NiMAXAnimationConverter::SetORT(pCont, pAlphaControl);
        
        if (NiMAXConverter::GetUseAppTime())
            pAlphaControl->SetAnimType(NiTimeController::APP_TIME);
        else
            pAlphaControl->SetAnimType(NiTimeController::APP_INIT);
        
        CreateAlphaProp(pTarget, srcBlend, destBlend);
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
// Create a simple NI material for an object that doesn't have a material
// in MAX.
int NiMAXMaterialConverter::CreateSimple(NiAVObject *pTarget, 
                                         INode *pMaxNode)
{
    CHECK_MEMORY();
    NiMaterialProperty *pMat;
    NiColor NiCol;
    int r, g, b;
    DWORD col;

    col = pMaxNode->GetWireColor();
    r = (int) GetRValue(col);
    g = (int) GetGValue(col);
    b = (int) GetBValue(col);

    pMat = new NiMaterialProperty;
    assert(pMat);

    NiCol.r = r / 255.0f;
    NiCol.g = g / 255.0f;
    NiCol.b = b / 255.0f;
    pMat->SetAmbientColor(NiCol);
    pMat->SetDiffuseColor(NiCol);
    pMat->SetSpecularColor(NiCol);

    pMat->SetEmittance(NiColor(0.0f, 0.0f, 0.0f));
    pMat->SetShineness(0);
    pMat->SetAlpha(1.0);

    pTarget->AttachProperty(pMat);
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
// Does "pDiffTm" contain an alpha channel?
bool NiMAXMaterialConverter::HasAlpha(Texmap *pDiffTm)
{
    BitmapTex* pBm;

    if (!pDiffTm)
        return(false);

    if (pDiffTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
        return(false);

    pBm = (BitmapTex*) pDiffTm;

    if (pBm->GetAlphaSource() != ALPHA_FILE)
        return(false);

    return(true);
}
//---------------------------------------------------------------------------
// Has the user signaled that "pDiffTm" is to be used for opacity and does
// it have an alpha channel?
bool NiMAXMaterialConverter::UseForOpacity(NiStdMat *pSm, 
                                           TimeValue animStart, 
                                           Texmap *pDiffTm)
{
    CHECK_MEMORY();
    Bitmap *pDiffuseBitMap, *pOpacityBitMap;
    BitmapTex *pDiffuseBMT, *pOpacityBMT;
    Texmap *pTm;

    if (!pSm->MapEnabled(ID_OP))
        return(false);

    // Check for diffuse texture map
    if (!pDiffTm)
        return(false);

    if (pDiffTm->ClassID() == Class_ID(VCOL_CLASS_ID, 0))
    {
        return(false);
    }

    if (pDiffTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
    {
        return(false);
    }

    pDiffuseBMT = (BitmapTex*) pDiffTm;

    pDiffuseBitMap = pDiffuseBMT->GetBitmap(animStart);
    if (pDiffuseBitMap == NULL)
        return(false);

    // Check for opacity map
    pTm = (BitmapTex*) pSm->GetSubTexmap(ID_OP);
    if (!pTm)
        return(false);

    if (pTm->ClassID() == Class_ID(VCOL_CLASS_ID, 0))
    {
        return(false);
    }

    if (pTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
    {
        return(false);
    }

    pOpacityBMT = (BitmapTex*) pTm;

    pOpacityBitMap = pOpacityBMT->GetBitmap(animStart);
    if (pOpacityBitMap == NULL)
        return(false);

    if (_tcscmp(pOpacityBMT->GetMapName(), pDiffuseBMT->GetMapName()))
        return(false);

    if (pOpacityBMT->GetAlphaSource() != ALPHA_FILE)
        return(false);
    CHECK_MEMORY();

    return(true);
}
//---------------------------------------------------------------------------
// Does "pSM" specify a MultiTextured material?
bool NiMAXMaterialConverter::IsMultiTextured(NiStdMat *pSM)
{
    CHECK_MEMORY();
    Texmap* pTm, *pSubTm;
    int i;

    if (!pSM->MapEnabled(ID_DI))
        return(false);

    pTm = (BitmapTex*) pSM->GetSubTexmap(ID_DI);
    if (!pTm)
        return(false);

    // There is a bitmap in the self-illum slot. It should be used as a
    // dark map
    Texmap *pSITm;

    pSITm = NULL;
    if (pSM->MapEnabled(ID_SI))
    {
        pSITm = (BitmapTex*) pSM->GetSubTexmap(ID_SI);
        if (pSITm && pSITm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
            pSITm = NULL;
    }

    if (pSITm && pTm && pTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0))
        return(true);

    // The other types of MultiTexturing
    if (pTm->ClassID() == Class_ID(MIX_CLASS_ID, 0))
    {
        Mix *pMix = (Mix *) pTm;

        // There is a "Mix" shader in the diffuse slot. It should be
        // used to set up a decal map

        if (pMix->NumSubTexmaps() != 2 && pMix->NumSubTexmaps() != 3)
            return(false);

        for (i = 0; i < pMix->NumSubTexmaps(); i++)
        {
            pSubTm = pMix->GetSubTexmap(i);
            if (pSubTm == NULL || 
                pSubTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
                return(false);
        }

        return(true);
    }
    else if (pTm->ClassID() == Class_ID(COMPOSITE_CLASS_ID, 0))
    {
        Composite *pComp = (Composite *) pTm;

        // There is a "Composite" shader in the diffuse slot. It 
        // should be used to set up a glow map.

        if (pComp->NumSubTexmaps() != 2)
            return(false);

        for (i = 0; i < pComp->NumSubTexmaps(); i++)
        {
            pSubTm = pComp->GetSubTexmap(i);
            if (pSubTm == NULL || 
                pSubTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
                return(false);
        }

        return(true);
    }
    else if (pTm->ClassID() == Class_ID(RGBMULT_CLASS_ID, 0))
    {
        RGBMult *pMult = (RGBMult *) pTm;

        // There is an "RGB Mult" shader in the diffuse slot. It should
        // be used to set up a dark map.

        if (pMult->NumSubTexmaps() != 2)
            return(false);

        for (i = 0; i < pMult->NumSubTexmaps(); i++)
        {
            pSubTm = pMult->GetSubTexmap(i);
            if (pSubTm == NULL || 
                pSubTm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
                return(false);
        }

        return(true);
    }
    CHECK_MEMORY();

    return(false);
}
//---------------------------------------------------------------------------
int NiMAXMaterialConverter::ConvertMultiTexture(
                                  NiStdMat *pSM,
                                  NiAVObject *pTarget,
                                  NiAlphaProperty::AlphaFunction srcBlend,
                                  NiAlphaProperty::AlphaFunction destBlend)
{
    CHECK_MEMORY();
    NiMAXTextureConverter texture(m_animStart, m_animEnd);
    bool bRequiresAlpha;
    Texmap *pTm, *pSubTm;
    unsigned int uiFlags;
    int i, iStatus;
    unsigned int uiWidth = 0;
    unsigned int uiHeight = 0;

    assert(pSM->MapEnabled(ID_DI));

    pTm = (BitmapTex*) pSM->GetSubTexmap(ID_DI);
    assert(pTm);

    NiTexture::FormatPrefs kPrefs;

    // self-illum slot --> dark map
    if (pTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0))
    {
        Texmap *pSITm;

        assert(pSM->MapEnabled(ID_SI));

        pSITm = (BitmapTex*) pSM->GetSubTexmap(ID_SI);
        assert(pSITm);

        assert(pSITm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

        NiTexturingProperty::Map* pkDarkMap;

        NiFlipController* pkDarkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kDarkTTControllers;
        iStatus = texture.Convert(pSITm, pkDarkMap, pkDarkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);
       
        if (iStatus)
            return(iStatus);

        m_pkNiMAXUV->AssignMapChannel(pkDarkMap, pkDarkFlipper, kDarkTTControllers);

        NiTexturingProperty::Map* pkBaseMap;

        NiFlipController* pkBaseFlipper;
        NiTArray<NiTextureTransformControllerPtr> kBaseTTControllers;
        
        iStatus = texture.Convert(pTm, pkBaseMap, pkBaseFlipper, kPrefs, uiFlags, uiWidth, uiHeight);
        if (iStatus)
            return(iStatus);

        m_pkNiMAXUV->AssignMapChannel(pkBaseMap, pkBaseFlipper, kBaseTTControllers);

        bool bUseForOpacity = UseForOpacity(pSM, m_animStart, pTm);

        bool bRequiresAlpha = false;
    
        if ((uiFlags & NiMAXTextureConverter::HAS_ALPHA) && bUseForOpacity)
            bRequiresAlpha = true;

        NiTexturingProperty* pkTex = new NiTexturingProperty;
        pkTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
        pkTex->SetBaseMap(pkBaseMap);
        pkTex->SetDarkMap(pkDarkMap);
        AssignFlipController(pkBaseFlipper, pkTex, pkBaseMap);
        AssignFlipController(pkDarkFlipper, pkTex, pkDarkMap);

        m_pkNiMAXUV->AssignTextureTransformControllers(kBaseTTControllers,
            pkTex, pkBaseMap);
        m_pkNiMAXUV->AssignTextureTransformControllers(kDarkTTControllers,
            pkTex, pkDarkMap);

        pTarget->AttachProperty(pkTex);

        if (bRequiresAlpha)
            CreateAlphaProp(pTarget, srcBlend, destBlend);

        float fSelfIllumAmt = pSM->GetTexmapAmt(ID_SI, m_animStart);

        NiVertexColorPropertyPtr spLitMode;
        
        spLitMode = new NiVertexColorProperty;
        assert(spLitMode);

        if (fSelfIllumAmt > 0.8f)
        {
            spLitMode->SetSourceMode(
                NiVertexColorProperty::SOURCE_EMISSIVE);
            spLitMode->SetLightingMode(
                NiVertexColorProperty::LIGHTING_E);
        }
        else
        {
            spLitMode->SetSourceMode(
                NiVertexColorProperty::SOURCE_AMB_DIFF);
            spLitMode->SetLightingMode(
                NiVertexColorProperty::LIGHTING_E_A_D);
        }

        if (pTarget->GetProperty(NiProperty::VERTEX_COLOR) == NULL)
            pTarget->AttachProperty(spLitMode);
    }

    // mix shader in diffuse slot --> decal
    if (pTm->ClassID() == Class_ID(MIX_CLASS_ID, 0))
    {
        Mix *pMix;
        bool bAlphaSet;
        int iAlphaFrom = -1;

        pMix = (Mix *) pTm;

        // we allow 3 in this assertion, but it's not actually handled
        // by the converter.
        assert(pMix->NumSubTexmaps() == 2 || pMix->NumSubTexmaps() == 3);

        NiTexturingProperty::Map** ppkMaps = new NiTexturingProperty::Map*[2];
        NiFlipController** ppkFlipper = new NiFlipController*[2];
        NiTArray<NiTextureTransformControllerPtr>* pkTTCont = new NiTArray<NiTextureTransformControllerPtr>[2];


        ppkMaps[0] = NULL;
        ppkMaps[1] = NULL;
        ppkFlipper[0] = NULL;
        ppkFlipper[1] = NULL;
        
        bAlphaSet = false;

        bRequiresAlpha = false;
        for (i = 0; i < 2; i++)
        {
            bool bUseForOpacity;

            pSubTm = pMix->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            bUseForOpacity = false;
            if (!bAlphaSet && UseForOpacity(pSM, m_animStart, pSubTm))
            {
                bUseForOpacity = true;
                iAlphaFrom = i;
                bAlphaSet = true;
            }

            iStatus = texture.Convert(pSubTm, ppkMaps[i], ppkFlipper[i],
                kPrefs, uiFlags, uiWidth, uiHeight);

            if (iStatus)
            {
                if(ppkMaps[0])
                {
                    ppkMaps[0]->SetTexture(0);
                    delete ppkMaps[0];
                }
                if(ppkMaps[1])
                {
                    ppkMaps[1]->SetTexture(0);
                    delete ppkMaps[1];
                }
                delete ppkFlipper[0];
                delete ppkFlipper[1];
                
                delete[] ppkMaps;
                delete[] ppkFlipper;
                delete[] pkTTCont;
                return(iStatus);
            }
            assert (ppkMaps[i]);

            m_pkNiMAXUV->AssignMapChannel(ppkMaps[i], ppkFlipper[i], pkTTCont[i]);

            if (iAlphaFrom == i &&
                ((uiFlags & NiMAXTextureConverter::HAS_ALPHA) && 
                    bUseForOpacity))
            {
                    bRequiresAlpha = true;
            }
        }

        NiTexturingProperty* pkTex = new NiTexturingProperty;
        pkTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
        pkTex->SetBaseMap(ppkMaps[0]);
        pkTex->SetDecalMap(0, ppkMaps[1]);
        pTarget->AttachProperty(pkTex);

        AssignFlipController(ppkFlipper[0], pkTex, ppkMaps[0]);
        AssignFlipController(ppkFlipper[1], pkTex, ppkMaps[1]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[0], pkTex, ppkMaps[0]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[1], pkTex, ppkMaps[1]);

        if (bRequiresAlpha)
            CreateAlphaProp(pTarget, srcBlend, destBlend);

        delete[] ppkMaps;
        delete[] ppkFlipper;
        delete[] pkTTCont;
    }
    
    // composite shader in diffuse slot --> glow
    else if (pTm->ClassID() == Class_ID(COMPOSITE_CLASS_ID, 0))
    {
        bool bAlphaSet;
        Composite *pComp;
        int iAlphaFrom = -1;

        pComp = (Composite *) pTm;

        assert(pComp->NumSubTexmaps() == 2);

        NiTexturingProperty::Map** ppkMaps = new NiTexturingProperty::Map*[2];
        NiFlipController** ppkFlipper = new NiFlipController*[2];
        NiTArray<NiTextureTransformControllerPtr>* pkTTCont = new NiTArray<NiTextureTransformControllerPtr>[2];

        bAlphaSet = false;

        ppkMaps[0] = NULL;
        ppkMaps[1] = NULL;
        ppkFlipper[0] = NULL;
        ppkFlipper[1] = NULL;

        bRequiresAlpha = false;
        for (i = 0; i < 2; i++)
        {
            bool bUseForOpacity;

            pSubTm = pComp->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            bUseForOpacity = false;
            if (!bAlphaSet && UseForOpacity(pSM, m_animStart, pSubTm))
            {
                bUseForOpacity = true;
                iAlphaFrom = i;
                bAlphaSet = true;
            }

            iStatus = texture.Convert(pSubTm, ppkMaps[i], ppkFlipper[i], 
                kPrefs, uiFlags, uiWidth, uiHeight);

            if (iStatus)
            {
                if(ppkMaps[0])
                {
                    ppkMaps[0]->SetTexture(0);
                    delete ppkMaps[0];
                }
                if(ppkMaps[1])
                {
                    ppkMaps[1]->SetTexture(0);
                    delete ppkMaps[1];
                }

                delete ppkFlipper[0];
                delete ppkFlipper[1];

                delete[] ppkMaps;
                delete[] ppkFlipper;
                delete[] pkTTCont;
                return(iStatus);
            }
            assert (ppkMaps[i]);

            m_pkNiMAXUV->AssignMapChannel(ppkMaps[i], ppkFlipper[i], pkTTCont[i]);

            if (iAlphaFrom == i &&
                ((uiFlags & NiMAXTextureConverter::HAS_ALPHA) && 
                    bUseForOpacity))
            {
                    bRequiresAlpha = true;
            }
        }


        NiTexturingProperty* pkTex = new NiTexturingProperty;
        pkTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
        pTarget->AttachProperty(pkTex);

        if (iAlphaFrom == 1)
        {
            pkTex->SetBaseMap(ppkMaps[1]);
            pkTex->SetGlowMap(ppkMaps[0]);               
        }
        else
        {
            pkTex->SetBaseMap(ppkMaps[0]);
            pkTex->SetGlowMap(ppkMaps[1]);
        }

        AssignFlipController(ppkFlipper[0], pkTex, ppkMaps[0]);
        AssignFlipController(ppkFlipper[1], pkTex, ppkMaps[1]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[0], pkTex, ppkMaps[0]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[1], pkTex, ppkMaps[1]);

        if (bRequiresAlpha)
            CreateAlphaProp(pTarget, srcBlend, destBlend);

        delete[] ppkMaps;
        delete[] ppkFlipper;

    }

    // RGBmultiply shader in diffuse slot --> dark map
    else if (pTm->ClassID() == Class_ID(RGBMULT_CLASS_ID, 0))
    {
        int iAlphaFrom = -1;
        RGBMult *pMult;

        pMult = (RGBMult *) pTm;

        if (pMult->alphaFrom == 0 || pMult->alphaFrom == 1)
            iAlphaFrom = pMult->alphaFrom;

        assert(pMult->NumSubTexmaps() == 2);

        NiTexturingProperty::Map** ppkMaps = new NiTexturingProperty::Map*[2];
        NiFlipController** ppkFlipper = new NiFlipController*[2];
        NiTArray<NiTextureTransformControllerPtr>* pkTTCont =
            new NiTArray<NiTextureTransformControllerPtr>[2];

        ppkMaps[0] = NULL;
        ppkMaps[1] = NULL;
        ppkFlipper[0] = NULL;
        ppkFlipper[1] = NULL;

        bRequiresAlpha = false;
        for (i = 0; i < 2; i++)
        {
            bool bUseForOpacity;

            pSubTm = pMult->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            // if this texture is where we get transparency from - save
            // the transparency
            bUseForOpacity = false;
            if (i == iAlphaFrom && UseForOpacity(pSM, m_animStart, pSubTm))
                bUseForOpacity = true;

            iStatus = texture.Convert(pSubTm, ppkMaps[i], ppkFlipper[i], kPrefs,
                uiFlags, uiWidth, uiHeight);

            if (iStatus)
            {
                if(ppkMaps[0])
                {
                    ppkMaps[0]->SetTexture(0);
                    delete ppkMaps[0];
                }
                if(ppkMaps[1])
                {
                    ppkMaps[1]->SetTexture(0);
                    delete ppkMaps[1];
                }
                delete ppkFlipper[0];
                delete ppkFlipper[1];

                delete[] ppkMaps;
                delete[] ppkFlipper;
                return(iStatus);
            }

            assert (ppkMaps[i]);

            m_pkNiMAXUV->AssignMapChannel(ppkMaps[i], ppkFlipper[i], pkTTCont[i]);

            if (iAlphaFrom == i &&
                ((uiFlags & NiMAXTextureConverter::HAS_ALPHA) && 
                    bUseForOpacity))
            {
                    bRequiresAlpha = true;
            }
        }

        NiTexturingProperty* pkTex = new NiTexturingProperty;
        pkTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
        pTarget->AttachProperty(pkTex);

        if (iAlphaFrom == 0 || iAlphaFrom == -1)
        {
            pkTex->SetBaseMap(ppkMaps[0]);
            pkTex->SetDarkMap(ppkMaps[1]);
        }
        else
        {
            pkTex->SetBaseMap(ppkMaps[1]);
            pkTex->SetDarkMap(ppkMaps[0]);
        }
        AssignFlipController(ppkFlipper[0], pkTex, ppkMaps[0]);
        AssignFlipController(ppkFlipper[1], pkTex, ppkMaps[1]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[0], pkTex, ppkMaps[0]);
        m_pkNiMAXUV->AssignTextureTransformControllers(pkTTCont[1], pkTex, ppkMaps[1]);


        if (bRequiresAlpha)
            CreateAlphaProp(pTarget, srcBlend, destBlend);

        delete[] ppkMaps;
        delete[] ppkFlipper;
    }
        
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
// Simply create an NiAlphaProperty for "pTarget"
void NiMAXMaterialConverter::CreateAlphaProp(
                                        NiAVObject *pTarget,
                                        NiAlphaProperty::AlphaFunction src,
                                        NiAlphaProperty::AlphaFunction dest)
{
    CHECK_MEMORY();
    NiAlphaProperty *pAlpha;
    
    if (m_bMtlIsTrans)  // pTarget already has an NiAlphaProperty
        return;

    pAlpha = new NiAlphaProperty;
    if (pAlpha)
    {
        m_bMtlIsTrans = ms_bSceneIsTrans = true;
        pAlpha->SetAlphaBlending(true);
        pAlpha->SetSrcBlendMode(src);
        pAlpha->SetDestBlendMode(dest);
        pTarget->AttachProperty(pAlpha);
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
// Convert a single (non-Multi) material ("pkMaterial") to NI format. Attach 
// the resulting property(ies) to "pTarget".
int NiMAXMaterialConverter::ConvertSingle(Mtl *pkMaterial, 
                                          NiNode *pParent,
                                          NiAVObject *pTarget, 
                                          INode *pMaxNode)
{
    CHECK_MEMORY();
    NiAlphaProperty::AlphaFunction srcBlend, destBlend;
    float fShine, fSelfIllum, fOpacity, fShinStr;
    NiMaterialProperty *pMat;
    int iShading, iStatus;
    Color amb, diff, spec;
    Class_ID cID;
    NiStdMat *pSM;

    NiTexturingProperty* pkTex = NULL;

    if (pkMaterial == NULL)
    {
        iStatus = CreateSimple(pTarget, pMaxNode);
        return(iStatus);
    }

    cID = pkMaterial->ClassID();

    if (cID != Class_ID(CMTL_CLASS_ID, 0) &&
        cID != Class_ID(DMTL_CLASS_ID, 0))
    {
        // MI can only hangle CMTL & DMTL materials
        // bail out if given something else
        iStatus = CreateSimple(pTarget, pMaxNode);
        return(iStatus);
    }

    if (1)
    {
        // now to do some serious conversion
        pSM = (NiStdMat *) pkMaterial;
        pSM->Update(0, FOREVER);
        
        // First get the simple material data out of MAX
        amb = pSM->GetAmbient(m_animStart);
        diff = pSM->GetDiffuse(m_animStart);
        spec = pSM->GetSpecular(m_animStart);
        
        fSelfIllum = pSM->GetSelfIllum(m_animStart);
        // Max's exported shine and shinestr ranges from 0.0-1.0, 
        //gamebryo expects 0-100
        fShine = 100.0f * pSM->GetShininess(m_animStart);
        fOpacity = pSM->GetOpacity(m_animStart);
        fShinStr = 100.0f * pSM->GetShinStr(m_animStart);
        
        iShading = pSM->GetShading();
        
        srcBlend  = NiAlphaProperty::ALPHA_SRCALPHA;
        destBlend = NiAlphaProperty::ALPHA_INVSRCALPHA;
        
        if (pSM->GetTransparencyType() == TRANSP_SUBTRACTIVE)
        {
            srcBlend  = NiAlphaProperty::ALPHA_ZERO;
            destBlend = NiAlphaProperty::ALPHA_SRCCOLOR;
        }
        else if (pSM->GetTransparencyType() == TRANSP_ADDITIVE)
        {
            srcBlend  = NiAlphaProperty::ALPHA_SRCALPHA;
            destBlend = NiAlphaProperty::ALPHA_ONE;
        }
        
        // Then create the NiMaterialProperty & fill in the simple data
        pMat = new NiMaterialProperty;
        if (pMat == NULL)
            return(W3D_STAT_NO_MEMORY);
        
        pTarget->AttachProperty(pMat);
        
        pMat->SetAmbientColor(NiColor(amb.r, amb.g, amb.b));
        pMat->SetDiffuseColor(NiColor(diff.r, diff.g, diff.b));
        pMat->SetSpecularColor(NiColor(spec.r, spec.g, spec.b));
        pMat->SetEmittance(NiColor(fSelfIllum * diff.r,
            fSelfIllum * diff.g,
            fSelfIllum * diff.b));
        pMat->SetShineness(fShine);
        pMat->SetAlpha(fOpacity);
        
        pMat->SetName(pkMaterial->GetName());
        
        if (iShading == SHADE_CONST)
        {
            NiShadeProperty *pShade = new NiShadeProperty;
            
            if (pShade)
            {
                pShade->SetSmooth(FALSE);
                pTarget->AttachProperty(pShade);
            }
        }
        
        if (fShinStr > 50.0f)
        {
            NiSpecularProperty *pSpec = new NiSpecularProperty;
            
            if (pSpec)
            {
                pSpec->SetSpecular(TRUE);
                pTarget->AttachProperty(pSpec);
            }
        }
        
        if (fOpacity < 1.0f)
        {
            // create NiAlphaProperty if the material is transparent
            // and we haven't created one already
            CreateAlphaProp(pTarget, srcBlend, destBlend);
        }
        
        if (pSM->GetTransparencyType() == TRANSP_SUBTRACTIVE ||
            pSM->GetTransparencyType() == TRANSP_ADDITIVE)
        {
            // create an NiAlphaProperty if the material uses Additive
            // transparency. We need to do this since if the material is
            // black the object will be transparent even if fOpacity == 1.0f
            CreateAlphaProp(pTarget, srcBlend, destBlend);
        }
        
        if (pSM->GetWire())
        {
            NiWireframeProperty *pWire = new NiWireframeProperty;
            
            if (pWire)
            {
                pWire->SetWireframe(TRUE);
                pTarget->AttachProperty(pWire);
            }
        }
        
        if (pSM->MapEnabled(ID_SI))
        {
            Texmap* pTm;
            
            pTm = (BitmapTex*) pSM->GetSubTexmap(ID_SI);
            if (pTm)
            {
                if (pTm->ClassID() == Class_ID(VCOL_CLASS_ID, 0) ||
                    pTm->ClassID() == PARTAGE_CLASSID)
                {
                    NiVertexColorPropertyPtr pLitMode;

                    pLitMode = new NiVertexColorProperty;
                    assert(pLitMode);

                    float fSelfIllumAmt = 
                            pSM->GetTexmapAmt(ID_SI, m_animStart);

                    if (fSelfIllumAmt > 0.8f)
                    {
                        pLitMode->SetSourceMode(
                            NiVertexColorProperty::SOURCE_EMISSIVE);
                        pLitMode->SetLightingMode(
                            NiVertexColorProperty::LIGHTING_E);
                    }
                    else
                    {
                        pLitMode->SetSourceMode(
                            NiVertexColorProperty::SOURCE_AMB_DIFF);
                        pLitMode->SetLightingMode(
                            NiVertexColorProperty::LIGHTING_E_A_D);
                    }
                    
                    if (pTarget->GetProperty(NiProperty::VERTEX_COLOR) == NULL)
                        pTarget->AttachProperty(pLitMode);
                }
            }
        }

        // add an AlphaProperty if the particle age material is being used
        // for opacity and all the alphas are not opaque. Note that this
        // can erroneously generate an alpha property if a particle age 
        // material is in the opacity slot of a non parrticle system object
        if (pSM->MapEnabled(ID_OP))
        {
            Texmap *pTm;

            pTm = (BitmapTex*) pSM->GetSubTexmap(ID_OP);
            if (pTm)
            {
                if (pTm->ClassID() == PARTAGE_CLASSID)
                {
                    PartAgeTex *pPartAge = (PartAgeTex *) pTm;
                    float fAlpha0, fAlpha1, fAlpha2;

                    fAlpha0 = (pPartAge->col1.r + pPartAge->col1.g + 
                                                pPartAge->col1.b) / 3.0f;
                    fAlpha1 = (pPartAge->col2.r + pPartAge->col2.g + 
                                                pPartAge->col2.b) / 3.0f;
                    fAlpha2 = (pPartAge->col3.r + pPartAge->col3.g + 
                                                pPartAge->col3.b) / 3.0f;

                    if (fAlpha0 < 1.0f || fAlpha1 < 1.0f || fAlpha2 < 1.0f)
                        CreateAlphaProp(pTarget, srcBlend, destBlend);
                }
            }
        }

        if (IsMultiTextured(pSM))
        {
            ConvertMultiTexture(pSM, pTarget, srcBlend, destBlend);
        }
        else if (pSM->MapEnabled(ID_DI) || pSM->MapEnabled(ID_RL))
        {
            NiMAXTextureConverter texture(m_animStart, m_animEnd);
            bool bUseForOpacity;

            bUseForOpacity = false;
            float fSelfIllumAmt = 0.0f;

            if (pSM->MapEnabled(ID_RL))
            {
                Texmap *pTm;
                unsigned int uiEnvMapFlags;
                NiTexturingProperty::Map* pkMap;
                NiTexture::FormatPrefs kPrefs;

                pTm = (BitmapTex*) pSM->GetSubTexmap(ID_RL);
                NiFlipController* pkFlipper;
                unsigned int uiWidth, uiHeight;
                texture.Convert(pTm, pkMap, pkFlipper, kPrefs, 
                    uiEnvMapFlags, uiWidth, uiHeight,false);
                // flip controller not supported in NiTextureEffects
                delete pkFlipper;

                if (pkMap)
                {
                    NiTexture* pkTexture = pkMap->GetTexture();
                    if (NiIsKindOf(NiSourceCubeMap, pkTexture))
                    {
                        NiMAXDynamicEffectConverter::CreateCubeMapTextureEffect(
                            (NiSourceCubeMap*) pkTexture, pParent);
                    }
                    else if (NiIsKindOf(NiSourceTexture, pkTexture))
                    {
                        NiMAXDynamicEffectConverter::CreateSphereMapTextureEffect(
                            (NiSourceTexture*) pkTexture, pParent);
                    }
                 
                    // delete Map, it was only needed to hold the texture 
                    // from the converter
                    delete pkMap;
                }
            }

            if (pSM->MapEnabled(ID_DI))
            {
                Texmap *pTm;
                float fDiffuseAmt;
                unsigned int uiDiffFlags;
                NiTexturingProperty::Map* pkMap;
                NiTexture::FormatPrefs kPrefs;

                pTm = (BitmapTex*) pSM->GetSubTexmap(ID_DI);
                fSelfIllumAmt = pSM->GetTexmapAmt(ID_DI, m_animStart);

                NiFlipController* pkFlipper;
                NiTArray<NiTextureTransformControllerPtr> kTTCont;
                unsigned int uiWidth, uiHeight;
                texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiDiffFlags, uiWidth, uiHeight);
        
                fDiffuseAmt = pSM->GetTexmapAmt(ID_DI, m_animStart);
                if (fDiffuseAmt >= .991f )
                {
                    // if the texture is fully on then the material color
                    // does not matter - so set it to white.
                    pMat->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
                }
                
                bUseForOpacity = UseForOpacity(pSM, m_animStart, pTm);

                if (uiDiffFlags & NiMAXTextureConverter::VERTCOL_MAP)
                {
                    NiVertexColorPropertyPtr pLitMode;
                    pLitMode = new NiVertexColorProperty;

                    if (fSelfIllumAmt > 0.8f)
                    {
                        pLitMode->SetSourceMode(
                            NiVertexColorProperty::SOURCE_EMISSIVE);
                        pLitMode->SetLightingMode(
                            NiVertexColorProperty::LIGHTING_E);
                    }
                    else
                    {
                        pLitMode->SetSourceMode(
                            NiVertexColorProperty::SOURCE_AMB_DIFF);
                        pLitMode->SetLightingMode(
                            NiVertexColorProperty::LIGHTING_E_A_D);
                    }
                    
                    if (pTarget->GetProperty(NiProperty::VERTEX_COLOR) == NULL)
                        pTarget->AttachProperty(pLitMode);
                }
                else if (pkMap)
                {

                    pkTex = new NiTexturingProperty;
                    pkTex->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
                    m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

                    pkTex->SetBaseMap(pkMap);
                    pTarget->AttachProperty(pkTex);
                    AssignFlipController(pkFlipper, pkTex, pkMap);
                    m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                    
                    if ((uiDiffFlags & NiMAXTextureConverter::HAS_ALPHA) && 
                        bUseForOpacity)
                    {
                        CreateAlphaProp(pTarget, srcBlend, destBlend);
                    }
                    else if((uiDiffFlags & NiMAXTextureConverter::HAS_ALPHA))
                    {
                        char acString[512];
                        sprintf(acString, "Map, \"%s\", has a DIFFUSE MAP with "
                            "alpha in the image,\nbut has no OPACITY MAP. Please "
                            "add the same texture as an OPACITY MAP to apply alpha.\n", 
                            pSM->GetName());
                        NILOGWARNING(acString);
                    }
                }
            }
        }
    }

    if (cID == Class_ID(DMTL_CLASS_ID, 0))
    {
        NiParamBlock *pBlock;
        NiStdMat *pSM = (NiStdMat *) pkMaterial;
        
        pBlock = pSM->GetParamBlockByID(std2_extended);
        
        if (pBlock)
        {
            Control *pCont;

            pCont = pBlock->GetController(STDMTL_PB_OPAC);
            if (pCont)
                ConvertAlphaAnim(pCont, pMat, pTarget, srcBlend, destBlend);
        }

        Shader *pShader;
        
        pShader = (Shader *) pSM->GetReference(SHADER_REF);
        if (pShader == NULL)
            return(ND_CB_CONTINUE);
        
        assert(pShader->SuperClassID() == SHADER_CLASS_ID);
        
        pBlock = pShader->GetParamBlockByID(shdr_params);

        if (pBlock)
        {
            Control *pCont;
            
            pCont = pBlock->GetController(STDMTL_PB_AMBIENT);
            if (pCont)
            {
                CreateAnimator(pCont, pMat,
                    NiMaterialColorController::AMB);
            }
            
            pCont = pBlock->GetController(STDMTL_PB_DIFFUSE);
            if (pCont)
            {
                CreateAnimator(pCont, pMat,
                    NiMaterialColorController::DIFF);
            }

            pCont = pBlock->GetController(STDMTL_PB_SELFI);
            if (pCont)
            {
                CreateSelfIllumAnimator(pCont, pMat, pSM);
            }
            
            pCont = pBlock->GetController(STDMTL_PB_SPECULAR);
            if (pCont)
            {
                CreateAnimator(pCont, pMat,
                    NiMaterialColorController::SPEC);
            }
        }
    }

    CHECK_MEMORY();
    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::ConvertDecal(NiMAXShader *pShader,
                                          Texmap *pTm, 
                                          unsigned int uiIndex,
                                          NiTexturingProperty* pkTex,
                                          NiTexture::FormatPrefs& kPrefs,
                                          bool& bAreAnyTextures)
{
    CHECK_MEMORY();
    NiMAXTextureConverter texture(m_animStart, m_animEnd);

    NiTexturingProperty::Map* pkMap;
    unsigned int uiFlags;
    NiFlipController* pkFlipper;
    NiTArray<NiTextureTransformControllerPtr> kTTCont;
        
    unsigned int uiWidth, uiHeight;
    texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);
    if (pkMap)
    {
        // decal L and K - psx2 only
        if (uiIndex == 0) // first decal map, use lk in Decal 1: slot
        {
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_DECAL1))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_DECAL1));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_DECAL1))
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_DECAL1));
        }
        else // secondary decal maps, use lk in Decal 2: slots
        {
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_DECAL2))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_DECAL2));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_DECAL2))
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_DECAL2));
        }

        m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

        if (pkMap) // may have been deleted by AssignMapChannel
        {
            pkTex->SetDecalMap(uiIndex, pkMap);

            AssignFlipController(pkFlipper, pkTex, pkMap);
            m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);

            bAreAnyTextures = true;
        }
    }
    CHECK_MEMORY();
}
// This must match what is in NiOptimization library file: NiOptimize_HelpFunc.cpp
#define NI_BONES_PER_PARTITION_KEY "NiBonesPerPartition"

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::AttachShaders(NiMAXShader* pkShader, 
                                           NiGeometry* pkGeom)
{
    CHECK_MEMORY();
    if (!pkShader)
        return;

    if (!pkGeom)
        return;

    unsigned int uiWhichNBT = pkShader->GetNormalMapTechnique();

    NiDevImageConverter::Platform eExportPlatform = NiMAXTextureConverter::GetPlatform();
    if (eExportPlatform == NiDevImageConverter::ANY ||
        eExportPlatform == NiDevImageConverter::XBOX)
    {
        // Setup the Normal/Binormal/Tangent method
        NiGeometryData::DataFlags eNBTMethod;
        BOOL bUsesNBT = pkShader->GetUseNormalMap();
        NiGeometryData* pkGeomData = pkGeom->GetModelData();

        if (bUsesNBT && !(pkGeomData->GetTextures()))
        {
            NILOGWARNING("No UVs present. Aborting NBT generation.\n");
            bUsesNBT = false;
        }

        TCHAR* pcShaderName = pkShader->GetShaderName();
        NiShaderToolkit* pkToolkit = NiShaderToolkit::GetToolkit();
        NiShaderDesc* pkShaderDesc = 
            pkToolkit->GetShaderDesc(pcShaderName);
        
        if (bUsesNBT)
        {
            switch(uiWhichNBT)
            {
                default:
                case NiMAXShader::MAX_NBT_NONE:
                    eNBTMethod = NiGeometryData::NBT_METHOD_NONE;
                    break;
                case NiMAXShader::MAX_NBT_NDL:
                    eNBTMethod = NiGeometryData::NBT_METHOD_NDL;
                    break;
                case NiMAXShader::MAX_NBT_ATI:
                    eNBTMethod = NiGeometryData::NBT_METHOD_ATI;
                    break;
            }
        }
        else
        {
                eNBTMethod = NiGeometryData::NBT_METHOD_NONE;
        }
        
        if (pkGeomData)
        {
            if (pkShaderDesc)
                eNBTMethod = pkShaderDesc->GetBinormalTangentMethod();
        
            pkGeomData->StoreNormalBinormalTangent(eNBTMethod);
            NiNBTCalculation::SetupBinormalTangentData(pkGeom);
        }

        if (stricmp(pcShaderName, NI_DEFAULT_SHADER_NAME) != 0)
        {
            unsigned int uiTechnique = 0;
            if (NiMAXConverter::GetViewerRun())
                uiTechnique = pkShader->GetViewerShaderTechnique();
            else
                uiTechnique = pkShader->GetExportShaderTechnique();

            uiTechnique = pkShader->ConvertNiMAXShaderToTechnique(uiTechnique);
            
            // Attach the proxy shader
            NiShader* pkNiShader = new NiShader();
            pkNiShader->SetName(pcShaderName);
            pkNiShader->SetImplementation(uiTechnique);
            pkGeom->SetShader(pkNiShader);
    
            // If the shader does matrix palette skinning, set that up
            if (pkShaderDesc)
            {
                unsigned int uiBonesPerPartition = 4;
                uiBonesPerPartition = pkShaderDesc->GetBonesPerPartition();
                NiIntegerExtraData* pkBonesPerPart = 
                    new NiIntegerExtraData(uiBonesPerPartition);
                pkBonesPerPart->SetName(NI_BONES_PER_PARTITION_KEY);
                pkGeom->AddExtraData(pkBonesPerPart);
            }
        }
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
int NiMAXMaterialConverter::ConvertCustom(Mtl *pkMaterial,
                                          NiNode *pParent,
                                          NiAVObject *pTarget, 
                                          INode *pMaxNode)
{
    CHECK_MEMORY();
    NiStdMat *pSM = (NiStdMat *) pkMaterial;
    NiMaterialProperty *pMat;
    NiMAXShader *pShader;

    // First, extract all the data from the custom shader
    pSM->Update(0, FOREVER);

    pShader = (NiMAXShader *) ((NiStdMtl *) pkMaterial)->GetShader();

    assert(pShader->ClassID() == NISHADER_CLASSID);

    AttachShaders(pShader, NiDynamicCast(NiGeometry, pTarget));
    
    Color amb = pShader->GetAmbientClr(m_animStart);
    Color diff = pShader->GetDiffuseClr(m_animStart);
    Color spec = pShader->GetSpecularClr(m_animStart);
    Color emit = pShader->GetEmittance(m_animStart);
    float fShininess = pShader->GetShininess(m_animStart);
    float fAlpha = pShader->GetAlpha(m_animStart);

    unsigned char ucTestRef = pShader->GetTestRef(m_animStart);
    NiAlphaProperty::AlphaFunction eSrcBlend = 
          (NiAlphaProperty::AlphaFunction) pShader->GetSrcBlend(m_animStart);
    NiAlphaProperty::AlphaFunction eDestBlend = 
        (NiAlphaProperty::AlphaFunction) pShader->GetDestBlend(m_animStart);
    NiAlphaProperty::TestFunction eTestMode = 
        (NiAlphaProperty::TestFunction) 
        pShader->GetAlphaTestMode(m_animStart);
    bool bAlphaTestOn = pShader->GetAlphaTestOn(m_animStart) ? true : false;
    
    bool bAlphaBlendOn;
    bool bForceAlphaProperty;
    int iAlphaMode = pShader->GetAlphaMode(m_animStart);
    
    if (iAlphaMode == 0) // automatic 
    {
        bAlphaBlendOn = true;
        bForceAlphaProperty = false;
    }
    else if (iAlphaMode == IDC_ALPHA_NONE - IDC_ALPHA_AUTOMATIC) // none
    {
        bAlphaBlendOn = false;
        bForceAlphaProperty = false;
    }
    else // standard, additive, multiplicative, or advanced
    {
        bAlphaBlendOn = true;
        bForceAlphaProperty = true;
    }

    NiTexturingProperty::ApplyMode eApplyMode = 
        (NiTexturingProperty::ApplyMode) 
        pShader->GetTextureApplyMode(m_animStart);

    bool bUseVertCols = 
        pShader->GetVertexColorsOn(m_animStart) ? true : false;
    NiVertexColorProperty::SourceVertexMode eSrcVertexMode = 
        (NiVertexColorProperty::SourceVertexMode) 
        pShader->GetSourceVertexMode(m_animStart);
    NiVertexColorProperty::LightingMode eLightingMode = 
        (NiVertexColorProperty::LightingMode) 
        pShader->GetLightingMode(m_animStart);
    bool bSpecularOn = pShader->GetSpecularOn(m_animStart) ? true : false;
    bool bNoSorter = pShader->GetNoSorter(m_animStart) ? true : false;
    int iShading = pSM->GetShading();
    int iWire = pSM->GetWire();
    bool bDither = pShader->GetDither(m_animStart) ? true : false;
    bool bDarkRGB = pShader->GetDarkRGB(m_animStart) ? true : false;
    bool bDetailRGB = pShader->GetDetailRGB(m_animStart) ? true : false;


    // kPrefs.m_eAlphaFmt can be left as ALPHA_DEFAULT,
    // since pixel format will determine whether the
    // preference has an alpha channel.  The only exception is 
    // BINARY, which is set for the base map if alpha testing 
    // is on, but alpha blending is off.
    NiTexture::FormatPrefs kPrefs;

    // Create the necessary Gamebryo properties

    // NiMaterialProperty
    pMat = new NiMaterialProperty;
    assert(pMat);

    pMat->SetName(pkMaterial->GetName());

    pMat->SetAmbientColor(NiColor(amb.r, amb.g, amb.b));
    pMat->SetDiffuseColor(NiColor(diff.r, diff.g, diff.b));
    pMat->SetSpecularColor(NiColor(spec.r, spec.g, spec.b));
    pMat->SetEmittance(NiColor(emit.r, emit.g, emit.b));
    pMat->SetShineness(fShininess);
    pMat->SetAlpha(fAlpha);

    pTarget->AttachProperty(pMat);

    // NiVertexColorProperty
    if (bUseVertCols)
    {
        NiVertexColorPropertyPtr pVertCols;

        pVertCols = new NiVertexColorProperty;
        assert(pVertCols);

        pVertCols->SetSourceMode(eSrcVertexMode);
        pVertCols->SetLightingMode(eLightingMode);

        if (pTarget->GetProperty(NiProperty::VERTEX_COLOR) == NULL)
        {
            if (NiIsKindOf(NiGeometry, pTarget))
            {
                NiGeometry* pkGeom = (NiGeometry*) pTarget;
                if (pkGeom->GetModelData() != NULL)
                {
                    NiColorA* pColors = pkGeom->GetModelData()->GetColors();
                    if (pColors == NULL)
                    {
                        pVertCols->SetSourceMode(
                            NiVertexColorProperty::SOURCE_IGNORE);
                    }
                    else if (!bForceAlphaProperty)
                    {
                        // Check if a vertex has an alpha value smaller than
                        // one.  If so, an alpha property must be attached
                        // to the object.
                        int iCount = (int)pkGeom->GetVertexCount();
                        for (int i = 0; i < iCount; i++)
                        {
                            if (pColors[i].a < 1.0f)
                            {
                                bForceAlphaProperty = true;
                                break;
                            }
                        }
                    }
                }
                pTarget->AttachProperty(pVertCols);
            }
        }
    }

    // NiSpecularProperty
    if (bSpecularOn)
    {
        NiSpecularProperty *pSpec;

        pSpec = new NiSpecularProperty;
        assert(pSpec);

        pSpec->SetSpecular(true);

        pTarget->AttachProperty(pSpec);
    }

    // NiAlphaProperty
    if (fAlpha < 1.0f ||
        bAlphaTestOn || bForceAlphaProperty)
    {
        NiAlphaProperty *pAlpha;

        pAlpha = new NiAlphaProperty;
        assert(pAlpha);

        pAlpha->SetAlphaBlending(bAlphaBlendOn);
        pAlpha->SetSrcBlendMode(eSrcBlend);
        pAlpha->SetDestBlendMode(eDestBlend);

        // these next four parameters are only relevant to alpha testing
        pAlpha->SetAlphaTesting(bAlphaTestOn);
        pAlpha->SetTestRef(ucTestRef);
        pAlpha->SetTestMode(eTestMode);
        pAlpha->SetNoSorter(bNoSorter);

        m_bMtlIsTrans = ms_bSceneIsTrans = true;

        pTarget->AttachProperty(pAlpha);
    }

    // NiShadeProperty
    if (iShading == SHADE_CONST)
    {
        NiShadeProperty *pShade;

        pShade = new NiShadeProperty;
        assert(pShade);
        
        pShade->SetSmooth(false);

        pTarget->AttachProperty(pShade);
    }

    // NiWireframeProperty
    if (iWire)
    {
        NiWireframeProperty *pWire;

        pWire = new NiWireframeProperty;
        assert(pWire);
        
        pWire->SetWireframe(true);

        pTarget->AttachProperty(pWire);
    }

    // NiDitherProperty
    if (bDither)
    {
        NiDitherProperty *pDither;

        pDither = new NiDitherProperty;
        assert(pDither);

        pDither->SetDithering(true);

        pTarget->AttachProperty(pDither);
    }

    // Now handle all the texture maps
    NiMAXTextureConverter texture(m_animStart, m_animEnd);

    bool bAreAnyTextures = false;
    unsigned int uiFlags;
    Texmap* pTm;
    NiTexturingProperty::Map* pkMap;
    NiTexturingProperty* pkTex = new NiTexturingProperty;
    pkTex->SetApplyMode(eApplyMode);

    NiSourceCubeMapPtr spCubeMap = NULL;

    // Set the default texture export settings
    texture.SetLocalPixelLayout(texture.GetPixelLayout());
    
    // First handle the "base" or diffuse texture map
    if (pSM->MapEnabled(S_BASE))
    {
        // Set the texture export settings
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                pShader->GetTextureExportSetting(S_BASE)));
        
        pTm = pSM->GetSubTexmap(S_BASE);

        if (bAlphaTestOn && !bAlphaBlendOn)
            kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::BINARY;

        NiFlipController* pkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);

        kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::ALPHA_DEFAULT;
        
        if (pkMap)
        {
            // base L and K - psx2 only
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_BASE))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_BASE));
            
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_BASE))
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_BASE));
            else
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                
                if(pkTexture)
                {
                    if(NiIsKindOf(NiSourceTexture, pkTexture))
                        pkMap->SetK(ComputeKValue(uiWidth, uiHeight));
                }
            }

            NiTexture* pkTexture = pkMap->GetTexture();
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }
            
            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);
            
            if (pkMap) // may have been deleted by AssignMapChannel
            {
                pkTex->SetBaseMap(pkMap);
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        
            if ((uiFlags & NiMAXTextureConverter::HAS_ALPHA) &&
                bAlphaBlendOn)
            {
                CreateAlphaProp(pTarget, eSrcBlend, eDestBlend);
            }

        }
    }

    // The Dark Map
    if (pSM->MapEnabled(S_DARK))
    {
        // Set the texture export settings
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                pShader->GetTextureExportSetting(S_DARK)));
        pTm = pSM->GetSubTexmap(S_DARK);

        NiMAXTextureConverter::SetPS23Pass(bDarkRGB);

        NiFlipController* pkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);

        // reset 3-pass mode
        NiMAXTextureConverter::SetPS23Pass(false);

        if (pkMap)
        {
            // Dark L and K - psx2 only
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_DARK))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_DARK));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_DARK))
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_DARK));
            else
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                
                if(pkTexture)
                {
                    if(NiIsKindOf(NiSourceTexture, pkTexture))
                        pkMap->SetK(ComputeKValue(uiWidth, uiHeight));
                }
            }
            // end psx2 only

            NiTexture* pkTexture = pkMap->GetTexture();
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }

            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

            if (pkMap) // may have been deleted by AssignMapChannel
            {
                pkTex->SetDarkMap(pkMap);        
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        }
    }

    // The Detail Map
    if (pSM->MapEnabled(S_DETAIL))
    {
        // Set the texture export settings
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                pShader->GetTextureExportSetting(S_DETAIL)));
        pTm = pSM->GetSubTexmap(S_DETAIL);

        NiMAXTextureConverter::SetPS23Pass(bDetailRGB);

        NiFlipController* pkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);

        // reset 3-pass mode
        NiMAXTextureConverter::SetPS23Pass(false);

        if (pkMap)
        {
            // Detail L and K - psx2 only
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_DETAIL))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_DETAIL));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_DETAIL))
            {
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_DETAIL));
            }
            else
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                
                if(pkTexture)
                {
                    if(NiIsKindOf(NiSourceTexture, pkTexture))
                        pkMap->SetK(ComputeKValue(uiWidth, uiHeight));
                }
            }
            // end psx2 only

            NiTexture* pkTexture = pkMap->GetTexture();
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }

            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

            if (pkMap) // may have been deleted by AssignMapChannel
            {
                pkTex->SetDetailMap(pkMap);        
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        }
    }

    // The Decal Map
    if (pSM->MapEnabled(S_DECAL))
    {
        // Set the texture export settings
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                pShader->GetTextureExportSetting(S_DECAL)));
        pTm = pSM->GetSubTexmap(S_DECAL);

        if (pTm->ClassID() == Class_ID(COMPOSITE_CLASS_ID, 0))
        {
            Composite *pComp;

            pComp = (Composite *) pTm;

            for (int i = 0; i < pComp->NumSubTexmaps(); i++)
            {
                Texmap *pSubTm = pComp->GetSubTexmap(i);
                if (!pSubTm)
                    continue;

                // To support the texture export settings for Decal2
                if(i == 2)
                {
                    texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                    pShader->GetTextureExportSetting(S_DECAL2)));
                }
                else if(i > 2) //All additional Decal Maps are to use the default
                {
                    texture.SetLocalPixelLayout(texture.GetPixelLayout());
                }

                ConvertDecal(pShader, pSubTm, i, pkTex, kPrefs,
                             bAreAnyTextures);
            }
        }
        else
        {
            ConvertDecal(pShader, pTm, 0, pkTex, kPrefs, bAreAnyTextures);
        }
    }

    // The Gloss Map
    if (pSM->MapEnabled(S_GLOSS))
    {
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                                pShader->GetTextureExportSetting(S_GLOSS)));

        pTm = pSM->GetSubTexmap(S_GLOSS);

        NiFlipController* pkFlipper; 
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);

        if (pkMap)
        {
            NiTexture* pkTexture = pkMap->GetTexture();
            // Detail L and K - psx2 only
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_GLOSS))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_GLOSS));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_GLOSS))
            {
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_GLOSS));
            }
            else
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                
                if(pkTexture)
                {
                    if(NiIsKindOf(NiSourceTexture, pkTexture))
                        pkMap->SetK(ComputeKValue(uiWidth, uiHeight));
                }
            }
            // end psx2 only

            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }

            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

            if (pkMap) // may have been deleted by AssignMapChannel
            {
                pkTex->SetGlossMap(pkMap);            
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        }
    }

    // The Bump Map
    if (pSM->MapEnabled(S_BUMP))
    {
        pTm = pSM->GetSubTexmap(S_BUMP);

        NiFlipController* pkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    

        kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::BUMPMAP;
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);

        if (pkMap)
        {
            // no L & K for bump map because it's not supported on ps2.

            NiTexture* pkTexture = pkMap->GetTexture();
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }

            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

            if (pkMap) // may have been deleted by AssignMapChannel
            {
                NiTexturingProperty::BumpMap* pkBump = 
                    (NiTexturingProperty::BumpMap*)pkMap;

                float fBumpMagnitude = pShader->GetBumpMagnitude();
                //float fOldBumpMagnitude = pSM->GetTexmapAmt(S_BUMP, m_animStart);
                pkBump->SetBumpMat00(fBumpMagnitude);
                pkBump->SetBumpMat01(0.0f);
                pkBump->SetBumpMat10(0.0f);
                pkBump->SetBumpMat11(fBumpMagnitude);

                pkBump->SetLumaOffset(pShader->GetLumaOffset());
                pkBump->SetLumaScale(pShader->GetLumaScale());


                pkTex->SetBumpMap(pkBump);            
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        }

        
    }
    
    
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
    // The Glow Map
    if (pSM->MapEnabled(S_GLOW))
    {
        texture.SetLocalPixelLayout(ComputePixelLayout(texture, 
                        pShader->GetTextureExportSetting(S_GLOW)));
        pTm = pSM->GetSubTexmap(S_GLOW);

        NiFlipController* pkFlipper;
        NiTArray<NiTextureTransformControllerPtr> kTTCont;
    
        
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, uiFlags, uiWidth, uiHeight);
        if (pkMap)
        {
            // Glow L and K - psx2 only
            if (pShader->GetLOn(m_animStart, NiMAXShader::LK_GLOW))
                pkMap->SetL(pShader->GetL(m_animStart, NiMAXShader::LK_GLOW));
            if (pShader->GetKOn(m_animStart, NiMAXShader::LK_GLOW))
                pkMap->SetK(pShader->GetK(m_animStart, NiMAXShader::LK_GLOW));
            else
            {
                NiTexture* pkTexture = pkMap->GetTexture();
                
                if(pkTexture)
                {
                    if(NiIsKindOf(NiSourceTexture, pkTexture))
                        pkMap->SetK(ComputeKValue(uiWidth, uiHeight));
                }
            }

            NiTexture* pkTexture = pkMap->GetTexture();
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                spCubeMap = (NiSourceCubeMap*) pkTexture;
                delete pkMap;
                pkMap = NULL;
            }

            // end psx2 only

            m_pkNiMAXUV->AssignMapChannel(pkMap, pkFlipper, kTTCont);

            if (pkMap) // may have been deleted by AssignMapChannel
            {
                pkTex->SetGlowMap(pkMap);
            
                AssignFlipController(pkFlipper, pkTex, pkMap);
                m_pkNiMAXUV->AssignTextureTransformControllers(kTTCont, pkTex, pkMap);
                bAreAnyTextures = true;
            }
        }
    }
    
    texture.SetLocalPixelLayout(texture.GetPixelLayout());

    if (pSM->MapEnabled(S_PARTICLE_OPACITY))
    {
        pTm = pSM->GetSubTexmap(S_PARTICLE_OPACITY);

        // If the user has specified alpha values for the particle system's
        // vertex colors we must provide an alphaproperty to get the
        // transparency to work correctly. This is a bit sloppy in that
        // all the alpha values could be 1.0f but that seems very unlikely.
        if (pTm->ClassID() == PARTAGE_CLASSID)
            CreateAlphaProp(pTarget, eSrcBlend, eDestBlend);
    }

    if (pSM->MapEnabled(S_REFLECTION))
    {
        unsigned int uiEnvMapFlags;
        NiTexturingProperty::Map* pkMap;
        NiTexture::FormatPrefs kPrefs;

        pTm = (BitmapTex*) pSM->GetSubTexmap(S_REFLECTION);
        NiFlipController* pkFlipper;
        unsigned int uiWidth, uiHeight;
        texture.Convert(pTm, pkMap, pkFlipper, kPrefs, 
            uiEnvMapFlags, uiWidth, uiHeight,false);
        // flip controller not supported in NiTextureEffects
        delete pkFlipper;

        if (pkMap)
        {
            NiTexture* pkTexture = pkMap->GetTexture();
            
            if (NiIsKindOf(NiSourceCubeMap, pkTexture))
            {
                NiMAXDynamicEffectConverter::CreateCubeMapTextureEffect(
                    (NiSourceCubeMap*) pkTexture, pParent);
            }
            else if (NiIsKindOf(NiSourceTexture, pkTexture))
            {
                NiMAXDynamicEffectConverter::CreateSphereMapTextureEffect(
                    (NiSourceTexture*) pkTexture, pParent);
            }
        
            // delete Map, it was only needed to hold the texture 
            // from the converter
            delete pkMap;
        }
    }

    if (bAreAnyTextures)
    {
        pTarget->AttachProperty(pkTex);
    }
    else
    {
        // no slots set
        // delete the NiTexturingProperty
        delete pkTex;
        pkTex = NULL;
    }

    // Somewhere along the line, we found a cube map, let's create
    // the dynamic texture effect
    if (spCubeMap != NULL)
    {
        NiMAXDynamicEffectConverter::CreateCubeMapTextureEffect(spCubeMap, 
            pParent);
    }

    // Now convert any animation applied to the material
    Control *pCont;
    NiParamBlock *pBlock = pShader->GetParamBlockByID(shader_params);
            
    pCont = pBlock->GetController(sk_amb);
    if (pCont)
        CreateAnimator(pCont, pMat, NiMaterialColorController::AMB);
            
    pCont = pBlock->GetController(sk_diff);
    if (pCont)
        CreateAnimator(pCont, pMat, NiMaterialColorController::DIFF);

    pCont = pBlock->GetController(sk_spec);
    if (pCont)
        CreateAnimator(pCont, pMat, NiMaterialColorController::SPEC);

    pCont = pBlock->GetController(sk_emit);
    if (pCont)
        CreateAnimator(pCont, pMat, NiMaterialColorController::SELF_ILLUM);

    pCont = pBlock->GetController(sk_alpha);
    if (pCont)
        ConvertAlphaAnim(pCont, pMat, pTarget, eSrcBlend, eDestBlend);

    CHECK_MEMORY();
    return(W3D_STAT_OK);
}


//---------------------------------------------------------------------------
// Convert accepts a MAX material to convert ("pkMaterial") and a
// NI NiAVObect the resulting NI material needs to be attached to 
// ("pAVObject"). When "pkMaterial" is a multimaterial "iAttrId" must be
// specified to determine which sub material to convert and assign.
//
// psUVRemapping - specifies where a given MAX UV channel has wound up in NI
int NiMAXMaterialConverter::Convert(Mtl *pkMaterial, 
                                    NiNode *pParent,
                                    NiAVObject *pAVObject, 
                                    INode *pMaxNode,
                                    int iAttrId,
                                    NiMAXUV* pkNiMAXUV)
{
    CHECK_MEMORY();
    int iStatus = 0;
    NiDevImageConverter::Platform iExportPlatform = NiMAXTextureConverter::GetPlatform();
    
    m_bMtlIsTrans = false;
    bool bUsesNiShader = false;
    assert (pkNiMAXUV);
    m_pkNiMAXUV = pkNiMAXUV;

    
    if (pkMaterial == NULL)
    {
        iStatus = CreateSimple(pAVObject, pMaxNode);
    }
    else if (pkMaterial->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pkMaterial->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
    {
        Shader *pShader = ((NiStdMat *) pkMaterial)->GetShader();

        Class_ID cID = pShader->ClassID();

        if (cID == NISHADER_CLASSID)
        {
            bUsesNiShader = true;
            // convert custom Gamebryo material
            iStatus = ConvertCustom(pkMaterial, pParent, pAVObject, pMaxNode);
        }
        else
        {
            iStatus = ConvertSingle(pkMaterial, pParent, pAVObject, pMaxNode);
        }
    }

    else if (pkMaterial->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        if (m_pkNiMAXUV)
            m_pkNiMAXUV->SetAttrId(iAttrId);
        MultiMtl *pMM;
        Mtl *pSub;

        pMM = (MultiMtl *) pkMaterial;
        pSub = pMM->GetSubMtl(iAttrId);
        pkMaterial = pSub;

        if (pSub && (pSub->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
            pSub->ClassID() == Class_ID(DMTL_CLASS_ID, 0)))
        {
            Shader *pShader = ((NiStdMat *) pSub)->GetShader();

            Class_ID cID = pShader->ClassID();

            if (cID == NISHADER_CLASSID)
            {
                bUsesNiShader = true;
                // convert custom Gamebryo material
                iStatus = ConvertCustom(pSub, pParent, pAVObject, pMaxNode);
            }
            else
                iStatus = ConvertSingle(pSub, pParent, pAVObject, pMaxNode);
        }
        else
        {
            return Convert(pkMaterial, pParent, pAVObject, pMaxNode,
                iAttrId, pkNiMAXUV);
        }
    }
    else if (pkMaterial->ClassID() == Class_ID(SHELLMTL_CLASS_ID, 0))
    {
        Mtl* pSub = pkMaterial->GetSubMtl(1);
        pkMaterial = pSub;

        if (!pSub)
        {
            return 0;
        }
        else
        {
            return Convert(pSub, pParent, pAVObject, pMaxNode,
                iAttrId, pkNiMAXUV);
        }    
    }
    else if (pkMaterial->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pkMaterial;

        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiMAXTextureConverter::GetPlatform());
            
        if (!pSub)
            return 0;
        else
            return Convert(pSub, pParent, pAVObject, pMaxNode, iAttrId, pkNiMAXUV);
    }
    
    if (iExportPlatform != NiDevImageConverter::ANY && 
        iExportPlatform != NiDevImageConverter::XBOX 
        && bUsesNiShader)
        return iStatus;

    NiTexturingProperty* pkTex = (NiTexturingProperty*)
        pAVObject->GetProperty(NiProperty::TEXTURING);
    NiMAXCustAttribConverter kAttribConverter(m_animStart, m_animEnd);
    kAttribConverter.Convert(pkMaterial, pAVObject, true, pkTex, pkNiMAXUV);
    CHECK_MEMORY();
    return iStatus;
}

//---------------------------------------------------------------------------
// Returns the number of NI materials needed to mimic this MAX material
int NiMAXMaterialConverter::GetNumMaterials(Mtl* pkMaterial)
{

    if (pkMaterial == NULL)
        return(1);

    if (pkMaterial->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        MultiMtl *pMM = (MultiMtl *) pkMaterial;

        return(pMM->NumSubMtls());
    }
    else if (pkMaterial->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pkMaterial;

        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiMAXTextureConverter::GetPlatform());
            
        if (!pSub)
            return 1;
        else
            return GetNumMaterials(pSub);
    }


    return(1);
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::GetMultiUV(NiStdMat *pSM, Texmap *pTm, 
    NiMAXUV* pkNiMAXUV)
{
    CHECK_MEMORY();
    Texmap *pSubTm;
    int i;

    assert(pTm);

    Texmap *pSITm;

    pSITm = NULL;
    if (pSM->MapEnabled(ID_SI))
    {
        pSITm = (BitmapTex*) pSM->GetSubTexmap(ID_SI);
        if (pSITm && pSITm->ClassID() != Class_ID(BMTEX_CLASS_ID, 0))
            pSITm = NULL;
    }

    if (pSITm && pTm && pTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0))
    {
        pkNiMAXUV->Convert(pTm);
        pkNiMAXUV->Convert(pSITm);
    }
    else if (pTm->ClassID() == Class_ID(MIX_CLASS_ID, 0))
    {
        Mix *pMix;

        pMix = (Mix *) pTm;

        assert(pMix->NumSubTexmaps() == 2 || pMix->NumSubTexmaps() == 3);

        for (i = 0; i < pMix->NumSubTexmaps(); i++)
        {
            pSubTm = pMix->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            if (i == 2)
                continue;

            pkNiMAXUV->Convert(pSubTm);
        }
    }
    else if (pTm->ClassID() == Class_ID(COMPOSITE_CLASS_ID, 0))
    {
        Composite *pComp;

        pComp = (Composite *) pTm;

        assert(pComp->NumSubTexmaps() == 2);

        for (i = 0; i < pComp->NumSubTexmaps(); i++)
        {
            pSubTm = pComp->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            pkNiMAXUV->Convert(pSubTm);
        }
    }
    else if (pTm->ClassID() == Class_ID(RGBMULT_CLASS_ID, 0))
    {
        RGBMult *pMult;

        pMult = (RGBMult *) pTm;

        assert(pMult->NumSubTexmaps() == 2);

        for (i = 0; i < pMult->NumSubTexmaps(); i++)
        {
            pSubTm = pMult->GetSubTexmap(i);
            assert(pSubTm);
            assert(pSubTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0));

            pkNiMAXUV->Convert(pSubTm);
        }
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::GetCustomUV(NiStdMat *pSM, NiMAXUV* pkNiMAXUV)
{
    CHECK_MEMORY();
    int i;

    for (i = 0; i < SHADER_NTEXMAPS; i++)
    {
        if (!pSM->MapEnabled(i))
            continue;

        Texmap *pTm = pSM->GetSubTexmap(i);

        if (i == S_DECAL && 
            pTm->ClassID() == Class_ID(COMPOSITE_CLASS_ID, 0))
        {
            Composite *pComp;

            pComp = (Composite *) pTm;

            for (int j = 0; j < pComp->NumSubTexmaps(); j++)
            {
                Texmap *pSubTm = pComp->GetSubTexmap(j);
                if (!pSubTm)
                    continue;

                pkNiMAXUV->Convert(pSubTm);
            }
        }
        else
            pkNiMAXUV->Convert(pTm);
    }
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::GetUVInfo(Mtl* pkMaterial, TimeValue kAnimStart,
    NiMAXUV*& pkNiMAXUV, int iAttrId, bool bFirstMulti)
{
    CHECK_MEMORY();
    if (!pkNiMAXUV)
        pkNiMAXUV = new NiMAXUV(kAnimStart);
    
    if (pkMaterial == NULL)
        return;

    pkNiMAXUV->SetAttrId(iAttrId);

    if (pkMaterial->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pkMaterial->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
    {
        NiStdMat *pSM;
        Texmap* pTm;

        pSM = (NiStdMat *) pkMaterial;

        pSM->Update(0, FOREVER);
        
        Shader *pShader = pSM->GetShader();

        Class_ID cID = pShader->ClassID();

        if (cID == NISHADER_CLASSID)
        {
            GetCustomUV(pSM, pkNiMAXUV);
        }
        else
        {
            pTm = (BitmapTex*) pSM->GetSubTexmap(ID_DI);
            if (!pTm)
                return;

            if (IsMultiTextured(pSM))
            {
                GetMultiUV(pSM, pTm, pkNiMAXUV);
            }
            else
                pkNiMAXUV->Convert(pTm);
        }
    }
    else if (pkMaterial->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        MultiMtl *pMM;
        Mtl *pSub;

        if (!bFirstMulti || !pkNiMAXUV)
            return;
        
        pMM = (MultiMtl *) pkMaterial;

        //In Max3.1 GetSubMtl(-1) would return the number of submats.  In
        //4.0 and up, it returns 0.  This conditional makes sure that pSub is
        //0 when needed.
        pSub = pMM->GetSubMtl(iAttrId < 0 ? 0 : iAttrId);

        GetUVInfo(pSub, kAnimStart, pkNiMAXUV, iAttrId, false);
    }
    else if (pkMaterial->ClassID() == Class_ID(SHELLMTL_CLASS_ID, 0))
    {
        Mtl *pSub;

        if (!pkNiMAXUV)
            return;
        
        pSub = pkMaterial->GetSubMtl(1);

        GetUVInfo(pSub, kAnimStart, pkNiMAXUV, iAttrId, false);
    }
    else if (pkMaterial->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pkMaterial;

        
        if (!pkNiMAXUV)
            return;
        
        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiMAXTextureConverter::GetPlatform());      
        
        GetUVInfo(pSub, kAnimStart, pkNiMAXUV, iAttrId, bFirstMulti);
    }


    NiMAXCustAttribConverter::GetUVInfo(pkMaterial, kAnimStart, pkNiMAXUV,
        iAttrId, bFirstMulti);
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
// Is a given non-multi/sub-object material 2sided?
bool NiMAXMaterialConverter::IsTwoSidedSingle(Mtl *pkMaterial)
{

    if (pkMaterial == NULL)
        return(false);

    if (pkMaterial->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pkMaterial->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
    {
        NiStdMat *pSM;

        pSM = (NiStdMat *) pkMaterial;
        pSM->Update(0, FOREVER);

        if (pSM->GetTwoSided())
            return(true);
        return(false);
    }
    
    if (pkMaterial->ClassID() == Class_ID(DOUBLESIDED_CLASS_ID, 0))
        return(true);

    return(false);
}

//---------------------------------------------------------------------------
// Is an arbitrary material 2sided?
bool NiMAXMaterialConverter::IsTwoSided(Mtl *pkMaterial, int iAttrId)
{

    if (pkMaterial == NULL)
        return(false);

    if (pkMaterial->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pkMaterial->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
        return IsTwoSidedSingle(pkMaterial);

    if (pkMaterial->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        MultiMtl *pMM;
        Mtl *pSub;

        pMM = (MultiMtl *) pkMaterial;
        pSub = pMM->GetSubMtl(iAttrId);
        return IsTwoSidedSingle(pSub);
    }
    else if (pkMaterial->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pkMaterial;

        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiMAXTextureConverter::GetPlatform());

        return IsTwoSided(pSub, iAttrId);
    }

    if (pkMaterial->ClassID() == Class_ID(DOUBLESIDED_CLASS_ID, 0))
        return(true);

    return(false);
}

//---------------------------------------------------------------------------
void ColorAlphaInsertionSort(NiColorA* pColors, float* pPercents, 
                        unsigned int& uiNumKeys, float fNewAlpha, float fNewPercent, 
                        unsigned int& uiStartIndex, float fNextAlpha)
{
    float fPrevPercentage = 0.0f;
    NiColorA kPrevColor = NiColorA::BLACK;
    for (unsigned int ui = uiStartIndex; ui < uiNumKeys; ui++)
    {
        if (fNewPercent == pPercents[ui])
        {
            pColors[ui].a = fNewAlpha;
            uiStartIndex = ui;
            return;
        }
        else if(fNewPercent < pPercents[ui])
        {
            uiNumKeys++;
            float fLastPercentage = fNewPercent;
            NiColorA kLastColor;
            NiColorA kOrigColor = pColors[ui];

            float fT = fNewPercent - fPrevPercentage;
            kLastColor.r = (1.0f - fT)*kPrevColor.r + (fT)*kOrigColor.r;
            kLastColor.g = (1.0f - fT)*kPrevColor.g + (fT)*kOrigColor.g;
            kLastColor.b = (1.0f - fT)*kPrevColor.b + (fT)*kOrigColor.b;
            kLastColor.a = fNewAlpha;

            pColors[ui].a = (1.0f - fT)*fNewAlpha + (fT)*fNextAlpha;
            
            for (unsigned int uj = ui; uj < uiNumKeys; uj++)
            {
                // Store the current color and position
                float fTempPercentage = pPercents[uj];
                NiColorA kTempColor = pColors[uj];

                // 
                pPercents[uj] = fLastPercentage;
                pColors[uj] = kLastColor;

                kLastColor = kTempColor;
                fLastPercentage = fTempPercentage;
            }
        }

        fPrevPercentage = pPercents[ui];
        kPrevColor = pColors[ui];
    }

    pColors[uiNumKeys].r = kPrevColor.r;
    pColors[uiNumKeys].g = kPrevColor.g;
    pColors[uiNumKeys].b = kPrevColor.b;
    pColors[uiNumKeys].a = fNewAlpha;
    pPercents[uiNumKeys] = fNewPercent;
    uiNumKeys++;
    uiStartIndex = uiNumKeys;

}

//---------------------------------------------------------------------------
void NiMAXMaterialConverter::GetPSysColorInfo(Mtl *pkMaterial, 
                                 int iAttrId,
                                 NiLinColorKey*& pColors,
                                 bool& bFound,
                                 unsigned int& uiNumKeys)
{
    bFound = false;

    if (pkMaterial == NULL)
        return;

    if (pkMaterial->ClassID() == Class_ID(CMTL_CLASS_ID, 0) || 
        pkMaterial->ClassID() == Class_ID(DMTL_CLASS_ID, 0))
    {
        PartAgeTex *pPartAge, *pPartOpac;
        NiStdMat *pSM;
        Texmap* pTm;

        pSM = (NiStdMat *) pkMaterial;

        pSM->Update(0, FOREVER);

        pPartAge = NULL;
        pPartOpac = NULL;

        NiMAXShader *pShader;
        
        pShader = (NiMAXShader *) pSM->GetShader();

        if (pShader->ClassID() == NISHADER_CLASSID)
        {
            if (pSM->MapEnabled(S_PARTICLE_COLOR) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(S_PARTICLE_COLOR)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartAge = (PartAgeTex *) pTm;
            }
            else if (pSM->MapEnabled(S_BASE) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(S_BASE)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartAge = (PartAgeTex *) pTm;
            }

            if (pSM->MapEnabled(S_PARTICLE_OPACITY) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(S_PARTICLE_OPACITY)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartOpac = (PartAgeTex *) pTm;
            }

        }
        else
        {
            if (pSM->MapEnabled(ID_DI) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(ID_DI)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartAge = (PartAgeTex *) pTm;
            }
            else if (pSM->MapEnabled(ID_SI) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(ID_SI)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartAge = (PartAgeTex *) pTm;
            }

            if (pSM->MapEnabled(ID_OP) &&
                (pTm = (BitmapTex*) pSM->GetSubTexmap(ID_OP)) &&
                pTm->ClassID() == PARTAGE_CLASSID)
            {
                pPartOpac = (PartAgeTex *) pTm;
            }
        }


        if (pPartAge)
        {
            NiColorA kColor1(pPartAge->col1.r, pPartAge->col1.g, pPartAge->col1.b, 1.0f);
            NiColorA kColor2(pPartAge->col2.r, pPartAge->col2.g, pPartAge->col2.b, 1.0f);
            NiColorA kColor3(pPartAge->col3.r, pPartAge->col3.g, pPartAge->col3.b, 1.0f);
            
            
            NiAnimationKey* pkKeys = new NiLinColorKey[1];
            NiLinColorKey* pkColorKeys = (NiLinColorKey*) pkKeys;
            pkColorKeys[0].SetTime(pPartAge->p1);
            pkColorKeys[0].SetColor(kColor1);
            uiNumKeys = 1;

            NiAnimationKey::InsertFunction pfnLinColorInsert = NiColorKey::GetInsertFunction(NiAnimationKey::LINKEY);
            assert(pfnLinColorInsert);
            NiAnimationKey::DeleteFunction pfnLinColorDelete = NiColorKey::GetDeleteFunction(NiAnimationKey::LINKEY);
            assert(pfnLinColorDelete);
            pfnLinColorInsert(pPartAge->p2, pkKeys, uiNumKeys);
            pfnLinColorInsert(pPartAge->p3, pkKeys, uiNumKeys);

            // Since the insertion functions will likely reassign the pointer to the array, we have to grab it again
            pkColorKeys = (NiLinColorKey*) pkKeys;
            
            for (unsigned int ui = 0; ui < uiNumKeys; ui++)
            {
                if (pkColorKeys[ui].GetTime() == pPartAge->p2)
                    pkColorKeys[ui].SetColor(kColor2);
                if (pkColorKeys[ui].GetTime() == pPartAge->p3)
                    pkColorKeys[ui].SetColor(kColor3);
            }

            bFound = true;

            if (pPartOpac)
            {
                unsigned int uiLastIndex = 0;
                float fAlpha1 = (pPartOpac->col1.r + pPartOpac->col1.g + 
                                                pPartOpac->col1.b) / 3.0f;
                float fAlpha2 = (pPartOpac->col2.r + pPartOpac->col2.g + 
                                                pPartOpac->col2.b) / 3.0f;
                float fAlpha3 = (pPartOpac->col3.r + pPartOpac->col3.g + 
                                                pPartOpac->col3.b) / 3.0f;

                NiAnimationKey* pkTempKeys = new NiLinFloatKey[1];
                NiLinFloatKey* pkAlphaKeys = (NiLinFloatKey*) pkTempKeys;
                pkAlphaKeys[0].SetTime(pPartOpac->p1);
                pkAlphaKeys[0].SetValue(fAlpha1);
                unsigned int uiNumAlphaKeys = 1;

                NiAnimationKey::InsertFunction pfnLinFloatInsert = 
                    NiFloatKey::GetInsertFunction(NiAnimationKey::LINKEY);
                assert(pfnLinFloatInsert);
                NiAnimationKey::DeleteFunction pfnLinFloatDelete = NiFloatKey::GetDeleteFunction(
                    NiAnimationKey::LINKEY);
                assert(pfnLinFloatDelete);

                pfnLinFloatInsert(pPartOpac->p2, pkTempKeys, uiNumAlphaKeys);
                pfnLinFloatInsert(pPartOpac->p3, pkTempKeys, uiNumAlphaKeys);
                pkAlphaKeys = (NiLinFloatKey*) pkTempKeys;

                for (unsigned int ui = 0; ui < uiNumAlphaKeys; ui++)
                {
                    if (pkAlphaKeys[ui].GetTime() == pPartOpac->p2)
                        pkAlphaKeys[ui].SetValue(fAlpha2);
                    if (pkAlphaKeys[ui].GetTime() == pPartOpac->p3)
                        pkAlphaKeys[ui].SetValue(fAlpha3);
                }

                pfnLinColorInsert(pPartOpac->p1, pkKeys, uiNumKeys);
                pfnLinColorInsert(pPartOpac->p2, pkKeys, uiNumKeys);
                pfnLinColorInsert(pPartOpac->p3, pkKeys, uiNumKeys);

                // Since the insertion functions will likely reassign the pointer to 
                //the array, we have to grab it again
                pkColorKeys = (NiLinColorKey*) pkKeys;
                unsigned int uiLastIdx = 0;
                    
                for (unsigned int uj = 0; uj < uiNumKeys; uj++)
                {
                    float fTime = pkColorKeys[uj].GetTime();
                    float fAlpha = pkAlphaKeys[0].GetValue();
                    if ((fTime >= pkAlphaKeys[0].GetTime()) && 
                        (fTime <= pkAlphaKeys[uiNumAlphaKeys-1].GetTime()))
                    {
                        fAlpha = pkAlphaKeys->GenInterp(fTime, pkAlphaKeys, 
                            NiAnimationKey::LINKEY, uiNumAlphaKeys, uiLastIdx,
                            sizeof(NiLinFloatKey));
                    }
                    else if(fTime > pkAlphaKeys[uiNumAlphaKeys-1].GetTime())
                    {
                        fAlpha = pkAlphaKeys[uiNumAlphaKeys-1].GetValue();
                    }
                    NiColorA kColorA = pkColorKeys[uj].GetColor();
                    kColorA.a = fAlpha;
                    pkColorKeys[uj].SetColor(kColorA);
                }

                pfnLinFloatDelete(pkTempKeys);
            }

            
            pColors = pkColorKeys;
            

        }
        else if (pPartOpac)
        {
            char acString[512];
            sprintf(acString, "Mtl \"%s\" has particle opacity but no particle color.\n"
                "This will not be exported without a particle color map.", 
                pkMaterial->GetName());
            NILOGWARNING(acString);
        }
    }
    else if (pkMaterial->ClassID() == Class_ID(MULTI_CLASS_ID, 0))
    {
        MultiMtl *pMM;
        Mtl *pSub;

        if (iAttrId == -1)
            return;
        
        pMM = (MultiMtl *) pkMaterial;
        pSub = pMM->GetSubMtl(iAttrId);
        GetPSysColorInfo(pSub, -1, pColors, bFound, uiNumKeys);
    }
    else if (pkMaterial->ClassID() == PLATFORM_MATERIAL_CLASS_ID)
    {
        Mtl* pSub = NULL;
        NiMAXPlatformMaterial* pkPlatformMtl = (NiMAXPlatformMaterial*) pkMaterial;

        pSub = 
            pkPlatformMtl->GetDevImagePlatformMtl(NiMAXTextureConverter::GetPlatform());

        GetPSysColorInfo(pSub, iAttrId, pColors, bFound, uiNumKeys);

    }
}
//---------------------------------------------------------------------------

NiTexture::FormatPrefs::PixelLayout 
NiMAXMaterialConverter::ComputePixelLayout(NiMAXTextureConverter converter, 
                                          NiMAXShader::TextureExportSetting setting)
{
    CHECK_MEMORY();

    // This is the global texture export setting
    NiTexture::FormatPrefs::PixelLayout kDefault = converter.GetPixelLayout();
    // We will use this in all cases if the override checkbox has been checked
    if(converter.GetPerTextureOverride())
        return kDefault;

    // Otherwise, we use the assigned setting
    switch(setting)
    {
        case NiMAXShader::NI_IMAGE_DEFAULTS:
            return NiTexture::FormatPrefs::PIX_DEFAULT;
            break;
        case NiMAXShader::NI_HIGH_COLOR: 
            return NiTexture::FormatPrefs::HIGH_COLOR_16;
            break;
        case NiMAXShader::NI_COMPRESSED:
            return NiTexture::FormatPrefs::COMPRESSED;
            break;
        case NiMAXShader::NI_PALETTIZED:
            return NiTexture::FormatPrefs::PALETTIZED_8;
            break;
        default:
            return kDefault;
            break;
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
int NiMAXMaterialConverter::ComputeKValue(unsigned int uiWidth, 
                                          unsigned int uiHeight)
{
    int iSize = max(uiWidth, uiHeight);

    int k = -100;
    if(iSize == 256)
        k = -115;
    else if(iSize == 128)
        k = -130;
    else if(iSize == 64)
        k = -145;
    else if(iSize == 32)
        k = -160;
    else if(iSize == 16)
        k = -175;
    else if(iSize == 8)
        k = -190;

    return k;
}
