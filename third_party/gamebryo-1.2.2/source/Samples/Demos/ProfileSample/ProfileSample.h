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

#ifndef PROFILE_H
#define PROFILE_H

#include <NiApplication.h>
#include "NiStopWatch.h"

class ProfileSample : public NiApplication
{
public:
    ProfileSample();

    virtual void ProcessInput(); 

protected:
    virtual bool CreateScene();
    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();
    virtual void OnIdle(void); 
    void LoopAnimations(NiAVObject* pkObject);
    void DumpProfileStats();

    void MyProcess();

    NiStopWatch m_kTimerOnIdle;
    NiStopWatch m_kTimerMyProcess;
    NiStopWatch m_kTimerUpdate;
    NiStopWatch m_kTimerClear;
    NiStopWatch m_kTimerClick;
    NiStopWatch m_kTimerSwap;

};

#endif
