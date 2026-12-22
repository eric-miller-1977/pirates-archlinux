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
#include "NiMAXHierConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXLODConverter.h"
#include "NiMAXCameraConverter.h"
#include "NiMAXLightConverter.h"
#include "NiMAXMorphConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiUtils.h"
#include "NiMAXCustAttribConverter.h"
#include "NiMAXOldPSysConverter.h"
#include "NiMAXPSysConverter.h"
void* NiMAXHierConverter::m_pUserData = NULL;

//---------------------------------------------------------------------------
bool PFNodeHashEq(const void* pSearch, const void* p, const void* p2Search, 
    const void* p2);
void PFNodeHashFree(const void* p2, NiNodePtr& pspNode);
NiString NiMAXHierConverter::ms_strCurrentName = "";
NiTHash<NiNodePtr>  NiMAXHierConverter::m_NodeHTab(113, 
                                                   PFNodeHashEq, 
                                                   PFNodeHashFree);

//---------------------------------------------------------------------------
NiMAXHierConverter::NiMAXHierConverter(TimeValue animStart,
                                       TimeValue animEnd)
{
    m_animStart = animStart;
    m_animEnd = animEnd;
}
//---------------------------------------------------------------------------
bool PFNodeHashEq(const void* pSearch, const void* p, const void* p2Search, 
    const void* p2)
{
    if (pSearch != p)
        return(false);

    ScaleInfo* pScaleSearch = (ScaleInfo *) p2Search;
    ScaleInfo* pScale = (ScaleInfo *) p2;

    if (pScaleSearch != NULL)
    {
        if (pScale->bIsIdent && pScaleSearch->bIsIdent)
            return(true);

        // if the scales & rots are the same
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
void PFNodeHashFree(const void* p2, NiNodePtr& spNode)
{
    spNode = NULL;
    delete ((ScaleInfo *) p2);
}


//---------------------------------------------------------------------------
// Get 3DSMAX's Object-Offset Transformation Matrix. Factor it into
// pScOut (unless it is the identity).
void NiMAXHierConverter::GetOOTM(INode* pMaxNode, Point3* pP, Quat* pQ, 
    const ScaleInfo* pScIn, ScaleInfo* pScOut)
{ 
    pP->x = pP->y = pP->z = 0.0f;
    pQ->Identity();
    *pScOut = *pScIn;

    INode *pParent = pMaxNode->GetParentNode();
    if (pParent)
    {
        ScaleValue s;
        Point3 p;
        Quat q;

        p = pMaxNode->GetObjOffsetPos();
        q = pMaxNode->GetObjOffsetRot();
        s = pMaxNode->GetObjOffsetScale();

        if (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f &&
            q.x == 0.0f && q.y == 0.0f && q.z == 0.0f && q.w == 1.0f &&
            s.q.x == 0.0f && s.q.y == 0.0f && s.q.z == 0.0f && 
            s.q.w == 1.0f &&
            s.s.x == 1.0f && s.s.y == 1.0f && s.s.z == 1.0f)
        {
            return;
        }
        else
        {
            Matrix3 ptm, rtm, srtm, stm, newtm, srtminv;
            AffineParts parts;
            Quat sqinv;
            
            sqinv = Inverse(s.q);
            ptm = TransMatrix(p);
            stm = ScaleMatrix(s.s);
            q.MakeMatrix(rtm);
            s.q.MakeMatrix(srtm);
            sqinv.MakeMatrix(srtminv);
            
            newtm = srtm * stm * srtminv * rtm * ptm;
            
            stm = ScaleMatrix(pScIn->scale.s);
            pScIn->scale.q.MakeMatrix(srtm);
            sqinv = Inverse(pScIn->scale.q);
            sqinv.MakeMatrix(srtminv);
            newtm = newtm * srtm * stm * srtminv;
            
            decomp_affine(newtm, &parts);
            
            *pQ = parts.q;
            *pP = parts.t;
            ScaleValue& sc = pScOut->scale;
            sc.s = parts.k;
            sc.q = parts.u;
            if (parts.f < 0.0f)
                sc.s = -sc.s;

            if (NiOptimize::CloseTo(sc.s.x, 1.0f) &&
                NiOptimize::CloseTo(sc.q.x, 0.0f) &&
                NiOptimize::CloseTo(sc.s.y, 1.0f) &&
                NiOptimize::CloseTo(sc.s.z, 1.0f) &&
                NiOptimize::CloseTo(sc.q.y, 0.0f) &&
                NiOptimize::CloseTo(sc.q.z, 0.0f) &&
                NiOptimize::CloseTo(sc.q.w, 1.0f))
            {
                pScOut->bIsIdent = true;
            }
            else 
            {
                pScOut->bIsIdent = false;
            }
        }
    }
}
//---------------------------------------------------------------------------
Matrix3 NiMAXHierConverter::UniformMatrix(Matrix3 orig_cur_mat)
{
    AffineParts   parts;  
    Matrix3       mat;   
     
    // Remove scaling from orig_cur_mat
    // 1) Decompose original and get decomposition info
    decomp_affine(orig_cur_mat, &parts); 
     
    // 2) construct 3x3 rotation from quaternion parts.q
    parts.q.MakeMatrix(mat);
     
    // 3) construct position row from translation parts.t  
    mat.SetRow(3, parts.t);
     
    return mat;
}

//---------------------------------------------------------------------------
//
// This implementation of NfGetLocalTM removes all scales from the returned
// Matrix3, but also stores them in the parameter pScaleOut (if specified)
// so that they can be pushed down to the geometry level.
//
Matrix3 NiMAXHierConverter::GetLocalTM(INode* pMaxNode, TimeValue t,
    const ScaleInfo* pScaleIn, ScaleInfo* pScaleOut)
{
    Matrix3 localScaleTM;
    INode* pParent;

    if (pParent = pMaxNode->GetParentNode())
    {
        Matrix3 parentTM = pParent->GetNodeTM(t);
        Matrix3 thisTM = pMaxNode->GetNodeTM(t);

        localScaleTM = thisTM * Inverse(parentTM);
    }
    else
        localScaleTM.IdentityMatrix();

    Matrix3     srtm, stm, srtminv;
    stm = ScaleMatrix(pScaleIn->scale.s);
    pScaleIn->scale.q.MakeMatrix(srtm);

    Quat        qinv;        
    qinv = Inverse(pScaleIn->scale.q);
    qinv.MakeMatrix(srtminv);

    localScaleTM = localScaleTM * srtm * stm * srtminv;

    Matrix3 localNoScaleTM;
    localNoScaleTM = UniformMatrix(localScaleTM);

    if (pScaleOut)
    {
        AffineParts parts;

        decomp_affine(localScaleTM, &parts);
        ScaleValue& sc = pScaleOut->scale;
        sc.q = parts.u;
        sc.s = parts.k;
        if (parts.f < 0.0f)
            sc.s = -sc.s;
        if (NiOptimize::CloseTo(sc.s.x, 1.0f) &&
            NiOptimize::CloseTo(sc.s.y, 1.0f) &&
            NiOptimize::CloseTo(sc.s.z, 1.0f) &&
            NiOptimize::CloseTo(sc.q.x, 0.0f) &&
            NiOptimize::CloseTo(sc.q.y, 0.0f) &&
            NiOptimize::CloseTo(sc.q.z, 0.0f) &&
            NiOptimize::CloseTo(sc.q.w, 1.0f))
            pScaleOut->bIsIdent = true;
        else
            pScaleOut->bIsIdent = false;
    }

    return localNoScaleTM;
}
//---------------------------------------------------------------------------

#define NfDeterminant2(a,b,c,d) ((a)*(d) - (c)*(b))

#define NfDeterminant3(a,b,c,d,e,f,g,h,i)\
    ((a)*NfDeterminant2((e),(f),(h),(i)) - \
     (b)*NfDeterminant2((d),(f),(g),(i)) + \
     (c)*NfDeterminant2((d),(e),(g),(h)))
                                              
float NiMAXHierConverter::GetLocalUScale(INode* pMaxNode, TimeValue t,
    const ScaleInfo* pScaleIn)
{
    Matrix3 localScaleTM;
    Matrix3     srtm, stm, srtminv;
    Quat        qinv;        
    float       fDet;

    if (INode* pParent = pMaxNode->GetParentNode())
    {
        Matrix3 parentTM = pParent->GetNodeTM(t);
        Matrix3 thisTM = pMaxNode->GetNodeTM(t);

        localScaleTM = thisTM * Inverse(parentTM);
    }
    else
        localScaleTM.IdentityMatrix();

    stm = ScaleMatrix(pScaleIn->scale.s);
    pScaleIn->scale.q.MakeMatrix(srtm);
    qinv = Inverse(pScaleIn->scale.q);
    qinv.MakeMatrix(srtminv);

    localScaleTM = localScaleTM * srtm * stm * srtminv;

    Point3 m[3];

    m[0] = localScaleTM.GetRow(0);
    m[1] = localScaleTM.GetRow(1);
    m[2] = localScaleTM.GetRow(2);
    fDet = NfDeterminant3(m[0].x, m[0].y, m[0].z,
                          m[1].x, m[1].y, m[1].z,
                          m[2].x, m[2].y, m[2].z);
    if (fDet < 0)
        fDet = (float) pow(-fDet, 0.33333333f);
    else
        fDet = (float) pow(fDet, 0.33333333f);
    return(fDet);
}
//---------------------------------------------------------------------------
NiMatrix3* NfScaleFactorsMatrix(INode* pMaxNode, TimeValue t)
{
    AffineParts parts;
    Matrix3 stm;
    Matrix3 srtm;
    NiMatrix3* pNiMat = new NiMatrix3;

    decomp_affine(pMaxNode->GetNodeTM(t), &parts);

    if (parts.f < 0.0f)
        stm = ScaleMatrix(-parts.k);
    else
        stm = ScaleMatrix(parts.k);
    parts.u.MakeMatrix(srtm);

    MaxToNI((srtm * stm * Inverse(srtm)), *pNiMat);
    return pNiMat;
}

//---------------------------------------------------------------------------
int NiMAXHierConverter::ConvertXform(INode* pMaxNode, NiAVObject* pAVObj, 
    const ScaleInfo* pScIn, ScaleInfo* pScOut)
{
    Matrix3 localTM = GetLocalTM(pMaxNode, m_animStart, pScIn, pScOut);

    AffineParts parts;
    decomp_affine(localTM, &parts);
    
    Matrix3 rot;
    NiMatrix3 niRot;
    parts.q.MakeMatrix(rot);
    MaxToNI(rot, niRot);

    pAVObj->SetRotate(niRot);
    pAVObj->SetTranslate(parts.t.x, parts.t.y, parts.t.z);
    
    return W3D_STAT_OK;
}

//---------------------------------------------------------------------------
NiNode* NiMAXHierConverter::Lookup(INode* pNode, ScaleInfo* pParentScale)
{
    return ((NiNode *) m_NodeHTab.Retrieve(pNode, pParentScale));
}

//---------------------------------------------------------------------------
static int BillboardReplaceNode(NiNodePtr* pspNode, NiBillboardNode::FaceMode eType)
{
    CHECK_MEMORY();
    NiBillboardNode* pNewNode = new NiBillboardNode;
    if (pNewNode == NULL)
        return(W3D_STAT_NO_MEMORY);

    pNewNode->SetMode(eType);

    pNewNode->SetName((*pspNode)->GetName());

    for (unsigned int i = 0; i < (*pspNode)->GetArrayCount(); i++)
    {
        NiAVObjectPtr spChild = (*pspNode)->DetachChildAt(i);
        if (spChild)
            pNewNode->AttachChild(spChild);
    }

    NiPropertyList* pPropList = &(*pspNode)->GetPropertyList();
    NiTListIterator kIter = pPropList->GetHeadPos();
    while (kIter)
    {
        NiPropertyPtr spProp = pPropList->GetNext(kIter);
        if (spProp)
            pNewNode->AttachProperty(spProp);
    }

    pNewNode->SetTranslate((*pspNode)->GetTranslate());
    pNewNode->SetRotate((*pspNode)->GetRotate());
    pNewNode->SetScale((*pspNode)->GetScale());

    // Move Controllers to control the new BillboardNode
    NiTimeControllerPtr spControl;
    while (spControl = (*pspNode)->GetControllers())
        spControl->SetTarget(pNewNode);

    //Propagate extra data to new NiBillboardNode
    for (unsigned int j=0; j < (*pspNode)->GetExtraDataSize(); j++)
    {
        NiExtraData* pkExtraData = (*pspNode)->GetExtraDataAt(j);
        if (pkExtraData)
        {
            pNewNode->AddExtraData(pkExtraData);
        }
    }

    *pspNode = pNewNode;
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
static int SwitchReplaceNode(NiNodePtr* pspNode, unsigned int uiWhichChild, 
                             bool bUpdateOnlyActive)
{
    CHECK_MEMORY();
    NiSwitchNode* pNewNode = new NiSwitchNode;
    if (pNewNode == NULL)
        return(W3D_STAT_NO_MEMORY);

    pNewNode->SetName((*pspNode)->GetName());

    for (unsigned int i = 0; i < (*pspNode)->GetArrayCount(); i++)
    {
        NiAVObjectPtr spChild = (*pspNode)->DetachChildAt(i);
        if (spChild)
            pNewNode->AttachChild(spChild);
    }

    NiPropertyList* pPropList = &(*pspNode)->GetPropertyList();
    NiTListIterator kIter = pPropList->GetHeadPos();
    while (kIter)
    {
        NiPropertyPtr spProp = pPropList->GetNext(kIter);
        if (spProp)
            pNewNode->AttachProperty(spProp);
    }

    pNewNode->SetTranslate((*pspNode)->GetTranslate());
    pNewNode->SetRotate((*pspNode)->GetRotate());
    pNewNode->SetScale((*pspNode)->GetScale());

    // Move Controllers to control the new SwitchNode
    NiTimeControllerPtr spControl;
    while (spControl = (*pspNode)->GetControllers())
        spControl->SetTarget(pNewNode);

    //Propagate extra data to new NiSwitchNode
    for (unsigned int j=0; j < (*pspNode)->GetExtraDataSize(); j++)
    {
        NiExtraData* pkExtraData = (*pspNode)->GetExtraDataAt(j);
        if (pkExtraData)
        {
            pNewNode->AddExtraData(pkExtraData);
        }
    }

    pNewNode->SetIndex(uiWhichChild);
    pNewNode->UpdateOnlyActiveChild(bUpdateOnlyActive);
    *pspNode = pNewNode;
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
static int SortAdjustReplaceNode(NiNodePtr* pspNode, 
                                 NiSortAdjustNode::SortingMode eType,
                                 NiAccumulator* pkAccumulator)
{
    CHECK_MEMORY();
    NiSortAdjustNode* pNewNode = new NiSortAdjustNode;
    if (pNewNode == NULL)
        return(W3D_STAT_NO_MEMORY);

    pNewNode->SetSortingMode(eType);
    pNewNode->SetSubSorter(pkAccumulator);
    pNewNode->SetName((*pspNode)->GetName());

    for (unsigned int i = 0; i < (*pspNode)->GetArrayCount(); i++)
    {
        NiAVObjectPtr spChild = (*pspNode)->DetachChildAt(i);
        if (spChild)
            pNewNode->AttachChild(spChild);
    }

    NiPropertyList* pPropList = &(*pspNode)->GetPropertyList();
    NiTListIterator kIter = pPropList->GetHeadPos();
    while (kIter)
    {
        NiPropertyPtr spProp = pPropList->GetNext(kIter);
        if (spProp)
            pNewNode->AttachProperty(spProp);
    }

    pNewNode->SetTranslate((*pspNode)->GetTranslate());
    pNewNode->SetRotate((*pspNode)->GetRotate());
    pNewNode->SetScale((*pspNode)->GetScale());

    // Move Controllers to control the new SortAdjustNode
    NiTimeControllerPtr spControl;
    while (spControl = (*pspNode)->GetControllers())
        spControl->SetTarget(pNewNode);

    //Propagate extra data to new NiSortAdjustNode
    for (unsigned int j=0; j < (*pspNode)->GetExtraDataSize(); j++)
    {
        NiExtraData* pkExtraData = (*pspNode)->GetExtraDataAt(j);
        if (pkExtraData)
        {
            pNewNode->AddExtraData(pkExtraData);
        }
    }

    *pspNode = pNewNode;
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}
//---------------------------------------------------------------------------
// Take a MAX INode and create a corresponding NI node.
int NiMAXHierConverter::BuildNode(Interface* pIntf, INode* pMaxNode,
    NiNodePtr* pspResult, ScaleInfo* pParentScale, bool bIgnoreHiddenFlag,
    bool bIgnoreVisAnim)
{
    CHECK_MEMORY();

    //Update the SceneGraph creation progress UI
    char* pcString = new char[256];
    sprintf(pcString,"%s", pMaxNode->GetName());
    ms_strCurrentName = pMaxNode->GetName();
    NiMAXConverter::GetDialog()->SetLineTwo(pcString);
#ifdef _DEBUG
    sprintf(pcString, "Current Object: %s\n", pMaxNode->GetName());
    NiOutputDebugString(pcString);
#endif
    delete pcString;

    int i, iStatus;

    *pspResult = (NiNode *) m_NodeHTab.Retrieve(pMaxNode, pParentScale);
    if (*pspResult)
    {
        /*
         * We have already seen this node elsewhere - so instance it
         */
        *pspResult = (NiNode *) (*pspResult)->Clone();
        return(W3D_STAT_OK);
    }

    NiNode* pkNiNode = new NiNode;

    if (pkNiNode == NULL)
        return(W3D_STAT_NO_MEMORY);

    // export user defined properties
    TSTR pcPropBuf;
    pMaxNode->GetUserPropBuffer(pcPropBuf);

    unsigned int uiBufLen = _tcslen(pcPropBuf);

    if (uiBufLen > 0)
    {
        NiStringExtraData* pStringExtra = new NiStringExtraData(pcPropBuf);
        assert(pStringExtra);
        pkNiNode->AddExtraData("UserPropBuffer", pStringExtra);
    }

    NiMAXCustAttribConverter kAttribConverter(m_animStart, m_animEnd);

    // set the node's name
    pkNiNode->SetName(pMaxNode->GetName());

    NiTextKeyExtraData* pkNoteTrackExtraData = 
        NiMAXAnimationConverter::BuildNoteTrack(pMaxNode);

    if (pkNoteTrackExtraData)
        pkNiNode->AddExtraData(pkNoteTrackExtraData);

    ScaleInfo* pScaleInfo = new ScaleInfo;
    *pScaleInfo = *pParentScale;

    // old Insert location

    *pspResult = pkNiNode;

    ObjectState kOState = pMaxNode->EvalWorldState(m_animStart);
    Object* pObj = kOState.obj;

    ScaleInfo scaleInfo;
    iStatus = ConvertXform(pMaxNode, pkNiNode, pParentScale, &scaleInfo);
    if (iStatus)
        return(iStatus);

    if (NiMAXLODConverter::IsLODNode(pMaxNode))
    {
        NiMAXLODConverter lod(m_animStart, m_animEnd);

        iStatus = lod.Convert(pIntf, pkNiNode, pMaxNode, &scaleInfo, 
            bIgnoreHiddenFlag ? false : 
            (pMaxNode->IsNodeHidden() ? true : false));
        if (iStatus)
            return(iStatus);

        NiMAXAnimationConverter anim(m_animStart, m_animEnd);

        iStatus = anim.Convert(pkNiNode, pMaxNode,
                               pParentScale, bIgnoreVisAnim);
        if (iStatus)
            return(iStatus);                 
    
        goto exit;
    }

    NiMAXConverter::GetDialog()->StepIt();
    for (i = 0; i < pMaxNode->NumberOfChildren(); i++)
    {
        INode *pMaxChild;
        char *pChildName;
        
        pMaxChild = pMaxNode->GetChildNode(i);

        pChildName = pMaxChild->GetName();

        NiNodePtr spNiChild;
        iStatus = BuildNode(pIntf, pMaxChild, &spNiChild, &scaleInfo,
                bIgnoreHiddenFlag, false);
        pkNiNode->AttachChild(spNiChild);
        if (iStatus)
        {
            return(iStatus);
        }
    }
    
    {
        NiMAXAnimationConverter anim(m_animStart, m_animEnd);

        iStatus = anim.Convert(pkNiNode, 
            pMaxNode, pParentScale, bIgnoreVisAnim);
        if (iStatus)
        {
            return(iStatus);                 
        }
    }

    if (pObj != NULL)
    {
        SClass_ID sID;

        sID = pObj->SuperClassID();

        while( sID == GEN_DERIVOB_CLASS_ID )
        {
            pObj = ((IDerivedObject*)pObj)->GetObjRef();
            sID = pObj->SuperClassID();
        }

        switch (sID)
        {
        case CAMERA_CLASS_ID:
            {
                NiMAXCameraConverter cam(m_animStart, m_animEnd);

                iStatus = cam.Convert(pIntf, pMaxNode, pObj, 
                                      pkNiNode, m_animStart);
                if (iStatus)
                    return(iStatus);
                break;
            }
        case LIGHT_CLASS_ID:
            {
                NiMAXLightConverter light(m_animStart, m_animEnd);

                iStatus = light.Convert(pObj, pkNiNode, pMaxNode, &scaleInfo);
                if (iStatus)
                    return(iStatus);
                break;
            }
        case GEOMOBJECT_CLASS_ID:
            {
                bool bHidden = pMaxNode->IsNodeHidden() ? true : false;
                bHidden = bIgnoreHiddenFlag ? false : bHidden;
                bool bNiHide = pMaxNode->UserPropExists("NiHide") ? true : false;

                if (bNiHide)
                    bHidden = true;

                iStatus = ConvertGeom(pObj, pkNiNode, 
                                      pMaxNode, pIntf, &scaleInfo, 
                                      bHidden);
                if (iStatus)
                    return(iStatus);
                break;
            }
        case HELPER_CLASS_ID:
            {
                Class_ID id = pObj->ClassID();

                break;
            }
        default:
            {
                // unknown class

                break;
            }
        }

        CHECK_MEMORY();
        kAttribConverter.Convert(pObj, pkNiNode, true);
        kAttribConverter.Convert(pMaxNode, pkNiNode, true);
        if (pMaxNode->GetObjectRef() != pObj)
            kAttribConverter.Convert(pMaxNode->GetObjectRef(), pkNiNode, true);
    }

exit:
    if (strstr(pcPropBuf, "zMode") && 
        strcmp((*pspResult)->GetName(), "Scene Root") != 0)
    {
        bool bTest, bWrite;
        NiZBufferProperty* pZMode;

        bTest = true;
        bWrite = true;

        if (strstr(pcPropBuf, "zMode00"))
        {
            bTest = false;
            bWrite = false;
        }
        else if (strstr(pcPropBuf, "zMode01"))
        {
            bTest = false;
            bWrite = true;
        }
        else if (strstr(pcPropBuf, "zMode10"))
        {
            bTest = true;
            bWrite = false;
        }

        pZMode = new NiZBufferProperty;

        pZMode->SetZBufferTest(bTest);
        pZMode->SetZBufferWrite(bWrite);

        (*pspResult)->AttachProperty(pZMode);
    }


    char* pcBillboardString = strstr(pcPropBuf, "billboard");
    if (pcBillboardString != NULL && NiIsExactKindOf(NiNode, (*pspResult)) && 
        strcmp((*pspResult)->GetName(), "Scene Root") != 0)
    {
        bool bMakeBillboard = true;
        if (pcBillboardString != pcPropBuf)
        {
            pcBillboardString -= 1;
            if (pcBillboardString[0] != ' ' &&
                pcBillboardString[0] != '\t' &&
                pcBillboardString[0] != '\n' &&
                pcBillboardString[0] != '\r')
            {
                bMakeBillboard = false;
            }
        }

        if (bMakeBillboard)
        {
            NiBillboardNode::FaceMode eType;

            if (strstr(pcPropBuf, "billboardUp"))
                eType = NiBillboardNode::ROTATE_ABOUT_UP;
            else if (strstr(pcPropBuf, "billboardRigidCenter"))
                eType = NiBillboardNode::RIGID_FACE_CENTER;
            else if (strstr(pcPropBuf, "billboardRigid"))
                eType = NiBillboardNode::RIGID_FACE_CAMERA;
            else if (strstr(pcPropBuf, "billboardCenter"))
                eType = NiBillboardNode::ALWAYS_FACE_CENTER;
            else                 
                eType = NiBillboardNode::ALWAYS_FACE_CAMERA;

            // Replace NiNode w/ a NiBillboardNode
            BillboardReplaceNode(pspResult, eType);
        }
    }

    if (strstr(pcPropBuf, "NiSwitchNode") && NiIsExactKindOf(NiNode, (*pspResult)) && 
        strcmp((*pspResult)->GetName(), "Scene Root") != 0)
    {
        // Replace NiNode w/ a NiSwitchNode
        int iWhichChild = 0;
        BOOL bUpdateOnlyActive = TRUE;
        pMaxNode->GetUserPropBool("UpdateOnlyActive", bUpdateOnlyActive);
        pMaxNode->GetUserPropInt("Index", iWhichChild);
        SwitchReplaceNode(pspResult, iWhichChild, bUpdateOnlyActive ? true : false);
    }

    if (strstr(pcPropBuf, "NiSortAdjustNode") && NiIsExactKindOf(NiNode, (*pspResult)) && 
        strcmp((*pspResult)->GetName(), "Scene Root") != 0)
    {
        NiSortAdjustNode::SortingMode eType;

        if (strstr(pcPropBuf, "SORTING_INHERIT"))
            eType = NiSortAdjustNode::SORTING_INHERIT;
        else if (strstr(pcPropBuf, "SORTING_OFF"))
            eType = NiSortAdjustNode::SORTING_OFF;
        else if (strstr(pcPropBuf, "SORTING_SUBSORT"))
            eType = NiSortAdjustNode::SORTING_SUBSORT;

        NiAccumulator* pkAccumulator = NULL;
        if (eType == NiSortAdjustNode::SORTING_SUBSORT)
        {
            if (strstr(pcPropBuf, "NiAlphaAccumulator"))
            {
                NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
                if (strstr(pcPropBuf, "NiAlphaAccumulator00"))
                {
                    pkAccum->SetObserveNoSortHint(false);
                    pkAccum->SetSortByClosestPoint(false);
                }
                else if (strstr(pcPropBuf, "NiAlphaAccumulator10"))
                {
                    pkAccum->SetObserveNoSortHint(true);
                    pkAccum->SetSortByClosestPoint(false);
                }
                else if (strstr(pcPropBuf, "NiAlphaAccumulator01"))
                {
                    pkAccum->SetObserveNoSortHint(false);
                    pkAccum->SetSortByClosestPoint(true);
                }
                else if (strstr(pcPropBuf, "NiAlphaAccumulator11"))
                {
                    pkAccum->SetObserveNoSortHint(true);
                    pkAccum->SetSortByClosestPoint(true);
                }

                pkAccumulator = pkAccum;
            }
        }
        // Replace NiNode w/ a NiSortAdjustNode
        SortAdjustReplaceNode(pspResult, eType, pkAccumulator);

    }
    m_NodeHTab.Insert(pMaxNode, pScaleInfo, *pspResult);
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}


//---------------------------------------------------------------------------
int NiMAXHierConverter::ConvertGeom(Object* pObj, NiNode* pCurNode,
    INode* pMaxNode, Interface* pIntf, ScaleInfo* pParentScale, 
    bool bIsHidden)
{
    CHECK_MEMORY();
    int iStatus;

    if (!pObj->IsRenderable())
        return(W3D_STAT_OK);

    if (NiMAXPSysConverter::IsPSys(pMaxNode))
    {
        if (NiMAXOptions::GetBool(NI_USE_OLD_PARTICLE_EXPORTER))
        {
            NiMAXOldPSysConverter psys(m_animStart, m_animEnd);

            iStatus = psys.Convert(pIntf, pMaxNode, pCurNode, pParentScale);
            return(iStatus);
        }
        else 
        {
            NiMAXPSysConverter psys(m_animStart, m_animEnd);

            iStatus = psys.Convert(pIntf, pMaxNode, pCurNode, pParentScale);
            return(iStatus);
        }
    }

    if (NiMAXMorphConverter::IsMorphObject(pMaxNode))
    { 
        NiMAXMorphConverter morph(m_animStart, m_animEnd);

        iStatus = morph.Convert(pMaxNode, pCurNode, pParentScale);
        if (bIsHidden)
 		{
 			for (unsigned int ui = 0 ;ui < pCurNode->GetArrayCount() ;ui++ )
 			{
 				NiAVObject *pkObj = pCurNode->GetAt(ui);
 				if (NiIsKindOf(NiGeometry, pkObj))
 				{
 					pkObj->SetAppCulled(bIsHidden);
 				}
 			}
 		}

        return(iStatus);
    }
    
    NiAVObject* pGeom;
    NiMAXMeshConverter mesh(m_animStart, m_animEnd);

    NiAVObject** ppRemapTargets = NULL;
    unsigned int uiNumRemapTargets = 0;
    unsigned short** ppRemappings;

    NiMAXUV* pkNiMAXUV = NULL;
    iStatus = mesh.ConvertGeomSub(pObj, pMaxNode, pCurNode, &pGeom, 
                                   false, false, pParentScale, 
                                   false, ppRemappings, ppRemapTargets, 
                                   uiNumRemapTargets, pkNiMAXUV);

    if (pkNiMAXUV && pGeom)
    {
        delete pkNiMAXUV;
    }
    

    if (iStatus)
        return(iStatus);

    if (pGeom)
    {
        pGeom->SetAppCulled(bIsHidden);
        pCurNode->AttachChild(pGeom);
    }
    CHECK_MEMORY();

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
void NiMAXHierConverter::Init()
{
    assert(m_NodeHTab.GetNumHashed() == 0);
}

//---------------------------------------------------------------------------
void NiMAXHierConverter::Shutdown()
{
    // cleanup the node hash table
    m_NodeHTab.Reset();
}
//---------------------------------------------------------------------------
const char* NiMAXHierConverter::GetCurrentExportObjectName()
{
    return ms_strCurrentName;
}
//---------------------------------------------------------------------------

