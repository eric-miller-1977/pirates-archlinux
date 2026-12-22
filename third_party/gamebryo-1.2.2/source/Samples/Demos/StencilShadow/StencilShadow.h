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

#ifndef STENCILSHADOW_H
#define STENCILSHADOW_H

#include <NiApplication.h>

class StencilShadow : public NiApplication
{
public:
    StencilShadow ();

    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:
    virtual bool CreateScene();
    virtual bool CreateScreenSpaceCamera();

    void HandleKeyboard();
    void HandleGamePad();

    NiNodePtr CreateRoom ();
    void CreateShadowVolume ();
    void CreateShadowOverlay ();

    void    SceneTranslateX( float fFactor );
    void    SceneTranslateY( float fFactor );
    void    SceneTranslateZ( float fFactor );
    void    SceneRotateX( float fAngle );
    void    SceneRotateY( float fAngle );
    void    SceneRotateZ( float fAngle );
    void    SceneScaleUp( float fFactor );
    void    SceneScaleDown( float fFactor );

    void    SwitchObject( void );

    NiAVObjectPtr m_spObject;

    NiNodePtr m_spShadow;

    NiMaterialPropertyPtr m_spMaterial;

    static void RemoveProperties(NiAVObject* pObj);

    static NiPoint3 ms_pPts[10];
    static unsigned short ms_pConn[48];
};

#endif
