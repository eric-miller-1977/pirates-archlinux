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

#ifndef NIMAXLODCONVERTER_H
#define NIMAXLODCONVERTER_H

#include "NiMAX.h"
#include "NiMAXConverter.h"

//---------------------------------------------------------------------------
class NiMAXLODConverter
{
public:
    NiMAXLODConverter(TimeValue animStart, TimeValue animEnd);
    ~NiMAXLODConverter() {};
    
    static bool IsLODNode(INode *pMaxNode);
    int Convert(Interface *pIntf, NiNode *pCurNode, INode *pMaxNode, 
             ScaleInfo *pParentScale, bool bIsHidden);

private:

    TimeValue m_animStart, m_animEnd;

    static void *m_pUserData;
};
//---------------------------------------------------------------------------

#endif
