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

#ifndef MDTANIM_H
#define MDTANIM_H

void gAnimDataGetCSlopeIn( int iShapeID, int iGroupID, int iFrame, float *pIn);
void gAnimDataGetCSlopeOut( int iShapeID, int iGroupID, int iFrame, float *pOut);
int  gAnimDataGetCKeyFrames(int iShapeID, int iGroupID);
float gAnimDataGetCKeyFrameTime(int iShapeID,int iGroupID, int iFrame);
void gAnimDataGetCKeyFrameValue( int iShapeID, int iGroupID, int iFrame, float *fvals);

void gAnimDataReset(void);
void gAnimDataAnimNew(void);

void gAnimDataGetSlopeInOut( int iShapeID, int iCurveType, int iFrame, float *pIn, float *pOut);

const char* gAnimDataGetTypeName( int iShapeID, int iCurveType );
const char* gAnimDataGetName( int iShapeID, int iCurveType );

int    gAnimDataGetNumKeyFrames(int iShapeID, int iCurveType );
float  gAnimDataGetKeyFrameTime(int iShapeID, int iCurveType, int iFrame);
double gAnimDataGetKeyFrameValue(int iShapeID, int iCurveType, int iFrame);
MFnAnimCurve::TangentType gAnimDataGetKeyFrameInTangentType(int iComponentID, int iCurveType, int iFrame);
MFnAnimCurve::TangentType gAnimDataGetKeyFrameOutTangentType(int iComponentID, int iCurveType, int iFrame);
bool   gAnimDataIsShapeAnimated(int iShapeID, bool *bPos, bool *bRot);

double gAnimControlGetPlayBackSpeed(void);
double gAnimControlGetFramesPerSecond(void);
double gAnimControlGetMinTime(void);
double gAnimControlGetMaxTime(void);
int    gAnimControlGetPlayBackMode(void);

#endif