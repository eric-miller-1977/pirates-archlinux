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

#ifndef BLUR_H
#define BLUR_H

#include "NiScreenText.h"

#include <NiApplication.h>

class Blur : public NiApplication
{
public:
    Blur();

    virtual void ProcessInput();
    virtual void OnIdle();

protected:
    virtual bool CreateScene();
    void SetScreenText();

    void SceneTranslateX(float fFactor);
    void SceneTranslateY(float fFactor);
    void SceneTranslateZ(float fFactor);
    void SceneRotateX(float fAngle);
    void SceneRotateY(float fAngle);
    void SceneRotateZ(float fAngle);

    NiScreenText m_kText;
    float m_fAlpha;
    float m_fEnlarge;
    NiRect<float> m_kPort;
    bool m_bFreeze;
};

#endif // BLUR_H
