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
#include "NiMAXAnimationConverter.h"
#include "NiMAXUV.h"


//---------------------------------------------------------------------------
NiMAXUV::NiMAXUV() : m_kChannels(1,5) 
{
    m_kAnimStart = 0;
    m_bUseVCForUV = false;
}
//---------------------------------------------------------------------------
NiMAXUV::NiMAXUV(TimeValue kAnimStart) : m_kChannels(1,5)
{
    m_kAnimStart = kAnimStart;
    m_bUseVCForUV = false;
    m_iAttrId = -1;
}
//---------------------------------------------------------------------------
NiMAXUV::Channel::Channel()
{
    CHECK_MEMORY();
    m_ausOrder[0] = 0;
    m_ausOrder[1] = 1;

    m_kUVCropOffset.x = 0.0f;
    m_kUVCropOffset.x = 0.0f;
    m_kUVCropDimensions.x = 1.0f;
    m_kUVCropDimensions.y = 1.0f;

    m_sMAXtoNIchannel = -1;
    m_iMaxChannel = -1;
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
NiMAXUV::Channel::Channel(Texmap* pkTm, UVGen* pkUVGen, TimeValue kAnimStart, 
    int iAttrId, int iMaxChannel)
{
    CHECK_MEMORY();
    int iAxis = pkUVGen->GetAxis();
    StdUVGen* pkStdUVGen = NULL;
    if (pkUVGen && pkUVGen->IsStdUVGen())
        pkStdUVGen = (StdUVGen*) pkUVGen;

    if (iAxis == AXIS_UV)
    {
        m_ausOrder[0] = 0;
        m_ausOrder[1] = 1;
    }
    else if (iAxis == AXIS_VW)
    {
        m_ausOrder[0] = 1;
        m_ausOrder[1] = 2;
    }
    else // (iAxis == AXIS_WU)
    {
        m_ausOrder[0] = 2;
        m_ausOrder[1] = 0;
    }
    
    TexmapInfo* pkTmInfo = new TexmapInfo;

    if (pkStdUVGen)
    {
        pkTmInfo->m_kUVOffset.x = pkStdUVGen->GetUOffs(kAnimStart);
        pkTmInfo->m_kUVOffset.y = pkStdUVGen->GetVOffs(kAnimStart);
        pkTmInfo->m_kUVScale.x = pkStdUVGen->GetUScl(kAnimStart);
        pkTmInfo->m_kUVScale.y = pkStdUVGen->GetVScl(kAnimStart);
    }
    else
    {
        pkTmInfo->m_kUVOffset.x = 0.0f;
        pkTmInfo->m_kUVOffset.y = 0.0f;
        pkTmInfo->m_kUVScale.x = 1.0f;
        pkTmInfo->m_kUVScale.y = 1.0f;
    }
    
    pkTmInfo->m_fWAngle = 0.0f;
    pkTmInfo->m_pkTexmap = pkTm;
    
    m_kUVCropOffset.x = 0.0f;
    m_kUVCropOffset.y = 0.0f;
    m_kUVCropDimensions.x = 1.0f;
    m_kUVCropDimensions.y = 1.0f;
    
    if (pkStdUVGen)
    {
        pkTmInfo->GenerateTextureTransformControllers(pkStdUVGen);
    }
    else
    {
        for (unsigned int ui = 0; ui < MAX_TEX_TRANSFORM_TYPE; ui++)
            pkTmInfo->m_spControllers[ui] = NULL;
    }
    
    m_kTexmaps.Add(pkTmInfo);

    // This is filled in later by the geometry converter.
    m_sMAXtoNIchannel = -1;

    m_iAttrId = iAttrId; // multi/sub-object id

    m_iMaxChannel = iMaxChannel;
}

//---------------------------------------------------------------------------
NiMAXUV::Channel::Channel(Texmap* pkTm, UVGen* pkUVGen, IParamBlock2 * pBlock, 
                          TimeValue kAnimStart, int iAttrId, int iMaxChannel)
{
    int iAxis = AXIS_UV;
    StdUVGen* pkStdUVGen = NULL;

    if (pkUVGen)
    {
        iAxis = pkUVGen->GetAxis();
        if (pkUVGen->IsStdUVGen())
            pkStdUVGen = (StdUVGen*) pkUVGen;
    }

    if (iAxis == AXIS_UV)
    {
        m_ausOrder[0] = 0;
        m_ausOrder[1] = 1;
    }
    else if (iAxis == AXIS_VW)
    {
        m_ausOrder[0] = 1;
        m_ausOrder[1] = 2;
    }
    else // (iAxis == AXIS_WU)
    {
        m_ausOrder[0] = 2;
        m_ausOrder[1] = 0;
    }
        
    TexmapInfo* pkTmInfo = new TexmapInfo;
    if (pkStdUVGen)
    {
        pkTmInfo->m_kUVOffset.x = pkStdUVGen->GetUOffs(kAnimStart);
        pkTmInfo->m_kUVOffset.y = pkStdUVGen->GetVOffs(kAnimStart);
        pkTmInfo->m_kUVScale.x = pkStdUVGen->GetUScl(kAnimStart);
        pkTmInfo->m_kUVScale.y = pkStdUVGen->GetVScl(kAnimStart);
    }
    else
    {
        pkTmInfo->m_kUVOffset.x = 0.0f;
        pkTmInfo->m_kUVOffset.y = 0.0f;
        pkTmInfo->m_kUVScale.x = 1.0f;
        pkTmInfo->m_kUVScale.y = 1.0f;
    }
    pkTmInfo->m_fWAngle = 0.0f;
    pkTmInfo->m_pkTexmap = pkTm;
    
    m_kUVCropOffset.x = 0.0f;
    m_kUVCropOffset.y = 0.0f;
    m_kUVCropDimensions.x = 1.0f;
    m_kUVCropDimensions.y = 1.0f;
    
    m_kTexmaps.Add(pkTmInfo);

    // These enumerated values are taken directly from the bmtex.cpp from the Max SDK and are what is
    // needed to communicate with the current clipping values.
    enum
    {
        bmtex_clipu,
        bmtex_clipv,
        bmtex_clipw,
        bmtex_cliph, 
        bmtex_jitter,
        bmtex_usejitter,
        bmtex_apply,
        bmtex_crop_place, 
    };

    if (pkUVGen != NULL)
    {
        Interval    valid;
        BOOL        bApply;
        if (pBlock)
        {
            pBlock->GetValue( bmtex_apply, 0, bApply, valid );

            if ( bApply )
            {
                pBlock->GetValue( bmtex_clipu, 0, m_kUVCropOffset.x, valid );
                pBlock->GetValue( bmtex_clipv, 0, m_kUVCropOffset.y, valid );
                pBlock->GetValue( bmtex_clipw, 0, m_kUVCropDimensions.x, valid );
                pBlock->GetValue( bmtex_cliph, 0, m_kUVCropDimensions.y, valid );
            }
        }

        if (pkStdUVGen)
            pkTmInfo->m_fWAngle = pkStdUVGen->GetWAng( 0 );
        

    }

    if (pkStdUVGen)
    {
        pkTmInfo->GenerateTextureTransformControllers(pkStdUVGen);
    }
    else
    {
        for (unsigned int ui = 0; ui < MAX_TEX_TRANSFORM_TYPE; ui++)
            pkTmInfo->m_spControllers[ui] = NULL;
    }
    
    // This is filled in later by the geometry converter.
    m_sMAXtoNIchannel = -1;

    m_iAttrId = iAttrId; // multi/sub-object id

    m_iMaxChannel = iMaxChannel;
}

//---------------------------------------------------------------------------
void NiMAXUV::Convert(Texmap* pkTm)
{
    if (pkTm/* && pkTm->ClassID() == Class_ID(BMTEX_CLASS_ID, 0)*/)
    {
        //BitmapTex       * pkBm = (BitmapTex*)pkTm;   
        IParamBlock2    * pBlock = pkTm->GetParamBlock( 0 );
        UVGen           * pkUVGen = pkTm->GetTheUVGen();
        StdUVGen        * pkStdUVGen = NULL;
        if (pkUVGen && pkUVGen->IsStdUVGen())
            pkStdUVGen = (StdUVGen*) pkUVGen;

        int iSource = pkTm->GetUVWSource();

        if (pkUVGen == NULL)
        {
            return;
        }
        else if (iSource == UVWSRC_EXPLICIT)
        {
            iSource = pkTm->GetMapChannel();
            assert(iSource != 0);
        }
        else if (iSource == UVWSRC_EXPLICIT2)
        {
            // MAX code for "use vertex colors"
            iSource = 0;
            m_bUseVCForUV = true;
        }
        else
        {
            // nothing really good to do if they use one of the 
            // other uv channels
            return;
        }

        NiMAXUV::ChannelPtr spChannel = new NiMAXUV::Channel(pkTm, pkUVGen, 
            pBlock, m_kAnimStart, m_iAttrId, iSource);

        int iChannelID = GetEquivalentChannelIndex(spChannel);
        if(iChannelID > -1)
        {
            NiMAXUV::ChannelPtr spOldChannel = m_kChannels.GetAt(iChannelID);
            spOldChannel->MergeChannelInfo(spChannel);
        }
        else
        {
            m_kChannels.Add(spChannel);
        }
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXUV::Channel::TexmapInfo::GenerateTextureTransformControllers(StdUVGen* pkUVGen)
{
    CHECK_MEMORY();
    assert (pkUVGen->NumSubs() >= 1);
    Animatable* pkSubAnim = pkUVGen->SubAnim(0);
    assert (pkSubAnim->SuperClassID() == PARAMETER_BLOCK_CLASS_ID);

    IParamBlock* pkPB = (IParamBlock*) pkSubAnim;

/*
  "Coordinates" Parameters 
    0  U Offset
    1  V Offset
    2  U Tiling
    3  V Tiling
    4  U Angle
    5  V Angle
    6  W Angle
    7  Blur
    8  Noise Amount
    9  Noise Size
    10 Noise Levels
    11 Phase
    12 Blur Offset
*/

    for (unsigned int ui = 0; ui < MAX_TEX_TRANSFORM_TYPE; ui++)
        m_spControllers[ui] = NULL;

/*    c=AnimatableName(map, "U Offset");
    c=AnimatableName(map, "V Offset");
    c=AnimatableName(map, "U Tiling");
    c=AnimatableName(map, "V Tiling");
    c=AnimatableName(map, "W Angle");
    */
    

    for (int j = 0; j < 12; j++)
    {
        Control* pkCont = pkPB->GetController(j);
        if (pkCont)
        {
            NiMAXAnimationConverter anim(0, 0);
            NiInterpolator* pkInterp = NULL;

            /*
            enum TransformMember {
                TT_TRANSLATE_U = 0,
                TT_TRANSLATE_V,
                TT_ROTATE,
                TT_SCALE_U,
                TT_SCALE_V
            };
            */
            unsigned int uiIndex = MAX_TEX_TRANSFORM_TYPE;
            switch (j)
            {
                case 0:
                    pkInterp = anim.ConvertFloatAnim(pkCont);
                    if (pkInterp)
                    {
                        uiIndex = (unsigned int) NiTextureTransformController::TT_TRANSLATE_U;
                        m_spControllers[uiIndex] = new NiTextureTransformController;
                        m_spControllers[uiIndex]->SetAffectedMember(
                            (NiTextureTransformController::TransformMember)uiIndex);
                
                        m_spControllers[uiIndex]->SetInterpolator(pkInterp);
                        m_spControllers[uiIndex]->ResetTimeExtrema();
                    }
                    break;
                case 1:
                    pkInterp = anim.ConvertFloatAnim(pkCont);
                    if (pkInterp)
                    {
                        uiIndex = (unsigned int) NiTextureTransformController::TT_TRANSLATE_V;
                        m_spControllers[uiIndex] = new NiTextureTransformController;
                        m_spControllers[uiIndex]->SetAffectedMember(
                            (NiTextureTransformController::TransformMember)uiIndex);
                
                        m_spControllers[uiIndex]->SetInterpolator(pkInterp);
                        m_spControllers[uiIndex]->ResetTimeExtrema();
                    }
                    break;
                case 2:
                    pkInterp = anim.ConvertFloatAnim(pkCont);
                    if (pkInterp)
                    {
                        uiIndex = (unsigned int) NiTextureTransformController::TT_SCALE_U;
                        m_spControllers[uiIndex] = new NiTextureTransformController;
                        m_spControllers[uiIndex]->SetAffectedMember(
                            (NiTextureTransformController::TransformMember)uiIndex);
                
                        m_spControllers[uiIndex]->SetInterpolator(pkInterp);
                        m_spControllers[uiIndex]->ResetTimeExtrema();
                    }
                    break;
                case 3:
                    pkInterp = anim.ConvertFloatAnim(pkCont);
                    if (pkInterp)
                    {
                        uiIndex = (unsigned int) NiTextureTransformController::TT_SCALE_V;
                        m_spControllers[uiIndex] = new NiTextureTransformController;
                        m_spControllers[uiIndex]->SetAffectedMember(
                            (NiTextureTransformController::TransformMember)uiIndex);
                
                        m_spControllers[uiIndex]->SetInterpolator(pkInterp);
                        m_spControllers[uiIndex]->ResetTimeExtrema();
                    }
                    break;

                /*case 4:
                case 5:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                    anim.ConvertFloatAnim(pkCont, &uiNumKeys, &pkKeys, &eType);
                    if (uiNumKeys > 1)
                    {
                        NiOutputDebugString("Found Keys\n");
                    }
                    break;*/
                case 6:
                    pkInterp = anim.ConvertFloatAnim(pkCont);
                    if (pkInterp)
                    {
                        uiIndex = (unsigned int) NiTextureTransformController::TT_ROTATE;
                        m_spControllers[uiIndex] = new NiTextureTransformController;
                        m_spControllers[uiIndex]->SetAffectedMember(
                            (NiTextureTransformController::TransformMember)uiIndex);
                
                        m_spControllers[uiIndex]->SetInterpolator(pkInterp);
                        m_spControllers[uiIndex]->ResetTimeExtrema();
                    }
                    break;
            }
            

            if (pkCont)
            {
                // if any of the tracks are not clamped, set the cycle type 
                // to that type (ie, loop or reverse).
                NiTimeController::CycleType eCycleType = 
                    NiMAXAnimationConverter::SetORT(pkCont, NULL);
        
                if (uiIndex != MAX_TEX_TRANSFORM_TYPE && 
                    m_spControllers[uiIndex] != NULL)
                {
                    if (eCycleType != NiTimeController::CLAMP)
                        m_spControllers[uiIndex]->SetCycleType(eCycleType);
                
                    if (NiMAXConverter::GetUseAppTime())
                        m_spControllers[uiIndex]->SetAnimType(NiTimeController::APP_TIME);
                    else
                        m_spControllers[uiIndex]->SetAnimType(NiTimeController::APP_INIT);
                }
            }
        }
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXUV::AssignTextureTransformControllers(
                                 NiTArray<NiTextureTransformControllerPtr>& kTTCont,
                                 NiTexturingProperty* pkProperty, 
                                 NiTexturingProperty::Map* pkMap)
{
    if (!pkProperty)
        return;

    if (!pkMap)
        return;

    for (unsigned int ui = 0; ui < kTTCont.GetSize(); ui++)
    {
        NiTextureTransformController* pkController = kTTCont.GetAt(ui);
        if (pkController)
        {
            pkController->SetTarget(pkProperty);
            pkController->SetMap(pkMap);
        }
    }
    
}
//---------------------------------------------------------------------------
short NiMAXUV::GetMAXChannel(unsigned int uiTexmapId)
{
    CHECK_MEMORY();
    int uiSize = m_kChannels.GetEffectiveSize();
    for(int i = 0; i < uiSize; i++)
    {
        NiMAXUV::Channel* pkChannel = m_kChannels.GetAt(i);
        if (pkChannel->m_iAttrId == m_iAttrId)
        {
            int uiTexmapArraySize = pkChannel->m_kTexmaps.GetSize();
            for(int j = 0; j < uiTexmapArraySize; j++)
            {
                Channel::TexmapInfo* pkInfo = pkChannel->m_kTexmaps.GetAt(j);
                if (pkInfo &&  uiTexmapId == (unsigned int)(pkInfo->m_pkTexmap))
                {
                    return i;
                }
            }
        }
    }
    CHECK_MEMORY();
    return -1;
}

//---------------------------------------------------------------------------
int NiMAXUV::GetEquivalentChannelIndex(NiMAXUV::Channel* pOther)
{
    CHECK_MEMORY();
    int uiSize = m_kChannels.GetEffectiveSize();
    for(int i = 0; i < uiSize; i++)
    {
        if(pOther->CanShareChannelInfo(m_kChannels.GetAt(i)))
        {
            return i;
        }
    }
    CHECK_MEMORY();
    return -1;
}
//---------------------------------------------------------------------------
short NiMAXUV::GetMAXtoNI(unsigned int uiMAXChannel)
{
    CHECK_MEMORY();
    int uiSize = m_kChannels.GetEffectiveSize();
    for(int i = 0; i < uiSize; i++)
    {
        NiMAXUV::Channel* pkChannel = m_kChannels.GetAt(i);
        if (pkChannel->m_iAttrId == m_iAttrId)
        {
            int uiTexmapArraySize = pkChannel->m_kTexmaps.GetSize();
            for(int j = 0; j < uiTexmapArraySize; j++)
            {
                Channel::TexmapInfo* pkInfo = pkChannel->m_kTexmaps.GetAt(j);
                if (pkInfo && uiMAXChannel == (unsigned int)(pkInfo->m_pkTexmap))
                {
                    CHECK_MEMORY();
                    return pkChannel->m_sMAXtoNIchannel;
                }
            }
        }
    }
    CHECK_MEMORY();
    return -1;
}
//---------------------------------------------------------------------------
NiTextureTransform* 
NiMAXUV::CreateTextureTransform(unsigned int uiMAXChannel, Texmap* pkTexmap)
{
    NiPoint2 kScale = GetTiling(uiMAXChannel, pkTexmap);
    NiPoint2 kTranslate = GetOffset(uiMAXChannel, pkTexmap);
    float fWAngle = GetWAngle(uiMAXChannel, pkTexmap);

    if (!HasIdentityTransforms(uiMAXChannel, pkTexmap))
    {
        NiTextureTransform* pTransform = new NiTextureTransform;
        pTransform->SetTransformMethod(NiTextureTransform::MAX_TRANSFORM);
        pTransform->SetScale(kScale);
        pTransform->SetTranslate(kTranslate);
        pTransform->SetRotate(fWAngle);
        NiPoint2 kCenter = GetCropOffset(uiMAXChannel) + 
            0.5f*(GetCropDimensions(uiMAXChannel));
        pTransform->SetCenter(kCenter);
        return pTransform;
    }
    else
    {
        return NULL;
    }

}
//---------------------------------------------------------------------------
bool NiMAXUV::HasAnimatedTransforms(unsigned int uiMAXChannel, Texmap* pkTexmap)
{
    Channel* pkChannel = m_kChannels.GetAt(uiMAXChannel);
    if (pkChannel == NULL)
        return false;

    Channel::TexmapInfo* pkInfo = pkChannel->GetTexmapInfo(pkTexmap);
    //assert(pkInfo);
    if (!pkInfo)
        return false;

    for (unsigned int ui = 0; ui < MAX_TEX_TRANSFORM_TYPE; ui++)
    {
        if (pkInfo->m_spControllers[ui] != NULL)
            return true;
    }
    return false;

}

//---------------------------------------------------------------------------
bool NiMAXUV::HasIdentityTransforms(unsigned int uiMAXChannel, Texmap* pkTexmap)
{
    NiPoint2 kScale = GetTiling(uiMAXChannel, pkTexmap);
    NiPoint2 kTranslate = GetOffset(uiMAXChannel, pkTexmap);
    float fWAngle = GetWAngle(uiMAXChannel, pkTexmap);

    // We disregard the Cropping offset and dimensions here as 
    // they are only necessary if we have scale, rotation, or translation

    if (HasAnimatedTransforms(uiMAXChannel, pkTexmap))
        return false;

    if (kScale.x != 1.0f || kScale.y != 1.0f || kTranslate.x != 0.0f 
        || kTranslate.y != 0.0f || fWAngle != 0.0f)
    {
        return false;
    }
    else
    {
        return true;
    }
}

//---------------------------------------------------------------------------
void NiMAXUV::AssignMapChannel(
    NiTexturingProperty::Map*& pkMap, NiFlipController*& pkFlipper,
    NiTArray<NiTextureTransformControllerPtr>& kTTCont, bool bAutoDelete)
{
    CHECK_MEMORY();

    if (pkMap == NULL)
        return;

    NiTexture* pkTexture = pkMap->GetTexture();
    if (pkTexture == NULL)
        return;

    if (NiIsKindOf(NiSourceCubeMap, pkTexture))
        return;

    // delete map if it is assigned to an undefined map channel
    if (GetMAXtoNI(pkMap->GetTextureIndex()) == -1 && bAutoDelete)
    {
        if (NiIsKindOf(NiSourceTexture, pkTexture))
        {
            char acString[1024];
            sprintf(acString, "Deleting texture, \"%s\", map due "
                "to invalid UV channel assignment.\n", 
                ((NiSourceTexture*)pkTexture)->GetFilename());
            NILOGWARNING(acString);
        }

        delete pkMap;
        pkMap = 0;
        delete pkFlipper;
        pkFlipper = 0;
    
    }
    else
    {
        unsigned int uiTexmapPointer = pkMap->GetTextureIndex();          
        unsigned int uiMAXIndex = GetMAXtoNI(uiTexmapPointer);
        if (GetMAXtoNI(uiTexmapPointer) == -1)
            uiMAXIndex = 0;
        unsigned int uiChannelIdx = GetMAXChannel(uiTexmapPointer);

        pkMap->SetTextureIndex(uiMAXIndex);
        NiTextureTransform* pkTransform = 
            CreateTextureTransform(uiChannelIdx, (Texmap*)uiTexmapPointer);

        GetTextureTransformControllers(uiChannelIdx, (Texmap*)uiTexmapPointer,
            kTTCont);

        if (pkTransform)
            pkMap->SetTextureTransform(pkTransform);

        
        
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXUV::GetTextureTransformControllers(unsigned int uiMAXChannel, 
        Texmap* pkTexmap, NiTArray<NiTextureTransformControllerPtr>& kTTControllers)
{
    Channel* pkChannel = m_kChannels.GetAt(uiMAXChannel);
    if (pkChannel == NULL)
        return;

    Channel::TexmapInfo* pkInfo = pkChannel->GetTexmapInfo(pkTexmap);
    //assert(pkInfo);
    if (!pkInfo)
        return;

    for (unsigned int ui = 0; ui < MAX_TEX_TRANSFORM_TYPE; ui++)
    {
        if (pkInfo->m_spControllers[ui] != NULL)
        {
            kTTControllers.Add(pkInfo->m_spControllers[ui]);
        }
    }
}

//---------------------------------------------------------------------------
NiMAXUV::Channel::TexmapInfo* NiMAXUV::Channel::GetTexmapInfo(Texmap* pkMap)
{
    for (unsigned int ui = 0; ui < m_kTexmaps.GetSize(); ui++)
    {
        Channel::TexmapInfo* pkInfo = m_kTexmaps.GetAt(ui);
        if (pkInfo != NULL && pkInfo->m_pkTexmap == pkMap)
            return pkInfo;
    }
    return NULL;
}
//---------------------------------------------------------------------------
bool NiMAXUV::Channel::MergeChannelInfo(Channel* pOther)
{
    if (!pOther)
        return false;

    for (unsigned int ui = 0; ui < pOther->m_kTexmaps.GetSize();ui++)
    {
        m_kTexmaps.Add(pOther->m_kTexmaps.GetAt(ui));
    }

    return true;
}
//---------------------------------------------------------------------------
void NiMAXUV::BakeTransformsIntoGeometry(NiGeometry* pkGeom, 
                                         NiTexturingProperty* pkProp)
{
    if (!pkProp || !pkGeom)
        return;

    const NiTArray<NiTexturingProperty::Map*>& kMaps = pkProp->GetMaps();

    NiTArray<NiTexturingProperty::Map*> kBakeMaps;

    for (unsigned int ui = 0; ui < kMaps.GetSize(); ui++)
    {
        NiTexturingProperty::Map* pkMap = kMaps.GetAt(ui);
        if (pkMap)
        {
            unsigned int uiTexIndex = pkMap->GetTextureIndex();
            NiTextureTransform* pkTransform = pkMap->GetTextureTransform();
            if (pkTransform)
            {
                bool bFound = false;
                // First check to make sure we aren't sharing this UV set 
                // with anyone else
                for (unsigned int uj = 0; uj < kMaps.GetSize(); uj++)
                {
                    NiTexturingProperty::Map* pkOtherMap = kMaps.GetAt(uj);
                    if (pkOtherMap && ui != uj)
                    {
                        unsigned int uiOtherTexIndex = 
                            pkOtherMap->GetTextureIndex();
                        if (uiOtherTexIndex == uiTexIndex)
                        {
                            bFound = true;
                            break;
                        }
            
                    }
                }

                // Now check to make sure there aren't any controllers on 
                // this object
                if (!bFound)
                {
                    bool bFoundTimeController = false;
                    NiTimeController* pkTimeControl = pkProp->GetControllers();
                    while (pkTimeControl != NULL)
                    {
                        if (NiIsKindOf(NiTextureTransformController, pkTimeControl))
                        {
                            NiTexturingProperty::Map* pkTCMap = 
                                ((NiTextureTransformController*) pkTimeControl)->GetMap();

                            if (pkTCMap && pkTCMap->GetTextureIndex() == uiTexIndex)
                            {
                                bFoundTimeController = true;
                                break;
                            }
                        }

                        pkTimeControl = pkTimeControl->GetNext();
                    }

                    if (!bFoundTimeController)
                        kBakeMaps.Add(pkMap);
                }
            }
        }
    }

    for (unsigned int uiIdx = 0; uiIdx < kBakeMaps.GetSize(); uiIdx++)
    {
        NiTexturingProperty::Map* pkMap = kBakeMaps.GetAt(uiIdx);
        if (pkMap)
        {
            unsigned int uiTexIndex = pkMap->GetTextureIndex();
            NiTextureTransform* pkTransform = pkMap->GetTextureTransform();
            assert(pkTransform);
            unsigned short usNumUVs = pkGeom->GetVertexCount();
            NiPoint2* pkUVs = pkGeom->GetTextureSet(uiTexIndex);
            const NiMatrix3* pkMatrix = pkTransform->GetMatrix();

            if (pkUVs && pkMatrix)
            {
                assert(pkMatrix);
                for (unsigned int us = 0; us < usNumUVs; us++)
                {
                    NiPoint3 kFakeUV(pkUVs[us].x, pkUVs[us].y, 1.0f);
                    kFakeUV = (*pkMatrix)*kFakeUV;
                    pkUVs[us].x = kFakeUV.x;
                    pkUVs[us].y = kFakeUV.y;
                }

                pkMap->SetTextureTransform(NULL);
            }
        }
    }
}
