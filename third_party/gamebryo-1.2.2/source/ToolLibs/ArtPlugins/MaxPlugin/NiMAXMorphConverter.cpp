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
#include "NiMAXMorphConverter.h"
#include "NiUtils.h"
#include "NiMAXHierConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXAnimationConverter.h"

bool PFMorphHashEq(const void *pSearch, const void *p, const void *p2Search, 
    const void *p2);
void PFMorphHashFree(const void *p2, NiAVObjectPtr &spObject);

NiTHash<NiAVObjectPtr> 
NiMAXMorphConverter::m_MorphHTab(113, PFMorphHashEq, PFMorphHashFree);

void *NiMAXMorphConverter::m_pUserData = NULL;

Point3 NfGetVertexNormal(Mesh* pMesh, int iFaceNo, RVertex* pRV);

//---------------------------------------------------------------------------
bool PFMorphHashEq(const void *pSearch, const void *p, const void *p2Search, 
    const void *p2)
{
    if (pSearch != p)
        return(false);

    ScaleInfo *pScaleSearch = (ScaleInfo *) p2Search;
    ScaleInfo *pScale = (ScaleInfo *) p2;

    if (pScaleSearch != NULL)
    {
        if (pScale->bIsIdent && pScaleSearch->bIsIdent)
            return(true);

        if (NiOptimize::CloseTo(pScaleSearch->scale.s.x, pScale->scale.s.x) &&
            NiOptimize::CloseTo(pScaleSearch->scale.s.y, pScale->scale.s.y) &&
            NiOptimize::CloseTo(pScaleSearch->scale.s.z, pScale->scale.s.z) &&
            NiOptimize::CloseTo(pScaleSearch->scale.q.x, pScale->scale.q.x) &&
            NiOptimize::CloseTo(pScaleSearch->scale.q.y, pScale->scale.q.y) &&
            NiOptimize::CloseTo(pScaleSearch->scale.q.z, pScale->scale.q.z) &&
            NiOptimize::CloseTo(pScaleSearch->scale.q.w, pScale->scale.q.w))
            return(true);

        // if the scales are isotropic the rots don't matter
        if (!pScaleSearch->IsAnisotropic() && !pScale->IsAnisotropic())
            return(true);
    }
    else
        return(true);

    return(false);
}

//---------------------------------------------------------------------------
void PFMorphHashFree(const void *p2, NiAVObjectPtr &spObject)
{
    spObject = NULL;
    delete ((ScaleInfo *) p2);
}

//---------------------------------------------------------------------------
NiMAXMorphConverter::NiMAXMorphConverter(TimeValue animStart,
                                         TimeValue animEnd)
{
    m_animStart = animStart;
    m_animEnd = animEnd;
}

//---------------------------------------------------------------------------
Modifier *
NiMAXMorphConverter::FindMorpherModifier(Object *pObj)
{
    CHECK_MEMORY();
    int i;

    if (!pObj)
        return(NULL);

    IDerivedObject *pDerived = NULL;
    if (pObj->SuperClassID() == GEN_DERIVOB_CLASS_ID)
    {
        pDerived = (IDerivedObject *) pObj;

        for (i = 0; i < pDerived->NumModifiers(); i++)
        {
            Modifier *pMod;
            Class_ID cID;

            pMod = pDerived->GetModifier(i);

            cID = pMod->ClassID();
            if (cID == MR3_CLASS_ID)
               return(pMod);
        }
    }

    if (pDerived)
        return FindMorpherModifier(pDerived->GetObjRef());
    else
        return(NULL);
}
//---------------------------------------------------------------------------
void NiMAXMorphConverter::Preprocess(INode* pNode)
{
    CHECK_MEMORY();
    for (int i = 0; i < pNode->NumberOfChildren(); i++)
        Preprocess(pNode->GetChildNode(i));
        
    ObjectState kOState = pNode->EvalWorldState(0);
    Object* pkEvalObj = kOState.obj;
    if (!pkEvalObj) 
        return;

    Object* pkObjectRef = pNode->GetObjectRef();
    // Disable Morph Modifier so that we can get the morph in its
    // base form
    Modifier* pkMod = FindMorpherModifier(pkObjectRef);

    if (pkMod)
        pkMod->DisableMod();

    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXMorphConverter::Postprocess(INode* pNode)
{
    CHECK_MEMORY();
    Object* pkObjectRef = pNode->GetObjectRef();
    
    // Re-Enable Morph Modifier
    Modifier* pkMod = FindMorpherModifier(pkObjectRef);
    if (pkMod)
        pkMod->EnableMod();

    for (int i = 0; i < pNode->NumberOfChildren(); i++)
        Postprocess(pNode->GetChildNode(i));
    CHECK_MEMORY();

}
//---------------------------------------------------------------------------
bool
NiMAXMorphConverter::IsMorphObject(INode *pMaxNode)
{
    CHECK_MEMORY();
    Object *pObjRef = pMaxNode->GetObjectRef();
    Class_ID cID = pObjRef->ClassID();

    Modifier *pMorpher = FindMorpherModifier(pMaxNode->GetObjectRef());
    if (pMorpher)
        return(true);

    if (cID == Class_ID(DERIVOB_CLASS_ID, 0))
    {
        IDerivedObject *pDObj = (IDerivedObject *) pObjRef;
        Object *pObjRef2 = pDObj->GetObjRef();
        Class_ID cID2 = pObjRef2->ClassID();
        
        if (cID2 == Class_ID(MORPHOBJ_CLASS_ID, 0))
            return(true);
    }
    else if (cID == Class_ID(MORPHOBJ_CLASS_ID, 0))
        return(true);

    return(false);
}

//---------------------------------------------------------------------------
bool NiMAXMorphConverter::ConvertBaseObject(INode *pMaxNode,
                                            NiNode *pNode,
                                            ScaleInfo *pParentScale,
                                            unsigned short **& ppVertexRemapping,
                                            NiAVObject**& ppRemapTargets,
                                            unsigned int& uiNumRemapTargets)
{
    CHECK_MEMORY();
    NiMAXUV* pkNiMAXUV = NULL;
    NiAVObject *pResult;

    ObjectState kOState = pMaxNode->EvalWorldState(m_animStart);
    Object* pObj = kOState.obj;
    assert(pObj != NULL);

    bool bReturn = true;
    Class_ID cID = pObj->ClassID();

    if (cID == Class_ID(PATCHOBJ_CLASS_ID, 0) ||
        cID == Class_ID(NURBSOBJ_CLASS_ID, 0)) 
    {
        NiString strName = pMaxNode->GetName();
        NiString strWarning = "Object, \"" + strName;
        strWarning += "\", has a morpher modifier but is not an editable mesh.\n"
            "The exporter will only convert the object, not the morphs.\n"
            "Please convert the object and its morph targets into an editable mesh\n"
            "in order to export out the morpher modifier.\n";

        NILOGWARNING((const char*) strWarning);
        bReturn = false;

        char acString[256];
        sprintf(acString, "Morph export unsuccessful for CID: ( 0x%x , 0x%x )\n",
            cID.PartA(), cID.PartB());
        NiOutputDebugString(acString);    
    }

    // use the mesh converter to get an NI version of the base Morpher 
    // object. Note that we request a remapping array.
    NiMAXMeshConverter mesh(m_animStart, m_animEnd);
    mesh.ConvertGeomSub(pObj,
                        pMaxNode,
                        pNode,
                        &pResult,
                        true,       // ignore hash table 
                        false,       // ignore materials
                        pParentScale,
                        true,
                        ppVertexRemapping,
                        ppRemapTargets,
                        uiNumRemapTargets,
                        pkNiMAXUV);
    CHECK_MEMORY();

    // place the morphee in the hierarchy
    assert(pResult != NULL);
    pNode->AttachChild(pResult);

    return bReturn;
}


//---------------------------------------------------------------------------
void NiMAXMorphConverter::ConvertMorpher(MorphR3 *pMorpher, 
                                         INode *pMaxNode,
                                         NiNode *pCurNode,
                                         ScaleInfo *pParentScale)
{   
    CHECK_MEMORY();
    unsigned int i, j;

    // first convert the base object
    unsigned int uiNewNumVerts;
    unsigned short **ppFromWhere;
    NiTriShape *pMorphee;
    NiPoint3 *pBaseVerts;
    NiAVObject** ppRemapTargets;
    unsigned int uiNumRemapTargets;
    
    bool bContinueConversion = ConvertBaseObject(pMaxNode, pCurNode, 
        pParentScale, ppFromWhere, ppRemapTargets, uiNumRemapTargets);

    if (!bContinueConversion)
        return;
    
    for (unsigned int uiRemapIdx = 0; uiRemapIdx < uiNumRemapTargets; uiRemapIdx++)
    {
        if (!ppRemapTargets[uiRemapIdx])
            continue;

        if (!NiIsKindOf(NiTriShape, ppRemapTargets[uiRemapIdx]))
            continue;

        assert(ppFromWhere[uiRemapIdx]);
    
        pMorphee = (NiTriShape*) ppRemapTargets[uiRemapIdx];

        uiNewNumVerts = pMorphee->GetVertexCount();

        // create the array of base vertices
        pBaseVerts = new NiPoint3[uiNewNumVerts];
        assert(pBaseVerts);

        memcpy(pBaseVerts, pMorphee->GetVertices(), 
            uiNewNumVerts * sizeof(NiPoint3));

        // then convert the delta arrays and the morph keys
        NiPoint3 *ppStaticDeltas[MR3_NUM_CHANNELS];
        NiInterpolator* ppStaticInterps[MR3_NUM_CHANNELS];
        TSTR pStaticNames[MR3_NUM_CHANNELS];
        
        NiMAXAnimationConverter anim(m_animStart, m_animEnd);
        morphChannel *pChannel;

        Control *pMorphControl = NULL;
        unsigned int uiNextFreeChannel = 0;
        for (i = 0; i < MR3_NUM_CHANNELS; i++)
        {
            pChannel = &(pMorpher->chanBank[i]);

            assert(pChannel);
            // skip over any set of deltas we won't be able to deal with
            if (!pChannel->mActive ||
                pChannel->mActiveOverride == FALSE ||
    #if      MAX_RELEASE >= 5000
                pChannel->mNumPoints != pMorpher->MC_Local.Count)
    #else
                pChannel->nPts != pMorpher->MC_Local.Count)
    #endif
                continue;

            ppStaticDeltas[uiNextFreeChannel] = new NiPoint3[uiNewNumVerts];
            assert(ppStaticDeltas[uiNextFreeChannel]);

            for (j = 0; j < uiNewNumVerts; j++)
            {
                ppStaticDeltas[uiNextFreeChannel][j].x = 
                    pChannel->mPoints[ppFromWhere[uiRemapIdx][j]].x;
                ppStaticDeltas[uiNextFreeChannel][j].y = 
                    pChannel->mPoints[ppFromWhere[uiRemapIdx][j]].y;
                ppStaticDeltas[uiNextFreeChannel][j].z = 
                    pChannel->mPoints[ppFromWhere[uiRemapIdx][j]].z;
            }

            NiMAXMeshConverter::ApplyScaleInfo(pParentScale, 
                                            ppStaticDeltas[uiNextFreeChannel],
                                            uiNewNumVerts);

            for (j = 0; j < uiNewNumVerts; j++)
                ppStaticDeltas[uiNextFreeChannel][j] -= pBaseVerts[j];

            pStaticNames[uiNextFreeChannel] = pChannel->mName;

            // employ the animation converter to convert each set of morph keys
            Control *pControl = pChannel->cblock->GetController(0);
            assert(pControl);
            if (pMorphControl == NULL)
                pMorphControl = pControl;
                    
            ppStaticInterps[uiNextFreeChannel] = anim.ConvertFloatAnim(pControl);
            if (ppStaticInterps[uiNextFreeChannel] != 0 &&
                NiIsKindOf(NiKeyBasedInterpolator, 
                ppStaticInterps[uiNextFreeChannel]))
            {
                ((NiKeyBasedInterpolator*)ppStaticInterps[uiNextFreeChannel])->
                    FillDerivedValues(0);
            }
            else if (ppStaticInterps[uiNextFreeChannel] == 0)
            {
                float fValue = pChannel->cblock->GetFloat(0);
                if (fValue < 0.001 && fValue > -0.001)
                    fValue = 0.0f;
                ppStaticInterps[uiNextFreeChannel] = new NiFloatInterpolator(fValue);
            }

            if (ppStaticInterps[uiNextFreeChannel])
                ppStaticInterps[uiNextFreeChannel]->Collapse();

            uiNextFreeChannel++;
        }

        // construct the morph data object
        NiMorphData* pNIMorphData = new NiMorphData;
        pNIMorphData->SetRelativeTargets(true);

        unsigned int uiNumTargets = uiNextFreeChannel + 1;
        NiMorphData::MorphTarget* aNIMorphTargets = 
            new NiMorphData::MorphTarget[uiNumTargets];

        aNIMorphTargets[0].ReplaceTargetVerts(pBaseVerts);
        aNIMorphTargets[0].SetName("Base");
        
        NiLinFloatKey* pkFloatKeys = new NiLinFloatKey[2];
        pkFloatKeys[0].SetValue(0.0f);
        pkFloatKeys[0].SetTime(0.0f);
        pkFloatKeys[1].SetValue(0.0f);
        pkFloatKeys[1].SetTime(0.00001f);

        NiFloatInterpolator* pkBaseInterp = new NiFloatInterpolator();
        pkBaseInterp->SetKeys(pkFloatKeys, 2, NiFloatKey::LINKEY);

        for (i = 1; i < uiNumTargets; i++)
        {
            unsigned int uiIndex = i - 1;
            aNIMorphTargets[i].ReplaceTargetVerts(ppStaticDeltas[uiIndex]);
            aNIMorphTargets[i].SetName(pStaticNames[uiIndex]);

            
            NiFloatInterpolator* pkInterp = NiDynamicCast(NiFloatInterpolator,
                ppStaticInterps[uiIndex]);
                
            if (pkInterp)
            {
                // Make weights sum to 1 instead of 100 (0.75 instead of 75.0)
                for (j = 0; j < pkInterp->GetKeyCount(0); j++)
                {
                    NiFloatKey* pStaticKey = (NiFloatKey*) pkInterp->GetKeyAt(j, 0);
                    pStaticKey->SetValue(pStaticKey->GetValue() * 0.01f);
                    if (pkInterp->GetKeyType(0) == NiFloatKey::BEZKEY)
                    {
                        // For Bez float keys, reset the tangent values as well
                        NiBezFloatKey* pBezKey = (NiBezFloatKey*)pStaticKey;
                        pBezKey->SetInTan(pBezKey->GetInTan() * 0.01f);
                        pBezKey->SetOutTan(pBezKey->GetOutTan() * 0.01f);
                    }
                }
            }
        }

        pNIMorphData->ReplaceTargets(aNIMorphTargets, uiNumTargets,
            uiNewNumVerts);

        // finally construct the morpher controller
        NiGeomMorpherController *pNIMorpher;

        pNIMorpher = new NiGeomMorpherController (pNIMorphData);
        assert(pNIMorpher);

        pNIMorpher->SetInterpolator(pkBaseInterp, 0);
        for (i = 1; i < uiNumTargets; i++)
        {
            unsigned int uiIndex = i - 1;
            pNIMorpher->SetInterpolator(ppStaticInterps[uiIndex], i);
        }
        pNIMorpher->ResetTimeExtrema();
        
        if (NiMAXConverter::GetUseAppTime())
            pNIMorpher->SetAnimType(NiTimeController::APP_TIME);
        else
            pNIMorpher->SetAnimType(NiTimeController::APP_INIT);

    //    pNIMorpher->SetUpdateNormals(true);

        pNIMorpher->SetTarget(pMorphee);

        NiMAXAnimationConverter::SetORT(pMorphControl,pNIMorpher);
        
        CHECK_MEMORY();
    }
    delete [] ppFromWhere;
    memset(ppRemapTargets, 0, uiNumRemapTargets * sizeof(NiAVObject*));
    delete [] ppRemapTargets;

    assert( _CrtCheckMemory( ) );
}

//---------------------------------------------------------------------------
int
NiMAXMorphConverter::Convert(INode *pMaxNode, 
                             NiNode *pCurNode,
                             ScaleInfo *pParentScale)
{
    CHECK_MEMORY();
    Object *pObjRef;
    Class_ID cID2;
    int iStatus;
    NiAVObject *pBase = NULL;
    NiAVObject **ppTargets = NULL;
    NiPoint3 **ppOrigVerts = NULL;
    unsigned int uiNumTargets;
    MorphObject *pMorph;
    Quat q;
    Point3 p;
    ScaleInfo scaleInfo, *pScaleInfo;
    NiAVObject *pMorphee;

    unsigned int *aNumKeys;
    unsigned int i, j;
    NiFloatKey **apMorphKeys;

    uiNumTargets = 0;

    pObjRef = pMaxNode->GetObjectRef();
    cID2 = pObjRef->ClassID();

    Modifier *pMorpher = FindMorpherModifier(pObjRef);
    if (pMorpher)
    {
        ConvertMorpher((MorphR3 *) pMorpher, pMaxNode, 
                       pCurNode, pParentScale);
        return(W3D_STAT_OK);
    }

    pMorph = NULL;
    if (cID2 == Class_ID(DERIVOB_CLASS_ID, 0))
    {
        IDerivedObject *pDObj;
        Object *pReffed;
        Class_ID cID3;
        
        pDObj = (IDerivedObject *) pObjRef;
        pReffed = pDObj->GetObjRef();
        cID3 = pReffed->ClassID();

        if (cID3 == Class_ID(MORPHOBJ_CLASS_ID, 0))
            pMorph = (MorphObject *) pReffed;
    }
    else if (cID2 == Class_ID(MORPHOBJ_CLASS_ID, 0))
        pMorph = (MorphObject *) pObjRef;

    if (!pMorph)
        return(0);

    NiMAXHierConverter::GetOOTM(pMaxNode, &p, &q, pParentScale, &scaleInfo);

    if (!pMorph->TestAFlag(A_WORK1))
        SetFlags(pMorph, ND_SET);
    else
    {
        NiAVObject *pResult;

        // instanced node
        pResult = m_MorphHTab.Retrieve(pMorph, &scaleInfo);
        if (pResult)
        {
            NiAVObject* pkClonedObj = (NiAVObject*)pResult->Clone();
            Matrix3 kMaxRot;
            NiMatrix3 kNiRot;

            q.MakeMatrix(kMaxRot);
            MaxToNI(kMaxRot, kNiRot);
            pkClonedObj->SetRotate(kNiRot);
            pkClonedObj->SetTranslate(p.x, p.y, p.z);
            pkClonedObj->SetScale(scaleInfo.scale.s.x);
            pCurNode->AttachChild(pkClonedObj);
            return(W3D_STAT_OK);
        }
    }

    MorphControl *pMorphCont = pMorph->morphCont;
    Class_ID cID5 = pMorphCont->ClassID();
    
    uiNumTargets = pMorphCont->NumMorphTargs();
    ppTargets = new NiAVObject *[uiNumTargets];
    assert(ppTargets);

    ppOrigVerts = new NiPoint3 *[uiNumTargets];
    assert(ppOrigVerts);
    memset(ppOrigVerts, 0, uiNumTargets * sizeof(NiPoint3 *));

    apMorphKeys = new NiFloatKey*[uiNumTargets];
    assert (apMorphKeys);

    aNumKeys = new unsigned int [uiNumTargets];
    assert (aNumKeys);
    memset(aNumKeys, 0, uiNumTargets * sizeof(unsigned int));

    for (i = 0; i < uiNumTargets; i++)
    {
        apMorphKeys[i] = NULL;

        if (cID5 == Class_ID(CUBICMORPHCONT_CLASS_ID, 0))
        {
            CubicMorphCont *pCubic = (CubicMorphCont *) pMorphCont;
            CubicMorphKey key;
        
            unsigned int uiNumKeys = pCubic->keys.Count();

            if (uiNumKeys)
            {
                NiTCBFloatKey* pFloatKeys = new NiTCBFloatKey[uiNumKeys];

                for (j = 0; j < uiNumKeys; j++)
                {
                    key = pCubic->keys[j];

                    float fWeight = 
                        pCubic->keys[j].targ == (int)i ? 1.0f : 0.0f;

                    pFloatKeys[j].SetTime(key.time * SECONDSPERTICK);
                    pFloatKeys[j].SetValue(fWeight);
                    pFloatKeys[j].SetTension(key.tens);
                    pFloatKeys[j].SetContinuity(key.cont);
                    pFloatKeys[j].SetBias(key.bias);
                }
                apMorphKeys[i] = pFloatKeys;
                aNumKeys[i] = uiNumKeys;

            }
        }
        else if (cID5 == Class_ID(BARYMORPHCONT_CLASS_ID, 0))
        {
            BaryMorphCont *pBary = (BaryMorphCont *) pMorphCont;
            BaryMorphKey key;
        
            unsigned int uiNumKeys = pBary->keys.Count();

            if (uiNumKeys)
            {
                NiTCBFloatKey* pFloatKeys = new NiTCBFloatKey[uiNumKeys];

                for (j = 0; j < uiNumKeys; j++)
                {
                    key = pBary->keys[j];

                    float fWeight = 0.0f;
                    for (int k = 0; k < key.wts->Count(); k++)
                    {
                        if ((*key.wts)[k].targ == (int)i)
                        {
                            fWeight = (*key.wts)[k].percent;
                            break;
                        }
                    }

                    pFloatKeys[j].SetTime(key.time * SECONDSPERTICK);
                    pFloatKeys[j].SetValue(fWeight);
                    pFloatKeys[j].SetTension(key.tens);
                    pFloatKeys[j].SetContinuity(key.cont);
                    pFloatKeys[j].SetBias(key.bias);
                }
                apMorphKeys[i] = pFloatKeys;
                aNumKeys[i] = uiNumKeys;

            }
        }
    }
    
    unsigned int uiTargetNumVerts, uiMasterNumVerts;
//    unsigned int uiTargetNumTris, uiMasterNumTris;
    unsigned short ** ppRemapping = NULL;
    unsigned int uiNumRemapTargets;
    NiAVObject** ppRemapTargets;

    for (i = 0; i < uiNumTargets; i++)
    {
        ObjectState kOState = pMorphCont->GetMorphTarg(i)->Eval(m_animStart);
        Object* pkTargetEval = kOState.obj;
        
        if (pkTargetEval != NULL)
        {
            SClass_ID sID;
            
            sID = pkTargetEval->SuperClassID(); 
            
            if (sID == GEOMOBJECT_CLASS_ID)
            {

                {
                    NiMAXMeshConverter mesh(m_animStart, m_animEnd);

                    mesh.GetVerts(pkTargetEval, pMaxNode, pParentScale,
                                  uiTargetNumVerts, ppOrigVerts[i]);

                    if (i == 0)
                    {
                        NiMAXUV* pkNiMAXUV = NULL;
                        iStatus = mesh.ConvertGeomSub(pkTargetEval, pMaxNode, 
                                                      pCurNode,
                                                      &pBase, 
                                                      true, false,
                                                      pParentScale, 
                                                      true,
                                                      ppRemapping,
                                                      ppRemapTargets,
                                                      uiNumRemapTargets,
                                                      pkNiMAXUV);
                        if (pkNiMAXUV && pBase)
                        {
                            delete pkNiMAXUV;
                        }
                        uiMasterNumVerts = uiTargetNumVerts;
                    }

                }

                assert(uiMasterNumVerts == uiTargetNumVerts);
            }
        }
    }

    NiPoint3 **ppVerts = new NiPoint3 *[uiNumTargets];
    assert(ppVerts);

    {
        unsigned int j;
        
        pMorphee = pBase;
        uiMasterNumVerts = ((NiTriShape *) pMorphee)->GetVertexCount();

        // remap the target vertices to the geometry we finished with
        for (i = 0; i < uiNumTargets; i++)
        {
            ppVerts[i] = new NiPoint3[uiMasterNumVerts];
            assert(ppVerts[i]);
        
            for (j = 0; j < uiMasterNumVerts; j++)
                ppVerts[i][j] = ppOrigVerts[i][ppRemapping[0][j]];
        }

        delete [] ppRemapping;
    }

    // create the morph data
    NiMorphData *pMorphData;
    
    pMorphData = new NiMorphData;
    pMorphData->SetRelativeTargets(false);

    // Precalculate the derived value information needed for interpolation
    NiFloatKey::FillDerivedValsFunction pDerived;
    
    pDerived = NiFloatKey::GetFillDerivedFunction(NiFloatKey::TCBKEY);
    assert(pDerived);

    unsigned char ucSize = NiFloatKey::GetKeySize(NiFloatKey::TCBKEY);
    
    NiMorphData::MorphTarget* aMorphTargets = 
        new NiMorphData::MorphTarget[uiNumTargets];
    NiFloatInterpolator** apMorphInterps = 
        new NiFloatInterpolator*[uiNumTargets];

    for (i = 0; i < uiNumTargets; i++)
    {

        if (aNumKeys[i])
            (*pDerived)((NiAnimationKey *) apMorphKeys[i], aNumKeys[i], ucSize);

        apMorphInterps[i] = new NiFloatInterpolator;
        apMorphInterps[i]->SetKeys(apMorphKeys[i], aNumKeys[i], 
            NiFloatKey::TCBKEY);
        
        TSTR strMorphName;
        pMorphCont->GetMorphTargName(i, strMorphName);
        aMorphTargets[i].SetName((const char*)strMorphName);
        aMorphTargets[i].ReplaceTargetVerts(ppVerts[i]);
    }
        
    pMorphData->ReplaceTargets(aMorphTargets, uiNumTargets, 
        uiMasterNumVerts);
    
    // create the morph controller
    NiGeomMorpherController *pMorphControl;

    pMorphControl = new NiGeomMorpherController(pMorphData);

    for (i = 0; i < uiNumTargets; i++)
    {
        pMorphControl->SetInterpolator(apMorphInterps[i], i);
    }

    pMorphControl->ResetTimeExtrema();
        
    if (NiMAXConverter::GetUseAppTime())
        pMorphControl->SetAnimType(NiTimeController::APP_TIME);
    else
        pMorphControl->SetAnimType(NiTimeController::APP_INIT);
    
    pMorphControl->SetUpdateNormals(true);
    
    NiMAXAnimationConverter::SetORT(pMorphCont, pMorphControl);
    
    pMorphControl->SetTarget(pMorphee);

    // finish up the creation of the NI object
    pCurNode->AttachChild(pMorphee);

    pScaleInfo = new ScaleInfo;
    *pScaleInfo = scaleInfo;

    m_MorphHTab.Insert(pMorph, pScaleInfo, pMorphee);

    delete[] apMorphKeys;
    delete[] aNumKeys;
    delete[] ppVerts;
    delete ppTargets;

    for (i = 0; i < uiNumTargets; i++)
        delete ppOrigVerts[i];
    delete ppOrigVerts;

    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------

void
NiMAXMorphConverter::Init()
{
    CHECK_MEMORY();

    
    assert(m_MorphHTab.GetNumHashed() == 0);
}

//---------------------------------------------------------------------------
void
NiMAXMorphConverter::Shutdown()
{
    CHECK_MEMORY();
    // cleanup the morph hash table
    m_MorphHTab.Reset();
}

//---------------------------------------------------------------------------
