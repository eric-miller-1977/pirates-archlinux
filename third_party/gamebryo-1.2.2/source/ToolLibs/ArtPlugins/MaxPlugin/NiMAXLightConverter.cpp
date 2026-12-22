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
#include "NiMAXLightConverter.h"
#include "NiMAXHierConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXTextureConverter.h"

const NiPoint3 NiMAXLightConverter::ms_akDefaultLightDirs[NUM_DEF_LIGHTS] = 
{
    NiPoint3(0.9f,  1.0f, -1.5f),
    NiPoint3(-.9f, -1.0f,  1.5f)
};

bool NiMAXLightConverter::ms_bConvertLights = true;

NiTPointerList<NiMAXLightConverter::LightInfo *> 
NiMAXLightConverter::ms_kLightList;

void* NiMAXLightConverter::ms_pvUserData = NULL;

const char* gpcDefaultLightName = "__MAX_Default_Light";

//---------------------------------------------------------------------------
NiMAXLightConverter::NiMAXLightConverter(TimeValue kAnimStart,
                                         TimeValue kAnimEnd)
{
    m_kAnimStart = kAnimStart;
    m_kAnimEnd = kAnimEnd;
}
    
//---------------------------------------------------------------------------
int NiMAXLightConverter::Convert(Object* pkObj, NiNode* pkCurNode, 
    INode* pkMaxNode, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    LightInfo* pkLightInfo = new LightInfo;

    if (pkLightInfo)
    {
        pkLightInfo->pkObj = pkObj;
        pkLightInfo->pkCurNode = pkCurNode;
        pkLightInfo->pkMaxNode = pkMaxNode;
        pkLightInfo->kScale = *pkParentScale;
        
        ms_kLightList.AddHead(pkLightInfo);
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}


//---------------------------------------------------------------------------
NiTextureEffect *NiMAXLightConverter::CreateNiTextureEffect(
    TimeValue kAnimStart, TimeValue kAnimEnd, GenLight* pkGL,
    LightState &kLState, Texmap *pkTexMap, 
    NiTextureEffect::TextureType eType)
{
    CHECK_MEMORY();

    assert (eType == NiTextureEffect::PROJECTED_LIGHT ||
            eType == NiTextureEffect::PROJECTED_SHADOW ||
            eType == NiTextureEffect::ENVIRONMENT_MAP);

    unsigned int uiFlags;
    NiTexturingProperty::Map* pkMap;
    NiTexture::FormatPrefs kPrefs;
    NiFlipController* pkFlipper;

    NiMAXTextureConverter texture(kAnimStart, kAnimEnd);

    // Atmosphere Shadows On checkbox checked --> use 3-pass mode on PS2
    if (eType != NiTextureEffect::ENVIRONMENT_MAP &&
        NiMAXTextureConverter::GetPlatform() == NiDevImageConverter::PLAYSTATION2 &&
        pkGL->GetAtmosShadows(kAnimStart))
        NiMAXTextureConverter::SetPS23Pass(true);

    unsigned int uiWidth, uiHeight;
    texture.Convert(pkTexMap, pkMap, pkFlipper, kPrefs, uiFlags,uiWidth, uiHeight);

    // reset 3-pass mode
    NiMAXTextureConverter::SetPS23Pass(false);
    
    // flip controller not supported on nitextureeffects
    delete pkFlipper;
    
    NiTextureEffect* pkTE = 0;

    if (pkMap)
    {
        pkTE = new NiTextureEffect;

        NiTexture* pkTexture = pkMap->GetTexture();

        if (NiIsKindOf(NiSourceTexture, pkTexture) && 
            NiMAXTextureConverter::GetPlatform() == NiDevImageConverter::PLAYSTATION2)
        {
            // psx2 only - Image channel scaling value 0-255 (128.5 = 1).
            float fOutputLevel = pkGL->GetIntensity(kAnimStart) * 128.5f;
            if (fOutputLevel < 0.0f)
                fOutputLevel = 0.0f;
            else if (fOutputLevel > 255.0f)
                fOutputLevel = 255.0f;
            NiPixelData* pkPixelData = 
                ((NiSourceTexture*)pkTexture)->GetSourcePixelData();

            if(pkPixelData)
            {
                NiDevImageConverter* pkConverter = 
                    (NiDevImageConverter* ) NiImageConverter::GetImageConverter();

                pkConverter->ScalePixelDataAlpha(pkPixelData, fOutputLevel);
            }
            // end psx2 only            
        }

        pkTE->SetEffectTexture(pkTexture);
        pkTE->SetTextureType(eType);
        pkTE->SetTextureClamp(NiTexturingProperty::CLAMP_S_CLAMP_T);

        if (eType == NiTextureEffect::ENVIRONMENT_MAP)
        {
            pkTE->SetTextureFilter(NiTexturingProperty::FILTER_TRILERP);
            pkTE->SetTextureCoordGen(NiTextureEffect::SPHERE_MAP);
        }
        else if (pkGL->IsDir())
        {
            pkTE->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
            NiMatrix3 kDirMat(NiMatrix3::ZERO);
            float fEntry = 0.5f/kLState.fallsize;
            kDirMat.SetEntry(0,0, fEntry);
            kDirMat.SetEntry(1,1, -fEntry);
            pkTE->SetModelProjectionMatrix(kDirMat);

            NiPoint3 kDirTrans(0.5f, 0.5f, 0.0f);
            pkTE->SetModelProjectionTranslation(kDirTrans);

            pkTE->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);
        }
        else if (pkGL->IsSpot())
        {
            pkTE->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
            // use fallsize as angle of projection
            float fEntry = 0.5f/(float)tan((NI_PI/360.0f)*kLState.fallsize);

            NiMatrix3 kSpotMat;
            kSpotMat.SetCol( 0, -fEntry, 0.0f, 0.0f);
            kSpotMat.SetCol( 1, 0.0f, fEntry, 0.0f);
            kSpotMat.SetCol( 2, 0.5f, 0.5f, 1.0f);

            pkTE->SetModelProjectionMatrix(kSpotMat);

            pkTE->SetModelProjectionTranslation(NiPoint3::ZERO);
            pkTE->SetTextureCoordGen(NiTextureEffect::WORLD_PERSPECTIVE);
        }
        else // omni projection not supported
        {
            assert(0);
            delete pkTE;
            pkTE = 0;
        }
        // delete Map, it was only needed to hold the texture from the converter
        delete pkMap;
    }
    CHECK_MEMORY();
    return pkTE;

}

//---------------------------------------------------------------------------
int NiMAXLightConverter::ReallyConvert(Object* pkObj, NiNode* pkCurNode, 
    INode* pkMaxNode, Interface* pkIntf, TimeValue kAnimStart,
    TimeValue kAnimEnd, NiNode* pkRoot, ScaleInfo* pkParentScale)
{
    CHECK_MEMORY();
    LightState kLState;

    if (!ms_bConvertLights)
        return(W3D_STAT_OK);

    NiDynamicEffect* pkDynEffect = NULL;

    // first extract all the light information
    GenLight* pkGL = (GenLight *) pkObj;

    pkGL->EvalLightState(kAnimStart, Interval(0,0), &kLState);

    // see if this should be converted to a dynamic texture effect

    Texmap* pkLightMap = pkGL->GetProjMap();
    Texmap* pkShadowMap = pkGL->GetShadowProjMap();

    if (pkLightMap && kLState.type != OMNI_LIGHT)
    {
        // create an nitextureeffect
        pkDynEffect = CreateNiTextureEffect(kAnimStart, kAnimEnd, pkGL, kLState,
            pkLightMap, NiTextureEffect::PROJECTED_LIGHT);
    }
    // if there are both light and shadow maps on the same light,
    // just do lightmap
    else if (pkShadowMap)
    {
        if (pkGL->GetLightAffectsShadow())
        {
            // environment map
            pkDynEffect = CreateNiTextureEffect(kAnimStart, kAnimEnd, pkGL, kLState,
                                    pkShadowMap, NiTextureEffect::ENVIRONMENT_MAP);
        }
        else if (kLState.type != OMNI_LIGHT)
        {
            // shadow map
            pkDynEffect = CreateNiTextureEffect(kAnimStart, kAnimEnd, pkGL, kLState,
                                    pkShadowMap, NiTextureEffect::PROJECTED_SHADOW);
        }
    }
    else
    {
        // build a NI light
        switch (kLState.type)
        {
        case OMNI_LIGHT:
            pkDynEffect = new NiPointLight;
            break;
        case FSPOT_LIGHT:
        case TSPOT_LIGHT:
            pkDynEffect = new NiSpotLight;
            break;
        case DIR_LIGHT:
            pkDynEffect = new NiDirectionalLight;
            break;
        default:
            break;
        }

        if (pkDynEffect == NULL)
            return(W3D_STAT_NO_MEMORY);


        NiColor kLightAmb;
        kLightAmb.r = kLightAmb.g = kLightAmb.b = 0.0f;
        NiLight* pkLight = (NiLight *)pkDynEffect;
        pkLight->SetAmbientColor(kLightAmb);
    
        NiColor kLightCol;
        kLightCol.r = kLState.color.r;
        kLightCol.g = kLState.color.g;
        kLightCol.b = kLState.color.b;
        pkLight->SetDiffuseColor(kLightCol);
        pkLight->SetSpecularColor(kLightCol);
    
        float fIntens = kLState.intens;
        pkLight->SetDimmer(fIntens);

        NiPointLight* pkPointLight = NiDynamicCast(NiPointLight, pkDynEffect);
        if(pkPointLight)
        {
            int iDecayType = pkGL->GetDecayType();

            // attenuation
            if (iDecayType == 0)  // constant "none"
            {
                pkPointLight->SetConstantAttenuation(1.0f);
                pkPointLight->SetLinearAttenuation(0.0f);
                pkPointLight->SetQuadraticAttenuation(0.0f);
            }
            else if (iDecayType == 1) // linear "inverse"
            {
                pkPointLight->SetConstantAttenuation(0.0f);
                pkPointLight->SetLinearAttenuation(4.0f/kLState.attenEnd);
                pkPointLight->SetQuadraticAttenuation(0.0f);
            }
            else // quadratic "inverse square"
            {
                pkPointLight->SetConstantAttenuation(0.0f);
                pkPointLight->SetLinearAttenuation(0.0f);
                pkPointLight->SetQuadraticAttenuation(
                    16.0f/(kLState.attenEnd*kLState.attenEnd));
            }

            NiSpotLight* pkSpotLight = NiDynamicCast(NiSpotLight, pkPointLight);
            // NiSpotLight is derived from NiPointLight
            if(pkSpotLight)
            {
                float fHotAngle = kLState.hotsize;
                float fFallAngle = kLState.fallsize;
            
                pkSpotLight->SetSpotAngle(fFallAngle/2.0f);
            }
        }

        // Must rotate the model direction <0,0,-1>
        NiMatrix3 kExtraRot(NiMatrix3::ZERO);

        kExtraRot.SetEntry(2,0,-1.0f);
        kExtraRot.SetEntry(0,1,1.0f);
        kExtraRot.SetEntry(1,2,-1.0f);

        pkDynEffect->SetRotate(kExtraRot);

    }

    if (pkDynEffect == NULL)
        return(W3D_STAT_NO_MEMORY);

    bool bLightOn = true;
    if (!kLState.on)
        bLightOn = false;
    pkDynEffect->SetSwitch(bLightOn);

    int iNumEntries = pkGL->GetExclusionList().Count();
    if (iNumEntries == 0) 
    {
        // attach scene to pkDynEffect for scope
        pkDynEffect->AttachAffectedNode(pkRoot);
    }
    else
    {
        bool bIncludeList = pkGL->GetExclusionList().TestFlag(NT_INCLUDE) ? true : false;
        if (!bIncludeList)
            pkDynEffect->AttachAffectedNode(pkRoot);
    
        int i;

        for (i = 0; i < iNumEntries; i++)
        {
            INode* pLitNode;
#if MAX_RELEASE < 4000
            TCHAR** ppIncStr = pkGL->GetExclusionList().Addr(i);
            pLitNode = pkIntf->GetINodeByName(*ppIncStr);
#else
            pLitNode = (*pkGL->GetExclList())[i];
#endif

            if (!pLitNode)
                continue;

            NiNode* pkRetNode = NiMAXHierConverter::Lookup(pLitNode, NULL);
            if (pkRetNode)
            {
                /*
                 * We have already built this node - so just refer to it
                 */
                if (bIncludeList)
                {
                    pkDynEffect->AttachAffectedNode(pkRetNode);
                }
                else
                {
                    pkDynEffect->AttachUnaffectedNode(pkRetNode);
                }
                continue;
            }
        }
    }

    Control *pkCont;

    pkCont = pkGL->GetColorControl();
    NiLight* pkLight = NiDynamicCast(NiLight, pkDynEffect);

    if (pkCont && pkLight)
    {
        NiMAXAnimationConverter anim(kAnimStart, kAnimEnd);
    
        NiInterpolatorPtr spInterp = anim.ConvertPoint3Anim(pkCont);

        if (spInterp)
        {
            NiKeyBasedInterpolator* pkKeyInterp = NiDynamicCast(NiKeyBasedInterpolator,
                spInterp);

            if (pkKeyInterp && pkKeyInterp->GetKeyCount(0) != 0)
            {
                NiLightColorController *pkColorControl;
                pkColorControl = new NiLightColorController;
                pkKeyInterp->FillDerivedValues(0);
                pkColorControl->SetInterpolator(spInterp);
                pkColorControl->ResetTimeExtrema();
                pkColorControl->SetTarget(pkLight);
            
                NiMAXAnimationConverter::SetORT(pkCont, pkColorControl);
            
                if (NiMAXConverter::GetUseAppTime())
                    pkColorControl->SetAnimType(NiTimeController::APP_TIME);
                else
                    pkColorControl->SetAnimType(NiTimeController::APP_INIT);
            }
        }
    }

    pkCurNode->AttachChild(pkDynEffect);
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
int NiMAXLightConverter::ConvertAmbientLight(Interface* pkIntf, 
    NiNode* pkRoot)
{
    CHECK_MEMORY();
    if (!ms_bConvertLights)
        return(W3D_STAT_OK);

    NiColor kLightCol;
    NiLight* pkLight;
    Interval kTmpValid = FOREVER;
    NiLightColorController *pkColorControl = NULL;

    Point3 kAmbCol = pkIntf->GetAmbient(m_kAnimStart, kTmpValid);

    pkLight = new NiAmbientLight;
    if (pkLight == NULL)
        return(W3D_STAT_NO_MEMORY);

    kLightCol.r = kAmbCol.x;
    kLightCol.g = kAmbCol.y;
    kLightCol.b = kAmbCol.z;
    pkLight->SetAmbientColor(kLightCol);

    pkLight->SetDiffuseColor(NiColor(0.0f, 0.0f, 0.0f));
    pkLight->SetSpecularColor(NiColor(0.0f, 0.0f, 0.0f));
    pkLight->SetDimmer(1.0);
    pkLight->SetSwitch(true);

    // attach scene to pkLight for scope
    pkLight->AttachAffectedNode(pkRoot);

    pkRoot->AttachChild(pkLight);

    Control* pkCont = pkIntf->GetAmbientController();
    if (pkCont)
    {
        NiMAXAnimationConverter anim(m_kAnimStart, m_kAnimEnd);
        
        NiInterpolatorPtr spInterp = anim.ConvertPoint3Anim(pkCont);

        if (spInterp)
        {
            NiKeyBasedInterpolator* pkKeyInterp = NiDynamicCast(NiKeyBasedInterpolator,
                spInterp);

            if (pkKeyInterp && pkKeyInterp->GetKeyCount(0) != 0)
            {            
                pkColorControl = new NiLightColorController;

                pkKeyInterp->FillDerivedValues(0);
                pkColorControl->SetInterpolator(spInterp);
                pkColorControl->ResetTimeExtrema();
                pkColorControl->SetTarget(pkLight);
                pkColorControl->SetAmbient(true);

                NiMAXAnimationConverter::SetORT(pkCont, pkColorControl);

                if (NiMAXConverter::GetUseAppTime())
                    pkColorControl->SetAnimType(NiTimeController::APP_TIME);
                else
                    pkColorControl->SetAnimType(NiTimeController::APP_INIT);
            }
        }
    }

    // if ambient light is black and non-animated
    if (!pkColorControl && 
        kLightCol.r == 0.0f && kLightCol.g == 0.0f && kLightCol.b == 0.0f)
    {
        // just delete it
        pkLight->DetachAllAffectedNodes();
        pkLight->GetParent()->DetachChild(pkLight);
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
int NiMAXLightConverter::ConvertDefaultLights(NiNode* pkRoot)
{
    CHECK_MEMORY();
    NiLight* pkLight;
    int i;

    if (!ms_bConvertLights)
        return(W3D_STAT_OK);

    for (i = 0; i < NUM_DEF_LIGHTS; i++)
    {
        // build the default lights
        pkLight = new NiDirectionalLight;
        if (pkLight == NULL)
            return(W3D_STAT_NO_MEMORY);

        // Create matrix to rotate <1,0,0> to default light dir
        NiPoint3 kXVec = ms_akDefaultLightDirs[i];
        kXVec.Unitize();
        NiPoint3 kYVec = kXVec.Perpendicular();
        NiPoint3 kZVec = kXVec.UnitCross(kYVec);
        NiMatrix3 kExtraRot(kXVec,kYVec,kZVec);
        
        pkLight->SetRotate(kExtraRot);

        pkLight->SetAmbientColor(NiColor(0.0f, 0.0f, 0.0f));
        pkLight->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
        pkLight->SetSpecularColor(NiColor(1.0f, 1.0f, 1.0f));
        pkLight->SetDimmer(1.0f);
        pkLight->SetSwitch(true);
        
        // attach scene to pkLight for scope
        pkLight->AttachAffectedNode(pkRoot);
        
        pkRoot->AttachChild(pkLight);

        // name the light for nioptimize
        pkLight->SetName(gpcDefaultLightName);
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
int NiMAXLightConverter::Finish(Interface* pkIntf, NiNode* pkRoot)
{
    CHECK_MEMORY();
    int iStatus;

    if (ms_kLightList.IsEmpty())
    {
        iStatus = ConvertDefaultLights(pkRoot); // m_spScene
        return(iStatus);
    }
    else
    {
        NiTPointerList<LightInfo *>* pkList = &ms_kLightList;

        NiTListIterator kIter = pkList->GetHeadPos();
        while (kIter)
        {
            LightInfo* pkLightInfo = pkList->GetNext(kIter);
            
            ReallyConvert(pkLightInfo->pkObj, pkLightInfo->pkCurNode,
                          pkLightInfo->pkMaxNode, pkIntf, m_kAnimStart,
                          m_kAnimEnd,
                          pkRoot, &pkLightInfo->kScale);
            
        }
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
void NiMAXLightConverter::Init()
{
    assert(ms_kLightList.IsEmpty());
    assert(ms_bConvertLights);
}
//---------------------------------------------------------------------------
void NiMAXLightConverter::Shutdown()
{ 
    NiTPointerList<LightInfo *>* pkList;

    ms_bConvertLights = true;

    pkList = &ms_kLightList;
    NiTListIterator kIter = pkList->GetHeadPos();
    while (kIter)
    {
        delete pkList->RemovePos(kIter);
    }
    
    ms_kLightList.RemoveAll();
}
//---------------------------------------------------------------------------


