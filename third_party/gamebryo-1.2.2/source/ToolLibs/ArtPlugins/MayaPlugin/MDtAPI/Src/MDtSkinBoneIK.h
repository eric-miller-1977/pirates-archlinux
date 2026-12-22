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

// MDtSkinBoneIK.h

#ifndef MDTSKINBONEIK_H
#define MDTSKINBONEIK_H

#include <maya/MStatus.h>
#include <maya/MFnDependencyNode.h>
#include <maya/MFnDagNode.h>
#include <maya/MPlug.h>
#include <maya/MString.h>
#include <maya/MDagPath.h>
#include <maya/MMatrix.h>
#include <maya/MFnTransform.h>

#include <MDt.h>    
#include <MDtExt.h>

class kDtIK
{
    public:
        int m_iModels;

        kDtIK(void);
        ~kDtIK(void);
        void IKNew(void);
        void GetRigidSkinningInfo(void);
        void GetSmoothSkinningInfo(void);

};

int addTransformJoint( MDagPath &transformPath,
                       MObject transformNode,
                       MObject parentNode );


void gIKDataNew(void);

extern kDtIK gIKData;
#endif