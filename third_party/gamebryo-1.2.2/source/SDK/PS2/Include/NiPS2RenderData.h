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

#ifndef NIPS2RENDERDATA_H
#define NIPS2RENDERDATA_H

#include "NiPS2VifCode.h"
#include <NiMatrix4_PS2.h>

#include <NiColor.h>
#include <NiDynamicEffect.h>
#include <NiVertexColorProperty.h>
#include <NiRect.h>
#include <eetypes.h>
#include <assert.h>

class NiFogProperty;
class NiFrustum;
class NiLight;
class NiMaterialProperty;
class NiPoint3;
class NiTextureEffect;
class NiTextureTransform;

class NiPS2RenderData
{
public:
    NiPS2RenderData();
    void Init(unsigned int uiWidth, unsigned int uiHeight,
        unsigned int uiZBPSM);

    void SetFrameSize(unsigned int uiWidth, unsigned int uiHeight);
    void RestoreFrameSize();
    unsigned int GetWidth() const;
    unsigned int GetOrigWidth() const;
    unsigned int GetHeight() const;
    unsigned int GetOrigHeight() const;
    void GetGuardRatio(float *pfGuard) const;
    void SetCamera(const NiPoint3 &kX, const NiPoint3 &kY, const NiPoint3 &kZ, 
        const NiPoint3 &kEye, const NiFrustum &kFrustum, 
        const NiRect<float> &kPort);
    void SetModelTransform(const NiTransform &kXform);
    void AddNormalMatrixData();
    bool AddLightData(NiLight *pkLight,
        const NiMaterialProperty *pkMaterial, 
        NiVertexColorProperty::SourceVertexMode eVertexMode,
        NiDynamicEffect::EffectType eType);
    void AddFogData(const NiFogProperty* pkFog);
    void AddParticleData(unsigned int uiTextureWidth, 
        unsigned int uiTextureHeight, float fWorldSize, float fColorScale);
    void AddTextureTransform(NiTextureEffect* pkTE);
    void AddTextureTransform(const NiTextureTransform* pkTextureTransform);
    void AddLinesData(float fColorScale, bool bClip);
    void Reset();
    unsigned int GetDataSize() const;
    void IncDataAddr(unsigned int uiInc);
    void SetResetAddr(unsigned int uiAddr);
    unsigned int GetDataAddr() const;
    void Finish();
    float GetWorldScale() const;
    void AddProjectData();
    void AddClipData(unsigned long ulPrim);
    void AddCameraPosition();
    int ScreenZ(float fZ) const;
    void EndFrame();
    unsigned int GetDmaSize() const;
    const u_long128* GetDmaData() const;
    float GetViewDistance(const NiPoint3& kWorld) const;
    float CalcScreenPixels(const NiBound& kWorldBound);

    void GetDefaultColor(NiColorA& kColor) const;
    void SetDefaultColor(const NiColor &kColor, float fAlpha);
    void AddDefaultColor(const NiColor &kColor);

    const NiMatrix4& GetWorldToCamera() const;

    typedef bool (NiPS2RenderData::*AddLightDataFunc)(NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eVertexMode);

    enum 
    { 
        MAX_LIGHTS = 8 
    };

    enum
    {
        // The renderer needs to know the maximum number of VU1 quadwords
        // required by the renderdata for a dynamic multitexture rendering
        // pass so it can pad the renderdata for all the other passes.

        TEXTURE_XFORM_SIZE = 5,
    };

protected:
    enum
    {
        FOG_DATA_SIZE = 3,
        CLIP_DATA_SIZE = 8,
        SINGLE_LIGHT_SIZE = 4, // spot light
        LIGHT_DATA_SIZE = SINGLE_LIGHT_SIZE * MAX_LIGHTS,
        TEXTURE_TRANSFORM_SIZE = 5,

        MAX_DATA_SIZE = FOG_DATA_SIZE + LIGHT_DATA_SIZE +
            CLIP_DATA_SIZE
    };

    void MakeViewMatrix(const NiPoint3 &kX, const NiPoint3 &kY, 
        const NiPoint3 &kZ, const NiPoint3 &kEye);
    void MakeProjMatrix(const NiFrustum &kFrustum);
    void MakeViewport(const NiRect<float> &kPort);
    void MakeVPPVMatrix();

    bool AddAmbientLightData(NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eVertexMode);
    bool AddDirectionalLightData(NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eVertexMode);
    bool AddPointLightData(NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eVertexMode);
    bool AddSpotLightData(NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eVertexMode);

    void AddDiffuseColor(const NiLight *pkLight, 
        const NiMaterialProperty *pkMaterial,
        NiVertexColorProperty::SourceVertexMode eMode);
    void AddColorData(const NiColor &kColor, float fDimmer);

    static AddLightDataFunc ms_apfnAddLightDataFunc[
        NiDynamicEffect::MAX_TYPES];

    NiPS2VifCode m_kStCycl __attribute__ ((aligned(16)));
    NiPS2VifCode m_kStRow;
    float m_afDefaultColor[4];
    NiPS2VifCode m_kNop;
    NiPS2VifCode m_kUnpack;
    u_long128 m_auqData[MAX_DATA_SIZE];

    NiPoint4 m_kViewportScale;
    NiPoint4 m_kViewportOffset;
    NiPoint4 m_kGuardRatio;
    NiMatrix4 m_kWorldToView;

    // Assembly code assumes these 6 matrices are adjacent. Don't reorder:
    NiMatrix4 m_kP_V;
    NiMatrix4 m_kVP_P_V;
    NiMatrix4 m_kVertexModelToWorld;
    NiMatrix4 m_kVertexWorldToModel;
    NiMatrix4 m_kVectorWorldToModel;
    NiMatrix4 m_kVectorModelToWorld;

    NiPoint3 m_kWorldCameraPos __attribute__((aligned(16)));
    NiPoint3 m_kWorldCameraDir __attribute__((aligned(16)));

    NiMatrix4 m_kP;
    float m_fNear, m_fFar;
    bool m_bOrtho;
    float m_f2DivRminusL, m_f2DivTminusB;
    float m_fRadiusMultiplier;
    float m_fWorldScale;
    unsigned int m_uiDataSize;
    unsigned int m_uiDataAddr;
    unsigned int m_uiResetAddr;
    unsigned int m_uiWidth, m_uiHeight;
    unsigned int m_uiOrigWidth, m_uiOrigHeight;
    unsigned int m_uiFrameID;
};

#include "NiPS2RenderData.inl"

#endif // NIPS2RENDERDATA_H
