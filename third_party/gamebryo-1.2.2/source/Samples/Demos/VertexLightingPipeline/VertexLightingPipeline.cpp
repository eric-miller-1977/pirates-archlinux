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

#include "VertexLightingPipeline.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new VertexLightingPipeline;
}
//---------------------------------------------------------------------------
VertexLightingPipeline::VertexLightingPipeline() : 
    NiApplication("VertexLightingPipeline Demo", 800, 600)
{
}
//---------------------------------------------------------------------------
NiTriShape* VertexLightingPipeline::CreateDome(unsigned int uiX, unsigned int uiY,
    float fSize)
{
    NiPoint3* pVerts = new NiPoint3[uiX * uiY];
    NiPoint2* pTUVs = new NiPoint2[uiX * uiY];
    NiColorA* pCols = new NiColorA[uiX * uiY];
    unsigned short* pConn = new unsigned short[(uiX - 1) * (uiY - 1) * 6];

    float fRadiusSq = fSize * fSize * 0.25f;
    float fHalfSize = 0.5f * fSize;

    unsigned int i, j;
    for (j = 0; j < uiY; j++)
    {
        for (i = 0; i < uiX; i++)
        {
            int index = j * uiX + i;

            pVerts[index].z = fSize * i / (float)(uiX - 1);
            pVerts[index].y = fSize * j / (float)(uiY - 1);

            pTUVs[index].x = i / (float)(uiX - 1);
            pTUVs[index].y = j / (float)(uiY - 1);

            float fDy = fHalfSize - pVerts[index].y;
            float fDz = fHalfSize - pVerts[index].z;
            float fZ = fRadiusSq - fDy * fDy - fDz * fDz;
            pVerts[index].x = ( fZ < 0.0f ? 0.0f : -NiSqrt(fZ) );

            pCols[index].r = i / (float)(uiX - 1);
            pCols[index].g = j / (float)(uiY - 1);
            pCols[index].b = 1.0f;
            pCols[index].a = 1.0f;

            pVerts[index] *= 0.1f;
        }
    }

    unsigned short* pTmp = pConn;
    for (j = 0; j < uiY - 1; j++)
    {
        for (i = 0; i < uiX - 1; i++)
        {
            *pTmp++ = (j + 1) * uiX + i + 1;
            *pTmp++ = (j + 1) * uiX + i;
            *pTmp++ = j * uiX + i;
            *pTmp++ = j * uiX + i + 1;
            *pTmp++ = (j + 1) * uiX + i + 1;
            *pTmp++ = j * uiX + i;
        }
    }

    NiTriShape* pDome = new NiTriShape(uiX * uiY, pVerts, 0, pCols, pTUVs,
        1, NiGeometryData::NBT_METHOD_NONE, (uiX - 1) * (uiY - 1) * 2, pConn);

    pDome->CalculateNormals();
    pDome->SetScale(10.0f);
    return pDome;
}
//---------------------------------------------------------------------------
bool VertexLightingPipeline::CreateScene()
{
    // build the scene graph root
    m_spScene = new NiNode;
    m_spScene->SetTranslate(NiPoint3(80.0f, 0.0f, 0.0f));

    // create dome
    NiTriShape* pDome = CreateDome(50, 50, 20.0f);
    pDome->SetTranslate(NiPoint3(0.0f, -10.0f, -10.0f));
    m_spScene->AttachChild(pDome);

    // use dynamic lighting
    m_spCol = new NiVertexColorProperty;
    m_spCol->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    m_spCol->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spScene->AttachProperty(m_spCol);

    NiTexturingProperty* pkTexProp = 
        new NiTexturingProperty(ConvertMediaFilename("Check.bmp"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    m_spScene->AttachProperty(pkTexProp);

    // attach a material property for lighting
    m_spMat = new NiMaterialProperty;
    m_spMat->SetAmbientColor(0.5f * NiColor::WHITE);
    m_spMat->SetDiffuseColor(NiColor::WHITE);
    m_spMat->SetEmittance(NiColor::BLACK);
    m_spMat->SetSpecularColor(NiColor::WHITE);
    m_spScene->AttachProperty(m_spMat);

    // attach a specular property for toggling
    m_spSpecular = new NiSpecularProperty;
    m_spSpecular->SetSpecular(false);
    m_spScene->AttachProperty(m_spSpecular);

    // make scene the default object that user input alters
    m_spObject = m_spScene;

    return true;
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::CreateLights ()
{
    m_spLightNode = new NiNode;

    m_spAmbLight = new NiAmbientLight;
    m_spAmbLight->AttachAffectedNode(m_spScene);
    m_spAmbLight->SetDimmer(1.0f);
    m_spAmbLight->SetAmbientColor(NiColor(0.5f, 0.5f, 0.5f));
    m_spLightNode->AttachChild(m_spAmbLight);

    m_spDirLight = new NiDirectionalLight;
    m_spDirLight->AttachAffectedNode(m_spScene);
    m_spDirLight->SetDimmer(1.0f);
    m_spDirLight->SetAmbientColor(NiColor(0.125f, 0.125f, 0.125f));
    m_spDirLight->SetDiffuseColor(NiColor::WHITE);
    m_spDirLight->SetSpecularColor(NiColor::WHITE);
    m_spLightNode->AttachChild(m_spDirLight);

    m_spPointLight = new NiPointLight;
    m_spPointLight->AttachAffectedNode(m_spScene);
    m_spPointLight->SetDimmer(1.0f);
    m_spPointLight->SetAmbientColor(NiColor(0.125f, 0.125f, 0.125f));
    m_spPointLight->SetDiffuseColor(NiColor::WHITE);
    m_spPointLight->SetSpecularColor(NiColor::WHITE);
    m_spPointLight->SetConstantAttenuation(0.0f);
    m_spPointLight->SetLinearAttenuation(0.01f);
    m_spPointLight->SetQuadraticAttenuation(0.0f);
    m_spLightNode->AttachChild(m_spPointLight);
    
    m_spSpotLight = new NiSpotLight;
    m_spSpotLight->AttachAffectedNode(m_spScene);
    m_spSpotLight->SetDimmer(1.0f);
    m_spSpotLight->SetAmbientColor(NiColor(0.125f,0.125f,0.125f));
    m_spSpotLight->SetDiffuseColor(NiColor::WHITE);
    m_spSpotLight->SetSpecularColor(NiColor::WHITE);
    m_spSpotLight->SetSpotAngle(5.0f);
    m_spSpotLight->SetConstantAttenuation(0.0f);
    m_spSpotLight->SetLinearAttenuation(0.01f);
    m_spSpotLight->SetQuadraticAttenuation(0.0f);
    m_spLightNode->AttachChild(m_spSpotLight);

    m_pCurrentLight = m_spPointLight;
    m_spAmbLight->SetSwitch(false);
    m_spDirLight->SetSwitch(false);
    m_spPointLight->SetSwitch(true);
    m_spSpotLight->SetSwitch(false);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::CreateText()
{
    m_spFont = NiFont::Create(m_spRenderer, 
        ConvertMediaFilename("CourierNew12.NFF"));
    assert (m_spFont != NULL);

    NiColorA kColor = NiColorA(0.2f, 0.2f, 0.8f, 1.0f);
    m_aspInstructions[0] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'1234' or SELECT - Select/Cycle Light Type.", 
        kColor, 20, 20);
    m_aspInstructions[1] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'b/B' or RUP or RDOWN w/ R2 - Adjust intensity.", 
        kColor, 20, 32);
    m_aspInstructions[2] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'z/Z' or LUP or LDOWN w/ R1 and R2 - Adjust Spotlight angle.", 
        kColor, 20, 44);
    m_aspInstructions[3] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'&' - Enable Specular. '7' - Disable Specular.",
        kColor, 20, 56);
    m_aspInstructions[4] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'WASDRF' - Translate. 'IJKLYH' - Rotate.",
        kColor, 20, 68);
    m_aspInstructions[5] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'5' or RLEFT with START - Cycle lighting modes.",
        kColor, 20, 80);
    m_aspInstructions[6] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'6' or RRIGHT with START - Cycle source modes.",
        kColor, 20, 92);
    m_aspInstructions[7] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'E/e' or A/B with R2 - Adjust Emittance.",
        kColor, 20, 104);
    m_aspInstructions[8] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "'Esc' or 'q' or START with SELECT - Quit Application.",
        kColor, 20, 116);

    //Stats
    unsigned int uiHeight = NiRenderer::GetRenderer()->GetBackbufferHeight();
    m_aspStats[0] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Light Type: Directional",
        kColor, 20, uiHeight - 92);
    m_aspStats[1] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Specular: Disabled",
        kColor, 20, uiHeight - 80);
    m_aspStats[2] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Light Intensity: 0.0f",
        kColor, 20, uiHeight -68);
    m_aspStats[3] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Material Emitance: (0.0f, 0.0f, 0.0f)",
        kColor, 20, uiHeight -56);
    m_aspStats[4] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Spot Light Angle: 0.0f",
        kColor, 20, uiHeight - 44);
    m_aspStats[5] = new NiString2D(m_spFont, NiFontString::COLORED, 
        80, "Lighting Mode: LIGHTING_E_A_D, Source Mode: SOURCE_IGNORE",
        kColor, 20, uiHeight - 32);
}
//---------------------------------------------------------------------------
bool VertexLightingPipeline::Initialize ()
{
    if ( !NiApplication::Initialize() )
        return false;

    CreateLights();

    CreateText();

    m_spLightNode->Update(0.0f);
    
    // propagate Effects to leaf nodes of scene graph
    m_spScene->UpdateEffects();

    return true;
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::Terminate ()
{
    m_spObject = 0;
    m_spLightNode = 0;
    m_spAmbLight = 0;
    m_spDirLight = 0;
    m_spPointLight = 0;
    m_spSpotLight = 0;
    m_spMat = 0;
    m_spSpecular = 0;
    int i;
    
    for (i = 0; i < NUM_INSTR_LINES; i++)
        m_aspInstructions[i] = 0;

    for (i = 0; i < NUM_STAT_LINES; i++)
        m_aspStats[i] = 0;

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::OnIdle(void)
{
    // MeasureTime returns false if the frame rate is over the pre-set limit
    if (!MeasureTime())
        return;

    // Always update the input system
    UpdateInput();
    // Always handle User Input
    ProcessInput();

    UpdateStats();

    if (m_bFrameRateEnabled && m_pkFrameRate)
    {
        m_pkFrameRate->TakeSample();
        m_pkFrameRate->Update();
    }

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);

    m_spCamera->Click();
    
    // Ideally we could breakout the rendering from click and only 
    // call BeginPaint and EndPaint once rather than once here and
    // once in click.
    m_spRenderer->BeginPaint();
    
    int i;
    for (i = 0; i < NUM_INSTR_LINES; i++)
    {
        if (m_aspInstructions[i] != 0)
            m_aspInstructions[i]->Draw(m_spRenderer);
    }
    for (i = 0; i < NUM_STAT_LINES; i++)
    {
        if (m_aspStats[i] != 0)
            m_aspStats[i]->Draw(m_spRenderer);
    }
    m_spRenderer->EndPaint();
    
    if (m_spScreenSpaceCamera)
        m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();

    if (m_pkAppWindow->GetNumStatusPanes() > 0)
    {
        DrawFrameRate();
    }

    m_iClicks++;
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::UpdateStats()
{
    char acLightType[16];
    if (m_pCurrentLight == m_spAmbLight)
        strcpy(acLightType, "Ambient");
    else if (m_pCurrentLight == m_spDirLight)
        strcpy(acLightType, "Directional");
    else if (m_pCurrentLight == m_spPointLight)
        strcpy(acLightType, "Point");
    else 
        strcpy(acLightType, "Spot");

    char acSourceMode[16];
    if (m_spCol->GetSourceMode() == NiVertexColorProperty::SOURCE_IGNORE)
    {
        strcpy(acSourceMode, "SOURCE_IGNORE");
    }
    else if (m_spCol->GetSourceMode() == 
        NiVertexColorProperty::SOURCE_EMISSIVE)
    {
        strcpy(acSourceMode, "SOURCE_EMISSIVE");
    }
    else 
    {
        strcpy(acSourceMode, "SOURCE_AMB_DIFF");
    }

    char acLightingMode[16];
    if (m_spCol->GetLightingMode() == NiVertexColorProperty::LIGHTING_E)
    {
        strcpy(acLightingMode, "LIGHTING_E");
    }
    else 
    {
        strcpy(acLightingMode, "LIGHTING_E_A_D");
    }

    m_aspStats[0]->sprintf("Light Type: %s", acLightType);
    m_aspStats[1]->sprintf("Specular: %s",
        m_spSpecular->GetSpecular() ? "Enabled" : "Disabled");
    m_aspStats[2]->sprintf("Light Intensity: %1.1f", 
        m_pCurrentLight->GetDimmer());
    m_aspStats[3]->sprintf("Material Emittance: (%1.1f, %1.1f, %1.1f)", 
        m_spMat->GetEmittance().r, m_spMat->GetEmittance().g,
        m_spMat->GetEmittance().b);
    m_aspStats[4]->sprintf("Spot Light Angle: %1.1f", 
        m_spSpotLight->GetSpotAngle());
    m_aspStats[5]->sprintf("Lighting Mode: %s, Source Mode: %s", 
        acLightingMode, acSourceMode);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::HandleKeyboard()
{
    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();
    
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    
    if (!pkKeyboard)
        return;
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_1))
    {
        SetCurrentLight(1);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_2))
    {
        SetCurrentLight(2);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_3))
    {
        SetCurrentLight(3);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_4))
    {
        SetCurrentLight(4);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Z))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustSpotAngle(1.0f);
        }
        else
        {
            AdjustSpotAngle(-1.0f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_X))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustPointLightParams(0.0f, 0.1f, 0.0f);
        }
        else
        {
            AdjustPointLightParams(1.0f, 0.0f, 0.0f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_C))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustDiffuseComponents(0.0f, 0.1f,  0.0f);
        }
        else
        {
            AdjustDiffuseComponents(0.0f, -0.1f, 0.0f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_V))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustDiffuseComponents(0.0f, 0.0f, 0.1f);
        }
        else
        {
            AdjustDiffuseComponents(0.0f, 0.0f, -0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_B))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustIntensity(0.1f);
        }
        else
        {
            AdjustIntensity(-0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_E))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            AdjustEmittance(0.1f);
        }
        else
        {
            AdjustEmittance(-0.1f);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_5))
    {
        ToggleLightingMode();
    }    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_6))
    {
        ToggleSourceMode();
    }    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_7) &&
        !pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) &&
        !pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
    {
        EnableSpecular(false);
    }    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_7) &&
        (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT)))
    {
        EnableSpecular(true);
    }    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
    {
        ObjectTranslateZ(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
    {
        ObjectTranslateZ(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
    {
        ObjectTranslateY(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
    {
        ObjectTranslateY(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
    {
        ObjectTranslateX(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
    {
        ObjectTranslateX(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_I))
    {
        ObjectRotateZ(-0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
    {
        ObjectRotateZ(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
    {
        ObjectRotateY(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_J))
    {
        ObjectRotateY(-0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Y))
    {
        ObjectRotateX(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_H))
    {
        ObjectRotateX(-0.1f);
    }
    
    
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication( );
    }
    
    m_spScene->Update(0.0f);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::HandleGamePad()
{
    float fFactor = 0.05f * m_spScene->GetWorldBound().GetRadius();
    
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    
    // Check the gamepad exists
    if (!pkGamePad)
        return;
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustSpotAngle(5.0f);
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateZ(0.1f);
        }
        else
        {
            ObjectTranslateY(-fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustSpotAngle(-5.0f);
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateZ(-0.1f);
        }
        else
        {
            ObjectTranslateY(fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustPointLightParams(1.0f, 0.0f, 0.0f);
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateY(0.1f);
        }
        else
        {
            ObjectTranslateZ(fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_LRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1) &&
            pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustPointLightParams(0.0f, 0.1f, 0.0f);
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateY(-0.1f);
        }
        else
        {
            ObjectTranslateZ(-fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L1))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateX(-0.1f);
        }
        else
        {
            ObjectTranslateX(-fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_L2))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
        {
            ObjectRotateX(0.1f);
        }
        else
        {
            ObjectTranslateX(fFactor);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            ToggleLightingMode();
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustDiffuseComponents(0.0f, -0.1f, 0.0f);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
        {
            ToggleSourceMode();
        }
        else if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustDiffuseComponents(0.0f, 0.1f, 0.0f);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustDiffuseComponents(0.0f, 0.0f, 0.1f);
        }
        else
        {
            AdjustIntensity(-0.1f);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustDiffuseComponents(0.0f, 0.0f, -0.1f);
        }
        else
        {
            AdjustIntensity(0.1f);
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_A))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustEmittance(-0.1f);
        }
        else
        {
            ToggleCurrentLight();
        }
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_B))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R2))
        {
            AdjustEmittance(0.1f);
        }
    }
    
    
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
    {
        ToggleCurrentLight();
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting VertexLightingPipeline tutorial!\n");
        QuitVertexLightingPipeline();
    }
    
    m_spScene->Update(0.0f);
}

//---------------------------------------------------------------------------
void VertexLightingPipeline::ToggleCurrentLight()
{
    if (m_pCurrentLight == NiSmartPointerCast(NiLight, m_spSpotLight))
        SetCurrentLight(1);
    else if (m_pCurrentLight == NiSmartPointerCast(NiLight, m_spAmbLight))
        SetCurrentLight(2);
    else if (m_pCurrentLight == NiSmartPointerCast(NiLight, m_spDirLight))
        SetCurrentLight(3);
    else if (m_pCurrentLight == NiSmartPointerCast(NiLight, m_spPointLight))
        SetCurrentLight(4);
}    
//---------------------------------------------------------------------------
void VertexLightingPipeline::SetCurrentLight(int iLight)
{
    switch (iLight)
    {
        case 1:
        {
            m_pCurrentLight = m_spAmbLight;
            NiOutputDebugString("Current light = ambient\n");
            m_spAmbLight->SetSwitch(true);
            m_spDirLight->SetSwitch(false);
            m_spPointLight->SetSwitch(false);
            m_spSpotLight->SetSwitch(false);
            break;
        }
        case 2:
        {
            m_pCurrentLight = m_spDirLight;
            m_spDirLight->SetSwitch(true);
            m_spAmbLight->SetSwitch(false);
            m_spPointLight->SetSwitch(false);
            m_spSpotLight->SetSwitch(false);
            NiOutputDebugString("Current light = directional\n");
            break;
        }
        case 3:
        {
            m_pCurrentLight = m_spPointLight;
            m_spPointLight->SetSwitch(true);
            m_spAmbLight->SetSwitch(false);
            m_spDirLight->SetSwitch(false);
            m_spSpotLight->SetSwitch(false);
            NiOutputDebugString("Current light = point\n");
            break;
        }
        case 4:
        {
            m_pCurrentLight = m_spSpotLight;
            m_spSpotLight->SetSwitch(true);
            m_spAmbLight->SetSwitch(false);
            m_spDirLight->SetSwitch(false);
            m_spPointLight->SetSwitch(false);
            NiOutputDebugString("Current light = spot\n");
            break;
        }
    }
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::AdjustSpotAngle(float fAmt)
{
    float fAngle;
    
    NiSpotLight* pSpot = NiDynamicCast(NiSpotLight, m_pCurrentLight);
    if (pSpot)
    {
        fAngle = pSpot->GetSpotAngle();
        if (fAmt < 0.0f)
        {
            if (fAngle > (0.0f - fAmt))
                fAngle += fAmt;
        }
        else
        {
            if (fAngle < ( 90.0f - fAmt))
                fAngle += fAmt;
        }
        pSpot->SetSpotAngle(fAngle);
    }
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::AdjustPointLightParams(float fConstant, float fLinear, 
    float fQuadratic)
{
    NiPointLight* pPoint = NiDynamicCast(NiPointLight, m_pCurrentLight);
    if ( pPoint )
    {
        pPoint->SetConstantAttenuation(fConstant);
        pPoint->SetLinearAttenuation(fLinear);
        pPoint->SetQuadraticAttenuation(fQuadratic);
    }
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::AdjustDiffuseComponents(float fR, float fG, float fB)
{            
    NiColor color;

    color = m_pCurrentLight->GetDiffuseColor();
    
    color.r += fR;
    if (color.r < 0.0f)
        color.r = 0.0f;
    if (color.r > 1.0f)
        color.r = 1.0f;
    color.g += fG;
    if (color.g < 0.0f)
        color.g = 0.0f;
    if (color.g > 1.0f)
        color.g = 1.0f;
    color.b += fB;
    if (color.b < 0.0f)
        color.b = 0.0f;
    if (color.b > 1.0f)
        color.b = 1.0f;
        
    m_pCurrentLight->SetDiffuseColor(color);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::AdjustIntensity(float fAmt)
{
    float fIntensity;
    
    fIntensity = m_pCurrentLight->GetDimmer() + fAmt;
    if (fIntensity < 0.0f)
        fIntensity = 0.0f;
    if (fIntensity > 1.0f)
        fIntensity = 1.0f;
    m_pCurrentLight->SetDimmer(fIntensity);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::AdjustEmittance(float fAmt)
{
    float fEmittance;

    fEmittance = m_spMat->GetEmittance().r + fAmt;
    if (fEmittance < 0.0f)
        fEmittance = 0.0f;
    if (fEmittance > 1.0f)
        fEmittance = 1.0f;
    m_spMat->SetEmittance(NiColor(fEmittance, fEmittance, fEmittance));
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ToggleLightingMode()
{
    if (m_spCol->GetLightingMode() == NiVertexColorProperty::LIGHTING_E)
        m_spCol->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    else
        m_spCol->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ToggleSourceMode()
{
    switch (m_spCol->GetSourceMode())
    {
        case NiVertexColorProperty::SOURCE_IGNORE:
            m_spCol->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
            break;
        case NiVertexColorProperty::SOURCE_EMISSIVE:
            m_spCol->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
            break;
        case NiVertexColorProperty::SOURCE_AMB_DIFF:
            m_spCol->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
            break;
    };
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::EnableSpecular(bool bEnable)
{
    m_spSpecular->SetSpecular(bEnable);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectTranslateX(float fFactor)
{
    NiPoint3 trn;

    trn  = m_spObject->GetTranslate();
    trn += fFactor * m_spCamera->GetWorldDirection();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectTranslateY(float fFactor)
{
    NiPoint3 trn;

    trn  = m_spObject->GetTranslate();
    trn += fFactor * m_spCamera->GetWorldUpVector();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectTranslateZ(float fFactor)
{
    NiPoint3 trn;

    trn  = m_spObject->GetTranslate();
    trn += fFactor * m_spCamera->GetWorldRightVector();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectRotateX(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeXRotation(fAngle);
    m_spObject->SetRotate(m_spObject->GetRotate() * rot);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectRotateY(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeYRotation(fAngle);
    m_spObject->SetRotate(m_spObject->GetRotate() * rot);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::ObjectRotateZ(float fAngle)
{
    NiMatrix3 rot;

    rot.MakeZRotation(fAngle);
    m_spObject->SetRotate(m_spObject->GetRotate() * rot);
}
//---------------------------------------------------------------------------
void VertexLightingPipeline::QuitVertexLightingPipeline()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
