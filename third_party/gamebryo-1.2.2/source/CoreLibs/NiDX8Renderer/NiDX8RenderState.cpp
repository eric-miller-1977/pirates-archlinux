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

#include "NiDX8RenderState.h"
#include "NiDX8Renderer.h"
#include "NiDX8ShaderConstantManager.h"

#include <NiMatrix3.h>
#include <NiPoint3.h>
#include <NiColor.h>
#include <NiFogProperty.h>
#include <NiDitherProperty.h>
#include <NiMaterialProperty.h>
#include <NiShadeProperty.h>
#include <NiSpecularProperty.h>
#include <NiTexturingProperty.h>
#include <NiTransform.h>
#include <NiWireframeProperty.h>

// Make sure these are always accurate!!!
// Entries labeled ** depend on device and must be set at runtime
NiD3DRenderState::RenderStateInitialValue
NiD3DRenderState::ms_akInitialRenderStateSettings[] = 
{
    D3DRS_ZENABLE,                  D3DZB_FALSE,        //**
    D3DRS_FILLMODE,                 D3DFILL_SOLID,
    D3DRS_SHADEMODE,                D3DSHADE_GOURAUD,
    D3DRS_LINEPATTERN,              0,
    D3DRS_ZWRITEENABLE,             TRUE,
    D3DRS_ALPHATESTENABLE,          FALSE,
    D3DRS_LASTPIXEL,                TRUE,
    D3DRS_SRCBLEND,                 D3DBLEND_ONE,
    D3DRS_DESTBLEND,                D3DBLEND_ZERO,
    D3DRS_CULLMODE,                 D3DCULL_CCW,
    D3DRS_ZFUNC,                    D3DCMP_LESSEQUAL,
    D3DRS_ALPHAREF,                 0x00000000,
    D3DRS_ALPHAFUNC,                D3DCMP_ALWAYS,
    D3DRS_DITHERENABLE,             FALSE,
    D3DRS_ALPHABLENDENABLE,         FALSE,
    D3DRS_FOGENABLE,                FALSE,
    D3DRS_SPECULARENABLE,           FALSE,
    D3DRS_ZVISIBLE,                 0x7FFFFFFF,
    D3DRS_FOGCOLOR,                 0x00000000,
    D3DRS_FOGTABLEMODE,             D3DFOG_NONE,
    D3DRS_FOGSTART,                 0x00000000,
    D3DRS_FOGEND,                   0x3F800000,
    D3DRS_FOGDENSITY,               0x3F800000,
    D3DRS_EDGEANTIALIAS,            FALSE,
    D3DRS_ZBIAS,                    0,
    D3DRS_RANGEFOGENABLE,           FALSE,
    D3DRS_STENCILENABLE,            FALSE,
    D3DRS_STENCILFAIL,              D3DSTENCILOP_KEEP,
    D3DRS_STENCILZFAIL,             D3DSTENCILOP_KEEP,
    D3DRS_STENCILPASS,              D3DSTENCILOP_KEEP,
    D3DRS_STENCILFUNC,              D3DCMP_ALWAYS,
    D3DRS_STENCILREF,               0,
    D3DRS_STENCILMASK,              0xFFFFFFFF,
    D3DRS_STENCILWRITEMASK,         0xFFFFFFFF,
    D3DRS_TEXTUREFACTOR,            0xFFFFFFFF,
    D3DRS_WRAP0,                    0,
    D3DRS_WRAP1,                    0,
    D3DRS_WRAP2,                    0,
    D3DRS_WRAP3,                    0,
    D3DRS_WRAP4,                    0,
    D3DRS_WRAP5,                    0,
    D3DRS_WRAP6,                    0,
    D3DRS_WRAP7,                    0,
    D3DRS_CLIPPING,                 TRUE,
    D3DRS_LIGHTING,                 TRUE,
    D3DRS_AMBIENT,                  0x00000000,
    D3DRS_FOGVERTEXMODE,            D3DFOG_NONE,
    D3DRS_COLORVERTEX,              TRUE,
    D3DRS_LOCALVIEWER,              TRUE,
    D3DRS_NORMALIZENORMALS,         FALSE,
    D3DRS_DIFFUSEMATERIALSOURCE,    D3DMCS_COLOR1,
    D3DRS_SPECULARMATERIALSOURCE,   D3DMCS_COLOR2,
    D3DRS_AMBIENTMATERIALSOURCE,    D3DMCS_COLOR2,
    D3DRS_EMISSIVEMATERIALSOURCE,   D3DMCS_MATERIAL,
    D3DRS_VERTEXBLEND,              D3DVBF_DISABLE,
    D3DRS_CLIPPLANEENABLE,          0,
    D3DRS_SOFTWAREVERTEXPROCESSING, TRUE,               //**
    D3DRS_POINTSIZE,                0x3F800000,
    D3DRS_POINTSIZE_MIN,            0x00000000,
    D3DRS_POINTSPRITEENABLE,        FALSE,
    D3DRS_POINTSCALEENABLE,         FALSE,
    D3DRS_POINTSCALE_A,             0x3F800000,
    D3DRS_POINTSCALE_B,             0x00000000,
    D3DRS_POINTSCALE_C,             0x00000000,
    D3DRS_MULTISAMPLEANTIALIAS,     TRUE,
    D3DRS_MULTISAMPLEMASK,          0xFFFFFFFF,
    D3DRS_PATCHEDGESTYLE,           D3DPATCHEDGE_DISCRETE,
    D3DRS_PATCHSEGMENTS,            0x3F800000,
    D3DRS_DEBUGMONITORTOKEN,        D3DDMT_ENABLE,
    D3DRS_POINTSIZE_MAX,            0x42800000,
    D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE,
    D3DRS_COLORWRITEENABLE,         0x0000000F,
    D3DRS_TWEENFACTOR,              0x00000000,
    D3DRS_BLENDOP,                  D3DBLENDOP_ADD,
    D3DRS_POSITIONORDER,            D3DORDER_CUBIC,
    D3DRS_NORMALORDER,              D3DORDER_LINEAR,
    (D3DRENDERSTATETYPE)0xFFFFFFFF, 0xFFFFFFFF
};

// Make sure these are always accurate!!!
// Entries labeled ** depend on stage value and must be set at runtime
NiD3DRenderState::TextureStageStateInitialValue 
NiD3DRenderState::ms_akInitialTextureStageStateSettings[] = 
{
    D3DTSS_COLOROP,                 D3DTOP_MODULATE,    //**
    D3DTSS_COLORARG1,               D3DTA_TEXTURE,
    D3DTSS_COLORARG2,               D3DTA_CURRENT,
    D3DTSS_ALPHAOP,                 D3DTOP_SELECTARG1,  //**
    D3DTSS_ALPHAARG1,               D3DTA_TEXTURE,
    D3DTSS_ALPHAARG2,               D3DTA_CURRENT,
    D3DTSS_BUMPENVMAT00,            0x00000000,
    D3DTSS_BUMPENVMAT01,            0x00000000,
    D3DTSS_BUMPENVMAT10,            0x00000000,
    D3DTSS_BUMPENVMAT11,            0x00000000,
    D3DTSS_TEXCOORDINDEX,           0,                  //**
    D3DTSS_ADDRESSU,                D3DTADDRESS_WRAP,
    D3DTSS_ADDRESSV,                D3DTADDRESS_WRAP,
    D3DTSS_BORDERCOLOR,             0x00000000,
    D3DTSS_MAGFILTER,               D3DTEXF_POINT,
    D3DTSS_MINFILTER,               D3DTEXF_POINT,
    D3DTSS_MIPFILTER,               D3DTEXF_NONE,
    D3DTSS_MIPMAPLODBIAS,           0x00000000,
    D3DTSS_MAXMIPLEVEL,             0,
    D3DTSS_MAXANISOTROPY,           1,
    D3DTSS_BUMPENVLSCALE,           0x00000000,
    D3DTSS_BUMPENVLOFFSET,          0x00000000,
    D3DTSS_TEXTURETRANSFORMFLAGS,   D3DTTFF_DISABLE,
    D3DTSS_ADDRESSW,                D3DTADDRESS_WRAP,
    D3DTSS_COLORARG0,               D3DTA_CURRENT,
    D3DTSS_ALPHAARG0,               D3DTA_CURRENT,
    D3DTSS_RESULTARG,               D3DTA_CURRENT,
    //
    (D3DTEXTURESTAGESTATETYPE)0xFFFFFFFF, 0xFFFFFFFF
};

// Sampler States
// Mappings
unsigned int NiD3DRenderState::ms_auiSamplesStateMappings[
    NiD3DRenderState::NISAMP_TOTAL_COUNT] = 
{
    D3DTSS_ADDRESSU,        //NISAMP_ADDRESSU,
    D3DTSS_ADDRESSV,        //NISAMP_ADDRESSV,
    D3DTSS_ADDRESSW,        //NISAMP_ADDRESSW,
    D3DTSS_BORDERCOLOR,     //NISAMP_BORDERCOLOR,
    D3DTSS_MAGFILTER,       //NISAMP_MAGFILTER,
    D3DTSS_MINFILTER,       //NISAMP_MINFILTER,
    D3DTSS_MIPFILTER,       //NISAMP_MIPFILTER,
    D3DTSS_MIPMAPLODBIAS,   //NISAMP_MIPMAPLODBIAS,
    D3DTSS_MAXMIPLEVEL,     //NISAMP_MAXMIPLEVEL,
    D3DTSS_MAXANISOTROPY,   //NISAMP_MAXANISOTROPY,
    0xFFFFFFFF,             //NISAMP_SRGBTEXTURE,
    0xFFFFFFFF,             //NISAMP_ELEMENTINDEX,
    0xFFFFFFFF,             //NISAMP_DMAPOFFSET,
    0xFFFFFFFF,             //NISAMP_ALPHAKILL,
    0xFFFFFFFF,             //NISAMP_COLORKEYOP,
    0xFFFFFFFF,             //NISAMP_COLORSIGN,
    0xFFFFFFFF              //NISAMP_COLORKEYCOLOR,
};

NiD3DRenderState::SamplerStateInitialValue 
NiD3DRenderState::ms_akInitialSamplerStateSettings[] = 
{
    (NiD3DRenderState::NiD3DSamplerState)0xFFFFFFFF,0xFFFFFFFF
};



//---------------------------------------------------------------------------
NiDX8RenderState::NiDX8RenderState(NiD3DRenderer* pkRenderer, 
    const D3DCAPS8& kD3DCaps8) :
    NiD3DRenderState(pkRenderer),
    m_bUsingSoftwareVP(false)
{
    memcpy((void*)&m_kD3DCaps8, (const void*)&kD3DCaps8, 
        sizeof(m_kD3DCaps8));
}
//---------------------------------------------------------------------------
NiDX8RenderState::~NiDX8RenderState()
{
}
//---------------------------------------------------------------------------
NiDX8RenderState* NiDX8RenderState::Create(NiD3DRenderer* pkRenderer, 
    const D3DCAPS8& kD3DCaps8, bool bHW, bool bZBuffer, bool bDefaultWBuffer,
    bool bStencil)
{
    NiDX8RenderState* pkRS = new NiDX8RenderState(pkRenderer, kD3DCaps8);
    assert(pkRS);

    if (bHW)
        pkRS->SetFlag(CAPS_HW);
    pkRS->ReadRenderStateCaps();

    // Initial render state values
    for (unsigned int i = 0; i < NI_MAX_RENDER_STATES; i++)
    {
        // D3DRS_SOFTWAREVERTEXPROCESSING initial value set elsewhere
        if (ms_akInitialRenderStateSettings[i].m_eType == 
            (D3DRENDERSTATETYPE)0xFFFFFFFF)
        {
            break;
        }
        else if (ms_akInitialRenderStateSettings[i].m_eType == D3DRS_ZENABLE)
        {
            ms_akInitialRenderStateSettings[i].m_uiValue = 
                (bZBuffer ? D3DZB_TRUE : D3DZB_FALSE);
        }
    }

    if (bStencil)
    {
        pkRS->SetFlag(CAPS_STENCIL);
        // We need to lookup the ZEnable initial render state
        NiD3DRenderState::RenderStateInitialValue* pkInitValue;

        int iIndex = 0;
        pkInitValue = 
            &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        while (pkInitValue->m_eType != D3DRS_ZENABLE)
        {
            iIndex++;
            pkInitValue = 
                &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        }
        pkInitValue->m_uiValue = D3DZB_TRUE;
    }

    if (bZBuffer)
        pkRS->SetFlag(CAPS_ZBUFFER);

    pkRS->m_bDefaultWBuffer = bDefaultWBuffer;

    pkRS->m_spShaderConstantManager = 
        NiDX8ShaderConstantManager::Create(pkRenderer, kD3DCaps8);

    return pkRS;
}
//---------------------------------------------------------------------------
void NiDX8RenderState::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    m_kMaterials.PurgeMaterial(pkMaterial);
}
//---------------------------------------------------------------------------
void NiDX8RenderState::InitShaderState()
{
//    m_kPixelShaderSetting.InitValue(0);
//    m_kVertexShaderSetting.InitValue(D3DFVF_XYZ);
    NiD3DRenderState::InitShaderState();
}
//---------------------------------------------------------------------------
void NiDX8RenderState::SetSoftwareVertexProcessing(bool bSoftwareVP)
{
    if (bSoftwareVP == (GetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING) != 0)
        || !m_pkD3DRenderer->GetSWVertexSwitchable())
    {
        return;
    }

    SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, bSoftwareVP);

    // This clears the current vertex shader on the device.
    m_hCurrentVertexShader = D3DFVF_XYZ;
}
//---------------------------------------------------------------------------
bool NiDX8RenderState::GetSoftwareVertexProcessing() const
{
    if (m_pkD3DRenderer->GetSWVertexSwitchable())
        return (GetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING) != 0);
    else
        return m_pkD3DRenderer->GetSWVertexCapable();
}
//---------------------------------------------------------------------------
void NiDX8RenderState::InitRenderModes()
{
    InitRenderState();
    InitShaderState();
    InitTextureStageState();
    InitTextures();

    m_kMaterials.Initialize();

    SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    SetRenderState(D3DRS_SRCBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCALPHA]);
    SetRenderState(D3DRS_DESTBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVSRCALPHA]);
    SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    SetRenderState(D3DRS_ALPHAREF, 0);
    SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    SetRenderState(D3DRS_DITHERENABLE, FALSE);
    SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    SetRenderState(D3DRS_FOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGTABLEMODE, IsFlag(CAPS_TABLE_FOG) ? 
        D3DFOG_LINEAR : D3DFOG_NONE);
    SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGCOLOR, 0);
    SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
    SetRenderState(D3DRS_ZENABLE, m_bDefaultWBuffer && IsFlag(CAPS_WBUFFER) ? 
        D3DZB_USEW : D3DZB_TRUE);
    SetRenderState(D3DRS_COLORVERTEX, TRUE);

    m_kCurrentFogColor = NiColor::BLACK;
    m_uiCurrentFogColor = D3DCOLOR_XRGB(
        (unsigned char)(255.0f*m_kCurrentFogColor.r),
        (unsigned char)(255.0f*m_kCurrentFogColor.g),
        (unsigned char)(255.0f*m_kCurrentFogColor.b));
}
//---------------------------------------------------------------------------
void NiDX8RenderState::ReadRenderStateCaps()
{
    //  Again, for DX8, these will be knowns...
    if ((m_kD3DCaps8.RasterCaps & D3DPRASTERCAPS_FOGTABLE) &&
        (m_kD3DCaps8.RasterCaps & D3DPRASTERCAPS_WFOG))
    {
        SetFlag(CAPS_TABLE_FOG);
    }
    else
    {
        ClearFlag(CAPS_TABLE_FOG);
    }

    if (m_kD3DCaps8.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
    {
        // D3DRS_SOFTWAREVERTEXPROCESSING flag is variable; default to FALSE
        //   Otherwise, it is pinned to TRUE.
        int iIndex = 0;
        NiD3DRenderState::RenderStateInitialValue* pkInitValue = 
            &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        while (pkInitValue->m_eType != D3DRS_SOFTWAREVERTEXPROCESSING)
        {
            iIndex++;
            pkInitValue = 
                &NiD3DRenderState::ms_akInitialRenderStateSettings[iIndex];
        }
        pkInitValue->m_uiValue = FALSE;
    }

    // now, test the alpha blending caps for blend modes
    // Note, we still won't work correctly on the old Permedia cards,
    // which cannot support some _combinations_ of supported modes
    // we would have to read the framebuffer to test this.
    m_uiSrcAlphaCaps = m_uiDestAlphaCaps = 0;

    for(unsigned int i = 0; i < NiAlphaProperty::ALPHA_MAX_MODES; i++)
    {
        if (m_auiAlphaMapping[i] & m_kD3DCaps8.SrcBlendCaps)
            m_uiSrcAlphaCaps |= (1<<i);
        if (m_auiAlphaMapping[i] & m_kD3DCaps8.DestBlendCaps)
            m_uiDestAlphaCaps |= (1<<i);
    }

    if (m_kD3DCaps8.TextureAddressCaps & D3DPTADDRESSCAPS_INDEPENDENTUV)
    {
        SetFlag(CAPS_IND_UV_WRAP);
    }
    else
    {
        ClearFlag(CAPS_IND_UV_WRAP);
    }

    if (m_kD3DCaps8.RasterCaps & D3DPRASTERCAPS_WBUFFER)
        SetFlag(CAPS_WBUFFER);
    else
        ClearFlag(CAPS_WBUFFER);
}
//---------------------------------------------------------------------------
