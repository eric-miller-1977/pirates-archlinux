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
#ifndef DYNAMICTEXTURE_H
#define DYNAMICTEXTURE_H

#include "NiApplication.h"
#include "FakePerlin.h"

class DynamicTexture : public NiApplication
{
public:
    DynamicTexture();

    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();

    void UpdateNoiseImage();
    void CreatePolygon();

    NiScreenPolygonPtr m_spScreenPoly;

    NiPixelDataPtr m_spRaw;
    NiSourceTexturePtr m_spIm;
    unsigned int m_uiOctaves;
    float m_fScale;
    float m_fPersist;
    float m_fSlide;

    FakePerlin m_kPerlin;
};

#endif
