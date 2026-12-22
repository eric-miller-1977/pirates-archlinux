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
//---------------------------------------------------------------------------
#include "MadLabUtils.h"

#ifdef PS2
#include <NiPS2Renderer.h>
#endif

//---------------------------------------------------------------------------
#if defined(_ENABLE_LOG_MESSAGE_)
char MadLabUtils::ms_szMessage[2048];
#endif  //#if defined(_ENABLE_LOG_MESSAGE_)
//---------------------------------------------------------------------------
MadLabUtils::MadLabUtils()
{
    /**/
}
//---------------------------------------------------------------------------
MadLabUtils::~MadLabUtils()
{
    /**/
}
//---------------------------------------------------------------------------
void MadLabUtils::ResetAnimation(NiObjectNET *pObject, bool bAppTime, 
    bool bClamp)
{
    NiTimeController *pControl;

    // Process any animation controllers to set them to LOOP and be APP_TIMEd
    for (pControl = pObject->GetControllers(); pControl;
        pControl = pControl->GetNext())
    {
        if (bClamp)
            pControl->SetCycleType(NiTimeController::CLAMP);
        else
            pControl->SetCycleType(NiTimeController::LOOP);
        if (bAppTime)
            pControl->SetAnimType(NiTimeController::APP_TIME);
        else
            pControl->SetAnimType(NiTimeController::APP_INIT);
    }

    // Do the same for any animation controllers attached to the rendering 
    // properties
    if (NiIsKindOf(NiAVObject, pObject))
    {
        NiAVObject* pAVObj = (NiAVObject*)pObject;
        
        NiTListIterator kPos = pAVObj->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty *pProp = pAVObj->GetPropertyList().GetNext(kPos);
            if (pProp)
            {
                for (pControl = pProp->GetControllers(); pControl; 
                     pControl = pControl->GetNext())
                {
                    if (bClamp)
                        pControl->SetCycleType(NiTimeController::CLAMP);
                    else
                        pControl->SetCycleType(NiTimeController::LOOP);
                    if (bAppTime)
                        pControl->SetAnimType(NiTimeController::APP_TIME);
                    else
                        pControl->SetAnimType(NiTimeController::APP_INIT);
                }
            }
        }

    }

    // Recurse over all children
    if (NiIsKindOf(NiNode, pObject))
    {        
        NiNode *pNode;
        unsigned int i;

        pNode = NiDynamicCast(NiNode, pObject);

        for (i = 0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject *pChild;
            
            pChild = pNode->GetAt(i);
            if (pChild)
                ResetAnimation(pChild, bAppTime, bClamp);
        }
    }
}
//---------------------------------------------------------------------------
void MadLabUtils::PrecacheGeometryRecursive(NiAVObject* pkAVObject)
{
    if (NiIsKindOf(NiGeometry, pkAVObject))
    {
        NiGeometry* pkGeom = (NiGeometry*)pkAVObject;
        if (pkGeom)
        {
            bool bSkip = false;

            // We do not want to precache particles
            if (NiIsKindOf(NiParticles, pkAVObject))
                bSkip = true;

            // We do not want to precache volatile objects
            if (pkGeom->GetModelData()->GetConsistency() ==
                NiGeometryData::VOLATILE)
            {
                bSkip = true;
            }

#if defined(NGC)
            // Search for spherical environment mapped objects -- 
            // this condition for being a dynamic object is 
            // currently unique to GameCube
            NiDynamicEffectState* pkState = pkGeom->GetEffectState();

            if (pkState)
            {
                NiTextureEffect* pkEffect = pkState->GetEnvironmentMap();
                if (pkEffect)
                {
                    assert(pkEffect->GetTextureType() == 
                        NiTextureEffect::ENVIRONMENT_MAP);
                    if (pkEffect->GetTextureCoordGen() == 
                        NiTextureEffect::SPHERE_MAP)
                    {
                        bSkip = true;
                    }
                }
            }
#endif

#if defined(PS2)
            unsigned int uiFlags = NiRenderer::VERTEX_FLAG_WRAP_ALL;
#else
            unsigned int uiFlags = 0;
#endif
            NiGeometryData::Consistency eConsistency = NiGeometryData::STATIC;

            // We need to ensure that there is no morpher controller attached.
            // If there is, we do NOT want to use the static flag.
            NiTimeController* pkCtrl;
            for (pkCtrl = pkGeom->GetControllers(); pkCtrl != NULL;
                    pkCtrl = pkCtrl->GetNext())
            {
                if (pkCtrl->IsVertexController())
                {
                    eConsistency = NiGeometryData::VOLATILE;
                    break;
                }
            }

            // Skinned geometry without partitions must not be precached
            // with the static flag
            NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
            if (pkSkin && (pkSkin->GetSkinPartition() == 0 || 
                (NiRenderer::GetRenderer()->GetFlags() & 
                NiRenderer::CAPS_HARDWARESKINNING) == 0))
            {
                eConsistency = NiGeometryData::VOLATILE;
            }

            if (!bSkip)
            {
                pkGeom->GetModelData()->SetConsistency(eConsistency);
                NiRenderer::GetRenderer()->PrecacheGeometry(pkGeom, uiFlags,
                    NULL);
            }
        }
    }
    else
    {
        if (NiIsKindOf(NiNode, pkAVObject))
        {
            NiNode* pkNode = (NiNode*)pkAVObject;
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if(pkChild)
                    PrecacheGeometryRecursive(pkChild);
            }
        }
    }
}
//---------------------------------------------------------------------------
void MadLabUtils::RemoveLights(NiAVObject* pkObj)
{
    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;

        pkNode->DetachAllEffects();

        for (unsigned int i=0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                RemoveLights(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void MadLabUtils::CalculateGeometryTotalsForObject(NiAVObject* pkObj,
    int& iNumVerts, int& iNumTris, int& iNumBones)
{
    if (!pkObj)
        return;

    if (NiIsKindOf(NiNode, pkObj))
    {
        NiNode* pkNode = (NiNode*) pkObj;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                CalculateGeometryTotalsForObject(pkChild, iNumVerts, 
                    iNumTris, iNumBones);
            }
        }
    }

    if (NiIsKindOf(NiGeometry, pkObj))
    {
        iNumVerts += ((NiGeometry*)pkObj)->GetVertexCount();
        NiSkinInstance* pkSkinInstance = 
            ((NiGeometry*)pkObj)->GetSkinInstance();

        if (pkSkinInstance)
        {
            NiSkinData* pkSkinData =  pkSkinInstance->GetSkinData();
            if (pkSkinData)
                iNumBones += pkSkinData->GetBoneCount();
        }
    }

    if (NiIsKindOf(NiTriBasedGeom, pkObj))
        iNumTris += ((NiTriBasedGeom*)pkObj)->GetTriangleCount();      
}
//---------------------------------------------------------------------------
void MadLabUtils::LogMessage(char* pszFmt, ...)
{
#if defined(_ENABLE_LOG_MESSAGE_)
    va_list kArgs;
    va_start(kArgs, pszFmt);
    vsprintf(ms_szMessage, pszFmt, kArgs);
    va_end(kArgs);

    NiOutputDebugString(ms_szMessage);
#endif  //#if defined(_ENABLE_LOG_MESSAGE_)
}
//---------------------------------------------------------------------------
