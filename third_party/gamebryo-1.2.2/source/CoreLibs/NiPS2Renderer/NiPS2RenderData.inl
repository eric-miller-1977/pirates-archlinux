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

//---------------------------------------------------------------------------
inline void NiPS2RenderData::GetGuardRatio(float *pfGuard) const
{
    pfGuard[0] = m_kGuardRatio.X();
    pfGuard[1] = m_kGuardRatio.Y();
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::RestoreFrameSize()
{
    SetFrameSize(m_uiOrigWidth, m_uiOrigHeight);
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetWidth() const
{
    return m_uiWidth;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetOrigWidth() const
{
    return m_uiOrigWidth;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetHeight() const
{
    return m_uiHeight;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetOrigHeight() const
{
    return m_uiOrigHeight;
}

//---------------------------------------------------------------------------
// Return the number of quadwords of VU data memory filled in by the
// RenderData.
inline unsigned int NiPS2RenderData::GetDataSize() const
{
    return m_uiDataSize;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetDataAddr() const
{
    return m_uiDataAddr;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::IncDataAddr(unsigned int uiInc)
{
    m_uiDataAddr += uiInc;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::SetResetAddr(unsigned int uiAddr)
{
    m_uiResetAddr = uiAddr;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::Reset()
{
    m_uiDataSize = 0;
    m_uiDataAddr = m_uiResetAddr;
}

//---------------------------------------------------------------------------
inline float NiPS2RenderData::GetWorldScale() const
{
    return m_fWorldScale;
}

//---------------------------------------------------------------------------
inline const NiMatrix4& NiPS2RenderData::GetWorldToCamera() const
{
    return m_kWorldToView;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::EndFrame()
{
    m_uiFrameID++;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::GetDefaultColor(NiColorA& kColor) const
{
    kColor.r = m_afDefaultColor[0];
    kColor.g = m_afDefaultColor[1];
    kColor.b = m_afDefaultColor[2];
    kColor.a = m_afDefaultColor[3];
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::SetDefaultColor(const NiColor &kColor, 
    float fAlpha)
{
    m_afDefaultColor[0] = kColor.r;
    m_afDefaultColor[1] = kColor.g;
    m_afDefaultColor[2] = kColor.b;
    m_afDefaultColor[3] = fAlpha;
}

//---------------------------------------------------------------------------
inline void NiPS2RenderData::AddDefaultColor(const NiColor &kColor)
{
    m_afDefaultColor[0] += kColor.r;
    m_afDefaultColor[1] += kColor.g;
    m_afDefaultColor[2] += kColor.b;
}

//---------------------------------------------------------------------------
inline unsigned int NiPS2RenderData::GetDmaSize() const
{
    return 2 + m_uiDataSize;
}

//---------------------------------------------------------------------------
inline const u_long128* NiPS2RenderData::GetDmaData() const
{
    return (u_long128*) &m_kStCycl;
}

//---------------------------------------------------------------------------
inline float NiPS2RenderData::GetViewDistance(const NiPoint3& kWorld) const
{
    // returns the distance from the camera to kWorld, projected onto the
    // camera's world direction vector.
    return (kWorld - m_kWorldCameraPos) * m_kWorldCameraDir;
}