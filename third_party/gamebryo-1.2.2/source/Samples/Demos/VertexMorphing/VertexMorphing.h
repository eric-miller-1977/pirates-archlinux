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

#ifndef VERTEXMORPHING_H
#define VERTEXMORPHING_H

#include "NiApplication.h"

class VertexMorphing : public NiApplication
{
public:
    VertexMorphing ();

    virtual void ProcessInput();
    virtual void OnIdle ();
    virtual void Terminate ();


protected:
    virtual bool CreateScene ();

    void HandleKeyboard();
    void HandleGamePad();
    
    NiTriShape* MakeMorphObjects (unsigned int uiNumDivisions);
    void MorphVertices ();

    void SwitchObject( void );
    void ObjectTranslateX( float fFactor );
    void ObjectTranslateY( float fFactor );
    void ObjectTranslateZ( float fFactor );
    void ObjectRotateX( float fAngle );
    void ObjectRotateY( float fAngle );
    void ObjectRotateZ( float fAngle );
    void ObjectScaleDown( float fAmt );
    void ObjectScaleUp( float fAmt );
    void QuitVertexMorphing( void );

    NiAVObjectPtr m_spObject;
    NiTriShapePtr m_spMorph;

    float m_fStep;
    float m_fParam;
    NiPoint3* m_pSphereVertex;
    NiPoint3* m_pCubeVertex;
};

#endif
