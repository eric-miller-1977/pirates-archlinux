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
#ifndef ROOM_MAXPOLY_H
#define ROOM_MAXPOLY_H

#include "Room_SingleDoor.h"
#include "PerformanceOptimizing.h"
#include <NiTransformController.h>

class DemoModel;

class Room_MaxPoly : public Room_SingleDoor
{
public:

protected:
    Room_MaxPoly(RoomType eType);

public:
    virtual ~Room_MaxPoly();

    // Static creation function - all derived classes should
    // provide a similar function... one which returns
    // a pointer to the base class (NiSampleEffect)
    static Room* Create(RoomType eType, char* pszName);

    virtual bool Initialize(NiRenderer* pkRenderer);

    // Accessors

    // UpdateRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly updating the current effect(s)
    // if they require it.
    virtual int UpdateRoom(float fTime);
    // RenderRoom - called from the OnIdle function in the NiApplication
    // framework. Responsible for properly rendering the current effect(s)
    // which require seperate rendering.
    virtual int RenderRoom(float fTime);

    virtual bool PrePrecacheProcess(void);

    // Input-handling overrides
    virtual void ProcessInput();

    virtual void OnEnterRoom(void);

protected:
    NiNodePtr m_spNode;
    NiTriShapePtr m_spMeshContainer;
    PerformanceOptimizing* m_pkPerfOpt;
};

#endif  //ROOM_MAXPOLY_H
