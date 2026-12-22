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

#ifndef NISCENE_H
#define NISCENE_H

#if defined (WIN32)
#include <windows.h>
#endif
#include <NiRefObject.h>
#include <NiNode.h>

class NiScene: public NiRefObject
{
public:
    NiScene();
    ~NiScene();

    bool CheckOutSceneGraph(NiNode*& pkSceneRoot, 
        bool bReturnImmediately = true);
    bool CheckInSceneGraph(NiNode*& pkSceneRoot);
    void DeleteScene();

protected:
    
#if defined (WIN32)
    HANDLE m_hIOMutex;
#endif
    NiNodePtr m_spScene;
};

NiSmartPointer(NiScene);

#endif