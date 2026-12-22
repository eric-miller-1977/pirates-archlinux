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

// Precompiled Header
#include "NiD3DRendererPCH.h"

#include "NiDX8Direct3DTextureData.h"
#include "NiDX8Direct3DTexture.h"
#include "NiDX8Renderer.h"

//---------------------------------------------------------------------------
NiDX8Direct3DTextureData* NiDX8Direct3DTextureData::Create(
    NiDX8Direct3DTexture* pkTexture, NiDX8Renderer* pkRenderer, 
    LPDIRECT3DBASETEXTURE8 pkD3DTexture)
{
    NiDX8Direct3DTextureData* pkThis = new NiDX8Direct3DTextureData(
        pkTexture, pkRenderer);

    bool bSuccess = pkThis->InitializeFromD3DTexture(pkD3DTexture);
    if (bSuccess == false)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkD3DTexture = pkD3DTexture;

    pkTexture->SetHeight(pkThis->GetHeight());
    pkTexture->SetWidth(pkThis->GetWidth());

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
//---------------------------------------------------------------------------
NiDX8Direct3DTextureData::NiDX8Direct3DTextureData(
    NiDX8Direct3DTexture* pkTexture, NiDX8Renderer* pkRenderer) : 
    NiDX8TextureData(pkTexture, pkRenderer),
    m_pkD3DTexture(0)
{
    /* */
}
//---------------------------------------------------------------------------
NiDX8Direct3DTextureData::~NiDX8Direct3DTextureData()
{
    if (m_pkD3DTexture)
    {
        assert (m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DTexture);
        D3D_POINTER_RELEASE(m_pkD3DTexture);
        m_pkD3DTexture = 0;
    }
}
//---------------------------------------------------------------------------
LPDIRECT3DBASETEXTURE8 NiDX8Direct3DTextureData::GetD3DTexture() const
{
    return m_pkD3DTexture;
}
//---------------------------------------------------------------------------
bool NiDX8Direct3DTextureData::IsLoaded() const
{
    return (m_pkD3DTexture != NULL);
}
//---------------------------------------------------------------------------
