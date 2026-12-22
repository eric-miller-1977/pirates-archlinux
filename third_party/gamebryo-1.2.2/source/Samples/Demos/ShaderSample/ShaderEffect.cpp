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

#include "ShaderEffect.h"

#include <NiApplication.h>
#include <NiInputGamePad.h>
#include <NiInputKeyboard.h>

//---------------------------------------------------------------------------
ShaderEffect::ShaderEffect() : 
    m_pkTransformTarget(NULL),
    m_bInitialized(false),
    m_bActive(false),
    m_bShadersLoaded(false)
{ /* */ }
//---------------------------------------------------------------------------
ShaderEffect::~ShaderEffect()
{ /* */ }
//---------------------------------------------------------------------------
bool ShaderEffect::Init(NiRenderer* pkRenderer, NiCamera* pkCamera)
{
    m_spRenderer = pkRenderer;
    m_spCamera = pkCamera;

    m_bShadersLoaded = RegisterShaderLibrary();

    m_spFont = NiFont::Create(m_spRenderer, 
        NiApplication::ConvertMediaFilename("CourierNew10.NFF"));

    NiColorA kColor(0.5f, 1.0f, 0.5f, 1.0f);
    m_spText = new NiString2D(m_spFont, NiFontString::COLORED, 512, 
        NULL, kColor, 32, 32);

    return m_bShadersLoaded;
}
//---------------------------------------------------------------------------
void ShaderEffect::Shutdown()
{
    m_spText = 0;

    if (m_spCamera)
    {
        m_spCamera->SetScene(NULL);
        m_spCamera->SetRenderer(NULL);
    }

    m_spScene = 0;
    m_spCamera = 0;
    m_spRenderer = 0;
}
//---------------------------------------------------------------------------
void ShaderEffect::UpdateScene(float fTime)
{
    m_spScene->Update(fTime);
}
//---------------------------------------------------------------------------
void ShaderEffect::RenderFrame()
{
    assert (m_bActive);

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    
    if (m_bShadersLoaded)
        m_spCamera->Click();

    m_spRenderer->BeginPaint();
    m_spText->Draw(m_spRenderer);
    m_spRenderer->EndPaint();
    
    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void ShaderEffect::Enable()
{
    m_spCamera->SetScene(m_spScene);
    m_bActive = true;

    m_kTransformFrame = m_spCamera->GetWorldRotate();

    // Rotate to nearest unit basis set
    for (unsigned int i = 0; i < 3; i++)
    {
        float fX;
        float fY;
        float fZ;
        
        m_kTransformFrame.GetRow(i, fX, fY, fZ);

        float fAbsX = fabsf(fX);
        float fAbsY = fabsf(fY);
        float fAbsZ = fabsf(fZ);

        if (fAbsX > fAbsY)
        {
            if (fAbsX > fAbsZ)
            {
                m_kTransformFrame.SetRow(i, 
                    (fX > 0.0f ? NiPoint3::UNIT_X : -NiPoint3::UNIT_X));
            }
            else //(fAbsX < fAbsZ)
            {
                m_kTransformFrame.SetRow(i, 
                    (fZ > 0.0f ? NiPoint3::UNIT_Z : -NiPoint3::UNIT_Z));
            }
        }
        else //(fAbsX < fAbsY)
        {
            if (fAbsY > fAbsZ)
            {
                m_kTransformFrame.SetRow(i, 
                    (fY > 0.0f ? NiPoint3::UNIT_Y : -NiPoint3::UNIT_Y));
            }
            else //(fAbsY < fAbsZ)
            {
                m_kTransformFrame.SetRow(i, 
                    (fZ > 0.0f ? NiPoint3::UNIT_Z : -NiPoint3::UNIT_Z));
            }
        }
    }
}
//---------------------------------------------------------------------------
void ShaderEffect::Disable()
{
    if (m_spCamera)
        m_spCamera->SetScene(NULL);
    m_bActive = false;
}
//---------------------------------------------------------------------------
bool ShaderEffect::GetInitialized() const
{
    return m_bInitialized;
}
//---------------------------------------------------------------------------
NiNode* ShaderEffect::GetScene() const
{
    return m_spScene;
}
//---------------------------------------------------------------------------
void ShaderEffect::HandleKeyboard(NiInputKeyboard* pkKeyboard, 
    float fDeltaTime)
{
    assert(pkKeyboard);

    // Handle basic transforms
    if (m_pkTransformTarget)
    {
        float fTrnFactor = fDeltaTime * 0.1f * 
            m_pkTransformTarget->GetWorldBound().GetRadius();
        float fRotFactor = fDeltaTime * NI_HALF_PI;
    
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_D))
            TranslateZ(-fTrnFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_A))
            TranslateZ(fTrnFactor);
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_F))
            TranslateX(-fTrnFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_R))
            TranslateX(fTrnFactor);
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_W))
            TranslateY(-fTrnFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_S))
            TranslateY(fTrnFactor);
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_K))
            RotateZ(fRotFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_I))
            RotateZ(-fRotFactor);
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_L))
            RotateY(fRotFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_J))
            RotateY(-fRotFactor);
        
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Y))
            RotateX(fRotFactor);
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_H))
            RotateX(-fRotFactor);
    }
}
//---------------------------------------------------------------------------
void ShaderEffect::HandleGamePad(NiInputGamePad* pkGamePad, float fDeltaTime)
{
    assert(pkGamePad);

    // Handle basic transforms
    if (m_pkTransformTarget)
    {
        float fTrnFactor = fDeltaTime * 0.1f * 
            m_pkTransformTarget->GetWorldBound().GetRadius();
        float fRotFactor = fDeltaTime * NI_HALF_PI;
    
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LUP))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateZ(-fRotFactor);
            else
                TranslateY(-fTrnFactor);
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LDOWN))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateZ(fRotFactor);
            else
                TranslateY(fTrnFactor);
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LLEFT))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateY(-fRotFactor);
            else
                TranslateZ(fTrnFactor);
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LRIGHT))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateY(fRotFactor);
            else
                TranslateZ(-fTrnFactor);
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateX(fRotFactor);
            else
                TranslateX(-fTrnFactor);
        }
        
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L2))
        {
            if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
                RotateX(-fRotFactor);
            else
                TranslateX(fTrnFactor);
        }
    }
}
//---------------------------------------------------------------------------
void ShaderEffect::TranslateX(float fFactor)
{
    NiPoint3 kTrn(fFactor, 0.0f, 0.0f);

    m_pkTransformTarget->SetTranslate(m_pkTransformTarget->GetTranslate() +
        m_kTransformFrame * kTrn);
}
//---------------------------------------------------------------------------
void ShaderEffect::TranslateY(float fFactor)
{
    NiPoint3 kTrn(0.0f, fFactor, 0.0f);

    m_pkTransformTarget->SetTranslate(m_pkTransformTarget->GetTranslate() +
        m_kTransformFrame * kTrn);
}
//---------------------------------------------------------------------------
void ShaderEffect::TranslateZ(float fFactor)
{
    NiPoint3 kTrn(0.0f, 0.0f, fFactor);

    m_pkTransformTarget->SetTranslate(m_pkTransformTarget->GetTranslate() +
        m_kTransformFrame * kTrn);
}
//---------------------------------------------------------------------------
void ShaderEffect::RotateX(float fAngle)
{
    NiPoint3 kAxis;
    m_kTransformFrame.GetCol(0, kAxis);

    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, kAxis);

    m_pkTransformTarget->SetRotate(kRot * m_pkTransformTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShaderEffect::RotateY(float fAngle)
{
    NiPoint3 kAxis;
    m_kTransformFrame.GetCol(1, kAxis);

    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, kAxis);

    m_pkTransformTarget->SetRotate(kRot * m_pkTransformTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShaderEffect::RotateZ(float fAngle)
{
    NiPoint3 kAxis;
    m_kTransformFrame.GetCol(2, kAxis);

    NiMatrix3 kRot;
    kRot.MakeRotation(fAngle, kAxis);

    m_pkTransformTarget->SetRotate(kRot * m_pkTransformTarget->GetRotate());
}
//---------------------------------------------------------------------------
void ShaderEffect::ScaleUp(float fFactor)
{
    m_pkTransformTarget->SetScale(m_pkTransformTarget->GetScale() * fFactor);
}
//---------------------------------------------------------------------------
void ShaderEffect::ScaleDown(float fFactor)
{
    m_pkTransformTarget->SetScale(m_pkTransformTarget->GetScale() / fFactor);
}
//---------------------------------------------------------------------------
