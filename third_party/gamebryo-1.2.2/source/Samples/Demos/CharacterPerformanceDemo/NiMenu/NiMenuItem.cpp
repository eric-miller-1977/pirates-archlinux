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

#include "NiMenuItem.h"
#include <NiApplication.h>
#include "NiScreenText.h"


//---------------------------------------------------------------------------
NiMenuItem::NiMenuItem(int iIdentifier, bool bSelectable, int iCharacterIndent,
    void* pvData, const char* pcText, NiColorA& kColor, 
    NiScreenSpaceCamera* pCamera)
{
    m_spCamera = NULL;
    m_pkScreenText = NULL;

    Initialize(iIdentifier, bSelectable, iCharacterIndent, pvData, pcText, 
        kColor, pCamera);
}
//---------------------------------------------------------------------------
NiMenuItem::NiMenuItem()
{
    // Default Constructor Do not use
    m_spCamera = NULL;
    m_pkScreenText = NULL;
}
//---------------------------------------------------------------------------
NiMenuItem::~NiMenuItem()
{
    delete m_pkScreenText;
}
//---------------------------------------------------------------------------
void NiMenuItem::Initialize(int iIdentifier, bool bSelectable, 
    int iCharacterIndent, void* pvData, const char* pcText, NiColorA& kColor, 
    NiScreenSpaceCamera* pCamera)
{
    assert(pcText != NULL);

    m_iIdentifier = iIdentifier;
    m_bSelectable = bSelectable;
    m_iCharacterIndent = iCharacterIndent;
    m_pvData = pvData;

    if(m_pkScreenText == NULL)
        m_pkScreenText = new NiScreenText(256, pCamera, kColor);

    SetText(pcText);
    
    m_spCamera = pCamera;
}
//---------------------------------------------------------------------------
short NiMenuItem::GetHeight()
{
    return m_pkScreenText->GetHeight();
}
//---------------------------------------------------------------------------
short NiMenuItem::GetWidth()
{
    return GetIndentOffset() + m_pkScreenText->GetWidth();
}
//---------------------------------------------------------------------------
void NiMenuItem::AdjustScreenTextureLocation(short sX, short sY)
{
    m_pkScreenText->SetTextOrigin(sX + GetIndentOffset(), sY);
}
//---------------------------------------------------------------------------
void NiMenuItem::SetVisible(bool bVisible)
{
    m_pkScreenText->SetVisible(bVisible);
}
//---------------------------------------------------------------------------
void NiMenuItem::SetColor(NiColorA& kNewColor)
{
    m_pkScreenText->SetColor(kNewColor);
}
//---------------------------------------------------------------------------
short NiMenuItem::GetIndentOffset()
{
    return m_iCharacterIndent * m_pkScreenText->GetCharacterSpacing();
}
//---------------------------------------------------------------------------
int NiMenuItem::Update(float fAccumTime)
{
    return 0;
}
//---------------------------------------------------------------------------
int NiMenuItem::GetIdentifier()
{
    return m_iIdentifier;
}
//---------------------------------------------------------------------------
const char* NiMenuItem::GetText()
{
    return m_pkScreenText->GetString();
}
//---------------------------------------------------------------------------
void NiMenuItem::SetText(const char* pcText)
{
    m_pkScreenText->SetString(pcText);
}
//---------------------------------------------------------------------------
void NiMenuItem::ChangeCamera(NiScreenSpaceCamera* pkCamera)
{
    assert(pkCamera);
    m_spCamera = pkCamera;
    if (m_pkScreenText)
        m_pkScreenText->ChangeCamera(pkCamera);
}
//---------------------------------------------------------------------------
