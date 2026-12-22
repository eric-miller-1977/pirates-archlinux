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

#ifndef PS2MOVIE_H
#define PS2MOVIE_H

#include "NiApplication.h"
#include "IPUMovie.h"

class PS2Movie3D : public NiApplication
{
public:
    PS2Movie3D();

    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();
    NiGeometry* CreateCube();

    void SceneTranslateX(float fFactor);
    void SceneTranslateY(float fFactor);
    void SceneTranslateZ(float fFactor);
    void SceneRotateX(float fAngle);
    void SceneRotateY(float fAngle);
    void SceneRotateZ(float fAngle);

    IPUMovie m_kMovie;
    NiSourceTexturePtr m_spSourceTexture;
    NiPS2VramTxfr* m_pkTxfr;
    bool m_bFreeze;
};

#endif // PS2MOVIE_H
