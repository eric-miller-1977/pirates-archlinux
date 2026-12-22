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
#ifdef NI_IK

#include "MaxImmerse.h"
#include "NiIKMaster.h"
#include "NiMAXIKConverter.h"

//---------------------------------------------------------------------------
NiTMap<IKMasterControl*, NiIKMaster*> NiMAXIKConverter::ms_MasterMap;
NiTMap<NiIKGoal*, TCHAR*> NiMAXIKConverter::ms_PinNodeMap;
NiTMap<NiAVObject*, TSTR> NiMAXIKConverter::ms_EEParentMap;
int NiMAXIKConverter::ms_iIKSolver = 0;
int NiMAXIKConverter::ms_iIKSolveMode = 0;


#include "NiMAXHierConverter.h"

// Standard MAX includes
#include "ikctrl.h"
#include "interpik.h"
#include "dummy.h"

// Includes provied by Kinetix for accessing IK information

#include "KTXikslaveclipobject.h"

#include <NiIKJointEnum.h>
#include <NiIKController.h>
#include <NiIKSolver.h>
#include <NiIKCCDSolver.h>
#include <NiIKJtSolver.h>

class IKSlaveClipObject;

#define DRAW_CUBES

#ifdef DRAW_CUBES
void MakeCube(NiNode *, float fScale = 10.0f);
#endif 



//---------------------------------------------------------------------------

inline void SetIKParams(
    NiIKController *pIKCtrl, 
    NiIKJointEnum j,
    float min, float max,
    float springto, float tens, float damp,
    bool enable, bool limit, bool ease, bool doSpring)
{
    // Joint min and max
    pIKCtrl->SetLimits(j, min, max);
    // Spring back position (radians or linear measure)
    pIKCtrl->SetSpringBack(j, springto);
    // Spring tension (apparently 1/50 of what appears in 3DSMax rollout)
    pIKCtrl->SetTension(j, tens);
    // Damping factor (0.0-1.0)
    pIKCtrl->SetDamping(j, damp);

    // Various booleans 
    pIKCtrl->SetEnabled(j, enable);
    pIKCtrl->SetLimited(j, limit);
    pIKCtrl->SetEase(j, ease);
    pIKCtrl->SetSpring(j, doSpring);

}
//---------------------------------------------------------------------------
    
inline void ConvertIKParams(
    IKSlaveClipObject *clip,
    NiIKController *pIKCtrl,
    int start, int end)
{
    for (int i = start; i<end; i++)
    {
        NiIKJointEnum j = NiIKJointEnum(i);
        SetIKParams(
            pIKCtrl, j, clip->min[i], clip->max[i],
            clip->spring[i], clip->stens[i], clip->damping[i],
            clip->Active(i),
            clip->Limited(i),
            clip->Ease(i),
            clip->Spring(i));
    }
}

//---------------------------------------------------------------------------
inline void ConvertIKParams(
    StdIKClipObject *clip,
    NiIKController *pIKCtrl,
    int start, int end)
{
    for (int i = start; i<end; i++)
    {
        NiIKJointEnum j = NiIKJointEnum(i);
        JointParams *jp = clip->jp;
        SetIKParams(
            pIKCtrl, j, jp->min[i], jp->max[i],
            jp->spring[i], jp->stens[i], jp->damping[i],
            jp->Active(i)!=0, jp->Limited(i)!=0, 
            jp->Ease(i)!=0, jp->Spring(i)!=0);
    }
}
    
//---------------------------------------------------------------------------
// **************************************************************************
//  This function inspired in large part by:
//  MAX ASCII Export example
//  By Christer Janson of Kinetix Development
// **************************************************************************
unsigned int *DCG_GetIKSlaveCont(INode *pNode)
{
    return 0;
}
IKSlaveClipObject *DCG_CopyIKParams(unsigned int *pFromCtrl,int which)
{
    return 0;
}

static void ConvertPosOrRot(
    INode* node, NiIKController *pIKCtrl,
    int POS_OR_ROT, Control *pos_or_rot_Cont)
{
    Control* cont;
        
    unsigned int *pIKSlaveCont;
    TSTR classname;

    int start = (POS_OR_ROT==COPYPASTE_IKPOS) ? 0 : 3;
    int end = start + 3;
    
    // let's try the Position or Rotation controller passed in
    cont = pos_or_rot_Cont;
    if (cont) {
        GetCOREInterface()->SelectNode(node);
        node->GetTMController()->GetClassName(classname); 
                
        // will it allow me to copy its IKPARMS?
        if (cont->CanCopyIKParams(POS_OR_ROT))
        {
            if (!strncmp(classname,"IK Controller",13 ) &&
                (pIKSlaveCont = DCG_GetIKSlaveCont(node))) 
            {
                // Lets try asking the TMController directly
                // instead for the IKParams. 
                IKSlaveClipObject *clip = 
                    DCG_CopyIKParams(pIKSlaveCont, POS_OR_ROT);
                ConvertIKParams(clip, pIKCtrl, start, end);
                clip->DeleteThis();
            } // got an IKSlaveINterface
            else {
                StdIKClipObject *clip = 
                    (StdIKClipObject *)cont->CopyIKParams(POS_OR_ROT);
                ConvertIKParams(clip, pIKCtrl, 0, 3);
                clip->DeleteThis();
            }
        }
        else
        {
            // couldn't copy the controller's IKParams
        }
    }  // end got a controller 

    // TRY TM Controller 
    else if ( (cont = node->GetTMController()))
    {
        // Did not find a Position controller
        // but found a TM Controller instead
        GetCOREInterface()->SelectNode(node);
        cont->GetClassName(classname); 
                        
        // is it an IK Controller? 
        if (strncmp(classname,"IK Controller",13 ) == 0 &&
            (pIKSlaveCont = DCG_GetIKSlaveCont(node)) )
        {                                        
            // DCG_GetClassName(pIKSlaveCont, classname);
                                        
                // Lets try asking the TMController directly 
                // instead for the IKParams. 

            IKSlaveClipObject *clip = 
                DCG_CopyIKParams(pIKSlaveCont,POS_OR_ROT);
            ConvertIKParams(clip, pIKCtrl, start, end);
            clip->DeleteThis();

        } // got an IKSlaveInterface
        else if (cont->CanCopyIKParams(POS_OR_ROT)) 
        {
            // it's not an IK Controller but IK params can be copied
            IKSlaveClipObject *clip = 
                (IKSlaveClipObject *)cont->CopyIKParams(POS_OR_ROT);
            ConvertIKParams(clip, pIKCtrl, start, end);
            clip->DeleteThis();
        } 
    }
}

//---------------------------------------------------------------------------
int NiMAXIKConverter::Convert(NiIKController *pIKCtrl, INode* node)
{
    Control *cont = node->GetTMController();
    Control *pPCont;
    Control *pRCont;
    if (cont) 
    {
        //  Handle Position Controller
        pPCont = cont->GetPositionController();
        ConvertPosOrRot(node, pIKCtrl, COPYPASTE_IKPOS, pPCont);

        //  Handle Rotation Controller
        pRCont = cont->GetRotationController();
        ConvertPosOrRot(node, pIKCtrl, COPYPASTE_IKROT, pRCont);
    }

    //
    //  Handle other stuff found on some IK controllers
    //
    if (node->TestAFlag(A_INODE_IK_TERMINATOR)) 
        pIKCtrl->SetTerminating(true);

    pIKCtrl->SetPrecedence((int)node->GetProperty(PROPID_PRECEDENCE));

    NiIKGoal *pIKGoal = 0; // set by ConvertGoal if there is one
    ConvertGoal(pIKGoal, pIKCtrl, node);

    // Get master controller if any.
    // It's OK to have no master controller, just means you're 
    // dead weight and won't be doing any IK solving.  
    IKMasterControl *pMaster = 0;
    if (cont->ClassID() == IKSLAVE_CLASSID)
        pMaster = ((IKSlaveControl*)(cont))->GetMaster();
    if (!pMaster && pPCont && pPCont->ClassID() == IKSLAVE_CLASSID)
        pMaster = ((IKSlaveControl*)(pPCont))->GetMaster();
    if (!pMaster && pRCont && pRCont->ClassID() == IKSLAVE_CLASSID)
        pMaster = ((IKSlaveControl*)(pRCont))->GetMaster();

    if (pMaster) {
        unsigned int *pSlave;
        pSlave = DCG_GetIKSlaveCont(node);

        ConvertInitialPose(pIKCtrl, node, pMaster);

        NiIKMaster *pNiMaster;
        if (!ms_MasterMap.GetAt(pMaster, pNiMaster))
        {
            pNiMaster = new NiIKMaster(CreateSolver());
            // set master related properties
            // (solver iterations, solution error tolerances etc)
            pNiMaster->GetSolver()->SetSolveFromPrevious(SolveFromPrev());
            pNiMaster->SetTranslationTolerance(
                pMaster->GetPosThresh());
            pNiMaster->SetRotationTolerance(
                pMaster->GetRotThresh());
            pNiMaster->GetSolver()->SetSolverIterations(
                pMaster->GetIterations());
            ms_MasterMap.SetAt(pMaster, pNiMaster);
        }    
        assert(pNiMaster);
        pNiMaster->AttachController(pIKCtrl);
        if (pIKGoal) pNiMaster->AttachGoal(pIKGoal);
        pIKCtrl->SetBeginKeyTime(pMaster->GetStartTime() * SECONDSPERTICK);
        pIKCtrl->SetEndKeyTime(pMaster->GetEndTime() * SECONDSPERTICK);
    }

#ifdef DRAW_CUBES
    NiNode *cubeNode = NiDynamicCast(NiNode, pIKCtrl->GetTarget());
    MakeCube(cubeNode);
#endif

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
// The Max2.5 implementation of INode::GetUserPropString has a bug which
// causes it to truncate the prop string at the first space character
static bool GetMaxUserPropString(INode *pNode, TSTR pProp, TSTR& pVal)
{
    TSTR pPropBuf;
    pNode->GetUserPropBuffer(pPropBuf);
    unsigned int uiBufLen = _tcslen(pPropBuf);
    if (uiBufLen == 0) return false;
    unsigned int uiKeyLen = _tcslen(pProp);
    while (1) {
        TCHAR* pMatch = _tcsstr(pPropBuf, pProp);
        if (!pMatch) return false;
        // check that match is at beginning of buf or previous char was \n
        if (pMatch!=pPropBuf && pMatch[-1] != _T('\n')) {
            pPropBuf += pMatch + uiKeyLen;
            continue;
        }
        // skip whitespace
        pMatch = pMatch + uiKeyLen;
        while (*pMatch == _T(' '))
            pMatch++;
        // and check that end of match is an '=' sign
        if (*pMatch != _T('=')) {
            pPropBuf = pMatch;
            continue;
        }
        pMatch++;
        while (*pMatch == _T(' '))
            pMatch++;
        // find end of property value
        TCHAR* pPropEnd = _tcschr(pMatch, _T('\n'));
        if (pPropEnd) {
            pVal.Resize(pPropEnd-pMatch);
            _tcsncpy(pVal, pMatch, pPropEnd-pMatch-1);
            pVal[pPropEnd-pMatch-1] = '\0';
        }
        else {
            unsigned int uiPropLen = _tcslen(pMatch);
            pVal.Resize(uiPropLen+1);
            _tcscpy(pVal, pMatch);
        }
        return true;
    }    
}

//---------------------------------------------------------------------------

int NiMAXIKConverter::ConvertGoal(NiIKGoal *&pIKGoal, 
                                  NiIKController *pIKCtrl, 
                                  INode* pNode)
{
    // There are two kinds of goals in MAX: pin nodes and end effectors.
    // If a pin nodes is set, it takes precedence over an end effector.
    // So we just ignore the end effector.  If there is a pin node, any
    // animation keys that guide the IK goal are present on the pin node 
    // itself.
    //
    // End effectors are only used with MAX bones.  For an end effector, 
    // the animation keys that direct the goal are actually on the bone
    // itself.

    if (pNode->GetProperty(PROPID_PINNODE)) {
        // make a goal with no follow node and 
        // put it in a list to be resolved later

        pIKGoal = new NiIKGoal;
        pIKGoal->SetEffector(pIKCtrl);
        INode *pPinNode = (INode*)pNode->GetProperty(PROPID_PINNODE);
        ms_PinNodeMap.SetAt(pIKGoal, pPinNode->GetName());

        // Look for pin nodes (aka bound or follow nodes) 
        // Make an NiIKGoal & associated AnimNode out of the keys
        bool enable = pNode->TestAFlag(A_INODE_IK_POS_PINNED)?true:false;
        pIKGoal->SetGoalEnabled(X_POS, 
            enable && pNode->GetTaskAxisState(0, 0));
        pIKGoal->SetGoalEnabled(Y_POS,
            enable && pNode->GetTaskAxisState(0, 1));
        pIKGoal->SetGoalEnabled(Z_POS,
            enable && pNode->GetTaskAxisState(0, 2));

        enable = pNode->TestAFlag(A_INODE_IK_ROT_PINNED)?true:false;
        pIKGoal->SetGoalEnabled(X_ROT,
            enable && pNode->GetTaskAxisState(1, 0));
        pIKGoal->SetGoalEnabled(Y_ROT,
            enable && pNode->GetTaskAxisState(1, 1));
        pIKGoal->SetGoalEnabled(Z_ROT,
            enable && pNode->GetTaskAxisState(1, 2));

        // the relative offset from pNode to its pin in world space
        Point3 *posn = (Point3*)pNode->GetProperty(PROPID_RELPOS);
        if (posn)
        {
            // Gamebryo's idea of relative offset is opposite of Max's.
            NiPoint3 niOffset(-posn->x, -posn->y, -posn->z);
            pIKGoal->SetRelativeTranslate(&niOffset);
        }

        // the relative quaternion from pNode to its pin in world space
        Quat *rotate = (Quat*)pNode->GetProperty(PROPID_RELROT);
        if (rotate)
        {
            // Gamebryo's idea of relative rotation is opposite of Max's.
            NiQuaternion 
                niRotQuat(rotate->w, -rotate->x, -rotate->y, -rotate->z);
            NiMatrix3 niRot;
            niRotQuat.ToRotation(niRot);
            pIKGoal->SetRelativeRotate(&niRot);
        }

        pIKGoal->SetTranslateWeight(pNode->GetPosTaskWeight());
        pIKGoal->SetRotateWeight(pNode->GetRotTaskWeight());

        return (W3D_STAT_OK);
    }

    // Check for MAX end effector (signalled by Key Control Interface)
    Control *pC = pNode->GetTMController();
    if (!pC) return (W3D_STAT_OK);
    Control *pPCont = pC->GetPositionController();
    Control *pRCont = pC->GetRotationController();

    if ((pPCont && GetKeyControlInterface(pPCont)) ||
        (pRCont && GetKeyControlInterface(pRCont)))
    {
        // MAXAnimationConverter knows to give animaiton keys 
        // that it converts to an IKGoal that has a follow node.
        // It ignores IKGoals that don't 
        pIKGoal = new NiIKGoal;
        pIKGoal->SetEffector(pIKCtrl);
        bool enable = (pPCont && GetKeyControlInterface(pPCont));
        pIKGoal->SetGoalEnabled(X_POS, enable);
        pIKGoal->SetGoalEnabled(Y_POS, enable);
        pIKGoal->SetGoalEnabled(Z_POS, enable);
        enable = (pRCont && GetKeyControlInterface(pRCont));
        pIKGoal->SetGoalEnabled(X_ROT, enable);
        pIKGoal->SetGoalEnabled(Y_ROT, enable);
        pIKGoal->SetGoalEnabled(Z_ROT, enable);

#if 0  
        // I don't believe these are apropos to end effectors
        DWORD sbits = pNode->GetTaskAxisStateBits();
        for (int i=0; i<3; i++) {
            int val0 = pNode->GetTaskAxisState(0/*pos*/, i);
            int val1 = pNode->GetTaskAxisState(1/*rot*/, i);
        }
#endif

        NiNode *pFollowNode = new NiNode;
        // NOTE: In some cases several goals might be actually following
        //  the same node.  We could save some memory in those cases by
        //  checking to see if there already is a follow node that has the
        //  same rotation and translation at all times.
#if _DEBUG
        // DEBUG AID: name the follow objects after their follower
        const char *pFollowName = pIKCtrl->GetTarget()->GetName();
        if (pFollowName) {
            char bigbuf[256];
            sprintf(bigbuf, "%s Leader", pFollowName);
            pFollowNode->SetName(bigbuf);
        }
#endif
        pIKGoal->SetFollowNode(pFollowNode);

        // MAX doesn't have a way to find the parent of an end effector, 
        // So generally we assume the end effector keys are in World space.
        // But as a workaround,  we allow a user to set a user property of 
        // the form "NiParent=<parent object name>".
        // Max2.5's UI doesn't let you set properties on Bones (or dummy 
        // objects) directly, so we also let you attach a dummy child 
        // to the Bone.  The name of that dummy specifies the EE parent if
        // it has the form "NiParent=<the parent>"
        
        // While Max2.5's UI does not let you set user props on Bones,
        // MAXScript does.  A script is available to make the process
        // of setting the EE parent property on many nodes easier.

        TSTR pName;
        // The buggy max 2.5 implementation of GetUserPropString only
        // returns the user prop string up to the first space
        // if (pNode->GetUserPropString(_T("NiParent"), pName))
        if (GetMaxUserPropString(pNode, _T("NiParent"), pName))
        {
            ms_EEParentMap.SetAt(pFollowNode, pName);
        }
        else // check children of pNode
        {
            bool bFound = false;
            for (int i=0; i<pNode->NumberOfChildren(); i++)
            {
                INode *pChild = pNode->GetChildNode(i);
                pName = pChild->GetName();
                if (!_tcsncmp(pName, _T("NiParent="), 9))
                {
                    bFound = true;
                    ms_EEParentMap.SetAt(pFollowNode, pChild->GetName()+9);
                    break;
                }
            }
            if (!bFound)
                ms_EEParentMap.SetAt(pFollowNode, (char*)0);
        }
    }

    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
void NiMAXIKConverter::ConvertInitialPose(
    NiIKController *pIKCtrl, INode *node, IKMasterControl *pMaster)
{
    // Stash the iteration limit and temporarily set it to zero
    // so we can get the resting pose.

    // The ExportTheFunc project from the DCG at Discreet has functions
    // to get the initial translate and rotate, but the rotation getter
    // does not work.

    int iSaveIters = pMaster->GetIterations();
    pMaster->SetIterations(0);
    node->InvalidateTM();

    const TimeValue t = 0;  // It really doesn't matter
    Point3 unityScale(1.0,1.0,1.0);
    ScaleValue maxScale(unityScale);
    ScaleInfo Scale;
    Scale.scale = maxScale; Scale.bIsIdent = true;
    Matrix3 tm = NiMAXHierConverter::GetLocalTM(node, t, &Scale);
    AffineParts parts;
    decomp_affine(tm, &parts);

    NiPoint3 initPos(parts.t.x, parts.t.y, parts.t.z);
    pIKCtrl->SetInitialTranslate(initPos);

    // Gamebryo Rotation is inverse of Max's
    NiQuaternion rotquat(parts.q.w, -parts.q.x, -parts.q.y, -parts.q.z);
    NiMatrix3 initRot;
    rotquat.ToRotation(initRot);
    pIKCtrl->SetInitialRotate(initRot);

    NiAVObject *pTarg = (NiAVObject*)pIKCtrl->GetTarget();
    if (pTarg) { 
        pTarg->SetTranslate(initPos); 
        pTarg->SetRotate(initRot);
    }

    // Restore iteration limit
    pMaster->SetIterations(iSaveIters);
    node->InvalidateTM();

}

//---------------------------------------------------------------------------

void NiMAXIKConverter::Finish(NiNode *pSceneRoot)
{
    assert (pSceneRoot);
    if (!pSceneRoot) return;

    // resolve any deferred pin nodes of an IKGoal.
    // Happens because we don't know the NiNode that corresponds
    // to the MAX pin node at conversion time.

    NiTMapIterator pos = ms_PinNodeMap.GetFirstPos();
    while ( pos )
    {
        NiIKGoal *pGoal;
        TCHAR *pName;
        ms_PinNodeMap.GetNext(pos,pGoal,pName);
        if (!pGoal || !pName) 
            continue;

        // Lookup the NiNode that this INode was converted to.
        pGoal->SetFollowNode(pSceneRoot->GetObjectByName(pName));
    }
    ms_PinNodeMap.RemoveAll();

    // Resolve MAX End Effectors.
    // Lookup the EE parent by name that was specified in user props 
    // or make follow node child of scene root if no name specified.
    //
    // NOTE: This is a work-around for not being able to get the parent
    // of an end effector directly out of MAX.

    pos = ms_EEParentMap.GetFirstPos();
    while ( pos )
    {
        NiAVObject *pFollow;
        TSTR pName;
        ms_EEParentMap.GetNext(pos,pFollow,pName);
        if (!pFollow)
            continue;

        // Lookup the NiNode that the EE parent node was converted to.
        NiAVObject *pEEParent;
        if (pName && (pEEParent = pSceneRoot->GetObjectByName(pName))
            && NiIsKindOf(NiNode, pEEParent))
            ((NiNode*)pEEParent)->AttachChild(pFollow);
        else {
            pSceneRoot->AttachChild(pFollow);
        }
    }
    ms_EEParentMap.RemoveAll();

    ms_MasterMap.RemoveAll();
}
//---------------------------------------------------------------------------


NiIKSolver *NiMAXIKConverter::CreateSolver()
{
    if (ms_iIKSolver == 0)
        return new NiIKCCDSolver;
    else
        return new NiIKJtSolver;
}

//---------------------------------------------------------------------------

#endif