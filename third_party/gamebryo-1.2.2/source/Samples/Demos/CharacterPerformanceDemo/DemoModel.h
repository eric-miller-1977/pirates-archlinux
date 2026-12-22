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
#include <NiActorManager.h>
#include <NiBoneLODController.h>
NiSmartPointer(NiRenderer);

class DemoModel
{
public:
    DemoModel();
    ~DemoModel();

    void Terminate();

    unsigned int m_uiTriangleCount;
    unsigned int m_uiVertexCount;
    unsigned int m_uiStripLengthSum;
    unsigned int m_uiBoneCount;
    unsigned int m_uiPartitionCount;
    NiAVObjectPtr GetModel() const { return m_pkAM->GetNIFRoot(); }

    bool m_bStrips;
    const char* m_pcName;

    NiActorManager* m_pkAM;
    unsigned int m_uiNumCodes;
    NiActorManager::EventCode* m_pkECArray;

};

#include "DemoModel.inl"

#endif  //DEMOMODEL_H
