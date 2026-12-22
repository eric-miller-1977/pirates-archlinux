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

#include "MousePicking.h"
#include <NiPick.h>
#include <NiSystemCursor.h>

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new MousePicking;
}
//---------------------------------------------------------------------------
MousePicking::MousePicking () : NiApplication("MousePicking Demo",640,480)
{
#if defined(WIN32) && !defined(_XBOX)
    // Disable system cursor since we're using NiCursor. 
    m_bExclusiveMouse = true;
#endif

    m_bLastIndexSet = false;
}
//---------------------------------------------------------------------------
NiTriShape* MousePicking::CreateDome (unsigned int uiX, unsigned int uiY,
    float fSize)
{
    NiPoint3* pkVerts = new NiPoint3[uiX*uiY];
    NiPoint2* pkText = new NiPoint2[uiX*uiY];
    NiColorA* pkCols = new NiColorA[uiX*uiY];
    unsigned short* pConn = new unsigned short[(uiX-1)*(uiY-1)*6];

    float fRadiusSq = fSize*fSize*0.25f;
    float fHalfSize = 0.5f*fSize;

    unsigned int i,j;
    for (j = 0; j < uiY; j++)
    {
        for (i = 0; i < uiX; i++)
        {
            int index = j*uiX + i;

            pkVerts[index].z = fSize*i / (float)(uiX-1);
            pkVerts[index].y = fSize*j / (float)(uiY-1);

            float fDy = fHalfSize - pkVerts[index].y;
            float fDz = fHalfSize - pkVerts[index].z;
            float fZ = fRadiusSq  - fDy*fDy - fDz*fDz;
            pkVerts[index].x = (fZ < 0.0f ? 0.0f : -NiSqrt(fZ));

            pkCols[index] = NiColorA::WHITE;
            pkText[index] = NiPoint2::ZERO;
        }
    }

    unsigned short* pusTmp = pConn;
    for (j = 0; j < uiY-1; j++)
    {
        for (i = 0; i < uiX-1; i++)
        {
            *pusTmp++ = (j+1)*uiX + i + 1;
            *pusTmp++ = (j+1)*uiX + i;
            *pusTmp++ = j*uiX + i;
            *pusTmp++ = j*uiX + i + 1;
            *pusTmp++ = (j+1)*uiX + i + 1;
            *pusTmp++ = j*uiX + i;
        }
    }

    NiTriShape* pDome = new NiTriShape(uiX*uiY, pkVerts, 0, pkCols, pkText,
        1, NiGeometryData::NBT_METHOD_NONE, (uiX-1)*(uiY-1)*2, pConn);

    pDome->CalculateNormals();

    return pDome;
}
//---------------------------------------------------------------------------
bool MousePicking::CreateScene ()
{
    // create mesh
    NiTriShape* pDome = CreateDome(10,10,20.0f);
    pDome->SetTranslate(NiPoint3(0.0f,-10.0f,-10.0f));

    // build the scene graph root
    m_spScene = new NiNode;
    m_spScene->AttachChild(pDome);
    m_spScene->SetTranslate(NiPoint3(60.0f,0.0f,0.0f));

    // attach texture
    NiTexturingProperty* pkTexProp = 
        new NiTexturingProperty(ConvertMediaFilename("Cross.bmp"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    m_spScene->AttachProperty(pkTexProp);

    // use dynamic lighting
    NiVertexColorProperty* pVertexColor = new NiVertexColorProperty;
    pVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spScene->AttachProperty(pVertexColor);

    // attach a material for lighting
    NiMaterialProperty* pMat = new NiMaterialProperty;
    pMat->SetAmbientColor(0.5f*NiColor::WHITE);
    pMat->SetDiffuseColor(NiColor::WHITE);
    pMat->SetEmittance(NiColor::BLACK);
    pMat->SetSpecularColor(NiColor::WHITE);
    m_spScene->AttachProperty(pMat);

    CreateLight();

    return true;
}

//---------------------------------------------------------------------------
void MousePicking::CreateLight ()
{
    NiDirectionalLightPtr spLight = new NiDirectionalLight;
    spLight->SetAmbientColor(NiColor(0.05f,0.05f,0.05f));
    spLight->SetDiffuseColor(NiColor(1.0f,1.0f,1.0f));
    spLight->SetSpecularColor(NiColor(1.0f,1.0f,1.0f));
    spLight->SetDimmer(0.5f);

    spLight->AttachAffectedNode(m_spScene);

    m_spLight = spLight;
    
    m_spLight->Update(0.0f);
}
//---------------------------------------------------------------------------
void MousePicking::CreatePick ()
{
    m_pPick = new NiPick;
    m_pPick->SetPickType(NiPick::FIND_ALL);
    m_pPick->SetSortType(NiPick::SORT);
    m_pPick->SetIntersectType(NiPick::TRIANGLE_INTERSECT);
    m_pPick->SetFrontOnly(false);
    m_pPick->SetReturnTexture(true);
    m_pPick->SetReturnNormal(true);
    m_pPick->SetReturnColor(true);
    m_pPick->SetTarget(m_spScene);
}
//---------------------------------------------------------------------------
bool MousePicking::Initialize ()
{
    if (!NiApplication::Initialize())
        return false;
    
    NiRect<int> kRect;

    kRect.m_left = 0;
    kRect.m_top = 0;
    kRect.m_right = m_spRenderer->GetBackbufferWidth();
    kRect.m_bottom = m_spRenderer->GetBackbufferHeight();

    m_spCursor = NiSystemCursor::Create(m_spRenderer, kRect, 
        NiCursor::IMMEDIATE, NiSystemCursor::STANDARD);

    if (m_spCursor == 0)
        return false;

    m_spCursor->SetPosition(0.0f, 320, 240);
    m_spCursor->Show(true);

    CreatePick();

    return true;
}
//---------------------------------------------------------------------------
void MousePicking::Terminate ()
{
    m_spLight = 0;
    delete m_pPick;

    NiSystemCursor::Shutdown();

    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
bool MousePicking::ReadMouse (int& iX, int& iY)
{
    NiInputMouse* pkMouse = m_spInputSystem->GetMouse();

    if (!pkMouse)
        return false;

    if (pkMouse->ButtonIsDown(NiInputMouse::NIM_LEFT))
    {
        m_spCursor->GetScreenSpacePosition(iX, iY);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void MousePicking::PickObjects (int iX, int iY)
{
    // construct the picking ray
    NiPoint3 origin, dir;
    m_spCamera->WindowPointToRay(iX,iY,origin,dir);
    
    if (m_pPick->PickObjects(origin,dir))
    {
        // get pick results
        NiPick::Results& pickResults = m_pPick->GetResults();
        NiPick::Record* pPickRecord = pickResults.GetAt(0);
        NiTriShape* pTriShape =
            NiDynamicCast(NiTriShape,pPickRecord->GetAVObject());
        assert(pTriShape);

        NiPoint2* pkTexture = pTriShape->GetTextures();

        if (m_bLastIndexSet)
        {
            pkTexture[m_usVertexIndex[0]].x = 0.0f;
            pkTexture[m_usVertexIndex[0]].y = 0.0f;
            pkTexture[m_usVertexIndex[1]].x = 0.0f;
            pkTexture[m_usVertexIndex[1]].y = 0.0f;
            pkTexture[m_usVertexIndex[2]].x = 0.0f;
            pkTexture[m_usVertexIndex[2]].y = 0.0f;
        }

        pPickRecord->GetVertexIndices(m_usVertexIndex[0],
            m_usVertexIndex[1],m_usVertexIndex[2]);
        
        pkTexture[m_usVertexIndex[0]].x = 0.5f;
        pkTexture[m_usVertexIndex[0]].y = 0.5f;
        pkTexture[m_usVertexIndex[1]].x = 0.5f;
        pkTexture[m_usVertexIndex[1]].y = 0.5f;
        pkTexture[m_usVertexIndex[2]].x = 0.5f;
        pkTexture[m_usVertexIndex[2]].y = 0.5f;

        m_bLastIndexSet = true;
        pTriShape->GetModelData()->MarkAsChanged(
            NiGeometryData::TEXTURE_MASK);
    }
}
//---------------------------------------------------------------------------
void MousePicking::OnIdle ()
{
    if (!MeasureTime())
        return;

    // Update the input system
    UpdateInput();

    // Handle User Input
    ProcessInput();

    int iX, iY;
    if (ReadMouse(iX,iY))
        PickObjects(iX,iY);

    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | 
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();

    m_spCursor->Draw(0);

    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void MousePicking::ProcessInput()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    if (!pkKeyboard)
        return;

    NiPoint3 trn;
    NiMatrix3 rot;
    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_1))
        m_pPick->SetSortType(NiPick::SORT);
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_2))
        m_pPick->SetSortType(NiPick::NO_SORT);
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_3))
        m_pPick->SetPickType(NiPick::FIND_ALL);
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_4))
        m_pPick->SetPickType(NiPick::FIND_FIRST);
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_5))
        m_pPick->SetFrontOnly(false);
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_6))
        m_pPick->SetFrontOnly(true);

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
    {
        trn = m_spScene->GetTranslate();
        trn -= fFactor*m_spCamera->GetWorldRightVector();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
    {
        trn = m_spScene->GetTranslate();
        trn += fFactor*m_spCamera->GetWorldRightVector();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
    {
        trn = m_spScene->GetTranslate();
        trn -= fFactor*m_spCamera->GetWorldUpVector();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
    {
        trn = m_spScene->GetTranslate();
        trn += fFactor*m_spCamera->GetWorldUpVector();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
    {
        trn = m_spScene->GetTranslate();
        trn -= fFactor*m_spCamera->GetWorldDirection();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
    {
        trn = m_spScene->GetTranslate();
        trn += fFactor*m_spCamera->GetWorldDirection();
        m_spScene->SetTranslate(trn);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_H))
    {
        rot.MakeXRotation(-0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Y))
    {
        rot.MakeXRotation(0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_J))
    {
        rot.MakeYRotation(-0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
    {
        rot.MakeYRotation(0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
    {
        rot.MakeZRotation(-0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_I))
    {
        rot.MakeZRotation(0.1f);
        m_spScene->SetRotate(m_spScene->GetRotate()*rot);
        
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication();
        
    }
    
    NiInputMouse* pkMouse = m_spInputSystem->GetMouse();
    if (pkMouse)
    {
        int iX, iY, iZ = 0;
        if (pkMouse->GetPositionDelta(iX, iY, iZ))
        {
            if ((iX != 0) || (iY != 0))
                m_spCursor->Move(0.0f, iX, iY);
        }
    }
    
    m_spScene->Update(0.0f);
}
//---------------------------------------------------------------------------
