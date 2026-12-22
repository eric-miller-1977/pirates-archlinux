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
#ifndef NIMENUITEM_H
#define NIMENUITEM_H


#include <NiScreenTexture.h>
#include <NiScreenSpaceCamera.h>

class NiScreenText;

class NiMenuItem
{
public:
    NiMenuItem(int iIdentifier, bool bSelectable, int iCharacterIndent,
        void* pvData, const char* pcText, NiColorA& kColor, 
        NiScreenSpaceCamera* pCamera);

    NiMenuItem();   // Default Constructor Do not use

    virtual ~NiMenuItem();

    virtual void SetVisible(bool bVisible);
    virtual void SetColor(NiColorA& kNewColor);

    virtual int GetIdentifier();

    virtual const char* GetText();
    virtual void SetText(const char* pcText);

    virtual short GetHeight();
    virtual short GetWidth();

    virtual void AdjustScreenTextureLocation(short sX, short sY);

    virtual int Update(float fAccumTime);

    virtual void ChangeCamera(NiScreenSpaceCamera* pkCamera);

protected:
    void Initialize(int iIdentifier, bool bSelectable, 
        int iCharacterIndent, void* pvData, const char* pcText, 
        NiColorA& kColor, NiScreenSpaceCamera* pCamera);

    short GetIndentOffset();

    int m_iIdentifier;
    bool m_bSelectable;
    int m_iCharacterIndent;
    void* m_pvData;
    NiScreenText* m_pkScreenText;
    NiScreenSpaceCameraPtr m_spCamera;

    friend class NiMenu;
};

#endif