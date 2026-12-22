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

#ifndef SHADOWOBJECT_H
#define SHADOWOBJECT_H

#include <NiAVObject.h>
#include <NiColor.h>

NiSmartPointer(NiCamera);
NiSmartPointer(NiRenderedTexture);
NiSmartPointer(NiRenderer);
NiSmartPointer(NiTextureEffect);

class ShadowObject
{
public:
    static ShadowObject* Create(NiRenderer* pkRenderer, 
        unsigned int uiDetail = 6);

    ~ShadowObject();
    
    void ClickAndStuff(float fTime);

    void SetCaster(NiAVObject* pkCaster);
    
    void SetLightDirection(const NiPoint3& kDir);
    const NiPoint3& GetLightDirection();

    NiTextureEffect* GetShadowEffect();

protected:
    ShadowObject();
    void UpdateShadowCamera(float fTime);
    void UpdateProjection();
    void RecursiveBatchRender(NiAVObject* pkObject);

    NiCameraPtr m_spCamera;

    NiRendererPtr m_spRenderer;

    NiRenderedTexturePtr m_spRenderedTexture;

    NiTextureEffectPtr m_spShadow;
    NiAVObjectPtr m_spCaster;
    NiPoint3 m_kDir;
    unsigned int m_uiIndex;

    NiPropertyStatePtr m_spPropertyState;
};
//---------------------------------------------------------------------------
inline void ShadowObject::SetCaster(NiAVObject* pkCaster)
{
    m_spCaster = pkCaster;
}
//---------------------------------------------------------------------------
inline void ShadowObject::SetLightDirection(const NiPoint3& kDir) 
{ 
    m_kDir = kDir; 
    m_kDir.Unitize(); 
}
//---------------------------------------------------------------------------
inline const NiPoint3& ShadowObject::GetLightDirection() 
{ 
    return m_kDir; 
}
//---------------------------------------------------------------------------
inline NiTextureEffect* ShadowObject::GetShadowEffect() 
{ 
    return m_spShadow; 
}
//---------------------------------------------------------------------------

#endif // SHADOWOBJECT_H

