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

#ifndef BACKGROUNDLOAD_H
#define BACKGROUNDLOAD_H

#include <NiApplication.h>
#include "CallbackStream.h"

class NiScreenText;

class BackgroundLoad : public NiApplication
{
public:
    BackgroundLoad();

    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();

    void HandleKeyboard();
    void HandleGamePad();

    CallbackStream m_kStream;
    NiScreenText* m_pkText;
    bool m_bWaiting;
};

#endif // BACKGROUNDLOAD_H
