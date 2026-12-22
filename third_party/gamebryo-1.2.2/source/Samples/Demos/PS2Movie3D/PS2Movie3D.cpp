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

#include "PS2Movie3D.h"

#include "NiPS2SourceTextureData.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new PS2Movie3D;
}

//---------------------------------------------------------------------------
PS2Movie3D::PS2Movie3D() : NiApplication("PS2Movie3D", 640, 480)
{
    m_bFreeze = false;
}

//---------------------------------------------------------------------------
NiGeometry* PS2Movie3D::CreateCube()
{
    enum
    {
        STRIPS = 4,
        VERTICES = 4 * STRIPS
    };

    NiPoint3* pkVertex = new NiPoint3[VERTICES];

    pkVertex[ 0] = NiPoint3(1.0f, -1.0f, -1.0f);
    pkVertex[ 1] = NiPoint3(1.0f, -1.0f , 1.0f);
    pkVertex[ 2] = NiPoint3(1.0f,  1.0f, -1.0f);
    pkVertex[ 3] = NiPoint3(1.0f,  1.0f,  1.0f);

    pkVertex[ 4] = NiPoint3( 1.0f, -1.0f, 1.0f);
    pkVertex[ 5] = NiPoint3(-1.0f, -1.0f, 1.0f);
    pkVertex[ 6] = NiPoint3( 1.0f,  1.0f, 1.0f);
    pkVertex[ 7] = NiPoint3(-1.0f,  1.0f, 1.0f);

    pkVertex[ 8] = NiPoint3(-1.0f, -1.0f,  1.0f);
    pkVertex[ 9] = NiPoint3(-1.0f, -1.0f, -1.0f);
    pkVertex[10] = NiPoint3(-1.0f,  1.0f,  1.0f);
    pkVertex[11] = NiPoint3(-1.0f,  1.0f, -1.0f);

    pkVertex[12] = NiPoint3(-1.0f, -1.0f, -1.0f);
    pkVertex[13] = NiPoint3( 1.0f, -1.0f, -1.0f);
    pkVertex[14] = NiPoint3(-1.0f,  1.0f, -1.0f);
    pkVertex[15] = NiPoint3( 1.0f,  1.0f, -1.0f);

    NiPoint2* pkTex = new NiPoint2[VERTICES];

    pkTex[ 0] = NiPoint2(1.0f, 1.0f);
    pkTex[ 1] = NiPoint2(0.0f, 1.0f);
    pkTex[ 2] = NiPoint2(1.0f, 0.0f);
    pkTex[ 3] = NiPoint2(0.0f, 0.0f);

    pkTex[ 4] = NiPoint2(1.0f, 1.0f);
    pkTex[ 5] = NiPoint2(0.0f, 1.0f);
    pkTex[ 6] = NiPoint2(1.0f, 0.0f);
    pkTex[ 7] = NiPoint2(0.0f, 0.0f);

    pkTex[ 8] = NiPoint2(1.0f, 1.0f);
    pkTex[ 9] = NiPoint2(0.0f, 1.0f);
    pkTex[10] = NiPoint2(1.0f, 0.0f);
    pkTex[11] = NiPoint2(0.0f, 0.0f);

    pkTex[12] = NiPoint2(1.0f, 1.0f);
    pkTex[13] = NiPoint2(0.0f, 1.0f);
    pkTex[14] = NiPoint2(1.0f, 0.0f);
    pkTex[15] = NiPoint2(0.0f, 0.0f);

    unsigned short* pusLengths = new unsigned short[STRIPS];
    unsigned short* pusIndices = new unsigned short[VERTICES];

    unsigned int i;

    for (i = 0; i < STRIPS; i++)
    {
        pusLengths[i] = 4;
    }

    for (i = 0; i < VERTICES; i++)
    {
        pusIndices[i] = i;
    }

    NiTriStripsData* pkStripsData = new NiTriStripsData(VERTICES, pkVertex,
        NULL, NULL, pkTex, 1, NiGeometryData::NBT_METHOD_NONE, 8, STRIPS, 
        pusLengths, pusIndices);

    return new NiTriStrips(pkStripsData);
}

//---------------------------------------------------------------------------
bool PS2Movie3D::CreateScene()
{
    if (!m_kMovie.Create("../skic.ipu"))
        return false;

    NiPixelData* pkPixelData = m_kMovie.GetPixelData();

    unsigned int uiWidth = pkPixelData->GetWidth();
    unsigned int uiHeight = pkPixelData->GetHeight();

    if ((uiWidth & (uiWidth - 1)) != 0 || (uiHeight & (uiHeight - 1)) != 0)
    {
        printf("ERROR: Width and height must be power of 2.\n");
        return false;
    }

    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;

    m_spSourceTexture = NiSourceTexture::Create(pkPixelData, kPrefs);
    m_spSourceTexture->SetStatic(false);

    m_spScene = new NiNode;
    NiGeometry* pkCube = CreateCube();
    m_spScene->AttachChild(pkCube);

    NiTexturingProperty* pkTexProp = new NiTexturingProperty;
    pkTexProp->SetBaseTexture(m_spSourceTexture);
    pkTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkCube->AttachProperty(pkTexProp);

    NiPS2SourceTextureData* pkData = (NiPS2SourceTextureData*)
        m_spSourceTexture->GetRendererData();
    m_pkTxfr = pkData->SetIPU(true);

    m_spCamera->SetTranslate(-10.0f, 0.0f, 0.0f);
    SceneRotateZ(0.3f);

    return true;
}

//---------------------------------------------------------------------------
void PS2Movie3D::OnIdle()
{
    UpdateInput();
    ProcessInput();

    m_kMovie.NextFrame(m_pkTxfr);

    if (!m_bFreeze)
    {
        SceneRotateY(0.01f);
        m_spScene->Update(0.0f);
    }

    m_spRenderer->ClearBuffer(NULL, NiRenderer::CLEAR_BACKBUFFER |
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spRenderer->SwapBuffers();
}

//---------------------------------------------------------------------------
void PS2Movie3D::Terminate()
{
    m_spSourceTexture = 0;
    NiApplication::Terminate();
}

//---------------------------------------------------------------------------
void PS2Movie3D::ProcessInput()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0, 0);
    assert(pkGamePad != NULL);

    unsigned int uiButtons = pkGamePad->GetCurrentButtons();
    unsigned int uiNewButtons = pkGamePad->GetNewButtons();

    if (uiButtons == 0)
        return;

    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();

    if (uiButtons & NiInputGamePad::NIGP_MASK_LUP)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateZ(0.1f);
        else
            SceneTranslateY(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LDOWN)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateZ(-0.1f);
        else
            SceneTranslateY(fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LLEFT)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateY(0.1f);
        else
            SceneTranslateZ(fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LRIGHT)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateY(-0.1f);
        else
            SceneTranslateZ(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_L1)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateX(-0.1f);
        else
            SceneTranslateX(-fFactor);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_L2)
    {
        if (uiButtons & NiInputGamePad::NIGP_MASK_R1)
            SceneRotateX(0.1f);
        else
            SceneTranslateX(fFactor);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_START)
    {
        m_bFreeze = !m_bFreeze;
    }

    m_spScene->Update(0.0f);
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneTranslateX(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.x -= fFactor;
    m_spScene->SetTranslate(kTrn);
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneTranslateY(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.y -= fFactor;
    m_spScene->SetTranslate(kTrn);
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneTranslateZ(float fFactor)
{
    NiPoint3 kTrn;

    kTrn = m_spScene->GetTranslate();
    kTrn.z -= fFactor;
    m_spScene->SetTranslate(kTrn);
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneRotateX(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeXRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneRotateY(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeYRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}

//---------------------------------------------------------------------------
void PS2Movie3D::SceneRotateZ(float fAngle)
{
    NiMatrix3 kRot;

    kRot.MakeZRotation(fAngle);
    m_spScene->SetRotate(kRot * m_spScene->GetRotate());
}
