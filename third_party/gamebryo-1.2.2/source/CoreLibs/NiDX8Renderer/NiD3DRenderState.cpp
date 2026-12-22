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

#include "NiD3DRenderState.h"
#include "NiD3DRendererHeaders.h"

#include <NiMatrix3.h>
#include <NiPoint3.h>
#include <NiFogProperty.h>
#include <NiDitherProperty.h>
#include <NiMaterialProperty.h>
#include <NiShadeProperty.h>
#include <NiSpecularProperty.h>
#include <NiTransform.h>
#include <NiWireframeProperty.h>
#include <NiZBufferProperty.h>
#include "NiD3DDefines.h"
#include "NiD3DPass.h"
#include "NiD3DUtils.h"

//---------------------------------------------------------------------------
// Device and renderer access functions
//---------------------------------------------------------------------------
void NiD3DRenderState::SetD3DDevice(D3DDevicePtr pkD3DDevice)
{
    if (m_pkD3DDevice)
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    m_pkD3DDevice = pkD3DDevice;
    if (m_pkD3DDevice)
        D3D_POINTER_REFERENCE(m_pkD3DDevice);
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
        SetD3DDevice(m_pkD3DRenderer->GetD3DDevice());
    else
        SetD3DDevice(0);
}
//---------------------------------------------------------------------------
NiD3DRenderState::NiD3DRenderState(NiD3DRenderer* pkD3DRenderer) :
    m_pkD3DDevice(0), 
    m_pkD3DRenderer(0)
{
    SetD3DRenderer(pkD3DRenderer);

    m_aD3DVertexBlendMappings[0] = D3DVBF_DISABLE;
    m_aD3DVertexBlendMappings[1] = D3DVBF_1WEIGHTS;             // 1
    m_aD3DVertexBlendMappings[2] = D3DVBF_1WEIGHTS;             // 1
    m_aD3DVertexBlendMappings[3] = D3DVBF_2WEIGHTS;             // 3
    m_aD3DVertexBlendMappings[4] = D3DVBF_3WEIGHTS;             // 5
#if defined(_XBOX)
    // NOTE: These are different than the actual mappings on Xbox!!!
    m_aD3DVertexBlendMappings[5] = D3DVBF_2WEIGHTS2MATRICES;    // 2
    m_aD3DVertexBlendMappings[6] = D3DVBF_3WEIGHTS3MATRICES;    // 4
    m_aD3DVertexBlendMappings[7] = D3DVBF_4WEIGHTS4MATRICES;    // 6
#endif  //#if defined(_XBOX)

    m_uiSrcAlphaCaps = 0;
    m_uiDestAlphaCaps = 0;

    m_spDisabledAlphaProperty = new NiAlphaProperty; // default is disabled

    m_auiAlphaMapping[NiAlphaProperty::ALPHA_ONE] = D3DBLEND_ONE;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_ZERO] = D3DBLEND_ZERO;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCCOLOR] = D3DBLEND_SRCCOLOR;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVSRCCOLOR] = 
        D3DBLEND_INVSRCCOLOR;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_DESTCOLOR] = 
        D3DBLEND_DESTCOLOR;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVDESTCOLOR] = 
        D3DBLEND_INVDESTCOLOR;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCALPHA] = D3DBLEND_SRCALPHA;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVSRCALPHA] = 
        D3DBLEND_INVSRCALPHA;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_DESTALPHA] = 
        D3DBLEND_DESTALPHA;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVDESTALPHA] = 
        D3DBLEND_INVDESTALPHA;
    m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCALPHASAT] = 
        D3DBLEND_SRCALPHASAT;

    m_auiAlphaTestMapping[NiAlphaProperty::TEST_ALWAYS] = D3DCMP_ALWAYS;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_LESS] = D3DCMP_LESS;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_EQUAL] = D3DCMP_EQUAL;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_LESSEQUAL] = 
        D3DCMP_LESSEQUAL;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_GREATER] = D3DCMP_GREATER;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_NOTEQUAL] = D3DCMP_NOTEQUAL;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_GREATEREQUAL] = 
        D3DCMP_GREATEREQUAL;
    m_auiAlphaTestMapping[NiAlphaProperty::TEST_NEVER] = D3DCMP_NEVER;

    m_auiStencilTestMapping[NiStencilProperty::TEST_ALWAYS] = D3DCMP_ALWAYS;
    m_auiStencilTestMapping[NiStencilProperty::TEST_LESS] = D3DCMP_LESS;
    m_auiStencilTestMapping[NiStencilProperty::TEST_EQUAL] = D3DCMP_EQUAL;
    m_auiStencilTestMapping[NiStencilProperty::TEST_LESSEQUAL] = 
        D3DCMP_LESSEQUAL;
    m_auiStencilTestMapping[NiStencilProperty::TEST_GREATER] = 
        D3DCMP_GREATER;
    m_auiStencilTestMapping[NiStencilProperty::TEST_NOTEQUAL] = 
        D3DCMP_NOTEQUAL;
    m_auiStencilTestMapping[NiStencilProperty::TEST_GREATEREQUAL] = 
        D3DCMP_GREATEREQUAL;
    m_auiStencilTestMapping[NiStencilProperty::TEST_NEVER] = D3DCMP_NEVER;

    m_auiStencilActionMapping[NiStencilProperty::ACTION_KEEP] = 
        D3DSTENCILOP_KEEP;
    m_auiStencilActionMapping[NiStencilProperty::ACTION_ZERO] = 
        D3DSTENCILOP_ZERO;
    m_auiStencilActionMapping[NiStencilProperty::ACTION_REPLACE] = 
        D3DSTENCILOP_REPLACE;
    m_auiStencilActionMapping[NiStencilProperty::ACTION_INCREMENT] = 
        D3DSTENCILOP_INCRSAT;
    m_auiStencilActionMapping[NiStencilProperty::ACTION_DECREMENT] = 
        D3DSTENCILOP_DECRSAT;
    m_auiStencilActionMapping[NiStencilProperty::ACTION_INVERT]    = 
        D3DSTENCILOP_INVERT;

    m_auiCullModeMapping[NiStencilProperty::DRAW_CCW_OR_BOTH][0] = 
        D3DCULL_CW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_CCW][0] = D3DCULL_CW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_CW][0] = D3DCULL_CCW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_BOTH][0] = D3DCULL_NONE;
    m_auiCullModeMapping[NiStencilProperty::DRAW_CCW_OR_BOTH][1] = 
        D3DCULL_CCW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_CCW][1] = D3DCULL_CCW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_CW][1] = D3DCULL_CW;
    m_auiCullModeMapping[NiStencilProperty::DRAW_BOTH][1] = D3DCULL_NONE;

    m_uiLeftHanded = 0;

    m_fCameraNear = 0.0f;
    m_fCameraFar = 0.0f;
    m_fCameraDepthRange = 0.0f;
    m_fMaxFogFactor = 0.0f;
    m_fMaxFogValue = 1.0f;

    m_kCurrentFogColor = NiColor::BLACK;
    m_uiCurrentFogColor = D3DCOLOR_XRGB(
        (unsigned char)(255.0f*m_kCurrentFogColor.r),
        (unsigned char)(255.0f*m_kCurrentFogColor.g),
        (unsigned char)(255.0f*m_kCurrentFogColor.b));

    m_uiFlags = 0;

    m_auiZBufferTestMapping[NiZBufferProperty::TEST_ALWAYS] = D3DCMP_ALWAYS;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_LESS] = D3DCMP_LESS;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_EQUAL] = D3DCMP_EQUAL;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_LESSEQUAL] = 
        D3DCMP_LESSEQUAL;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_GREATER] = D3DCMP_GREATER;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_NOTEQUAL] = 
        D3DCMP_NOTEQUAL;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_GREATEREQUAL] = 
        D3DCMP_GREATEREQUAL;
    m_auiZBufferTestMapping[NiZBufferProperty::TEST_NEVER] = D3DCMP_NEVER;

    m_bWBufferActive = false;
    m_bDefaultWBuffer = false;

#if defined(_XBOX)
    m_uiMaxStreams = m_pkD3DRenderer->GetMaxStreams();
    m_pkStreamSources = new NiStreamSource[m_uiMaxStreams];
    assert(m_pkStreamSources);
    for (unsigned int ui = 0; ui < m_uiMaxStreams; ui++)
    {
        m_pkStreamSources[ui].m_pkVB = 0;
        m_pkStreamSources[ui].m_uiStride = 0;
    }
#endif  //#if defined(_XBOX)

    m_bForceNormalizeNormals = false;
    m_bInternalNormalizeNormals = false;
}
//---------------------------------------------------------------------------
NiD3DRenderState::~NiD3DRenderState()
{
#if defined(_XBOX)
    delete [] m_pkStreamSources;
#endif  //#if defined(_XBOX)
    m_spDisabledAlphaProperty = 0;
    SetD3DRenderer(0);
}
//---------------------------------------------------------------------------
void NiD3DRenderState::UpdateRenderState(const NiPropertyState* pkNew)
{
    // Fog gets applied by SetupRenderingPass in the shader system default
    // pipeline.
    ApplyWireframe(pkNew->GetWireframe());
    ApplyShading(pkNew->GetShade());
    ApplyAlpha(pkNew->GetAlpha());
    ApplyZBuffer(pkNew->GetZBuffer());
    ApplyDitherMode(pkNew->GetDither());
    ApplySpecular(pkNew->GetSpecular());
    ApplyStencil(pkNew->GetStencil());
    ApplyMaterial(pkNew->GetMaterial());
    ApplyFog(pkNew->GetFog());
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyAlpha(const NiAlphaProperty* pkNew)
{
    bool bNewAlpha = pkNew->GetAlphaBlending();
    if (bNewAlpha)
    {
        SetRenderState(D3DRS_ALPHABLENDENABLE, true);
        SetRenderState(D3DRS_SRCBLEND, 
            m_auiAlphaMapping[pkNew->GetSrcBlendMode()]);
        SetRenderState(D3DRS_DESTBLEND, 
            m_auiAlphaMapping[pkNew->GetDestBlendMode()]);
    }
    else
    {
        SetRenderState(D3DRS_ALPHABLENDENABLE, false);
    }

    if (pkNew->GetAlphaTesting())
    {
        SetRenderState(D3DRS_ALPHATESTENABLE, true);
        SetRenderState(D3DRS_ALPHAFUNC, 
            m_auiAlphaTestMapping[pkNew->GetTestMode()]);
        SetRenderState(D3DRS_ALPHAREF, pkNew->GetTestRef());
    }
    else
    {
        SetRenderState(D3DRS_ALPHATESTENABLE, false);
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyDitherMode(const NiDitherProperty* pkNew)
{
    SetRenderState(D3DRS_DITHERENABLE, pkNew->GetDithering());
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyFog(const NiFogProperty* pkNew)
{
    // there are 3 possible outcomes:
    //
    // Linear Z per-vertex fog computed by D3D
    // Per-vertex fog supplied to D3D in TLVERT by IGP (or NI)
    // No fog
    if (pkNew->GetFog())
    {
        SetRenderState(D3DRS_FOGENABLE, TRUE);
        // Replacement code for above allowing the renderer to use a max
        // fog density other than 100%.  The given fog density is the 
        // fraction fog that is attained at the far plane.  Note that values
        // less than 1.0f can allow far-plane clipping to be evident
        float fWorldDepth = m_fCameraDepthRange * pkNew->GetDepth();
        float fFogNear = m_fCameraFar - fWorldDepth;
        float fFogFar = m_fCameraFar + m_fMaxFogFactor * fWorldDepth;

        float fDensity = 1.0f / fWorldDepth;
        SetRenderState(D3DRS_FOGDENSITY, F2DW(fDensity));
        SetRenderState(D3DRS_FOGSTART, F2DW(fFogNear));
        SetRenderState(D3DRS_FOGEND, F2DW(fFogFar));            

        // the following code assumes that:
        // 1) D3DRS_FOGVERTEXMODE = D3DFOG_LINEAR at app start
        // 2) D3DRS_FOGTABLEMODE is not changed unless table fog is
        // available
        // 3) The table fog capability never changes during an app - this is
        // sensible, since HW caps don't change

        if (pkNew->GetFogFunction() == NiFogProperty::FOG_Z_LINEAR)
        {
            // this flag cannot change over the course of the app
            if (IsFlag(CAPS_TABLE_FOG))
            {
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
#if !defined(_XBOX)
                SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
#endif  //#if !defined(_XBOX)
            }

#if !defined(_XBOX)
            SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
#endif  //#if !defined(_XBOX)
        }
        else if (pkNew->GetFogFunction() == NiFogProperty::FOG_RANGE_SQ)
        {
            if (IsFlag(CAPS_TABLE_FOG))
            {
#if defined(_XBOX)
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_EXP);
#else   //#if defined(_XBOX)
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);

                SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
#endif  //#if defined(_XBOX)
            }

#if !defined(_XBOX)
            SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
#endif  //#if !defined(_XBOX)
        }
        else
        {
            // This turns off fogging if fog vertex alpha is supported
            SetRenderState(D3DRS_FOGENABLE, FALSE);
        }

        // Only reconvert the fog color from NiColor to DWORD when 
        // the new fog color is different from the last known fog color
        const NiColor& kFogColor = pkNew->GetFogColor();
        if (kFogColor.r != m_kCurrentFogColor.r ||
            kFogColor.g != m_kCurrentFogColor.g ||
            kFogColor.b != m_kCurrentFogColor.b)
        {
            m_uiCurrentFogColor = D3DCOLOR_XRGB(
                (unsigned char)(255.0f*kFogColor.r),
                (unsigned char)(255.0f*kFogColor.g),
                (unsigned char)(255.0f*kFogColor.b));

            m_kCurrentFogColor = kFogColor;
        }

        // Always set render state with the last known fog color, in case
        // the fog color has been changed outside of this function
        // (due to a shader or application changing the render state).
        // Redundant state changes will be caught by the standard mechanism.
        SetRenderState(D3DRS_FOGCOLOR, m_uiCurrentFogColor);
    }
    else
    {
        SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyMaterial(NiMaterialProperty* pkNew)
{
    m_kMaterials.SetCurrentMaterial(*pkNew);
    m_kMaterials.UpdateToDevice(m_pkD3DDevice);
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyShading(const NiShadeProperty* pkNew)
{
    SetRenderState(D3DRS_SHADEMODE, 
        (pkNew->GetSmooth() ? D3DSHADE_GOURAUD : D3DSHADE_FLAT));
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplySpecular(const NiSpecularProperty* pkNew)
{
    SetRenderState(D3DRS_SPECULARENABLE, pkNew->GetSpecular());
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyStencil(const NiStencilProperty* pkNew)
{

    if(pkNew->GetStencilOn())
    {
        SetRenderState(D3DRS_STENCILENABLE, TRUE);
        SetRenderState(D3DRS_STENCILFUNC, 
            m_auiStencilTestMapping[pkNew->GetStencilFunction()]);
        SetRenderState(D3DRS_STENCILREF, pkNew->GetStencilReference());
        SetRenderState(D3DRS_STENCILMASK, pkNew->GetStencilMask());
        SetRenderState(D3DRS_STENCILFAIL, 
            m_auiStencilActionMapping[pkNew->GetStencilFailAction()]);
        SetRenderState(D3DRS_STENCILZFAIL, 
            m_auiStencilActionMapping[pkNew->GetStencilPassZFailAction()]);
        SetRenderState(D3DRS_STENCILPASS, 
            m_auiStencilActionMapping[pkNew->GetStencilPassAction()]);
    }
    else
    {
        SetRenderState(D3DRS_STENCILENABLE, FALSE);
    }

    SetRenderState(D3DRS_CULLMODE, 
        m_auiCullModeMapping[pkNew->GetDrawMode()][m_uiLeftHanded]);
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyWireframe(const NiWireframeProperty* pkNew)
{
    SetRenderState(D3DRS_FILLMODE, 
        (pkNew->GetWireframe() ? D3DFILL_WIREFRAME : D3DFILL_SOLID));
}
//---------------------------------------------------------------------------
void NiD3DRenderState::ApplyZBuffer(const NiZBufferProperty* pkNew)
{
    if (pkNew->GetZBufferTest())
    {
        SetRenderState(D3DRS_ZENABLE, 
            m_bWBufferActive ? D3DZB_USEW : D3DZB_TRUE);
        SetRenderState(D3DRS_ZFUNC, 
            m_auiZBufferTestMapping[pkNew->GetTestFunction()]);
    }
    else
    {
        SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    }

    SetRenderState(D3DRS_ZWRITEENABLE, pkNew->GetZBufferWrite());
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetModelTransform(const NiTransform& kXform)
{
    if (((kXform.m_fScale >= 0.99f) && (kXform.m_fScale <= 1.01f)) &&
        !m_bInternalNormalizeNormals && !m_bForceNormalizeNormals)
    {
        SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
    }
    else
    {
        SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
    }
}
//---------------------------------------------------------------------------
unsigned int NiD3DRenderState::GetZBias()
{
#if !defined(_DX9)
    return GetRenderState(D3DRS_ZBIAS);
#else   //#if !defined(_DX9)
    return 0;
#endif  //#if !defined(_DX9)
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetZBias(unsigned int uiZBias)
{
#if !defined(_DX9)
    SetRenderState(D3DRS_ZBIAS, uiZBias);
#endif  //#if !defined(_DX9)
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetAntiAlias(bool bOn)
{
    /* */
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetWBuffer(bool bOn)
{
    if (IsFlag(CAPS_WBUFFER))
        m_bWBufferActive = bOn;
    else
        m_bWBufferActive = false;
}
//---------------------------------------------------------------------------
void NiD3DRenderState::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    m_kMaterials.PurgeMaterial(pkMaterial);
}
//---------------------------------------------------------------------------
void NiD3DRenderState::InitRenderState()
{
    NiD3DRenderState::RenderStateInitialValue* pkInit = 
        &ms_akInitialRenderStateSettings[0];
    unsigned int uiIndex = 0;
    while (pkInit->m_eType != 0xFFFFFFFF)
    {
#if defined(_XBOX)
        if (pkInit->m_eType >= D3DRS_PS_MAX)
        {
            m_akRenderStateSettings[pkInit->m_eType].InitValue(
                pkInit->m_uiValue);
            if ((pkInit->m_eType != D3DRS_PRESENTATIONINTERVAL) &&
                (pkInit->m_eType != D3DRS_SWAPFILTER) &&
                (pkInit->m_eType != D3DRS_MULTISAMPLEMODE))
            {
                m_pkD3DDevice->SetRenderState(pkInit->m_eType, 
                    pkInit->m_uiValue);
            }
        }
#else   //#if defined(_XBOX)
        m_akRenderStateSettings[pkInit->m_eType].InitValue(
            pkInit->m_uiValue);
        m_pkD3DDevice->SetRenderState(pkInit->m_eType, 
            pkInit->m_uiValue);
#endif  //#if defined(_XBOX)
        uiIndex++;
        pkInit = &ms_akInitialRenderStateSettings[uiIndex];
        assert(pkInit);
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SaveRenderState()
{
    for (unsigned int i = 0; i < NI_MAX_RENDER_STATES; i++)
    {
#if defined(_XBOX)
        if (i < D3DRS_PS_MAX)
            continue;
#endif  //#if defined(_XBOX)
        m_akRenderStateSettings[i].SaveValue();
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::RestoreRenderState()
{
    for (unsigned int i = 0; i < NI_MAX_RENDER_STATES; i++)
    {
#if defined(_XBOX)
        if (i < D3DRS_PS_MAX)
            continue;
#endif  //#if defined(_XBOX)
        RestoreRenderState((D3DRENDERSTATETYPE)i);
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::InitShaderState()
{
    m_hCurrentVertexShader = (NiD3DVertexShaderHandle)0;
    m_hPreviousVertexShader = (NiD3DVertexShaderHandle)1;
    m_hCurrentPixelShader = (NiD3DPixelShaderHandle)0;
    m_hPreviousPixelShader = (NiD3DPixelShaderHandle)1;
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SaveShaderState()
{
    m_hPreviousVertexShader = m_hCurrentVertexShader;
    m_hPreviousPixelShader = m_hCurrentPixelShader;
}
//---------------------------------------------------------------------------
void NiD3DRenderState::RestoreShaderState()
{
    RestorePixelShader();
    RestoreVertexShader();
}
//---------------------------------------------------------------------------
void NiD3DRenderState::InitTextureStageState()
{
    for (unsigned int i = 0; i < NiD3DPass::ms_uiMaxTextureBlendStages; i++)
    {
        unsigned int uiIndex = 0;

        TextureStageStateInitialValue* pkTSSInit = 
            &ms_akInitialTextureStageStateSettings[0];

        D3DTEXTURESTAGESTATETYPE eTSSType = pkTSSInit->m_eType;
        while (eTSSType != 0xFFFFFFFF)
        {
            if (eTSSType == D3DTSS_TEXCOORDINDEX)
            {
                pkTSSInit->m_uiValue = i;
            }
            else if (eTSSType == D3DTSS_COLOROP || eTSSType == D3DTSS_ALPHAOP)
            {
                if (i != 0)
                    pkTSSInit->m_uiValue = D3DTOP_DISABLE;
            }

            m_akTextureStageStateSettings[i][eTSSType].InitValue(
                pkTSSInit->m_uiValue);
            m_pkD3DDevice->SetTextureStageState(i, eTSSType, 
                pkTSSInit->m_uiValue);

            uiIndex++;
            pkTSSInit = &ms_akInitialTextureStageStateSettings[uiIndex];
            assert(pkTSSInit);
            eTSSType = pkTSSInit->m_eType;
        }

        uiIndex = 0;

        SamplerStateInitialValue* pkSSInit = 
            &ms_akInitialSamplerStateSettings[0];

        NiD3DSamplerState eSSType = pkSSInit->m_eType;
        while (eSSType != 0xFFFFFFFF)
        {
            // Slight hack to ensure the sampler state gets set correctly
            m_akSamplerStateSettings[i][eSSType].InitValue(
                pkSSInit->m_uiValue + 1);

            SetSamplerState(i, eSSType, pkSSInit->m_uiValue);

            uiIndex++;
            pkSSInit = &ms_akInitialSamplerStateSettings[uiIndex];
            assert(pkSSInit);
            eSSType = pkSSInit->m_eType;
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SaveTextureStageState()
{
    for (unsigned int i = 0; i < NiD3DPass::ms_uiMaxTextureBlendStages; i++)
    {
        unsigned int j = 0;
        for (; j < NI_MAX_TEXTURE_STAGE_STATES; j++)
        {
            m_akTextureStageStateSettings[i][j].SaveValue();
        }
        for (j = 0; j < NISAMP_TOTAL_COUNT; j++)
        {
            m_akSamplerStateSettings[i][j].SaveValue();
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::RestoreTextureStageState()
{
    for (unsigned int i = 0; i < NiD3DPass::ms_uiMaxTextureBlendStages; i++)
    {
        unsigned int j = 0;
        for (; j < NI_MAX_TEXTURE_STAGE_STATES; j++)
        {
            RestoreTextureStageState(i, (D3DTEXTURESTAGESTATETYPE)j);
        }
        for (j = 0; j < NISAMP_TOTAL_COUNT; j++)
        {
            RestoreSamplerState(i, (NiD3DSamplerState)j);
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DRenderState::SetSoftwareVertexProcessing(bool bSoftwareVP)
{
    //** **//
}
//---------------------------------------------------------------------------
bool NiD3DRenderState::GetSoftwareVertexProcessing() const
{
    return false;
}
//---------------------------------------------------------------------------
void NiD3DRenderState::InitRenderModes()
{
    InitRenderState();
    InitShaderState();
    InitTextureStageState();
    InitTextures();
#if defined(_XBOX)
    InitPalettes();
#endif  //#if defined(_XBOX)

    m_kMaterials.Initialize();

    SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, FALSE);
    SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    SetRenderState(D3DRS_SRCBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_SRCALPHA]);
    SetRenderState(D3DRS_DESTBLEND, 
        m_auiAlphaMapping[NiAlphaProperty::ALPHA_INVSRCALPHA]);
    SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
    SetRenderState(D3DRS_ALPHAREF, 0);
    SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    SetRenderState(D3DRS_DITHERENABLE, FALSE);
    SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    SetRenderState(D3DRS_FOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGTABLEMODE, IsFlag(CAPS_TABLE_FOG) ? 
        D3DFOG_LINEAR : D3DFOG_NONE);
    SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
    SetRenderState(D3DRS_FOGCOLOR, 0);
    SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
    SetRenderState(D3DRS_ZENABLE, 
        m_bDefaultWBuffer && IsFlag(CAPS_WBUFFER) ? 
        D3DZB_USEW : D3DZB_TRUE);
    SetRenderState(D3DRS_COLORVERTEX, TRUE);
}
//---------------------------------------------------------------------------
unsigned int NiD3DRenderState::GetSamplerStateMapping(
    unsigned int uiSamplerState)
{
    if (uiSamplerState < NISAMP_TOTAL_COUNT)
        return ms_auiSamplesStateMappings[uiSamplerState];
    else
        return 0xFFFFFFFF;
}
//---------------------------------------------------------------------------
