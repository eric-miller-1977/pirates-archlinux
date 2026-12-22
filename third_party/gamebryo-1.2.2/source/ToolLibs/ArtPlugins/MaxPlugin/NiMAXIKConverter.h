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
#ifndef NIMAXIKCONVERTER_H
#define NIMAXIKCONVERTER_H

#include "NiMain.h"
#include "NiAnimation.h"

#include "NiMAX.h"

#include "NiMAXConverter.h"
#include "NiUtils.h"

class NiIKController;
class NiIKMaster;
class NiIKGoal;
class NiIKSolver;
//---------------------------------------------------------------------------

class NiMAXIKConverter
{
public:
    int Convert(NiIKController *pIKCtrl, INode *pMaxNode);
    int ConvertGoal(NiIKGoal *&pIKGoal, NiIKController *pNode,
                    INode *pMaxNode);
    void ConvertInitialPose(NiIKController *pIKCtrl, INode *pMaxNode,
                            IKMasterControl *pMaxMaster);

    static void Finish(NiNode *pSceneRoot);

    // Interaction with the MAX GUI IK Rollout
    static void SetUISolverType(int iType);
    static void SetUISolveMode(int iMode);
    static int GetUISolverType();
    static int GetUISolveMode();

    static NiIKSolver* CreateSolver();
    static bool SolveFromPrev();

protected:

    static NiTMap<IKMasterControl*, NiIKMaster*> ms_MasterMap;
    static NiTMap<NiIKGoal*, TCHAR*> ms_PinNodeMap;
    static NiTMap<NiAVObject*, TSTR> ms_EEParentMap;
    static int        ms_iIKSolver;
    static int        ms_iIKSolveMode;

};
//---------------------------------------------------------------------------
inline void NiMAXIKConverter::SetUISolverType(int iType)
{
    ms_iIKSolver = iType;
}
//---------------------------------------------------------------------------
inline void NiMAXIKConverter::SetUISolveMode(int iMode)
{
    ms_iIKSolveMode = iMode;
}
//---------------------------------------------------------------------------
inline int NiMAXIKConverter::GetUISolverType()
{
    return ms_iIKSolver;
}
//---------------------------------------------------------------------------
inline int NiMAXIKConverter::GetUISolveMode()
{
    return ms_iIKSolveMode;
}
//---------------------------------------------------------------------------
inline bool NiMAXIKConverter::SolveFromPrev(void)
{
    return ms_iIKSolveMode == 0;
}
//---------------------------------------------------------------------------
#endif
#endif 