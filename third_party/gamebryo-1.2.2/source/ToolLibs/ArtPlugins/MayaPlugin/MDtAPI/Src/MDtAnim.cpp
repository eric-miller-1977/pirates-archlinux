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

// MDtAnim.cpp
// The purpose of this module is to extend the functionality of MDt
// to support simple animations

// Precompiled Headers
#include "MDtAPIPCH.h"



//#include "MDtAnim.h"
extern void BezierInterpolate(float *x, float *y, float time);

char szPlugType[10][16] = 
{
    "translateX",
    "translateY",
    "translateZ",
    "rotateX",
    "rotateY",
    "rotateZ",
    "scaleX",
    "scaleY",
    "scaleZ",
    "visibility"
};

float kMaxTan = 5729577.9485111479f;

#define XMASK 1
#define YMASK 2
#define ZMASK 4


//---------------------------------------------------------------------------
//   ANIMATION CONSTANTS
//---------------------------------------------------------------------------

MTime kANIMATION_START_TIME;
MTime kANIMATION_END_TIME;


// Same as SKeyInfo, but this structure is
// for when we collapse all three axis...

void LoadAnimationConstants()
{

#ifdef MAYA60
    kANIMATION_START_TIME = MAnimControl::animationStartTime();
    kANIMATION_END_TIME = MAnimControl::animationEndTime();
#else


    MStatus s;
    MString sValue;
    s = MGlobal::executeCommand(MString("currentUnit -q -t;"), sValue);

    assert(s == MS::kSuccess);

    if( strcmp(sValue.asChar(), "game") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kGames);
        kANIMATION_END_TIME.setUnit(MTime::kGames);
    }
    else if( strcmp(sValue.asChar(), "film") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kFilm);
        kANIMATION_END_TIME.setUnit(MTime::kFilm);
    }
    else if( strcmp(sValue.asChar(), "pal") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kPALFrame);
        kANIMATION_END_TIME.setUnit(MTime::kPALFrame);
    }
    else if( strcmp(sValue.asChar(), "ntsc") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kNTSCFrame);
        kANIMATION_END_TIME.setUnit(MTime::kNTSCFrame);
    }
    else if( strcmp(sValue.asChar(), "show") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kShowScan);
        kANIMATION_END_TIME.setUnit(MTime::kShowScan);
    }
    else if( strcmp(sValue.asChar(), "palf") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kPALField);
        kANIMATION_END_TIME.setUnit(MTime::kPALField);
    }
    else if( strcmp(sValue.asChar(), "ntscf") == 0)
    {
        kANIMATION_START_TIME.setUnit(MTime::kNTSCField);
        kANIMATION_END_TIME.setUnit(MTime::kNTSCField);
    }
    else 
    {
        char szBuffer[512];
        sprintf(szBuffer,
			"Error Reading current working unit for time: %s is "
            "not supported.\n", sValue.asChar());
        DtExt_Err(szBuffer);
    }

    // Get the Animation Start Time
    double dValue;
    s = MGlobal::executeCommand(MString("playbackOptions -q -ast;"), dValue);

    assert(s == MS::kSuccess);
    kANIMATION_START_TIME.setValue(dValue);

    // Get the Animation End Time
    s = MGlobal::executeCommand(MString("playbackOptions -q -aet;"), dValue);

    assert(s == MS::kSuccess);
    kANIMATION_END_TIME.setValue(dValue);

#endif
}



//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
typedef struct SCombinedKeyInfo
{
    int m_iOrigIndex[3];        // Indexs into uncombined key info.

    float m_fInTanSlope[3];
    float m_fOutTanSlope[3];
    float m_fInWeight[3];
    float m_fOutWeight[3];

    float m_fKeyTime;
    double m_dValue[3];

    SCombinedKeyInfo(void);
} SCombinedKeyInfo;
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
SCombinedKeyInfo::SCombinedKeyInfo(void)
{
    for (int i=0; i<3; i++)
    {
        m_iOrigIndex[i]     = -1;
        m_fInTanSlope[i]    = 0;
        m_fOutTanSlope[i]   = 0;
        m_dValue[i]         = 0;
    }
    m_fKeyTime = 0.0f;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
class kCombinedAnimCurveInfo
{
    public:
        bool    bInUse;
        bool    bIsWeighted;
        MString msTypeName;
        MString msName;

        unsigned int m_NumKeyFrames;

        SCombinedKeyInfo *pKeyInfo;

        MFnAnimCurve::AnimCurveType eCurveType;

        kCombinedAnimCurveInfo(void);
        ~kCombinedAnimCurveInfo(void);
};
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
kCombinedAnimCurveInfo::~kCombinedAnimCurveInfo(void)
{
    if (pKeyInfo)
        delete [] pKeyInfo;
    pKeyInfo = NULL;
}
//---------------------------------------------------------------------------
kCombinedAnimCurveInfo::kCombinedAnimCurveInfo(void)
{
    bInUse = false;
    pKeyInfo = NULL;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
typedef struct SKeyInfo
{
    int m_iCombIndex;       // Indices into Combined key info.

    MFnAnimCurve::TangentType   m_eInTangentType;
    MFnAnimCurve::TangentType   m_eOutTangentType;

    float m_fInTanX;
    float m_fInTanY;
    float m_fOutTanX;
    float m_fOutTanY;

    float m_fInWeight;
    float m_fOutWeight;

    float m_fKeyTime;
    double m_dValue;

    SKeyInfo(void);
} SKeyInfo;
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
SKeyInfo::
SKeyInfo(void)
{
    m_iCombIndex        = -1;
    m_fKeyTime          = 0.0f;
    m_dValue            = 0.0f;
    m_fInTanX           = 0.0f;
    m_fInTanY           = 0.0f;
    m_fOutTanX          = 0.0f;
    m_fOutTanY          = 0.0f;
}
//---------------------------------------------------------------------------
class kAnimCurveInfo
{
    public:
        bool    bInUse;
        bool    bIsWeighted;
        MString msTypeName;
        MString msName;

        unsigned int m_NumKeyFrames;

        SKeyInfo *pKeyInfo;

        MFnAnimCurve::AnimCurveType eCurveType;

        kAnimCurveInfo(void);
        ~kAnimCurveInfo(void);
};
//---------------------------------------------------------------------------
kAnimCurveInfo::~kAnimCurveInfo(void)
{
    if (pKeyInfo)
        delete [] pKeyInfo;
    pKeyInfo = NULL;
}
//---------------------------------------------------------------------------
kAnimCurveInfo::kAnimCurveInfo(void)
{
    bInUse = false;
    pKeyInfo = NULL;
    m_NumKeyFrames = 0; 
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
class kDtAnimInfo
{
    public:
        kAnimCurveInfo          **m_ppModelAnimCurve;
        kCombinedAnimCurveInfo  **m_ppCombinedModelAnimCurve;

        int m_iComponents;

        kDtAnimInfo(void);
        ~kDtAnimInfo(void);
        void AnimNew(void);
        void Reset(void);
        void ArchiveAnimInfoFromPlug( int iComponentID, 
                             MFnDependencyNode &transformDependNode,
                             int iPlugType );
        void CombineKeyFrames(int iComponentID, int iGroup);

        void MergeTransAxis(kCombinedAnimCurveInfo *pCCurves,
               kAnimCurveInfo *pCurves, int *pTags, unsigned int *pTotalCnt, 
               int axis, int iComponentID); 

        void EvalTangentsAndPos(int iComponentID, int iGroup, int iAxis, 
            int iMask, int *pTags,MFnAnimCurve *pAC);
        
        void InterpolateHermite(SKeyInfo *pLeft,SKeyInfo *pRight,
                 SCombinedKeyInfo *pMiddle, int iAxis);
        void InterpolateBezier(SKeyInfo *pLeft,SKeyInfo *pRight,
                 SCombinedKeyInfo *pMiddle, int iAxis);

    protected:

        class BakedAnimCurve
        {
        public:
            MObject m_kObject;
            int m_iPlugType;
            MPlug m_kPlug;
            MFnAnimCurve m_kCurve;
        };

        BakedAnimCurve* m_kBakedCurves;
        unsigned int m_uiNumBakedAnimations;

        void RemoveSingleKeyEulerRotations(int iComponentID);
        void AllocateBakedAnimationCurves();
        void CreateBakedAnimationCurves();
        void DeleteBakedAnimationCurves();
        bool GetBakedAnimationCurve(MObject kObject, int iCurveType, 
            MFnAnimCurve **pAnimCurve);

        bool GetBakedAnimationCurve(int iComponentID, int iCurveType, 
            MFnAnimCurve **pAnimCurve);

};
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool DtExt_GetAnimCurve(MObject MTransform, const char* pcPlugName, 
    MFnAnimCurve **pAnimCurve, bool& bBake)
{
    MStatus status;
    MFnDependencyNode transformDependNode(MTransform,&status);

    if (status!=MS::kSuccess)
        return false;

    // Find the plug
    MPlug transPlug = transformDependNode.findPlug(pcPlugName, &status);

    if (status!=MS::kSuccess)
        return false;

    MPlugArray plugArr;
    MPlug destPlug;
    MObject destNodeObj;

    // If the plug isn't connected it isn't animated
    if (!transPlug.isConnected()) 
    {
        // Check for a parent plug connection
        if (!transPlug.isChild())
        {
            return false;
        }

        MPlug kParent = transPlug.parent();

        // See if the parent is connected to something
        kParent.connectedTo(plugArr, true, false, &status);

        if (plugArr.length() != 1)
            return false;

        destPlug = plugArr[0];
        destNodeObj = destPlug.node();

        // Find the plug index for the transPlug
        unsigned int uiIndex = 0;
        for(uiIndex = 0; uiIndex < kParent.numChildren(); uiIndex++)
        {
            if (kParent.child(uiIndex) == transPlug)
            {
                break;
            }
        }

        if (uiIndex == kParent.numChildren())
            return false;

        // Set the destPlug to be the appropriate child
        destPlug = destPlug.child(uiIndex, &status);

        if( status != MS::kSuccess)
            return false;
    }
    else
    {
        transPlug.connectedTo(plugArr, true, false, &status);

        if (plugArr.length() != 1)
        {
            //if length > 1, plug assigned to multiple shapes?  Not supported
            assert(0);
            return false;
        }

        destPlug = plugArr[0];
        destNodeObj = destPlug.node();
    }


    char szBuffer[256];
    MFnDependencyNode DestNode(destNodeObj,&status);
    strcpy(szBuffer, destNodeObj.apiTypeStr());
    strcpy(szBuffer, DestNode.name().asChar());

    // Check for a character
    if (destNodeObj.hasFn(MFn::kCharacter))
    {
        destPlug.connectedTo(plugArr, true, false, &status);

        if (plugArr.length() == 1)
        {
            destPlug = plugArr[0];
            destNodeObj = destPlug.node();
        }
    }


    DestNode.setObject(destNodeObj);
    strcpy(szBuffer, destNodeObj.apiTypeStr());
    strcpy(szBuffer, DestNode.name().asChar());

    // Check for a Handle
    if (destNodeObj.hasFn(MFn::kTransform))
    {
        destPlug.connectedTo(plugArr, true, false, &status);

        if (plugArr.length() == 1)
        {
            destPlug = plugArr[0];
            destNodeObj = destPlug.node();
        }
    }

    DestNode.setObject(destNodeObj);
    strcpy(szBuffer, destNodeObj.apiTypeStr());
    strcpy(szBuffer, DestNode.name().asChar());

    if (destNodeObj.hasFn(MFn::kAnimCurve))
    {
        *pAnimCurve = new MFnAnimCurve(destNodeObj,&status);
        if (status!=MS::kSuccess)
            return false;

        // Check for Animation Curves we recognice and can convert directly
        if (((*pAnimCurve)->animCurveType() == MFnAnimCurve::kAnimCurveTA) ||
            ((*pAnimCurve)->animCurveType() == MFnAnimCurve::kAnimCurveTL) ||
            ((*pAnimCurve)->animCurveType() == MFnAnimCurve::kAnimCurveTU))
        {
            bBake = false;
        }
        else
        {
            delete *pAnimCurve;
            *pAnimCurve = NULL;
            bBake = true;
        }
    }
    else
    {
        // We are connected but we can't resolve to what so we should bake.
        bBake = true;
    }

    return true;
}
//---------------------------------------------------------------------------
bool DtExt_GetAnimCurve(int iComponentID, int iCurveType, 
    MFnAnimCurve **pAnimCurve)
{
    // Get a particular animcurve from a shape...
    MObject mobject;
    
    int iResult = gMDtObjectGetTransform(iComponentID, mobject);

    if (iResult==false) 
        return false;

    bool bBake = false;
    if (!DtExt_GetAnimCurve(mobject, szPlugType[iCurveType], pAnimCurve, 
        bBake))
        return false;

    // only return true if we found the curve
    return (*pAnimCurve != NULL);

}
//---------------------------------------------------------------------------
kDtAnimInfo::~kDtAnimInfo(void)
{
    // Allocate 10 TranslateXYZ, RotateXYZ, ScaleXYZ, Visibility
    // for each model.
    Reset();
}
//---------------------------------------------------------------------------
void kDtAnimInfo::Reset(void)
{
    if (m_ppModelAnimCurve)
    {
        for(int i=0; i<m_iComponents; i++)
        {
            // 10 elements
            kAnimCurveInfo *pCurves = m_ppModelAnimCurve[i];
            if (pCurves)
                delete [] pCurves;
            pCurves = NULL;
        }
        delete [] m_ppModelAnimCurve;
    }
    m_ppModelAnimCurve = NULL;

    if (m_ppCombinedModelAnimCurve)
    {
        for(int i=0; i<m_iComponents; i++)
        {
            // 10 elements
            kCombinedAnimCurveInfo *pCurves = m_ppCombinedModelAnimCurve[i];
            if (pCurves)
                delete [] pCurves;
            pCurves = NULL;
        }
        delete [] m_ppCombinedModelAnimCurve;
    }
    m_ppCombinedModelAnimCurve = NULL;

    m_iComponents = 0;
}
//---------------------------------------------------------------------------
kDtAnimInfo::kDtAnimInfo(void)
{
    m_iComponents = 0;
    m_ppModelAnimCurve          = NULL;
    m_ppCombinedModelAnimCurve  = NULL;

    m_kBakedCurves = NULL;
    m_uiNumBakedAnimations = 0;
}
//---------------------------------------------------------------------------
void kDtAnimInfo::AnimNew(void)
{

    // LOAD THE ANIMATION CONSTANTS
    LoadAnimationConstants();


    MStatus status;
    // For every shape we have in MDt
    // We will grab it's transform node
    // and pass it on to DtProcessAnimations

    // Animation Info will be accessable by shapeID

    m_iComponents = gMDtObjectGetUsed();

    if (m_iComponents < 1)
        return;

    // This shouldn't be done unless there is animations...
    // we will have to come back to make this more efficient
    m_ppModelAnimCurve = new kAnimCurveInfo*[m_iComponents];
    int i=0;
    for (; i<m_iComponents; i++)
        m_ppModelAnimCurve[i] = NULL;

    // Allocate the "BAKED" ANIMATIONS
    AllocateBakedAnimationCurves();

    // Create the "BAKED" ANIMATIONS
    CreateBakedAnimationCurves();
    

    int iComponentID=0;
    for (; iComponentID < m_iComponents; iComponentID++)
    {
        MObject mobject;
        int bResult = gMDtObjectGetTransform(iComponentID, mobject);

        if (bResult==false)
        {
            assert(bResult);
            return;
        }

        MFnDependencyNode transformDependNode(mobject,&status);

        for (int iPlugType =0; iPlugType <10; iPlugType++)
        {
            ArchiveAnimInfoFromPlug( iComponentID, transformDependNode, 
                iPlugType );
        }

        RemoveSingleKeyEulerRotations(iComponentID);
    }

    // This shouldn't be done unless there is animations...
    // we will have to come back to make this more efficient
    m_ppCombinedModelAnimCurve = new kCombinedAnimCurveInfo*[m_iComponents];
    for (i=0; i<m_iComponents; i++)
        m_ppCombinedModelAnimCurve[i] = NULL;

    for (iComponentID=0; iComponentID < m_iComponents; iComponentID++)
    {
        assert(m_ppCombinedModelAnimCurve[iComponentID]==NULL);

        // allocate space for TranslationXYZ, RotationXYZ, ScaleXYZ)
        m_ppCombinedModelAnimCurve[iComponentID] = 
            new kCombinedAnimCurveInfo[3]; 

        // Now Combine our keyframes which may be different on different 
        // axis into one set of keyframes (one set for translation, one 
        // for rotation...)
        CombineKeyFrames(iComponentID,0); // Translation
        //CombineKeyFrames(iShapeID,1); // Rotation
        //CombineKeyFrames(iShapeID,2); // Scale
    }

    // DELETE the "BAKED" ANIMATIONS
    DeleteBakedAnimationCurves();

}
//---------------------------------------------------------------------------
void kDtAnimInfo::AllocateBakedAnimationCurves()
{
    MStatus kStatus;
    MPlugArray plugArr;

    // First Count the number of Baked Curves

    // Loop through each component
    for (int iComponentID=0; iComponentID < m_iComponents; iComponentID++)
    {
        MObject kObject;
        
        if (gMDtObjectGetTransform(iComponentID, kObject))
        {

// DEBUG BEGIN
/*
            MFnDependencyNode transformDependNode(kObject);
            char szBuffer[256];
            NiStrcpy(szBuffer, 256, transformDependNode.name().asChar());
            if (strcmp(szBuffer, "left_knee") == 0)
                int iFoo = 1;
*/
// DEBUG END

            // Examine each plug
            for(int iPlugType = 0; iPlugType < 10; iPlugType++)
            {
                MFnAnimCurve* pAnimCurve = NULL;
                bool bBake = false;

                if (DtExt_GetAnimCurve(kObject, szPlugType[iPlugType], 
                    &pAnimCurve, bBake) &&  bBake)
                {
                    m_uiNumBakedAnimations++;
                }

                // Delete the AnimCurve if one was created
                if (pAnimCurve)
                    delete pAnimCurve;
            }
        }
    }



    // Search for the ikHandles
    MItDag dagIterator( 
        MItDag::kDepthFirst,    // Traversal Type
        //MItDag::kBreadthFirst,    // Traversal Type
        MFn::kIkHandle,          // Filter - ie. what the iterator selects
        &kStatus );


    for( ; !dagIterator.isDone(); dagIterator.next() )
    {
        MFnIkHandle kIKHandle(dagIterator.item(), &kStatus);

        MDagPath kStartJoint;
        MDagPath kEndEffector;
       

        if ((kIKHandle.getStartJoint(kStartJoint) == MS::kSuccess) &&
            (kIKHandle.getEffector(kEndEffector) == MS::kSuccess))
        {
            // Start at the end effector and work our way up.
            MDagPath kCurrentPath = kEndEffector;
            kCurrentPath.pop();

            bool bFinished = false;

            // Verify the IK blend Value is near zero then the
            // IK Handle has no effect and we will skip it.
            MPlug kIKBlendPlug = kIKHandle.findPlug("ikBlend", &kStatus);
            if (kStatus == MS::kSuccess)
            {
                // Read the plug
                float fIKBlend = 0.0f;
                kIKBlendPlug.getValue(fIKBlend);

                // If the plug is near zero then we have finishe processing 
                // this IK handle
                if (fIKBlend <= 0.0001f)
                    bFinished = true;
            }

            while (!bFinished)
            {
                MFnDagNode kDagNode(kCurrentPath.node(), &kStatus);
                assert(kStatus == MS::kSuccess);

// DEBUG BEGIN
/*
                char szBuffer[256];
                NiStrcpy(szBuffer, 256, kDagNode.name().asChar());
                if (strcmp(szBuffer, "left_knee") == 0)
                    int iFoo = 1;
*/
// DEBUG EMD

                // Always sample joints connected to an IK Handle
                for(int iPlugType = 3; iPlugType <= 5; iPlugType++)
                {
                    m_uiNumBakedAnimations++;
                }

                bFinished = (kCurrentPath == kStartJoint);

                // Move to the next node up
                kCurrentPath.pop();
            }
        }
    }



    // Allocate the curves and then reset our counter
    m_kBakedCurves = NULL;

    if (m_uiNumBakedAnimations)
        m_kBakedCurves = new BakedAnimCurve[m_uiNumBakedAnimations];

}
//---------------------------------------------------------------------------
void kDtAnimInfo::CreateBakedAnimationCurves()
{
    if (m_uiNumBakedAnimations == 0)
        return;

    MStatus kStatus;
    MPlugArray plugArr;
    unsigned int uiNumBakedAnimations = 0;


    // Collect the infor
    // Loop through each component
    for (int iComponentID=0; iComponentID < m_iComponents; iComponentID++)
    {
        MObject kObject;
        
        if (gMDtObjectGetTransform(iComponentID, kObject))
        {
            MFnDependencyNode transformDependNode(kObject);

            // Examine each plug
            for(int iPlugType = 0; iPlugType < 10; iPlugType++)
            {
                MFnAnimCurve* pAnimCurve = NULL;
                bool bBake = false;

                if (DtExt_GetAnimCurve(kObject, szPlugType[iPlugType], 
                    &pAnimCurve, bBake) && bBake)
                {
                    m_kBakedCurves[uiNumBakedAnimations].m_kObject = kObject;
                    m_kBakedCurves[uiNumBakedAnimations].m_kPlug = 
                        transformDependNode.findPlug(szPlugType[iPlugType], 
                        &kStatus);;

                    m_kBakedCurves[uiNumBakedAnimations].m_iPlugType = 
                        iPlugType;

                    // Create the Curve
                    m_kBakedCurves[uiNumBakedAnimations].m_kCurve.create(
                        MFnAnimCurve::kAnimCurveTU, NULL, &kStatus);
                    uiNumBakedAnimations++;
                }

                // Delete the AnimCurve if one was created
                if (pAnimCurve)
                    delete pAnimCurve;

            }
        }
    }


    // Search for the ikHandles
    MItDag dagIterator( 
        MItDag::kDepthFirst,    // Traversal Type
        //MItDag::kBreadthFirst,    // Traversal Type
        MFn::kIkHandle,          // Filter - ie. what the iterator selects
        &kStatus );


    for( ; !dagIterator.isDone(); dagIterator.next() )
    {
        MFnIkHandle kIKHandle(dagIterator.item(), &kStatus);

        MDagPath kStartJoint;
        MDagPath kEndEffector;
        
        if ((kIKHandle.getStartJoint(kStartJoint) == MS::kSuccess) &&
            (kIKHandle.getEffector(kEndEffector) == MS::kSuccess))
        {

            MDagPath kCurrentPath = kEndEffector;
            kCurrentPath.pop();
            bool bFinished = false;

            // Verify the IK blend Value is near zero then the
            // IK Handle has no effect and we will skip it.
            MPlug kIKBlendPlug = kIKHandle.findPlug("ikBlend", &kStatus);
            if (kStatus == MS::kSuccess)
            {
                // Read the plug
                float fIKBlend = 0.0f;
                kIKBlendPlug.getValue(fIKBlend);

                // If the plug is near zero then we have finishe processing 
                // this IK handle
                if (fIKBlend <= 0.0001f)
                    bFinished = true;
            }


            while (!bFinished)
            {
                MObject kObject = kCurrentPath.node();
                MFnDagNode kNode(kObject);

// DEBUG BEGIN
/*
                char szBuffer[256];
                NiStrcpy(szBuffer, 256, kNode.name().asChar());
                if (strcmp(szBuffer, "left_knee") == 0)
                    int iFoo = 1;
*/
// DEBUG END

                // Sample the rotations
                for (int iPlugType = 3; iPlugType <=5; iPlugType++)
                {
                    MPlug transPlug = kNode.findPlug(
                        szPlugType[iPlugType], &kStatus);

                    // X, Y, and Z rotation for each
                    m_kBakedCurves[uiNumBakedAnimations].m_kObject = 
                        kObject;

                    m_kBakedCurves[uiNumBakedAnimations].m_kPlug = 
                        transPlug;

                    m_kBakedCurves[uiNumBakedAnimations].m_iPlugType = 
                        iPlugType;

                    // Create the Curve
                    m_kBakedCurves[uiNumBakedAnimations].m_kCurve.create(
                        MFnAnimCurve::kAnimCurveTU, NULL, &kStatus);

                    uiNumBakedAnimations++;
                }

                bFinished = (kCurrentPath == kStartJoint);
                kCurrentPath.pop();
            }
        }
    }

    // Get the Animation Range
    MTime kMinTime = kANIMATION_START_TIME;
    MTime kMaxTime = kANIMATION_END_TIME;
    MTime kCurrentTime = MAnimControl::currentTime();
    MTime kLoopTime = kMinTime;

    MTime::Unit kUnti = kMinTime.unit();
    double dValue;

    // Create a linear key for each plug for each frame.
    while (kLoopTime < kMaxTime)
    {
        MAnimControl::setCurrentTime(kLoopTime);

        for(unsigned int uiLoop = 0; uiLoop < uiNumBakedAnimations; uiLoop++)
        {
            m_kBakedCurves[uiLoop].m_kPlug.getValue(dValue);

            m_kBakedCurves[uiLoop].m_kCurve.addKey(kLoopTime, dValue, 
                MFnAnimCurve::kTangentLinear, MFnAnimCurve::kTangentLinear, 
                NULL, &kStatus);
        }

        kLoopTime++;
    }

}
//---------------------------------------------------------------------------
void kDtAnimInfo::DeleteBakedAnimationCurves()
{
    delete[] m_kBakedCurves;
    m_kBakedCurves = NULL;
    m_uiNumBakedAnimations = 0;
}
//---------------------------------------------------------------------------
bool kDtAnimInfo::GetBakedAnimationCurve(MObject kObject, int iCurveType,
    MFnAnimCurve **pAnimCurve)
{
    if (!m_kBakedCurves)
        return false;

    for(unsigned int uiLoop = 0; uiLoop < m_uiNumBakedAnimations; uiLoop++)
    {
        if ((m_kBakedCurves[uiLoop].m_kObject == kObject) &&
            (m_kBakedCurves[uiLoop].m_iPlugType == iCurveType))
        {
            *pAnimCurve = 
                new MFnAnimCurve(m_kBakedCurves[uiLoop].m_kCurve.object());
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool kDtAnimInfo::GetBakedAnimationCurve(int iComponentID, int iCurveType,
    MFnAnimCurve **pAnimCurve)
{
    MObject kObject;
    
    int iResult = gMDtObjectGetTransform(iComponentID, kObject);

    if (iResult==false) 
        return false;

    return GetBakedAnimationCurve(kObject, iCurveType, pAnimCurve);
}
//---------------------------------------------------------------------------
void kDtAnimInfo::ArchiveAnimInfoFromPlug( int iComponentID, 
    MFnDependencyNode &transformDependNode,
    int iPlugType )
{
    MStatus status;
    MPlug transPlug = 
        transformDependNode.findPlug(szPlugType[iPlugType], &status);

    MPlugArray plugArr;

//    char szBuffer2[256];
//    strcpy(szBuffer2, transformDependNode.name().asChar());

    kAnimCurveInfo *pCurves = m_ppModelAnimCurve[iComponentID];

    MFnAnimCurve* pAnimCurve = NULL;

    // Check for No animations
    if (!GetBakedAnimationCurve(transformDependNode.object(), iPlugType, 
        &pAnimCurve))
    {
        bool bBake = false;

        // Find the Animation Curve
        if (!DtExt_GetAnimCurve(transformDependNode.object(), 
            szPlugType[iPlugType], &pAnimCurve, bBake))
        {    
            return;
        }
    }


    // Make sure we found a curve
    if (!pAnimCurve)
        return;


    // Allocate the curves if they are needed
    if (pCurves == NULL)
    {
        // This is our first time... we know our shape is animated
        m_ppModelAnimCurve[iComponentID] = new kAnimCurveInfo[10];
        pCurves = m_ppModelAnimCurve[iComponentID];
    }




    // Info from AnimCurve
    pCurves = &pCurves[iPlugType];
    pCurves->bInUse = true;
    pCurves->bIsWeighted = pAnimCurve->isWeighted (&status ); 
    pCurves->msTypeName = pAnimCurve->typeName(&status);
    pCurves->msName     = pAnimCurve->name(&status);
    pCurves->eCurveType = pAnimCurve->animCurveType(&status);

    unsigned int uiNumMayaKeys = pAnimCurve->numKeyframes(&status);
    if (uiNumMayaKeys == 0)
        return;

    assert(pCurves->pKeyInfo == NULL);

    // Determine the number of keys adding an extra for each stepped key
    // Don't add extra keys for a final stepped key
    int iTotalKeys = uiNumMayaKeys;
    for(unsigned int uiLoop = 0; (int)uiLoop < (int)(uiNumMayaKeys - 1); 
        uiLoop++)
    {
        // Add an extra key if it is a step key
        if(pAnimCurve->outTangentType(uiLoop,&status) == 
            MFnAnimCurve::kTangentStep)
            iTotalKeys++;
    }

    pCurves->m_NumKeyFrames = iTotalKeys;
    pCurves->pKeyInfo = new SKeyInfo[iTotalKeys];

    // Index.
    bool bInTangent = true;
    int iCurrentKey = 0;
    for (unsigned int index=0; index < uiNumMayaKeys; index++,iCurrentKey++)
    {
        pCurves->pKeyInfo[iCurrentKey].m_eInTangentType  = 
            pAnimCurve->inTangentType(index,&status);

        pCurves->pKeyInfo[iCurrentKey].m_eOutTangentType = 
            pAnimCurve->outTangentType(index,&status);

        // Just to make sure we havn't used this slot already (debugging)
        assert(pCurves->pKeyInfo[iCurrentKey].m_fKeyTime == 0.0f);


        status = pAnimCurve->getTangent ( index, 
            pCurves->pKeyInfo[iCurrentKey].m_fInTanX,
            pCurves->pKeyInfo[iCurrentKey].m_fInTanY,
            bInTangent );

        //MAngle angle;
        //float fWeight;
        //status = pAnimCurve->weight(&fWeight);

        assert(status==MS::kSuccess);

        status = pAnimCurve->getTangent ( index,
            pCurves->pKeyInfo[iCurrentKey].m_fOutTanX,
            pCurves->pKeyInfo[iCurrentKey].m_fOutTanY,
            !bInTangent );
        //status = pAnimCurve->getTangent ( index, angle, 
        //pCurves->pKeyInfo[index].m_fOutWeight, !bInTangent);

        assert(status==MS::kSuccess);

        pCurves->pKeyInfo[iCurrentKey].m_fKeyTime = 
            (float) pAnimCurve->time( index, &status ).as(MTime::kSeconds);
        pCurves->pKeyInfo[iCurrentKey].m_dValue = pAnimCurve->value( index,
            &status);

        // If the out tangent is stepped then we need to add an extra key
        if(pCurves->pKeyInfo[iCurrentKey].m_eOutTangentType == 
            MFnAnimCurve::kTangentStep)
        {
            // Flatten the out tangent for the stepped key
            pCurves->pKeyInfo[iCurrentKey].m_fOutTanX = 1.0f;
            pCurves->pKeyInfo[iCurrentKey].m_fOutTanY = 0.0f;
            pCurves->pKeyInfo[iCurrentKey].m_eOutTangentType = 
                MFnAnimCurve::kTangentFlat;

            // Create a stepped key
            if(index < (uiNumMayaKeys - 1))
            {
                iCurrentKey++;

                pCurves->pKeyInfo[iCurrentKey].m_dValue = 
                    pCurves->pKeyInfo[iCurrentKey-1].m_dValue;

                pCurves->pKeyInfo[iCurrentKey].m_fInTanX = 1.0f;
                pCurves->pKeyInfo[iCurrentKey].m_fInTanY = 0.0f;

                pCurves->pKeyInfo[iCurrentKey].m_fOutTanX = 1.0f;
                pCurves->pKeyInfo[iCurrentKey].m_fOutTanY = 0.0f;

                // Create this new key immediately before the next key.  
                pCurves->pKeyInfo[iCurrentKey].m_fKeyTime = 
                    (float) pAnimCurve->time( index+1, &status ).
                    as(MTime::kSeconds) - 0.001f; 

                pCurves->pKeyInfo[iCurrentKey].m_eInTangentType  = 
                    MFnAnimCurve::kTangentFlat;

                pCurves->pKeyInfo[iCurrentKey].m_eOutTangentType = 
                    MFnAnimCurve::kTangentFlat;
            }
        }
    }

    // Initialize the First Key In Tangent to Flat and the Last Key out 
    // tangent to flat
    pCurves->pKeyInfo[0].m_fInTanX = 1.0f;
    pCurves->pKeyInfo[0].m_fInTanY = 0.0f;
    pCurves->pKeyInfo[0].m_eInTangentType = MFnAnimCurve::kTangentFlat;

    pCurves->pKeyInfo[iTotalKeys - 1].m_fOutTanX = 1.0f;
    pCurves->pKeyInfo[iTotalKeys - 1].m_fOutTanY = 0.0f;
    pCurves->pKeyInfo[iTotalKeys - 1].m_eOutTangentType = 
        MFnAnimCurve::kTangentFlat;
}
//---------------------------------------------------------------------------
void SetCombinedKeyInfo( SCombinedKeyInfo *pCKeyInfo, SKeyInfo *pKeyInfo)
{
    pCKeyInfo->m_fKeyTime = pKeyInfo->m_fKeyTime;
}   
//---------------------------------------------------------------------------
void kDtAnimInfo::CombineKeyFrames(int iComponentID,int iGroup)
{
    kAnimCurveInfo *pCurves = m_ppModelAnimCurve[iComponentID]; 
    kCombinedAnimCurveInfo *pCCurves = 
        m_ppCombinedModelAnimCurve[iComponentID];

    pCCurves = &pCCurves[iGroup];
    assert(pCCurves != NULL);

    int iX, iY, iZ;
    switch(iGroup)
    {
        case 0: // Translation
            iX = 0; iY = 1; iZ = 2;
            pCCurves->eCurveType = MFnAnimCurve::kAnimCurveTL;
            break;
        case 1:
            iX = 3; iY = 4; iZ = 5;
            pCCurves->eCurveType = MFnAnimCurve::kAnimCurveTL;
            break;
        case 2:
            iX = 6; iY = 7; iZ = 8;
            pCCurves->eCurveType = MFnAnimCurve::kAnimCurveTL;
            break;
        default:
            assert(0);
            break;
    }
    // We will take each axis keyframes and combine them into one...
    
    int iXKeys, iYKeys, iZKeys;
    if (pCurves)
    {
        iXKeys = pCurves[iX].m_NumKeyFrames;
        iYKeys = pCurves[iY].m_NumKeyFrames;
        iZKeys = pCurves[iZ].m_NumKeyFrames;
    }
    else return;

    // First, we'll assume the worst an allocate mem as if each 3 axis
    // had a different set of key frames... which is possible.
    int iWorst = iXKeys + iYKeys + iZKeys;

    // Should be all the same... if in use...
    // We'll just make it of type CurveTL
    assert (pCCurves->pKeyInfo == NULL);
    pCCurves->pKeyInfo = new SCombinedKeyInfo[iWorst];

    // Simple tag to let us know which xyz values are valid
    // x is bit 0.  y is bit 1.  z is bit 2.
    int *pTags = new int[iWorst];
    memset(pTags, 0, sizeof(int) * iWorst);

    // Assuming 1) that Maya keeps the entries sorted by time
    //          2) no two entries have the same time for a single axis
    pCCurves->m_NumKeyFrames = 0;
    MergeTransAxis(pCCurves, pCurves, pTags, &pCCurves->m_NumKeyFrames, iX, 
        iComponentID); 

    MergeTransAxis(pCCurves, pCurves, pTags, &pCCurves->m_NumKeyFrames, iY, 
        iComponentID); 

    MergeTransAxis(pCCurves, pCurves, pTags, &pCCurves->m_NumKeyFrames, iZ, 
        iComponentID); 


    // Zero out the In Tangent for the First Key and the Out Tangent for 
    // the Last Key
    if(pCCurves->m_NumKeyFrames > 0)
    {
        pCCurves->pKeyInfo[0].m_fInTanSlope[0] = 0.0f;
        pCCurves->pKeyInfo[0].m_fInTanSlope[1] = 0.0f;
        pCCurves->pKeyInfo[0].m_fInTanSlope[2] = 0.0f;
pCCurves->pKeyInfo[pCCurves->m_NumKeyFrames - 1].m_fOutTanSlope[0] = 0.0f;
pCCurves->pKeyInfo[pCCurves->m_NumKeyFrames - 1].m_fOutTanSlope[1] = 0.0f;
pCCurves->pKeyInfo[pCCurves->m_NumKeyFrames - 1].m_fOutTanSlope[2] = 0.0f;
    }

    if (pCurves[iX].bInUse)
        pCCurves->bIsWeighted = pCurves[iX].bIsWeighted;
    else if (pCurves[iY].bInUse)
        pCCurves->bIsWeighted = pCurves[iY].bIsWeighted;
    else if (pCurves[iZ].bInUse)
        pCCurves->bIsWeighted = pCurves[iZ].bIsWeighted;
    else
    {
        //assert(0); // want to observe this if it happens during testing.
        return;
    }

    // process each axis values
    for (int iAxis = 0; iAxis<3; iAxis++)
    {
        MFnAnimCurve *pAC = NULL;
        if ((DtExt_GetAnimCurve(iComponentID, iX+iAxis, &pAC) == true) ||
            (GetBakedAnimationCurve(iComponentID, iX+iAxis, &pAC) == true))
        {
            int iMask = 1<<iAxis;

            EvalTangentsAndPos( iComponentID, iGroup, iAxis, iMask, pTags, 
                pAC);

            if (pAC)
                delete pAC;
            pAC = NULL;
        }
    }

    // Set the In Tangents and Out Tangents to the ZERO
//    pCCurves;
    return;
}
//---------------------------------------------------------------------------
void kDtAnimInfo::EvalTangentsAndPos( int iComponentID, int iGroup, 
    int iAxis, int iMask, int *pTags, MFnAnimCurve *pAC)
{
    kAnimCurveInfo *pCurves = m_ppModelAnimCurve[iComponentID]; 
    kCombinedAnimCurveInfo *pCCurves = 
        m_ppCombinedModelAnimCurve[iComponentID];

    pCCurves                            = &pCCurves[iGroup];
    assert(pCCurves != NULL);


    if(pCCurves->m_NumKeyFrames == 1)
    {
        pCCurves->pKeyInfo->m_fInTanSlope[0] = 0.0f;
        pCCurves->pKeyInfo->m_fInTanSlope[1] = 0.0f;
        pCCurves->pKeyInfo->m_fInTanSlope[2] = 0.0f;

        pCCurves->pKeyInfo->m_fOutTanSlope[0] = 0.0f;
        pCCurves->pKeyInfo->m_fOutTanSlope[1] = 0.0f;
        pCCurves->pKeyInfo->m_fOutTanSlope[2] = 0.0f;

        pCCurves->pKeyInfo->m_fInWeight[0] = 0.0f;
        pCCurves->pKeyInfo->m_fInWeight[1] = 0.0f;
        pCCurves->pKeyInfo->m_fInWeight[2] = 0.0f;

        pCCurves->pKeyInfo->m_fOutWeight[0] = 0.0f;
        pCCurves->pKeyInfo->m_fOutWeight[1] = 0.0f;
        pCCurves->pKeyInfo->m_fOutWeight[2] = 0.0f;
    }

    int iLastGood = -1;
    for (unsigned int i=0; i<pCCurves->m_NumKeyFrames;i++)
    {
        if (pTags[i] & iMask)
        {
            iLastGood = i;
            continue; // because entry is good.
        }

        // This entry needs an evaluation for this time...
        double dValue;
        const MTime mTime((double)pCCurves->pKeyInfo[i].m_fKeyTime);

        assert( pCCurves->eCurveType == MFnAnimCurve::kAnimCurveTA ||
                pCCurves->eCurveType == MFnAnimCurve::kAnimCurveTL ||
                pCCurves->eCurveType == MFnAnimCurve::kAnimCurveTU);

        // Evaluate Curve at Time mTime and interpolate the position value...
        MStatus status;
        dValue = pAC->evaluate(mTime, &status);
        pCCurves->pKeyInfo[i].m_dValue[iAxis] = dValue;

        //
        // Now Evaluate Tangents in,out for all axis at time m_fKeyTime...
        //
        int iNextGood;
        if (iLastGood != -1)
        {
            unsigned int oi = 
                pCCurves->pKeyInfo[iLastGood].m_iOrigIndex[iAxis]+1;

            if (oi >= pCurves[iAxis].m_NumKeyFrames)
                iNextGood = -1;
            else
                iNextGood = pCurves[iAxis].pKeyInfo[oi].m_iCombIndex;
        }

        // Now Evaluate the Curve and determine the Tangent values...
        if (iLastGood == -1)
        {
            // Special case, we'll just mirror the tangent of the first
            // good one we find.
        }
        else
        {
            // pCCurves->pKeyInfo[i].m_fInTanX
            if (iNextGood == -1)
            {
                // just mirror last good
            }
            else
            {
                // i: entry for which interpolation is needed.
                // iLastGood and iNextGood are the left,right endpnts
                //      from which to grab our end tangents.
                SKeyInfo *pLeft,*pRight;
                SCombinedKeyInfo *pCMid;

                int iLindex = 
                    pCCurves->pKeyInfo[iLastGood].m_iOrigIndex[iAxis];

                pLeft = &pCurves[iAxis].pKeyInfo[iLindex];

                int iNindex = 
                    pCCurves->pKeyInfo[iNextGood].m_iOrigIndex[iAxis];

                pRight = &pCurves[iAxis].pKeyInfo[iNindex];

                pCMid = &pCCurves->pKeyInfo[i];

                if (pCCurves->bIsWeighted)
                    InterpolateBezier(pLeft,pRight,pCMid,iAxis);
                else
                    InterpolateHermite(pLeft,pRight,pCMid,iAxis);
            }
        }
    }
}
//---------------------------------------------------------------------------
void kDtAnimInfo::MergeTransAxis(kCombinedAnimCurveInfo *pCCurves,
    kAnimCurveInfo *pCurves, int *pTags, unsigned int *pTotalCnt, int axis, 
    int iComponentID) 
{
    // Axis = 0=x,1=y,2=z
    // Default Values
    float fDefaultX;
    float fDefaultY;
    float fDefaultZ;
    gMDtObjectGetTranslation(iComponentID, &fDefaultX, &fDefaultY, &fDefaultZ);


    // Setup
    int iKeys = pCurves[axis].m_NumKeyFrames;

    SKeyInfo  *pKeyInfo;
    SCombinedKeyInfo *pCKeyInfo;
    int i;

    // Now merge Y values over...
    for (i=0; i<iKeys;i++)
    {
        pKeyInfo  = &pCurves[axis].pKeyInfo[i];

        // Need to see if this key is unique in time.
        // If it is, we need to insert it.
        // otherwise, we use the already existing key.
        
        // Brute force search
        unsigned int x;
        int InsertAt = *pTotalCnt;
        for (x=0; x<*pTotalCnt;x++)
        {
            pCKeyInfo = &pCCurves->pKeyInfo[x];

            if (pKeyInfo->m_fKeyTime < pCKeyInfo->m_fKeyTime)
            {
                // No chance now.  We have to insert this key
                // into the list.  Push array over.  push tags over 
                // as well.
                InsertAt = x;
                break;
            }

            if (pKeyInfo->m_fKeyTime == pCKeyInfo->m_fKeyTime)
            {
                // Have a match.  Hurray.
                // Questions.  Are the tangent types the same?
                //             Are the In and Out values the same?
                pCKeyInfo->m_dValue[axis] = pKeyInfo->m_dValue;
                pCKeyInfo->m_iOrigIndex[axis]   = i;
                pKeyInfo->m_iCombIndex          = x;

                // Set tangents...
                pCKeyInfo->m_fInTanSlope[axis]  = 
                    FindSlope(pKeyInfo->m_fInTanX, pKeyInfo->m_fInTanY);

                pCKeyInfo->m_fOutTanSlope[axis] = 
                    FindSlope(pKeyInfo->m_fOutTanX,pKeyInfo->m_fOutTanY);

                pTags[x] |= (1<<axis);
                InsertAt = -1;
                break;
            }
        }

        if (InsertAt >= 0)
        {
            // We have to insert this node.
            int y;
            for (y=*pTotalCnt;y>InsertAt;y--)
            {
                pCCurves->pKeyInfo[y] = pCCurves->pKeyInfo[y-1];

                // Notify orignal of change
                for (int a=0; a<3; a++)
                {
                    int orig = pCCurves->pKeyInfo[y].m_iOrigIndex[a];
                    if (orig >= 0)
                    {
                        kAnimCurveInfo *pC = 
                            m_ppModelAnimCurve[iComponentID];

                        pC = &pC[a];
                        pC->pKeyInfo[orig].m_iCombIndex = y;
                    }
                }

                pTags[y] = pTags[y-1];
            }

            pCKeyInfo = &pCCurves->pKeyInfo[InsertAt];
            SetCombinedKeyInfo( pCKeyInfo, pKeyInfo);
            
            // Set the Defaults
            pCKeyInfo->m_dValue[0] = (double)fDefaultX;
            pCKeyInfo->m_dValue[1] = (double)fDefaultY;
            pCKeyInfo->m_dValue[2] = (double)fDefaultZ;


            pCKeyInfo->m_dValue[axis]       = pKeyInfo->m_dValue;
            pCKeyInfo->m_iOrigIndex[axis]   = i;
            pKeyInfo->m_iCombIndex          = InsertAt;

            // Set tangents... and check for infinity slope!!!
            pCKeyInfo->m_fInTanSlope[axis]  = 
                FindSlope(pKeyInfo->m_fInTanX, pKeyInfo->m_fInTanY);

            pCKeyInfo->m_fOutTanSlope[axis] = 
                FindSlope(pKeyInfo->m_fOutTanX,pKeyInfo->m_fOutTanY);

            pTags[InsertAt] = (1<<axis);
            (*pTotalCnt)++;
        }
    }
}
//---------------------------------------------------------------------------
void kDtAnimInfo::InterpolateBezier(SKeyInfo *pLeft,SKeyInfo *pRight,
    SCombinedKeyInfo *pMiddle, int iAxis)
{
    // First, Caclulate delta and normalize the time
    float fLOutTanX = pLeft->m_fOutTanX;
    float fLOutTanY = pLeft->m_fOutTanY;
    float fRInTanX  = pRight->m_fInTanX;
    float fRInTanY  = pRight->m_fInTanY;

    float x[4],y[4];
    x[0] = pLeft->m_fKeyTime;
    x[1] = x[0] + fLOutTanX; 
    
    y[0] = (float)pLeft->m_dValue;
    y[1] = y[0] + fLOutTanY; 

    x[3] = pRight->m_fKeyTime;
    x[2] = x[3] - fRInTanX;
    
    y[3] = (float)pRight->m_dValue;
    y[2] = y[3] - fRInTanY;

    // Now do bezier...
    BezierInterpolate(x,y,pMiddle->m_fKeyTime);
}
//---------------------------------------------------------------------------
float FindSlope(float fX, float fY)
{
    if (fX != 0.0)
        return (fY/fX);
    else
        return kMaxTan;
}
//---------------------------------------------------------------------------
void kDtAnimInfo::InterpolateHermite(SKeyInfo *pLeft,SKeyInfo *pRight,
    SCombinedKeyInfo *pMiddle, int iAxis)
{
    float fOldDeltaX = (float)pRight->m_dValue - (float)pLeft->m_dValue;
    float fOldDeltaT = pRight->m_fKeyTime - pLeft->m_fKeyTime;
    float fNewDeltaTA = pMiddle->m_fKeyTime - pLeft->m_fKeyTime;
    float fNewDeltaTB = pRight->m_fKeyTime - pMiddle->m_fKeyTime;

    // calculate normalized time
    float t = fNewDeltaTA / fOldDeltaT;
    
    float fLOutSlope = FindSlope(pLeft->m_fOutTanX, pLeft->m_fOutTanY);
    float fRInSlope = FindSlope(pRight->m_fInTanX, pRight->m_fInTanY);

    // Premultiply the Slopes because the algorithm only works with 
    // Normalized tangents
    fLOutSlope *= fOldDeltaT;
    fRInSlope *= fOldDeltaT;

    float a = -2.0f * fOldDeltaX + fLOutSlope + fRInSlope;
    float b = 3.0f * fOldDeltaX - 2.0f * fLOutSlope - fRInSlope;
    float c = fLOutSlope;
    float d = (float)pLeft->m_dValue;

    // Calculate the new Result
    pMiddle->m_dValue[iAxis] = ((a * t + b) * t + c) * t + d;

    // calculate tangents
    pMiddle->m_fInTanSlope[iAxis] = (((3.0f * a * t + 2.0f * b) * t + 
        fLOutSlope) / fOldDeltaT);

    pMiddle->m_fOutTanSlope[iAxis] = pMiddle->m_fInTanSlope[iAxis];
}
//---------------------------------------------------------------------------
void kDtAnimInfo::RemoveSingleKeyEulerRotations(int iComponentID)
{
    // Check if there are no curves for this component
    if(m_ppModelAnimCurve[iComponentID] == NULL)
        return;

    kAnimCurveInfo* pCurves = m_ppModelAnimCurve[iComponentID];

    // Check for ANIMATIONS with 1 key and turn them into two key animations

    for(int iLoop = 0; iLoop < 10; iLoop++)
    {
        if(pCurves[iLoop].m_NumKeyFrames == 1) 
        {
            SKeyInfo* pNewKeyInfo = new SKeyInfo[2];

            // Add an extra Frame
            pNewKeyInfo[0].m_iCombIndex = pNewKeyInfo[1].m_iCombIndex = 
                pCurves[iLoop].pKeyInfo->m_iCombIndex;

            pNewKeyInfo[0].m_eInTangentType = 
                pNewKeyInfo[1].m_eInTangentType = 
                    MFnAnimCurve::kTangentFlat; 
                        // pCurves[iLoop].pKeyInfo->m_eInTangentType;

            pNewKeyInfo[0].m_eOutTangentType = 
                pNewKeyInfo[1].m_eOutTangentType = 
                MFnAnimCurve::kTangentFlat; 
                        //pCurves[iLoop].pKeyInfo->m_eOutTangentType;

            pNewKeyInfo[0].m_fInTanX = pNewKeyInfo[1].m_fInTanX = 1.0f;
            pNewKeyInfo[0].m_fInTanY = pNewKeyInfo[1].m_fInTanY = 0.0f;

            pNewKeyInfo[0].m_fOutTanX = pNewKeyInfo[1].m_fOutTanX = 1.0f;
            pNewKeyInfo[0].m_fOutTanY = pNewKeyInfo[1].m_fOutTanY = 0.0f;

            pNewKeyInfo[0].m_fInWeight = pNewKeyInfo[1].m_fInWeight = 0.0f;
            pNewKeyInfo[0].m_fOutWeight = pNewKeyInfo[1].m_fOutWeight = 0.0f;

            pNewKeyInfo[0].m_dValue = 
                pNewKeyInfo[1].m_dValue = 
                    pCurves[iLoop].pKeyInfo->m_dValue;

            pNewKeyInfo[0].m_fKeyTime = 
                pNewKeyInfo[1].m_fKeyTime = 
                    pCurves[iLoop].pKeyInfo->m_fKeyTime;

            // Add One Frame
            pNewKeyInfo[1].m_fKeyTime += 
                1.0f / (float)gAnimControlGetFramesPerSecond();

            // Replace the single key with the new dupicated keys
            delete pCurves[iLoop].pKeyInfo;
            pCurves[iLoop].pKeyInfo = pNewKeyInfo;

            pCurves[iLoop].m_NumKeyFrames = 2;
        }
    }
}
//---------------------------------------------------------------------------
//
// C Wrappers
//
//---------------------------------------------------------------------------
kDtAnimInfo gAnimData;

void gAnimDataGetSlopeInOut( int iShapeID, int iCurveType, int iFrame, 
    float *pIn, float *pOut)
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iShapeID]; 
    pCurves = &pCurves[iCurveType];

    float fInTanX  = pCurves->pKeyInfo[iFrame].m_fInTanX;
    float fInTanY  = pCurves->pKeyInfo[iFrame].m_fInTanY;
    float fOutTanX = pCurves->pKeyInfo[iFrame].m_fOutTanX;
    float fOutTanY = pCurves->pKeyInfo[iFrame].m_fOutTanY;

    float tanx,m1,m2;
    
    tanx = fInTanX;
    m1 = m2 = kMaxTan;

    if (tanx != 0.0)
        m1 = fInTanY / tanx;

    tanx = fOutTanX;
    if (tanx != 0.0)
        m2 = fOutTanY / tanx;

    *pIn  = m1;
    *pOut = m2;
}
//---------------------------------------------------------------------------
void gAnimDataGetCSlopeIn( int iShapeID, int iGroupID, int iFrame, float *pIn)
{
    kCombinedAnimCurveInfo *pCCurves = 
        gAnimData.m_ppCombinedModelAnimCurve[iShapeID];

    pCCurves = &pCCurves[iGroupID]; // 0=Translations,1=Rotations,2=Scale
    pIn[0] = pCCurves->pKeyInfo[iFrame].m_fInTanSlope[0];
    pIn[1] = pCCurves->pKeyInfo[iFrame].m_fInTanSlope[1];
    pIn[2] = pCCurves->pKeyInfo[iFrame].m_fInTanSlope[2];
}
//---------------------------------------------------------------------------
void gAnimDataGetCSlopeOut( int iShapeID, int iGroupID, int iFrame, 
    float *pOut)
{
    kCombinedAnimCurveInfo *pCCurves = 
        gAnimData.m_ppCombinedModelAnimCurve[iShapeID];

    pCCurves = &pCCurves[iGroupID]; // 0=Translations,1=Rotations,2=Scale
    pOut[0] = pCCurves->pKeyInfo[iFrame].m_fOutTanSlope[0];
    pOut[1] = pCCurves->pKeyInfo[iFrame].m_fOutTanSlope[1];
    pOut[2] = pCCurves->pKeyInfo[iFrame].m_fOutTanSlope[2];
}
//---------------------------------------------------------------------------
int gAnimDataGetCKeyFrames(int iShapeID, int iGroupID)
{
    // This returns the Combined Translation KeyFrame number
    kCombinedAnimCurveInfo *pCCurves = 
        gAnimData.m_ppCombinedModelAnimCurve[iShapeID];

    pCCurves = &pCCurves[iGroupID]; // 0=Translations,1=Rotations,2=Scale
    return pCCurves->m_NumKeyFrames;
}
//---------------------------------------------------------------------------
float gAnimDataGetCKeyFrameTime(int iShapeID,int iGroupID, int iFrame)
{
    kCombinedAnimCurveInfo *pCCurves = 
        gAnimData.m_ppCombinedModelAnimCurve[iShapeID];

    pCCurves = &pCCurves[iGroupID]; // 0=Translations,1=Rotations,2=Scale
    return pCCurves->pKeyInfo[iFrame].m_fKeyTime;
}
//---------------------------------------------------------------------------
void gAnimDataGetCKeyFrameValue( int iShapeID, int iGroupID, int iFrame, 
    float *fvals)
{
    kCombinedAnimCurveInfo *pCCurves = 
        gAnimData.m_ppCombinedModelAnimCurve[iShapeID];

    pCCurves = &pCCurves[iGroupID]; // 0=Translations,1=Rotations,2=Scale

    fvals[0] = (float)pCCurves->pKeyInfo[iFrame].m_dValue[0];
    fvals[1] = (float)pCCurves->pKeyInfo[iFrame].m_dValue[1];
    fvals[2] = (float)pCCurves->pKeyInfo[iFrame].m_dValue[2];
}
//---------------------------------------------------------------------------
void gAnimDataReset(void)
{
    gAnimData.Reset();
}
//---------------------------------------------------------------------------
void gAnimDataAnimNew(void)
{

    gAnimData.AnimNew();

}
//---------------------------------------------------------------------------
const char* gAnimDataGetTypeName( int iComponentID, int iCurveType )
{
    // Curve type is    translatex=0,   translatey, translatez
    //                  rotatex,        rotatey,    rotatez,
    //                  scalex,         scaley,     scalez,
    //                  visibility

    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->msTypeName.asChar();
}
//---------------------------------------------------------------------------
const char* gAnimDataGetName( int iComponentID, int iCurveType )
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->msName.asChar();
}
//---------------------------------------------------------------------------
int gAnimDataGetNumKeyFrames(int iComponentID, int iCurveType )
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->m_NumKeyFrames;
}
//---------------------------------------------------------------------------
float gAnimDataGetKeyFrameTime(int iComponentID, int iCurveType, int iFrame)
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    if (pCurves->pKeyInfo == NULL)
        return -1.0f;
    return pCurves->pKeyInfo[iFrame].m_fKeyTime;
}
//---------------------------------------------------------------------------
double gAnimDataGetKeyFrameValue(int iComponentID, int iCurveType, int iFrame)
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->pKeyInfo[iFrame].m_dValue;
}
//---------------------------------------------------------------------------
MFnAnimCurve::TangentType gAnimDataGetKeyFrameInTangentType(int iComponentID, 
    int iCurveType, int iFrame)
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->pKeyInfo[iFrame].m_eInTangentType;
}
//---------------------------------------------------------------------------
MFnAnimCurve::TangentType gAnimDataGetKeyFrameOutTangentType(int iComponentID, 
    int iCurveType, int iFrame)
{
    kAnimCurveInfo *pCurves = gAnimData.m_ppModelAnimCurve[iComponentID]; 
    pCurves = &pCurves[iCurveType];
    return pCurves->pKeyInfo[iFrame].m_eOutTangentType;
}
//---------------------------------------------------------------------------
bool gAnimDataIsObjectAnimated(int iComponentID, bool *bPos, bool *bRot,
                               bool *bScale, bool *bVisible)
{
    for (int i=0; i<3; i++)
    {
        bPos[i] = false;
        bRot[i] = false;
        bScale[i] = false;
    }
    *bVisible = false;


    // The shape is animated if we have any animation curves.
    if (gAnimData.m_ppModelAnimCurve)
    {
        if (gAnimData.m_ppModelAnimCurve[iComponentID] != NULL)
        {
            kAnimCurveInfo *pCurves = 
                gAnimData.m_ppModelAnimCurve[iComponentID];

            if (pCurves[0].m_NumKeyFrames > 0)
                bPos[0] = true;

            if (pCurves[1].m_NumKeyFrames > 0)
                bPos[1] = true;
        
            if (pCurves[2].m_NumKeyFrames > 0)
                bPos[2] = true;

            if (pCurves[3].m_NumKeyFrames > 0)
                bRot[0] = true;

            if (pCurves[4].m_NumKeyFrames > 0)
                bRot[1] = true;

            if (pCurves[5].m_NumKeyFrames > 0)
                bRot[2] = true;

            if (pCurves[6].m_NumKeyFrames > 0)
                bScale[0] = true;

            if (pCurves[7].m_NumKeyFrames > 0)
                bScale[1] = true;

            if (pCurves[8].m_NumKeyFrames > 0)
                bScale[2] = true;

            if (pCurves[9].m_NumKeyFrames > 0)
                *bVisible = true;
        }
    }

    return (bPos[0] || bPos[1] || bPos[2] || bRot[0] || bRot[1] || bRot[2] ||
        bScale[0] || bScale[1] || bScale[2] || *bVisible);
}
//---------------------------------------------------------------------------
double gAnimControlGetPlayBackSpeed(void)
{
    double dPlaybackSpeed = MAnimControl::playbackSpeed();

    // Check for Invalid playback speed of "Play every frame"
    if(dPlaybackSpeed <= 0.0001)
    {
         dPlaybackSpeed = 1.0;   
         DtExt_Err("Error:: Invalid Playback Speed. Defaulting to Real-Time. "
             "In your <Preferences>, please use a setting other then <Play "
             "every frame>.\n");
    }

    return dPlaybackSpeed;
}
//---------------------------------------------------------------------------
double gAnimControlGetFramesPerSecond(void)
{

    MStatus s;
    MString sValue;
    s = MGlobal::executeCommand(MString("currentUnit -q -t;"), sValue);

    assert(s == MS::kSuccess);

    if( strcmp(sValue.asChar(), "game") == 0)
    {
        return 15.0;
    }
    else if( strcmp(sValue.asChar(), "film") == 0)
    {
        return 24.0;
    }
    else if( strcmp(sValue.asChar(), "pal") == 0)
    {
        return 25.0;
    }
    else if( strcmp(sValue.asChar(), "ntsc") == 0)
    {
        return 30.0;
    }
    else if( strcmp(sValue.asChar(), "show") == 0)
    {
        return 48.0;
    }
    else if( strcmp(sValue.asChar(), "palf") == 0)
    {
        return 50.0;
    }
    else if( strcmp(sValue.asChar(), "ntscf") == 0)
    {
        return 60.0;
    }
    else 
    {
        char szBuffer[512];
        sprintf(szBuffer, "Error Reading current working unit for "
            "time: %s is not supported.\n", sValue.asChar());

        DtExt_Err(szBuffer);
    }

    return 0.0; 
}
//---------------------------------------------------------------------------
double gMDtGetLinearUnitMultiplier(void)
{
    MStatus s;
    MString sValue;
    s = MGlobal::executeCommand(MString("currentUnit -q -l -f;"), sValue);

    assert(s == MS::kSuccess);


    if( strcmp(sValue.asChar(), "millimeter") == 0)
    {
        return 10.0;
    }
    else if( strcmp(sValue.asChar(), "centimeter") == 0)
    {
        return 1.0;
    }
    else if( strcmp(sValue.asChar(), "meter") == 0)
    {
        return 0.01;
    }
    else if( strcmp(sValue.asChar(), "inch") == 0)
    {
        return (1.0 / 2.54);
    }
    else if( strcmp(sValue.asChar(), "foot") == 0)
    {
        return (1.0 / 30.48);
    }
    else if( strcmp(sValue.asChar(), "yard") == 0)
    {
        return (1.0 / 91.44);
    }
    else 
    {
        char szBuffer[512];
        sprintf(szBuffer, 
			"Error Reading current working unit for linear "
            "distance: %s is not supported.\n", sValue.asChar());

        DtExt_Err(szBuffer);
    }

    return 0.0; 
}
//---------------------------------------------------------------------------
double gAnimControlGetMinTime(void)
{
    MTime mtime = MAnimControl::minTime();

    return mtime.as( mtime.unit());
}
//---------------------------------------------------------------------------
double gAnimControlGetMaxTime(void)
{
    MTime mtime = MAnimControl::maxTime();
    return mtime.as( mtime.unit() );
}
//---------------------------------------------------------------------------
int gAnimControlGetPlayBackMode(void)
{
    //
    // Various Playback Modes include:
    //
    //      o kPlaybackOnce 
    //      o kPlaybackLoop 
    //      o kPlaybackOscillate  
    //

    return ((int)(MAnimControl::playbackMode()));
} 
//---------------------------------------------------------------------------
