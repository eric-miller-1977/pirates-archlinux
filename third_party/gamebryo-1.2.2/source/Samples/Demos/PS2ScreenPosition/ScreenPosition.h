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

#ifndef SCREENPOSITION_H
#define SCREENPOSITION_H

#include <NiApplication.h>

class ScreenPosition : public NiApplication
{
public:
    ScreenPosition();

    virtual void ProcessInput();
    virtual void OnIdle();

protected:
    virtual bool CreateScene();
    void AdjustScreenPosition(int iDeltaX, int iDeltaY);
    void ResetScreenPosition();

    NiScreenPolygon* m_pkScreenPolygon;
};

#endif // SCREENPOSITION_H
