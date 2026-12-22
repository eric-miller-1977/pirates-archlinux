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

#ifndef SHADEREFFECT_H
#define SHADEREFFECT_H

class NiInputKeyboard;
class NiInputGamePad;

#include <NiCamera.h>
#include <NiNode.h>
#include <NiRenderer.h>

#include <NiFont.h>
#include <NiString2D.h>

#include "ShaderFormatCompatibility.h"

class ShaderEffect
{
public:
    virtual bool Init(NiRenderer* pkRenderer, NiCamera* pkCamera);
    virtual void Shutdown();

    virtual void UpdateScene(float fTime);
    virtual void RenderFrame();

    virtual void Enable();
    virtual void Disable();

    virtual void HandleKeyboard(NiInputKeyboard* pkKeyboard, 
        float fDeltaTime);
    virtual void HandleGamePad(NiInputGamePad* pkGamePad, 
        float fDeltaTime);

    virtual void ReloadShader() = 0;

    bool GetInitialized() const;

    NiNode* GetScene() const;

protected:
    ShaderEffect();
    virtual ~ShaderEffect();

    virtual bool RegisterShaderLibrary() = 0;

    virtual void TranslateX(float fFactor);
    virtual void TranslateY(float fFactor);
    virtual void TranslateZ(float fFactor);
    virtual void RotateX(float fAngle);
    virtual void RotateY(float fAngle);
    virtual void RotateZ(float fAngle);
    virtual void ScaleUp(float fFactor);
    virtual void ScaleDown(float fFactor);

    NiNodePtr m_spScene;
    NiCameraPtr m_spCamera;
    NiRendererPtr m_spRenderer;

    NiAVObject* m_pkTransformTarget;
    NiMatrix3 m_kTransformFrame;

    bool m_bInitialized;
    bool m_bActive;
    bool m_bShadersLoaded;

    NiFontPtr m_spFont;
    NiString2DPtr m_spText;
};

#endif  //#ifndef SHADEREFFECT_H
