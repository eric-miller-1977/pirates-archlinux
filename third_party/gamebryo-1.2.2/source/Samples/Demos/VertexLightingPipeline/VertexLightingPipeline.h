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

#ifndef VERTEXLIGHTINGPIPELINE_H
#define VERTEXLIGHTINGPIPELINE_H

#include <NiApplication.h>
#include <NiFont.h>
#include <NiString2D.h>

#define NUM_INSTR_LINES 9
#define NUM_STAT_LINES 6

class VertexLightingPipeline : public NiApplication
{
public:
    VertexLightingPipeline();

    virtual void OnIdle();
    virtual bool Initialize();
    virtual void Terminate();
    
    virtual void ProcessInput();

protected:
    virtual bool CreateScene();

    void HandleKeyboard();
    void HandleGamePad();

    NiTriShape* CreateDome(unsigned int uiX, unsigned int uiY, float fSize);
    void CreateLights();
    void CreateText();
    void UpdateStats();

    void ToggleCurrentLight();
    void SetCurrentLight(int iLight);
    void AdjustSpotAngle(float fAmt);
    void AdjustPointLightParams(float fConstant, float fLinear,
        float fQuadratic );
    void AdjustDiffuseComponents(float fR, float fG, float fB);
    void AdjustIntensity(float fAmt);
    void AdjustEmittance(float fAmt);
    void ToggleLightingMode();
    void ToggleSourceMode();
    void EnableSpecular(bool bEnable);
    void SwitchObject();
    void ObjectTranslateX(float fFactor);
    void ObjectTranslateY(float fFactor);
    void ObjectTranslateZ(float fFactor);
    void ObjectRotateX(float fAngle);
    void ObjectRotateY(float fAngle);
    void ObjectRotateZ(float fAngle);
    void QuitVertexLightingPipeline();

    NiAVObjectPtr m_spObject;
    NiNodePtr m_spLightNode;
    NiAmbientLightPtr m_spAmbLight;
    NiDirectionalLightPtr m_spDirLight;
    NiPointLightPtr m_spPointLight;
    NiSpotLightPtr m_spSpotLight;
    NiLight* m_pCurrentLight;
    
    NiSpecularPropertyPtr m_spSpecular;
    NiMaterialPropertyPtr m_spMat;
    NiVertexColorPropertyPtr m_spCol;

    NiFontPtr m_spFont;
    NiString2DPtr m_aspInstructions[NUM_INSTR_LINES];
    NiString2DPtr m_aspStats[NUM_STAT_LINES];
};

#endif
