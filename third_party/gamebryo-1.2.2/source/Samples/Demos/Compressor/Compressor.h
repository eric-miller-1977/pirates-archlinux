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

#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include "NiApplication.h"


class NiScreenText;


class Compressor : public NiApplication
{
public:
    Compressor();

    virtual void ProcessInput();
    virtual void Terminate();

protected:
    void CreateBackdrop();
    void AddSourceRGBAScreens();
    void AddRuntimeCompressedScreens();
    void AddOfflineCompressedScreens();
    void AddOfflineForceCompressedScreens();

    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();

    void CreatePolygonGrid();
    void NextFrame();

    enum 
    {
        SCREENS = 4
    };

    NiScreenPolygonPtr m_aspGrid[6];
    NiScreenPolygonPtr m_spBackdrop;

    unsigned int m_uiScreenImageCount[SCREENS];
    NiSourceTexturePtr m_aaspScreens[SCREENS][6];
    char* m_apcCaption[SCREENS];
    unsigned int m_uiMaxIndex;

    NiScreenText* m_pkText;

    unsigned int m_uiIndex;
};

#endif
