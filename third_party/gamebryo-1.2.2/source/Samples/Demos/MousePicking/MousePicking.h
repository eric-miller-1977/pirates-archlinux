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

#ifndef MOUSEPICKING_H
#define MOUSEPICKING_H

#include "NiApplication.h"
#include "NiCursor.h"

class MousePicking : public NiApplication
{
public:
    MousePicking ();

    virtual bool Initialize ();
    virtual void ProcessInput();
    virtual void OnIdle ();
    virtual void Terminate ();

protected:
    virtual bool CreateScene ();
    NiTriShape* CreateDome (unsigned int uiX, unsigned int uiY, float fSize);
    void CreateLight ();
    void CreatePick ();

    void PickObjects (int iX, int iY);
    bool ReadMouse (int& iX, int& iY);

    NiCursorPtr m_spCursor;
    NiLightPtr m_spLight;
    NiPick* m_pPick;
    bool m_bLastIndexSet;
    unsigned short m_usVertexIndex[3];
};

#endif
