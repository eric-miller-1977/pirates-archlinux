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

#include "PS2MipMap.h"

#include <devfont.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new PS2MipMap;
}
//---------------------------------------------------------------------------
PS2MipMap::PS2MipMap() : 
    NiApplication("PS2MipMap", 640, 480)
{
}
//---------------------------------------------------------------------------
bool PS2MipMap::Initialize()
{
    if (!CreateRenderer())
        return false;

    unsigned int uiX = ((4096 - m_spRenderer->GetBackbufferWidth()) / 2 + 350)
        << 4;
    unsigned int uiY = ((4096 - m_spRenderer->GetBackbufferHeight()) / 2 + 8)
        << 4;
    const unsigned int uiWidth = 40;
    const unsigned int uiHeight = 4;
    
    sceDevConsInit();
    m_iConsole = sceDevConsOpen(uiX, uiY, uiWidth, uiHeight);    
    sceDevConsAttribute(m_iConsole, 0);

    if (!CreateInputSystem())
        return false;

    return CreateScene();
}
//---------------------------------------------------------------------------
void PS2MipMap::Terminate()
{
    sceDevConsClose(m_iConsole);
    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
bool PS2MipMap::CreateScene()
{
    m_spScene = new NiNode;
    assert(m_spScene);

    NiStream kStream;

    if (!kStream.Load("./Data/lktest.nif"))
    {
        printf("File load failed.\n");
        return false;
    }

    unsigned int uiChild = 0;
    for (unsigned int i = 0; i < kStream.GetObjectCount(); i++)
    {
        NiObject *pkObject = kStream.GetObjectAt(i);

        if (NiIsKindOf(NiNode, pkObject) || NiIsKindOf(NiGeometry, pkObject))
        {
            NiAVObject *pkChild = (NiAVObject*) pkObject;
            m_spScene->SetAt(uiChild++, pkChild);
        }
        else if (NiIsKindOf(NiCamera, pkObject))
        {
            m_spCamera = (NiCamera*) pkObject;
        }
    }

    const char* apcFilenames[5] =
    {
        "./Data/128-0.bmp", 
        "./Data/128-1.bmp", 
        "./Data/128-2.bmp", 
        "./Data/128-3.bmp", 
        "./Data/128-4.bmp"
    };
    
    // assume use of dev image converter
    NiDevImageConverter* pkDev = 
        (NiDevImageConverter*)NiImageConverter::GetImageConverter();
    NiPixelDataPtr pkLevels = pkDev->GenerateMipmapPyramidFromFiles(
        apcFilenames, 5);

    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::PALETTIZED_8;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    NiSourceTexture* pSrc = NiSourceTexture::Create(pkLevels, kPrefs);

    m_spTexProp = new NiTexturingProperty;
    m_spTexProp->SetBaseTexture(pSrc);
    m_spTexProp->SetBaseL(0);
    m_spTexProp->SetBaseK(-170);
    m_spTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spTexProp->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
    m_spTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spScene->AttachProperty(m_spTexProp);

    m_spScene->Update(0.0f);
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    // Detach camera from scene graph (as this is how it is exported from
    // MaxImmerse) -- this will allow for tumble mode style rotation.  
    // Increase far plane distance to allow increased translation range.
    assert(m_spCamera);
    m_spCamera->SetRotate(m_spCamera->GetWorldRotate());
    m_spCamera->SetTranslate(m_spCamera->GetWorldTranslate());
    m_spCamera->GetParent()->DetachChild(m_spCamera);
    NiFrustum frust = m_spCamera->GetViewFrustum();
    frust.m_fFar = 10000.0f;
    m_spCamera->SetViewFrustum(frust);
    m_spCamera->Update(0.0f);

    m_spCamera->SetRenderer(m_spRenderer);
    m_spCamera->SetScene(m_spScene);

    return true;
}
//---------------------------------------------------------------------------
void PS2MipMap::ProcessInput()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0, 0);
    assert(pkGamePad != NULL);

    unsigned int uiButtons = pkGamePad->GetCurrentButtons();
    unsigned int uiNewButtons = pkGamePad->GetNewButtons();

    if (uiButtons == 0)
        return;

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_LUP)
    {
        short sL = m_spTexProp->GetBaseL();
        if (sL < 3)
        {
            sL++;
        }
        m_spTexProp->SetBaseL(sL);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_LDOWN)
    {
        short sL = m_spTexProp->GetBaseL();
        if (sL > 0)
        {
            sL--;
        }
        m_spTexProp->SetBaseL(sL);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LLEFT)
    {
        short sK = m_spTexProp->GetBaseK();
        if (sK > -2047)
        {
            sK--;
        }
        m_spTexProp->SetBaseK(sK);
    }

    if (uiButtons & NiInputGamePad::NIGP_MASK_LRIGHT)
    {
        short sK = m_spTexProp->GetBaseK();
        if (sK < 2047)
        {
            sK++;
        }
        m_spTexProp->SetBaseK(sK);
    }

    if (uiNewButtons & NiInputGamePad::NIGP_MASK_RRIGHT)
    {
            m_spTexProp->SetBaseL(0);
            m_spTexProp->SetBaseK(0);
    }
}
//---------------------------------------------------------------------------
void PS2MipMap::ShowString(unsigned int uiX, unsigned int uiY, 
    const char* pcString)
{
    sceDevConsLocate(m_iConsole, uiX, uiY);
    sceDevConsPrintf(m_iConsole, pcString);
}
//---------------------------------------------------------------------------
void PS2MipMap::OnIdle()
{
    UpdateInput();
    ProcessInput();

    const NiFrustum& kFrustum = m_spCamera->GetViewFrustum();

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();

    NiPoint3 kScenePos = m_spScene->GetWorldTranslate();
    NiPoint3 kCamPos = m_spCamera->GetWorldTranslate();
    int iZ = (int) (kScenePos.y - kCamPos.y - kFrustum.m_fNear);
    sprintf(m_acZString, "Sample Z Value: %d", iZ);
    // Note that the division by 16 is done here because we treat the
    // value fed to the GS as a signed 11-bit value, whereas the GS 
    // interprets it as a signed 7:4 value.  
    short sScaledK = m_spTexProp->GetBaseK() / 16;
    sprintf(m_acLODString, "Sample MipMap LOD using Z: %d", 
        (NiFastLog(iZ) << m_spTexProp->GetBaseL()) + sScaledK);
    sprintf(m_acLString, "User specified L: %d", m_spTexProp->GetBaseL()); 
    sprintf(m_acKString, "User specified K: %d (%d)", 
        m_spTexProp->GetBaseK(), sScaledK); 

    sceDevConsClear(m_iConsole);
    ShowString(0, 0, m_acZString);
    ShowString(0, 1, m_acLODString);
    ShowString(0, 2, m_acLString);
    ShowString(0, 3, m_acKString);
    sceDevConsDraw(m_iConsole);

    m_spCamera->SwapBuffers();
}
