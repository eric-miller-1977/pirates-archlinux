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
#ifndef DEMOMODEL_H
#define DEMOMODEL_H

#include <NiSmartPointer.h>

#include <NiAVObject.h>
NiSmartPointer(NiRenderer);

class DemoModel
{
public:
    DemoModel();
    ~DemoModel();

    void Terminate();

    void InitializeModel(bool bDynamicLighting, bool bPrecache = true);

    unsigned int m_uiTriangleCount;
    unsigned int m_uiVertexCount;
    unsigned int m_uiStripLengthSum;
    NiAVObjectPtr m_spModel;
    NiAVObjectPtr m_spOriginalModel;
    bool m_bStrips;
    bool m_bUseClones;
    const char* m_pcName;

    static void RemoveNormalsAndSetApplyReplace(NiAVObject* pkObject);

};

#include "DemoModel.inl"

#endif  //DEMOMODEL_H
