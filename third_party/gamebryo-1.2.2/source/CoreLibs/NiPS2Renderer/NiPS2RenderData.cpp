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

#include "NiPS2RenderData.h"
#include <NiFogProperty.h>
#include <NiMaterialProperty.h>
#include <NiCamera.h> // for NiFrustum
#include <NiLight.h>
#include <NiDirectionalLight.h>
#include <NiPointLight.h>
#include <NiSpotLight.h>
#include <NiTextureEffect.h>
#include <eeregs.h>
#include <libgraph.h>

#if !defined(_WIN32)

NiPS2RenderData::AddLightDataFunc NiPS2RenderData::ms_apfnAddLightDataFunc[] = 
{
    &NiPS2RenderData::AddAmbientLightData,
    &NiPS2RenderData::AddDirectionalLightData,
    &NiPS2RenderData::AddPointLightData,
    &NiPS2RenderData::AddSpotLightData
};

//---------------------------------------------------------------------------
NiPS2RenderData::NiPS2RenderData()
{
    m_uiFrameID = 0;
    m_uiResetAddr = 0;

    Reset();
    m_kStCycl = NiPS2VifCode::StCycl(1, 1);
    m_kStRow = NiPS2VifCode::StRow();
    m_kNop = NiPS2VifCode::Nop();

    assert(ms_apfnAddLightDataFunc[NiDynamicEffect::AMBIENT_LIGHT] == 
        &NiPS2RenderData::AddAmbientLightData);
    assert(ms_apfnAddLightDataFunc[NiDynamicEffect::DIR_LIGHT] == 
        &NiPS2RenderData::AddDirectionalLightData);
    assert(ms_apfnAddLightDataFunc[NiDynamicEffect::POINT_LIGHT] == 
        &NiPS2RenderData::AddPointLightData);
    assert(ms_apfnAddLightDataFunc[NiDynamicEffect::SPOT_LIGHT] == 
        &NiPS2RenderData::AddSpotLightData);

    m_kViewportOffset.SetW(1.0f);

    asm __volatile__("SQC2 vf00, 0x30(%0)" : : "r" (&m_kVectorModelToWorld));
}

//---------------------------------------------------------------------------
void NiPS2RenderData::Init(unsigned int uiWidth, unsigned int uiHeight,
    unsigned int uiZBPSM)
{
    SetFrameSize(uiWidth, uiHeight);
    m_uiOrigWidth = uiWidth;
    m_uiOrigHeight = uiHeight;

    // Z values in the range -1..1 are scaled and then offset. We
    // want to scale z take advantage of the full precision of whatever
    // z-buffer format is being used.  The ideal scale/offset would transform 
    // 1.0 to a value whose integer representation has as many 1s as
    // there are bits in the z buffer and would transform -1.0 to 0. 
    // However, we decrease the Z scale slightly from the ideal value to
    // prevent floating point imprecisions from causing overflow/underflow. 
    // (The ideal scale value would be the same as the offset value.)

    // To simplify fogging, we always use the XYZF2 register to specify
    // vertices. That limits Z Buffer precision to 24 bits, so 32- and 24-bit
    // are treated identically.

    switch (uiZBPSM)
    {
        case SCE_GS_PSMZ16:
        case SCE_GS_PSMZ16S:
            m_kViewportScale.SetZ(32760.0f);
            m_kViewportOffset.SetZ(32767.5f);
            break;
        case SCE_GS_PSMZ24:
        case SCE_GS_PSMZ32:
            m_kViewportScale.SetZ(8388600.0f);
            m_kViewportOffset.SetZ(8388607.5f);
            break;
    }
}

//---------------------------------------------------------------------------
void NiPS2RenderData::SetFrameSize(unsigned int uiWidth,
    unsigned int uiHeight)
{
    m_uiWidth = uiWidth;
    m_uiHeight = uiHeight;
    m_fRadiusMultiplier = NiMax(
        m_f2DivRminusL * (float) m_uiWidth,
        m_f2DivTminusB * (float) m_uiHeight);
    const float fVirtualFrameBufferSize = 4095.0f;
    m_kGuardRatio.Set(
        fVirtualFrameBufferSize / m_uiWidth,
        fVirtualFrameBufferSize / m_uiHeight, 
        m_uiWidth / fVirtualFrameBufferSize,
        m_uiHeight / fVirtualFrameBufferSize);
}

//---------------------------------------------------------------------------
float NiPS2RenderData::CalcScreenPixels(const NiBound& kWorldBound)
{
    float fPixels = kWorldBound.GetRadius() * m_fRadiusMultiplier;

    if (!m_bOrtho)
    {
        float fViewDist = GetViewDistance(kWorldBound.GetCenter());
        fPixels /= fViewDist;
    }

    return fPixels;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::SetCamera(const NiPoint3 &kX, const NiPoint3 &kY,
    const NiPoint3 &kZ, const NiPoint3 &kEye, const NiFrustum &kFrustum,
    const NiRect<float> &kPort)
{
    MakeViewMatrix(kX, kY, kZ, kEye);
    MakeProjMatrix(kFrustum);
    m_fNear = kFrustum.m_fNear;
    m_fFar = kFrustum.m_fFar;
    m_bOrtho = kFrustum.m_bOrtho;
    MakeViewport(kPort);
    MakeVPPVMatrix();

    m_kWorldCameraPos = kEye;
    m_kWorldCameraDir = -kZ;
    m_f2DivRminusL = 2.0f / (kFrustum.m_fRight - kFrustum.m_fLeft);
    m_f2DivTminusB = 2.0f / (kFrustum.m_fTop - kFrustum.m_fBottom);
    m_fRadiusMultiplier = NiMax(
        m_f2DivRminusL * (float) m_uiWidth,
        m_f2DivTminusB * (float) m_uiHeight);
}

//---------------------------------------------------------------------------
void NiPS2RenderData::MakeViewMatrix(const NiPoint3 &kX, const NiPoint3 &kY,
    const NiPoint3 &kZ, const NiPoint3 &kEye)
{
    m_kWorldToView.m_akCols[0].SetVector(kX.x, kY.x, kZ.x);
    m_kWorldToView.m_akCols[1].SetVector(kX.y, kY.y, kZ.y);
    m_kWorldToView.m_akCols[2].SetVector(kX.z, kY.z, kZ.z);
    m_kWorldToView.m_akCols[3].Set(-kX * kEye, -kY * kEye, -kZ * kEye, 1.0f);
}

//---------------------------------------------------------------------------
//
// m_kP projects:
//      points on the right frustum plane to x = 1
//      points on the left frustum plane to x = -1
//      points on the bottom frustum plane to y = 1
//      points on the top frustum plane to y = -1
//      points on the near frustum plane to z = 1
//      points on the far frustum plane to z = -1
//
// The matrix produces a w value which equals (-z). Since the Q texture
// coordinate is 1/w, our Q value is (-1/z). That z is in camera space. Since
// our camera looks down the negative z axis, Q will be positive.

void NiPS2RenderData::MakeProjMatrix(const NiFrustum &kFrustum)
{
    float fInvFminusN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);

    if (kFrustum.m_bOrtho)
    {
        float fInvRminusL = 1.0f / (kFrustum.m_fRight - kFrustum.m_fLeft);
        float fInvBminusT = 1.0f / (kFrustum.m_fBottom - kFrustum.m_fTop);

        m_kP.m_akCols[0].SetVector(2.0f * fInvRminusL, 0.0f, 0.0f);        
        m_kP.m_akCols[1].SetVector(0.0f, 2.0f * fInvBminusT, 0.0f);        
        m_kP.m_akCols[2].SetVector(0.0f, 0.0f, 2.0f * fInvFminusN);        
        m_kP.m_akCols[3].Set(
            -(kFrustum.m_fRight + kFrustum.m_fLeft) * fInvRminusL,
            -(kFrustum.m_fBottom + kFrustum.m_fTop) * fInvBminusT,
            (kFrustum.m_fFar + kFrustum.m_fNear) * fInvFminusN, 1.0f);
    }
    else
    {
        // kFrustum contains values defined at 1 unit along direction vector.
        // scale them to be on the near plane for opengl-like projection
        // matrix.
        float fL = kFrustum.m_fLeft * kFrustum.m_fNear;
        float fR = kFrustum.m_fRight * kFrustum.m_fNear;
        float fT = kFrustum.m_fTop * kFrustum.m_fNear;
        float fB = kFrustum.m_fBottom * kFrustum.m_fNear;
        float fTwoNear = 2.0f * kFrustum.m_fNear;
        float fInvRminusL = 1.0f / (fR - fL);
        float fInvBminusT = 1.0f / (fB - fT);

        m_kP.m_akCols[0].SetVector(
            fTwoNear * fInvRminusL, 
            0.0f, 
            0.0f);
        
        m_kP.m_akCols[1].SetVector(
            0.0f, 
            fTwoNear * fInvBminusT,
            0.0f);
        
        m_kP.m_akCols[2].Set(
            (fR + fL) * fInvRminusL,
            (fT + fB) * fInvBminusT,
            (kFrustum.m_fFar + kFrustum.m_fNear) * fInvFminusN,
            -1.0f);
        
        m_kP.m_akCols[3].SetVector(
            0.0f, 
            0.0f, 
            fTwoNear * kFrustum.m_fFar * fInvFminusN);
    }

    m_kP_V = m_kP * m_kWorldToView;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::MakeViewport(const NiRect<float> &kPort)
{
    assert(kPort.m_left >= 0.0f);
    assert(kPort.m_left <= kPort.m_right);
    assert(kPort.m_right <= 1.0f);
    assert(kPort.m_bottom >= 0.0f);
    assert(kPort.m_bottom <= kPort.m_top);
    assert(kPort.m_top <= 1.0f);

    float fRminusL = kPort.m_right - kPort.m_left;
    float fTminusB = kPort.m_top - kPort.m_bottom;
    float fHalfWidth = m_uiWidth / 2;
    float fHalfHeight = m_uiHeight / 2;
    float fScaleX = fHalfWidth * fRminusL;
    m_kViewportScale.SetX(fScaleX);
    float fScaleY = fHalfHeight * fTminusB;
    m_kViewportScale.SetY(fScaleY);

    // The (2048.0f - fHalfWidth) term accounts for the value of (2048 - w/2)
    // in the GS XYOFFSET register.
    float fOffx = (kPort.m_left + kPort.m_right) * fHalfWidth +
        (2048.0f - fHalfWidth);
    m_kViewportOffset.SetX(fOffx);

    // The (2048.0f - fHalfHeight) term accounts for the value of (2048 - h/2)
    // in the GS XYOFFSET register.
    float fOffy = (2.0f - (kPort.m_top + kPort.m_bottom)) * fHalfHeight +
        (2048.0f - fHalfHeight);
    m_kViewportOffset.SetY(fOffy);
}

//---------------------------------------------------------------------------
void NiPS2RenderData::MakeVPPVMatrix()
{
    // If clipping is required, vertices are transformed by (m_kP_V *
    // m_kVertexModelToWorld), then translated by m_kViewportOffset, then 
    // scaled by m_kViewportScale. If clipping is not required,
    // all of those operations are combined into one matrix, (m_kVP_P_V *
    // m_kVertexModelToWorld). This function calculates the matrix m_kVP_P_V.

    NiMatrix4 kVP;

    kVP.m_akCols[0].SetVector(
        m_kViewportScale.X(),
        0.0f,
        0.0f);

    kVP.m_akCols[1].SetVector(
        0.0f,
        m_kViewportScale.Y(),
        0.0f);

    kVP.m_akCols[2].SetVector(
        0.0f,
        0.0f,
        m_kViewportScale.Z());

    kVP.m_akCols[3] = m_kViewportOffset;

    m_kVP_P_V = kVP * m_kP_V;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddTextureTransform(NiTextureEffect* pkTE)
{
    // The texture coordinate calculation is performed in world space.  
    NiMatrix4* pkM2W;

    if (pkTE->GetTextureCoordGen() == NiTextureEffect::SPHERE_MAP)
    {
        AddCameraPosition();

        // The model space reflection vector for a vertex is calculated
        // in spheremap vu1 code.  This reflection vector is multiplied
        // by the matrix calculated here which is the combination of 
        // the object's model to world matrix and the world texture
        // projection from the texture effect.
        pkM2W = &m_kVectorModelToWorld;
    }
    else
    {
        // Incoming model space vertices are transformed to world space.
        // In this frame, the texture effect's world projection transforms 
        // are applied to generate the texture coordinates.
        pkM2W = &m_kVertexModelToWorld;
    }

#ifdef _DEBUG
    // Assembly code assumes translation is stored immediately after
    // rotation. Make sure that is true:
    const float *pfProjRot = (float *) &pkTE->GetWorldProjectionMatrix();
    const float *pfProjTrans = 
        (float *) &pkTE->GetWorldProjectionTranslation();
    assert(&pfProjRot[12] == &pfProjTrans[0]);
#endif

    // W is the matrix formed by combining pkTE->GetWorldProjectionMatrix()
    // and pkTE->GetWorldProjectionTranslation() into a 4x4 matrix. This code
    // computes the matrix W * m_kVertexModelToWorld and adds it to the 
    // RenderData.

    asm __volatile__("
        LQC2 vf10, 0x00(%0)
        LQC2 vf11, 0x10(%0)
        LQC2 vf12, 0x20(%0)
        LQC2 vf13, 0x30(%0)
        LQC2 vf20, 0x00(%1)
        LQC2 vf21, 0x10(%1)
        LQC2 vf22, 0x20(%1)
        LQC2 vf23, 0x30(%1)
        VMOVE.w vf13, vf00
        VMULAx.xyzw ACC, vf10, vf20x
        VMADDAy.xyzw ACC, vf11, vf20y
        VMADDz.xyzw vf15, vf12, vf20z
        VMULAx.xyzw ACC, vf10, vf21x
        VMADDAy.xyzw ACC, vf11, vf21y
        VMADDz.xyzw vf16, vf12, vf21z
        VMULAx.xyzw ACC, vf10, vf22x
        VMADDAy.xyzw ACC, vf11, vf22y
        VMADDz.xyzw vf17, vf12, vf22z
        VMULAx.xyzw ACC, vf10, vf23x
        VMADDAy.xyzw ACC, vf11, vf23y
        VMADDAz.xyzw ACC, vf12, vf23z
        VMADDw.xyzw vf18, vf13, vf00w
        SQC2 vf15, 0x00(%2)
        SQC2 vf16, 0x10(%2)
        SQC2 vf17, 0x20(%2)
        SQC2 vf18, 0x30(%2)
    ": 
     : "r" (&pkTE->GetWorldProjectionMatrix()),
       "r" (pkM2W),
       "r" (&m_auqData[m_uiDataSize])
    );

    m_uiDataSize += 4;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddTextureTransform(
    const NiTextureTransform* pkTextureTransform)
{
    const u_long128* puqMatrix = (const u_long128*)
        pkTextureTransform->GetMatrix();
    u_long128* puqData = &m_auqData[m_uiDataSize];
    puqData[0] = puqMatrix[0];
    puqData[1] = puqMatrix[1];
    puqData[2] = puqMatrix[2];
    m_uiDataSize += 3;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::SetModelTransform(const NiTransform &kXform)
{
    asm __volatile__ ("
        LQC2 vf04, 0x30(%0)          # vf04 = (scale, trans)
        LQC2 vf01, 0x00(%0)
        LQC2 vf02, 0x10(%0)
        LQC2 vf03, 0x20(%0)          # vf01-vf03 = rot

        SQC2 vf01, 0xc0(%1)
        SQC2 vf02, 0xd0(%1)
        SQC2 vf03, 0xe0(%1)          # m_kVectorModelToWorld

        VDIV Q, vf00w, vf04w         # Q = 1 / scale

                                     #         x    y    z    w
                                     # vf01 = (c0r0 c0r1 c0r2 0)
                                     # vf02 = (c1r0 c1r1 c1r2 0)
                                     # vf03 = (c2r0 c2r1 c2r2 0)

        VMOVE.xw vf08, vf01          # vf08 = (c0r0 -    -    0)
        VADDx.y vf08, vf00, vf02x    # vf08 = (c0r0 c1r0 -    0)
        VADDx.z vf08, vf00, vf03x    # vf08 = (c0r0 c1r0 c2r0 0)

        VADDy.x vf09, vf00, vf01y    # vf09 = (c0r1 -    -    0)
        VMOVE.yw vf09, vf02          # vf09 = (c0r1 c1r1 -    0)
        VADDy.z vf09, vf00, vf03y    # vf09 = (c0r1 c1r1 c2r1 0)

        VADDz.x vf10, vf00, vf01z    # vf10 = (c0r2 -    -    -)
        VADDz.y vf10, vf00, vf02z    # vf10 = (c0r2 c1r2 -    -)
        VMOVE.zw vf10, vf03          # vf10 = (c0r2 c1r2 c2r2 0)

        SQC2 vf08, 0x80(%1)
        SQC2 vf09, 0x90(%1)
        SQC2 vf10, 0xa0(%1)          # vf08-vf09 = m_kVectorWorldToModel

        VMULw.xyz vf01, vf01, vf04w
        VMULw.xyz vf02, vf02, vf04w
        VMULw.xyz vf03, vf03, vf04w
        VMOVE.w vf04, vf00
        SQC2 vf01, 0x00(%1)
        SQC2 vf02, 0x10(%1)
        SQC2 vf03, 0x20(%1)
        SQC2 vf04, 0x30(%1)          # vf01-vf04 = m_kVertexModelToWorld

        VSUB.xyz vf15, vf00, vf04    # vf10 = -trans

        VMULq.xyz vf12, vf08, Q
        VMULq.xyz vf13, vf09, Q
        VMULq.xyz vf14, vf10, Q      # vf12-14 = transpose(R) / scale

        VMULAx.xyz  ACC, vf12, vf15x
        VMADDAy.xyz ACC, vf13, vf15y
        VMADDz.xyz vf15, vf14, vf15z # vf15 = (transpose(R) / scale) * -trans

        SQC2 vf12, 0x40(%1)
        SQC2 vf13, 0x50(%1)
        SQC2 vf14, 0x60(%1)
        SQC2 vf15, 0x70(%1)          # store m_kVertexWorldToModel
    ":
     : "r" (&kXform), "r" (&m_kVertexModelToWorld)
    );

    m_fWorldScale = kXform.m_fScale;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddProjectData()
{
    // GCC has been observed to output bad code for the NiMatrix4 function that
    // multiplies two matrices, so do the multiplication here manually:

    asm __volatile__ ("
        LQC2 vf01, 0x00(%0)
        LQC2 vf02, 0x10(%0)
        LQC2 vf03, 0x20(%0)
        LQC2 vf04, 0x30(%0) # vf01-vf04 = m_kVP_P_V

        LQC2 vf05, 0x40(%0)
        LQC2 vf06, 0x50(%0)
        LQC2 vf07, 0x60(%0)
        LQC2 vf08, 0x70(%0) # vf05-vf08 = m_kVertexModelToWorld

        VMULAx.xyzw ACC, vf01, vf05x
        VMADDAy.xyzw ACC, vf02, vf05y
        VMADDz.xyzw vf09, vf03, vf05z

        VMULAx.xyzw ACC, vf01, vf06x
        VMADDAy.xyzw ACC, vf02, vf06y
        VMADDz.xyzw vf10, vf03, vf06z

        VMULAx.xyzw ACC, vf01, vf07x
        VMADDAy.xyzw ACC, vf02, vf07y
        VMADDz.xyzw vf11, vf03, vf07z

        VMULAw.xyzw ACC, vf04, vf00w
        VMADDAx.xyzw ACC, vf01, vf08x
        VMADDAy.xyzw ACC, vf02, vf08y
        VMADDz.xyzw vf12, vf03, vf08z

        SQC2 vf09, 0x00(%1)
        SQC2 vf10, 0x10(%1)
        SQC2 vf11, 0x20(%1)
        SQC2 vf12, 0x30(%1)
    ":
     : "r" (&m_kVP_P_V), "r" (&m_auqData[m_uiDataSize])
    );

    m_uiDataSize += 4;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddClipData(unsigned long ulPrim)
{
    AddProjectData();

    m_auqData[m_uiDataSize + 0] = m_kViewportScale;
    m_auqData[m_uiDataSize + 1] = m_kViewportOffset;
    m_auqData[m_uiDataSize + 2] = m_kGuardRatio;

    // Because the clipping code uses fans for clipped triangles and a strip
    // for the unclipped triangles, it must set the PRE flag in the giftag so
    // that the PRIM setting in the giftag register is used. So we pack the two
    // values it needs for giftag word1 as arguments to the clipping code.

    // 3 << 28: giftag.NREG
    // 1 << 14: giftag.PRE

    unsigned int uiGifTagWord1 = (3 << 28) | (1 << 14) | (ulPrim << 15);
    union
    {
        unsigned int m_auiInt[4];
        u_long128 m_uqQuad;
    } u;

    u.m_auiInt[1] = uiGifTagWord1;

    // Now, change the PRIM setting in uiGifTagWord1 from triangle strip to
    // triangle fan:

    uiGifTagWord1 |= 0x8000;
    u.m_auiInt[2] = uiGifTagWord1;
    m_auqData[m_uiDataSize + 3] = u.m_uqQuad;

    m_uiDataSize += 4;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::Finish()
{
    m_kUnpack = NiPS2VifCode::Unpack(m_uiDataAddr, m_uiDataSize,
        NiPS2VifCode::V4_32, false, false);

#ifdef _DEBUG
    // This can be useful for debugging if alternate code in NiPS2VifCode::Nop
    // is enabled.
    m_kNop = NiPS2VifCode::Nop();
#endif
}

//---------------------------------------------------------------------------
bool NiPS2RenderData::AddLightData(NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eVertexMode, 
    NiDynamicEffect::EffectType eType)
{
    bool bFast;
    
    assert(eType == NiDynamicEffect::AMBIENT_LIGHT ||
        eType == NiDynamicEffect::DIR_LIGHT ||
        eType == NiDynamicEffect::POINT_LIGHT ||
        eType == NiDynamicEffect::SPOT_LIGHT);
    bFast = (this->*ms_apfnAddLightDataFunc[eType])(pkLight, pkMaterial,
        eVertexMode);

    // All lights require ambient color, so add it here.

    NiColor kAmbColor = pkLight->GetAmbientColor();
    if (eVertexMode != NiVertexColorProperty::SOURCE_AMB_DIFF)
    {
        kAmbColor *= pkMaterial->GetAmbientColor();
    }
    AddColorData(kAmbColor, pkLight->GetDimmer());

    return bFast;
}

//---------------------------------------------------------------------------
bool NiPS2RenderData::AddAmbientLightData(NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eVertexMode)
{
    // No data to add in addition to data added by AddLightData().

    // pkLight might not really be an ambient light. Any light will be treated
    // as an ambient light when no normals are provided.
    return true;
}

//---------------------------------------------------------------------------
bool NiPS2RenderData::AddDirectionalLightData(NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eVertexMode)
{
    assert(NiIsKindOf(NiDirectionalLight, pkLight));
    NiDirectionalLight *pkDirectional = (NiDirectionalLight *) pkLight;

    // Convert light direction from world space to the model
    // space of the object being rendered:

    asm __volatile__("
        LQC2 vf05, 0(%0)
        LQC2 vf01, 0x00(%1)
        LQC2 vf02, 0x10(%1)
        LQC2 vf03, 0x20(%1)
        VSUB.xyz vf05, vf00, vf05
        VMULAx.xyzw ACC, vf01, vf05x
        VMADDAy.xyzw ACC, vf02, vf05y
        VMADDz.xyzw vf05, vf03, vf05z
        SQC2 vf05, 0(%2)
    ": 
     : "r" (&pkDirectional->GetWorldDirection()), "r" (&m_kVectorWorldToModel),
       "r" (&m_auqData[m_uiDataSize])
    );

    m_uiDataSize++;
    AddDiffuseColor(pkLight, pkMaterial, eVertexMode);

    return true;
}

//---------------------------------------------------------------------------
bool NiPS2RenderData::AddPointLightData(NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eVertexMode)
{
    assert(NiIsKindOf(NiPointLight, pkLight));
    u_long128 *puqData = pkLight->GetRenderData();
    NiPointLight *pkPoint = (NiPointLight *) pkLight;

    if (pkLight->GetRevisionID() != m_uiFrameID)
    {
        NiPoint4 *pkPointData = (NiPoint4 *) puqData;
        pkPointData[0] = NiPoint4(pkPoint->GetWorldLocation(), 1.0f);
        pkLight->SetRevisionID(m_uiFrameID);
        
        pkPointData[0].SetVector(
            pkPoint->GetConstantAttenuation(),
            pkPoint->GetLinearAttenuation(),
            pkPoint->GetQuadraticAttenuation());

        (bool &) puqData[1] = 
            (pkPointData[0] == NiPoint4(1.0f, 0.0f, 0.0f, 0.0f));
    }

    // Convert light position from world space to the model
    // space of the object being rendered:

    asm __volatile__("
        LQC2 vf04, 0x30(%1)
        LQC2 vf05, 0(%0)
        LQC2 vf01, 0x00(%1)
        LQC2 vf02, 0x10(%1)
        LQC2 vf03, 0x20(%1)
        LQC2 vf06, 0x00(%2)
        VMULAw.xyzw ACC, vf04, vf00w
        VMADDAx.xyzw ACC, vf01, vf05x
        VMADDAy.xyzw ACC, vf02, vf05y
        VMADDz.xyzw vf05, vf03, vf05z
        SQC2 vf06, 0x10(%3)
        SQC2 vf05, 0x00(%3)
    ": 
     : "r" (&pkPoint->GetWorldLocation()), "r" (&m_kVertexWorldToModel),
       "r" (puqData), "r" (&m_auqData[m_uiDataSize])
    );

    bool bFast = (bool &) puqData[1];

    if (!bFast)
    {
        // Attenuation calculations should be done in world space. Lighting
        // code does them in lit object's local space. To compensate:
        // Multiply linear attenuation coefficent by m_fWorldScale.
        // Multiply quadratic attenuation factor by m_fWorldScale^2.

        float* pfAtten = (float *) &m_auqData[m_uiDataSize + 1];
        pfAtten[1] *= m_fWorldScale;
        pfAtten[2] *= m_fWorldScale * m_fWorldScale;
    }

    m_uiDataSize += 2;

    AddDiffuseColor(pkLight, pkMaterial, eVertexMode);
            
    return bFast;
}

//---------------------------------------------------------------------------
bool NiPS2RenderData::AddSpotLightData(NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eVertexMode)
{
    AddDiffuseColor(pkLight, pkMaterial, eVertexMode);

    assert(NiIsKindOf(NiSpotLight, pkLight));

    NiSpotLight *pkSpot = (NiSpotLight *) pkLight;
    u_long128 *puqData = pkLight->GetRenderData();

    if (pkLight->GetRevisionID() != m_uiFrameID)
    {
        NiPoint4 *pkPointData = (NiPoint4 *) puqData;
        float fRadT = NI_PI / 180.0f * pkSpot->GetSpotAngle();
        float fSinTSq = NiSin(fRadT);
        fSinTSq *= fSinTSq;
        pkLight->SetRevisionID(m_uiFrameID);

        pkPointData[0].Set(pkSpot->GetConstantAttenuation(),
            pkSpot->GetLinearAttenuation(),
            pkSpot->GetQuadraticAttenuation(),
            fSinTSq);

        (bool &) puqData[1] = 
            (pkPointData[0] == NiPoint4(1.0f, 0.0f, 0.0f, fSinTSq));
    }

    // Convert light position and direction from world space to the model
    // space of the object being rendered:

    asm __volatile__("
        LQC2 vf04, 0x30(%1)
        LQC2 vf08, 0(%0)
        LQC2 vf01, 0x00(%1)
        LQC2 vf02, 0x10(%1)
        LQC2 vf03, 0x20(%1)

        LQC2 vf09, 0(%2)
        LQC2 vf05, 0x00(%3)
        LQC2 vf06, 0x10(%3)
        LQC2 vf07, 0x20(%3)

        VMULAw.xyzw ACC, vf04, vf00w
        VMADDAx.xyzw ACC, vf01, vf08x
        VMADDAy.xyzw ACC, vf02, vf08y
        VMADDz.xyzw vf08, vf03, vf08z # vf08 = model pos

        VMULAx.xyzw ACC, vf05, vf09x
        VMADDAy.xyzw ACC, vf06, vf09y
        VMADDz.xyzw vf09, vf07, vf09z # vf09 = model dir

        SQC2 vf08, 0x10(%4)
        SQC2 vf09, 0x00(%4)
    ": 
     : "r" (&pkSpot->GetWorldLocation()), "r" (&m_kVertexWorldToModel),
       "r" (&pkSpot->GetWorldDirection()), "r" (&m_kVectorWorldToModel),
       "r" (&m_auqData[m_uiDataSize])
    );

    m_auqData[m_uiDataSize + 2] = puqData[0];

    bool bFast = (bool &) puqData[1];

    if (!bFast)
    {
        // Attenuation calculations should be done in world space. Lighting
        // code does them in lit object's local space. To compensate:
        // Multiply linear attenuation coefficent by m_fWorldScale.
        // Multiply quadratic attenuation factor by m_fWorldScale^2.

        float* pfAtten = (float *) &m_auqData[m_uiDataSize + 2];
        pfAtten[1] *= m_fWorldScale;
        pfAtten[2] *= m_fWorldScale * m_fWorldScale;
    }

    m_uiDataSize += 3;

    return bFast;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddParticleData(unsigned int uiTextureWidth, 
    unsigned int uiTextureHeight, float fWorldSize, float fColorScale)
{
    float *pfData = (float *) &m_auqData[m_uiDataSize];
    ((unsigned int *) pfData)[0] = uiTextureWidth << 4;
    ((unsigned int *) pfData)[1] = uiTextureHeight << 4;
    pfData[3] = fColorScale;

    pfData[4] = fWorldSize * m_kP.m_akCols[0].X();
    pfData[5] = fWorldSize * m_kP.m_akCols[1].Y();

    (NiMatrix4&) m_auqData[m_uiDataSize + 2] = m_kP_V * m_kVertexModelToWorld;
    m_auqData[m_uiDataSize + 6] = m_kViewportScale;
    m_auqData[m_uiDataSize + 7] = m_kViewportOffset;
    
    m_uiDataSize += 8;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddLinesData(float fColorScale, bool bClip)
{
    ((float *) &m_auqData[m_uiDataSize])[0] = fColorScale;
    ((int *) &m_auqData[m_uiDataSize])[1] = bClip;
    
    m_uiDataSize++;

    AddProjectData();

    if (bClip)
    {
        // Add a matrix that clip code can use for fast clip test.
        (NiMatrix4&) m_auqData[m_uiDataSize] =
            m_kP_V * m_kVertexModelToWorld;
        m_auqData[m_uiDataSize + 4] = m_kGuardRatio;
        m_uiDataSize += 5;
    }
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddDiffuseColor(const NiLight *pkLight, 
    const NiMaterialProperty *pkMaterial,
    NiVertexColorProperty::SourceVertexMode eMode)
{
    NiColor kDiffColor = pkLight->GetDiffuseColor();
    if (eMode != NiVertexColorProperty::SOURCE_AMB_DIFF)
    {
        kDiffColor *= pkMaterial->GetDiffuseColor();
    }

    AddColorData(kDiffColor, pkLight->GetDimmer());
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddColorData(const NiColor &kColor, float fDimmer)
{
    float *pfData = (float*) (&m_auqData[m_uiDataSize]);
    pfData[0] = kColor.r;
    pfData[1] = kColor.g;
    pfData[2] = kColor.b;
    pfData[3] = fDimmer;
    m_uiDataSize++;
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddFogData(const NiFogProperty* pkFog)
{
    float *pfData = (float *) &m_auqData[m_uiDataSize];
    const float fFogMax = 255.0f;
    float fInvScale = 1.0f / m_fWorldScale;

    asm __volatile__("
        LQC2 vf04, 0x30(%1)
        LQC2 vf08, 0(%0)
        LQC2 vf01, 0x00(%1)
        LQC2 vf02, 0x10(%1)
        LQC2 vf03, 0x20(%1)
        VMULAw.xyzw ACC, vf04, vf00w
        VMADDAx.xyzw ACC, vf01, vf08x
        VMADDAy.xyzw ACC, vf02, vf08y
        VMADDz.xyzw vf08, vf03, vf08z # vf08 = camera model pos
    ":
     : "r" (&m_kWorldCameraPos), "r" (&m_kVertexWorldToModel)
    );

    float fNear = fInvScale * m_fNear;
    float fFar = fInvScale * m_fFar;
    float fFogDepth = pkFog->GetDepth();

    // fFogNear is the distance from the camera where fog starts
    float fFogNear = fFar + fFogDepth * (fNear - fFar);

    if (pkFog->GetFogFunction() == NiFogProperty::FOG_Z_LINEAR)
    {
        asm __volatile__("
            LQC2 vf09, 0(%0)
            LQC2 vf05, 0x00(%1)
            LQC2 vf06, 0x10(%1)
            LQC2 vf07, 0x20(%1)
            VMULAx.xyzw ACC, vf05, vf09x
            VMADDAy.xyzw ACC, vf06, vf09y
            VMADDz.xyzw vf09, vf07, vf09z # vf09 = camera model dir
        ":
         : "r" (&m_kWorldCameraDir), "r" (&m_kVectorWorldToModel), 
           "r" (pfData)
        );

        float fFogInvDepth;
        
        fFogInvDepth = fFogMax / (fFar - fFogNear);
        pfData[10] = -fFogInvDepth; // A
        pfData[11] = fFogInvDepth * fFar; // B

        asm __volatile__("
            SQC2 vf09, 0x10(%0)
        ":
         : "r" (pfData)
        );

        m_uiDataSize += 3;
    }
    else
    {
        float fFogMaxRangeSq, fFogMinRangeSq;

        fFogMaxRangeSq = fFar * fFar;
        fFogMinRangeSq = NiAbs(fFogNear) * fFogNear;
        pfData[6] = fFogMax / (fFogMinRangeSq - fFogMaxRangeSq); // A
        pfData[7] = -pfData[6] * fFogMaxRangeSq; // C

        m_uiDataSize += 2;
    }

    asm __volatile__("
        SQC2 vf08, 0x0(%0)
    ":
     : "r" (pfData)
    );
}

//---------------------------------------------------------------------------
void NiPS2RenderData::AddCameraPosition()
{
    asm __volatile__("
        LQC2 vf04, 0x30(%1)
        LQC2 vf08, 0(%0)
        LQC2 vf01, 0x00(%1)
        LQC2 vf02, 0x10(%1)
        LQC2 vf03, 0x20(%1)
        VMULAw.xyzw ACC, vf04, vf00w
        VMADDAx.xyzw ACC, vf01, vf08x
        VMADDAy.xyzw ACC, vf02, vf08y
        VMADDz.xyzw vf08, vf03, vf08z # vf08 = camera model pos
        SQC2 vf08, 0(%2)
    ":
     : "r" (&m_kWorldCameraPos), "r" (&m_kVertexWorldToModel), 
       "r" (&m_auqData[m_uiDataSize])
    );

    m_uiDataSize++;
}
//---------------------------------------------------------------------------
int NiPS2RenderData::ScreenZ(float fZ) const
{
    float fCameraZ = -(m_fNear + fZ * (m_fFar - m_fNear));
    NiPoint4 kCamera(0.0f, 0.0f, fCameraZ, 1.0f);
    NiPoint4 kProject;
    kProject = m_kP * kCamera;
    float fProjectZ = kProject.Z() / kProject.W();
    int iZ = (int) (m_kViewportOffset.Z() + m_kViewportScale.Z() * fProjectZ);
    return iZ;
}

#endif // !defined(_WIN32)
