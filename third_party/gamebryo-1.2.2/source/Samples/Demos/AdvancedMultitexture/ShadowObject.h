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

#include <NiColor.h>
#include <NiNode.h>

NiSmartPointer(NiCamera);
NiSmartPointer(MasterPropertyAccumulator);
NiSmartPointer(NiRenderedTexture);
NiSmartPointer(NiRenderer);
NiSmartPointer(NiTextureEffect);

class ShadowObject
{
public:
    static ShadowObject* Create(NiRenderer* pRenderer, 
        unsigned int uiDetail = 6);

    ~ShadowObject();
    
    void ClickAndStuff(float fTime);

    void SetCaster(NiNode* pCaster);
    
    void SetLightDirection(const NiPoint3& dir);
    const NiPoint3& GetLightDirection();

    NiTextureEffect* GetShadowEffect();

protected:
    ShadowObject();
    void UpdateShadowCamera(float fTime);
    void UpdateProjection();

    NiCameraPtr m_spCamera;

    NiRendererPtr m_spRenderer;

    NiRenderedTexturePtr m_spRenderedTexture;

    NiTextureEffectPtr m_spShadow;
    NiNodePtr m_spCaster;
    NiPoint3 m_dir;
    unsigned int m_uiIndex;

    MasterPropertyAccumulatorPtr m_spSort;
};
//---------------------------------------------------------------------------
inline void ShadowObject::SetCaster(NiNode* pCaster)
{
    m_spCaster = pCaster;
}
//---------------------------------------------------------------------------
inline void ShadowObject::SetLightDirection(const NiPoint3& dir) 
{ 
    m_dir = dir; 
    m_dir.Unitize(); 
}
//---------------------------------------------------------------------------
inline const NiPoint3& ShadowObject::GetLightDirection() 
{ 
    return m_dir; 
}
//---------------------------------------------------------------------------
inline NiTextureEffect* ShadowObject::GetShadowEffect() 
{ 
    return m_spShadow; 
}
//---------------------------------------------------------------------------

#endif // SHADOWOBJECT_H

