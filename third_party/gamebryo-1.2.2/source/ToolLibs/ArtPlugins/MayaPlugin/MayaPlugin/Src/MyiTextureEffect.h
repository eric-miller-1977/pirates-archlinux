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

#ifndef MYITEXTUREEFFECT_H
#define MYITEXTUREEFFECT_H

#include <NiSmartPointer.h>
#include <NiTList.h>
#include "MyiObject.h"

NiSmartPointer(NiTextureEffect);






class MyiTextureEffect : public MyiObject
{
public:
    MyiTextureEffect(int iLightID);
    MyiTextureEffect();
    NiTextureEffect *GetTextureEffect();
    int GetLightID();

protected:

    void LoadTextureEffect();

    NiTextureEffectPtr m_spTextureEffect;
    int m_iLightID;
};

//---------------------------------------------------------------------------
inline NiTextureEffect *MyiTextureEffect::GetTextureEffect()
{
    return m_spTextureEffect;
}
//---------------------------------------------------------------------------
inline int MyiTextureEffect::GetLightID()
{
    return m_iLightID;
}
//---------------------------------------------------------------------------











class MyiTextureEffectManager
{
public:
    
    MyiTextureEffectManager();
    ~MyiTextureEffectManager();

    void AddTextureEffect(int iLightID);

    NiTextureEffect *GetTextureEffect(int iLightID);
    bool Fail();

protected:

    bool IsTextureEffect(int iLightID);

    NiTList<MyiTextureEffect*> m_pTextureEffects;
    bool m_bFail;

};

//---------------------------------------------------------------------------
inline bool MyiTextureEffectManager::Fail()
{
    return m_bFail;
}
//---------------------------------------------------------------------------






#endif 
