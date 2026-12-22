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

#include "NiDX8SystemDesc.h"

//---------------------------------------------------------------------------
D3DFORMAT NiDX8DeviceDesc::DisplayFormatInfo::ms_aeDepthStencilFormats[
    NiDX8DeviceDesc::DisplayFormatInfo::DEPTH_STENCIL_NUM] = 
{
    D3DFMT_D16_LOCKABLE,
    D3DFMT_D32,
    D3DFMT_D15S1,
    D3DFMT_D24S8,
    D3DFMT_D16,
    D3DFMT_D24X8,
    D3DFMT_D24X4S4
};

//---------------------------------------------------------------------------
NiDX8DeviceDesc::DisplayFormatInfo::RenderTargetInfo::RenderTargetInfo()
{
    memset(m_akWindowedDSFormats, 0, 
        sizeof(m_akWindowedDSFormats));
    memset(m_akFullscreenDSFormats, 0, 
        sizeof(m_akFullscreenDSFormats));

    assert (sizeof(m_akFullscreenDSFormats[0]) == sizeof(int));
}
//---------------------------------------------------------------------------
NiDX8DeviceDesc::DisplayFormatInfo::DisplayFormatInfo(LPDIRECT3D8 pkD3D8,
    unsigned int uiAdapter, D3DDEVTYPE kDevType, D3DFORMAT eFormat, 
    bool bFullscreen, bool bWindowed)
{
    m_eFormat = eFormat;
    m_bFullscreen = bFullscreen;
    m_bWindowed = bWindowed;

    // For each texture format that could be a render target, loop
    for (unsigned int uiRendTarget = 0; 
        uiRendTarget < NiDX8Renderer::FBFMT_NUM; uiRendTarget++)
    {
        if (uiRendTarget == NiDX8Renderer::FBFMT_UNKNOWN)
            continue;

        D3DFORMAT eRenderFormat = NiDX8Renderer::GetD3DFormat(
            (NiDX8Renderer::FrameBufferFormat)uiRendTarget);

        HRESULT eD3dRet = pkD3D8->CheckDeviceFormat(uiAdapter,
            kDevType, eFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE,
            eRenderFormat);

        if (FAILED(eD3dRet))
            continue;

        RenderTargetInfo* pkRenderTarget = new RenderTargetInfo;

        unsigned int uiWindowedRTMultiSampleTypes = 0;
        unsigned int uiFullscreenRTMultiSampleTypes = 0;

        // Check for multisample support in the render target type
        // Assume all render targets support D3DMULTISAMPLE_NONE
        unsigned int i = 1;
        for (; i < 16; i++)
        {
            D3DMULTISAMPLE_TYPE eType = (D3DMULTISAMPLE_TYPE)(i + 1);
            if (bWindowed &&
                SUCCEEDED(pkD3D8->CheckDeviceMultiSampleType(uiAdapter, 
                kDevType, eFormat, true, eType)))
            {                
                uiWindowedRTMultiSampleTypes |= (1 << i);
            }

            if (bFullscreen &&
                SUCCEEDED(pkD3D8->CheckDeviceMultiSampleType(uiAdapter, 
                kDevType, eFormat, false, eType)))
            {
                uiFullscreenRTMultiSampleTypes |= (1 << i);
            }
        }

        // Check for depth stencil support for the render target type
        bool bDSFound = false;
        for (i = 0; i < DEPTH_STENCIL_NUM; i++)
        {
            D3DFORMAT eDepthStencilFormat = ms_aeDepthStencilFormats[i];

            HRESULT hr = pkD3D8->CheckDeviceFormat(uiAdapter,
                kDevType, eFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE,
                eDepthStencilFormat);

            if (FAILED(hr))
                continue;

            hr = pkD3D8->CheckDepthStencilMatch(
                uiAdapter, kDevType, eFormat, eRenderFormat, 
                eDepthStencilFormat);

            if (FAILED(hr))
                continue;

            bDSFound = true;

            DepthStencilInfo* pkWindowed = 
                &(pkRenderTarget->m_akWindowedDSFormats[i]);

            DepthStencilInfo* pkFullscreen = 
                &(pkRenderTarget->m_akFullscreenDSFormats[i]);

            pkWindowed->m_bValid = bWindowed;
            pkFullscreen->m_bValid = bFullscreen;

            // Check for multisample support in the depth stencil type
            for (unsigned int uiMSIndex = 1; uiMSIndex < 16; uiMSIndex++)
            {
                unsigned int uiMask = 1 << uiMSIndex;
                D3DMULTISAMPLE_TYPE eType = 
                    (D3DMULTISAMPLE_TYPE)(uiMSIndex + 1);

                if ((uiWindowedRTMultiSampleTypes | uiMask) != 0)
                {
                    if (SUCCEEDED(pkD3D8->CheckDeviceMultiSampleType(
                        uiAdapter, kDevType, eDepthStencilFormat, true, 
                        eType)))
                    {

                        pkWindowed->m_usMultiSampleTypes |= uiMask;
                    }
                }

                if ((uiFullscreenRTMultiSampleTypes | uiMask) != 0)
                {
                    if (SUCCEEDED(pkD3D8->CheckDeviceMultiSampleType(
                        uiAdapter, kDevType, eDepthStencilFormat, false, 
                        eType)))
                    {

                        pkFullscreen->m_usMultiSampleTypes |= uiMask;
                    }
                }
            }
        }

        if (bDSFound)
        {
            m_kRenderTargets.SetAt(eRenderFormat, pkRenderTarget);
        }
        else
        {
            delete pkRenderTarget;
        }
    }
}
//---------------------------------------------------------------------------
NiDX8DeviceDesc::DisplayFormatInfo::~DisplayFormatInfo()
{
    NiTMapIterator kIter = m_kRenderTargets.GetFirstPos();

    while (kIter)
    {
        D3DFORMAT eFormat;
        RenderTargetInfo* pkRenderTarget;
        m_kRenderTargets.GetNext(kIter, eFormat, pkRenderTarget);

        delete pkRenderTarget;
    }
}
//---------------------------------------------------------------------------
bool NiDX8DeviceDesc::DisplayFormatInfo::IsDepthStencilValid(
    bool bWindowed, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const
{
    RenderTargetInfo* pkRenderTarget = NULL;
    m_kRenderTargets.GetAt(eRenderFormat, pkRenderTarget);
    if (pkRenderTarget == NULL)
        return false;

    unsigned int uiIndex = GetDepthStencilIndex(eDepthFormat);

    if (bWindowed)
        return pkRenderTarget->m_akWindowedDSFormats[uiIndex].m_bValid;
    else
        return pkRenderTarget->m_akFullscreenDSFormats[uiIndex].m_bValid;
}
//---------------------------------------------------------------------------
void NiDX8DeviceDesc::DisplayFormatInfo::GetDepthStencilBPPFromFormat(
    D3DFORMAT eD3DFmt, unsigned int& uiDepthBPP, unsigned int& uiStencilBPP)
{
    switch (eD3DFmt)
    {
    case D3DFMT_D16_LOCKABLE:
        uiDepthBPP = 16;
        uiStencilBPP = 0;
        break;
    case D3DFMT_D24S8:
        uiDepthBPP = 24;
        uiStencilBPP = 8;
        break;
    case D3DFMT_D32:
        uiDepthBPP = 32;
        uiStencilBPP = 0;
        break;
    case D3DFMT_D15S1:
        uiDepthBPP = 15;
        uiStencilBPP = 1;
        break;
    case D3DFMT_D16:
        uiDepthBPP = 16;
        uiStencilBPP = 0;
        break;
    case D3DFMT_D24X8:
        uiDepthBPP = 24;
        uiStencilBPP = 0;
        break;
    case D3DFMT_D24X4S4:
        uiDepthBPP = 24;
        uiStencilBPP = 4;
        break;
    case D3DFMT_UNKNOWN:
    default:
        uiDepthBPP = 0;
        uiStencilBPP = 0;
        break;
    }
}
//---------------------------------------------------------------------------
D3DMULTISAMPLE_TYPE 
    NiDX8DeviceDesc::DisplayFormatInfo::GetHighestMultiSampleType(
    bool bWindowed, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const
{
    RenderTargetInfo* pkRenderTarget = NULL;
    m_kRenderTargets.GetAt(eRenderFormat, pkRenderTarget);
    if (pkRenderTarget == NULL)
        return D3DMULTISAMPLE_NONE;

    unsigned int uiDSIndex = GetDepthStencilIndex(eDepthFormat);

    DepthStencilInfo* pkDSInfo = NULL;
    if (bWindowed)
        pkDSInfo = &(pkRenderTarget->m_akWindowedDSFormats[uiDSIndex]);
    else
        pkDSInfo = &(pkRenderTarget->m_akFullscreenDSFormats[uiDSIndex]);

    if (pkDSInfo->m_usMultiSampleTypes == 0)
        return D3DMULTISAMPLE_NONE;

    unsigned int uiMSIndex = 15;
    while (uiMSIndex > 0 &&
        ((pkDSInfo->m_usMultiSampleTypes) & (1 << uiMSIndex)) == 0)
    {
        uiMSIndex--;
    }
    assert (uiMSIndex < 16);

    return (D3DMULTISAMPLE_TYPE)(uiMSIndex + 1);
}
//---------------------------------------------------------------------------
bool NiDX8DeviceDesc::DisplayFormatInfo::IsMultiSampleValid(
    bool bWindowed, D3DMULTISAMPLE_TYPE eMultiSampleType, 
    D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const
{
    RenderTargetInfo* pkRenderTarget = NULL;
    m_kRenderTargets.GetAt(eRenderFormat, pkRenderTarget);
    if (pkRenderTarget == NULL)
        return false;

    if (eMultiSampleType == D3DMULTISAMPLE_NONE)
        return true;

    unsigned int uiDSIndex = GetDepthStencilIndex(eDepthFormat);

    DepthStencilInfo* pkDSInfo = NULL;
    if (bWindowed)
        pkDSInfo = &(pkRenderTarget->m_akWindowedDSFormats[uiDSIndex]);
    else
        pkDSInfo = &(pkRenderTarget->m_akFullscreenDSFormats[uiDSIndex]);

    unsigned int uiMSIndex = (unsigned int)eMultiSampleType - 1;
    assert (uiMSIndex < 16);

    return (((pkDSInfo->m_usMultiSampleTypes) & (1 << uiMSIndex)) != 0);
}
//---------------------------------------------------------------------------
NiDX8Renderer::DepthStencilFormat 
    NiDX8DeviceDesc::DisplayFormatInfo::FindClosestDepthStencil(
    unsigned int uiDesiredDepthBPP, unsigned int uiDesiredStencilBPP) const
{
    return FindClosestDepthStencil(m_eFormat, uiDesiredDepthBPP,
        uiDesiredStencilBPP);
}
//---------------------------------------------------------------------------
NiDX8Renderer::DepthStencilFormat 
    NiDX8DeviceDesc::DisplayFormatInfo::FindClosestDepthStencil(
    D3DFORMAT eFBFormat, unsigned int uiDesiredDepthBPP, 
    unsigned int uiDesiredStencilBPP) const
{
    NiDX8Renderer::DepthStencilFormat eFormat = NiDX8Renderer::DSFMT_UNKNOWN;

    RenderTargetInfo* pkRenderTarget = NULL;
    if (m_kRenderTargets.GetAt(eFBFormat, pkRenderTarget))
    {
        NiDX8Renderer::DepthStencilFormat eClosestFormat = 
            NiDX8Renderer::DSFMT_UNKNOWN;
        unsigned int uiClosestDepth = 0;
        unsigned int uiClosestStencil = 0;

        // Depth stencil formats should be the same for windowed
        // or fullscreen
        for (unsigned int i = 0; i < DEPTH_STENCIL_NUM; i++)
        {
            if (!pkRenderTarget->m_akFullscreenDSFormats[i].m_bValid)
                continue;

            D3DFORMAT eTmpFormat = ms_aeDepthStencilFormats[i];
            unsigned int uiDepth = 0;
            unsigned int uiStencil = 0;

            GetDepthStencilBPPFromFormat(eTmpFormat, uiDepth, uiStencil);
            
            if ((abs((int)uiClosestDepth - (int)uiDesiredDepthBPP) >=
                 abs((int)uiDepth - (int)uiDesiredDepthBPP)) &&
                (abs((int)uiClosestStencil - (int)uiDesiredStencilBPP) >=
                 abs((int)uiStencil - (int)uiDesiredStencilBPP)))
            {
                uiClosestDepth = uiDepth;
                uiClosestStencil = uiStencil;
                eClosestFormat 
                    = (NiDX8Renderer::DepthStencilFormat)eTmpFormat;
            }
        }
        eFormat = eClosestFormat;
    }

    return eFormat;
}
//---------------------------------------------------------------------------
unsigned int NiDX8DeviceDesc::DisplayFormatInfo::GetDepthStencilIndex(
    D3DFORMAT eDepthFormat)
{
    switch (eDepthFormat)
    {
    case D3DFMT_D16_LOCKABLE:
        assert (ms_aeDepthStencilFormats[0] == D3DFMT_D16_LOCKABLE);
        return 0;
    case D3DFMT_D32:
        assert (ms_aeDepthStencilFormats[1] == D3DFMT_D32);
        return 1;
    case D3DFMT_D15S1:
        assert (ms_aeDepthStencilFormats[2] == D3DFMT_D15S1);
        return 2;
    case D3DFMT_D24S8:
        assert (ms_aeDepthStencilFormats[3] == D3DFMT_D24S8);
        return 3;
    case D3DFMT_D16:
        assert (ms_aeDepthStencilFormats[4] == D3DFMT_D16);
        return 4;
    case D3DFMT_D24X8:
        assert (ms_aeDepthStencilFormats[5] == D3DFMT_D24X8);
        return 5;
    case D3DFMT_D24X4S4:
        assert (ms_aeDepthStencilFormats[6] == D3DFMT_D24X4S4);
        return 6;
    default:
        assert (false);
        return DEPTH_STENCIL_NUM;
    }
}
//---------------------------------------------------------------------------
NiDX8DeviceDesc::NiDX8DeviceDesc(LPDIRECT3D8 pkD3D8, 
    unsigned int uiAdapter, D3DDEVTYPE kD3DDevType, 
    D3DFORMAT eCurrDisplayFormat) :
    m_kD3DDevType(kD3DDevType)
{

    assert(pkD3D8);

    HRESULT eD3dRet = pkD3D8->GetDeviceCaps(uiAdapter, m_kD3DDevType, 
        &m_kD3DCaps8);

    if (SUCCEEDED(eD3dRet))
    {
        //  Add in the default windowable mode...

        unsigned int uiTotalAdapterModes = pkD3D8->GetAdapterModeCount(
            uiAdapter);
        for (unsigned int ui = 0; ui < uiTotalAdapterModes; ui++)
        {
            D3DDISPLAYMODE kD3DMode;

            bool bWindowedValid = false;
            bool bFullscreenValid = false;

            HRESULT eD3dRet = pkD3D8->EnumAdapterModes(uiAdapter, ui, 
                &kD3DMode);
            if (SUCCEEDED(eD3dRet))
            {
                //  Check for valid full-screen operation
                eD3dRet = pkD3D8->CheckDeviceType(uiAdapter, m_kD3DDevType, 
                    eCurrDisplayFormat, kD3DMode.Format, false);

                bFullscreenValid = true;
            }

            //  Check for valid windowed operation
            eD3dRet = pkD3D8->CheckDeviceType(uiAdapter, m_kD3DDevType, 
                eCurrDisplayFormat, kD3DMode.Format, true);
            if (SUCCEEDED(eD3dRet))
            {
                if (m_kD3DCaps8.Caps2 & D3DCAPS2_CANRENDERWINDOWED)
                    bWindowedValid = true;
            }

            if (bFullscreenValid || bWindowedValid)
            {
                //  See if this is in the valid format list...
                bool bFound = false;

                NiTListIterator kPos = m_kScreenFormats.GetHeadPos();
                while (kPos)
                {
                    DisplayFormatInfo* pkFormatInfo 
                        = m_kScreenFormats.GetNext(kPos);
                    if (pkFormatInfo)
                    {
                        if (pkFormatInfo->GetFormat() == kD3DMode.Format)
                        {
                            bFound = true;
                            break;
                        }
                    }
                }

                if (!bFound)
                {
                    //  Create a new entry...
                    DisplayFormatInfo* pkNewFormatInfo 
                        = new DisplayFormatInfo(pkD3D8, uiAdapter, 
                        m_kD3DDevType, kD3DMode.Format, bFullscreenValid, 
                        bWindowedValid);
                    assert(pkNewFormatInfo);

                    m_kScreenFormats.AddTail(pkNewFormatInfo);
                }
            }
        }
    }
    else
    {
        m_kD3DCaps8.DeviceType = (D3DDEVTYPE)0;
    }

    const DisplayFormatInfo* pkFormat = GetFormatInfo(eCurrDisplayFormat); 
    
    if (pkFormat && pkFormat->CanRenderWindowed())
        m_bRenderWindowed = true;
    else
        m_bRenderWindowed = false;
}
//---------------------------------------------------------------------------
NiDX8DeviceDesc::~NiDX8DeviceDesc()
{
    NiTListIterator kListPos = m_kScreenFormats.GetHeadPos();
    while (kListPos)
    {
        DisplayFormatInfo* pkFormatInfo = m_kScreenFormats.GetNext(kListPos);
        delete pkFormatInfo;
    }
}
//---------------------------------------------------------------------------
NiDX8Renderer::FrameBufferFormat 
NiDX8DeviceDesc::GetNearestFrameBufferFormat(bool bWindowed, 
    unsigned int uiDesiredBPP) const
{
    NiDX8Renderer::FrameBufferFormat eFormat = NiDX8Renderer::FBFMT_UNKNOWN;

    if (bWindowed)
    {
        NiTListIterator kPos = m_kScreenFormats.GetHeadPos();
        while (kPos)
        {
            DisplayFormatInfo* pkFormatInfo = 
                (DisplayFormatInfo*)(m_kScreenFormats.GetNext(kPos));
            if (pkFormatInfo)
            {
                if (!pkFormatInfo->CanRenderWindowed())
                {
                    continue;
                }
                else
                {
                    unsigned int uiTestBPP = 
                        NiDX8SystemDesc::GetBPPFromFormat(
                        pkFormatInfo->GetFormat());
                    if (uiTestBPP == uiDesiredBPP)
                    {
                        eFormat = NiDX8Renderer::GetNiFBFormat(
                            pkFormatInfo->GetFormat());
                        break;
                    }
                }
            }
        }
    }
    else
    {
        NiTListIterator kPos = m_kScreenFormats.GetHeadPos();
        while (kPos)
        {
            DisplayFormatInfo* pkFormatInfo = 
                (DisplayFormatInfo*)(m_kScreenFormats.GetNext(kPos));
            if (pkFormatInfo)
            {
                if (!pkFormatInfo->CanRenderFullscreen())
                {
                    continue;
                }
                else
                {
                    unsigned int uiTestBPP = 
                        NiDX8SystemDesc::GetBPPFromFormat(
                            pkFormatInfo->GetFormat());
                    if (uiTestBPP == uiDesiredBPP)
                    {
                        eFormat = NiDX8Renderer::GetNiFBFormat(
                            pkFormatInfo->GetFormat());
                        break;
                    }
                }
            }
        }
    }

    return eFormat;
}
//---------------------------------------------------------------------------
NiDX8Renderer::DepthStencilFormat 
NiDX8DeviceDesc::GetNearestDepthStencilFormat(D3DFORMAT eAdapterMode, 
    D3DFORMAT eFBFormat, unsigned int uiDesiredDepthBPP, 
    unsigned int uiDesiredStencilBPP) const
{
    DisplayFormatInfo* pkMatchFormatInfo = NULL;

    m_kScreenFormats.GetHeadPos();

    NiTListIterator kPos = m_kScreenFormats.GetHeadPos();
    while (kPos)
    {
        DisplayFormatInfo* pkFormatInfo = m_kScreenFormats.GetNext(kPos);
        if (pkFormatInfo)
        {
            if (pkFormatInfo->GetFormat() == eAdapterMode)
            {
                pkMatchFormatInfo = pkFormatInfo;
                break;
            }
        }
    }

    if (!pkMatchFormatInfo)
        return NiDX8Renderer::DSFMT_UNKNOWN;

    //  If they desire a stencil buffer, then we need to subtract the
    //  stencil bits from the depth bits when the depth bpp is > 24.
    // For now, we assume that there are either 0, 1 or 8 stencil bits
    if (uiDesiredStencilBPP)
    {
        if (uiDesiredDepthBPP > 16)
        {
            uiDesiredDepthBPP = 24;
            if (uiDesiredStencilBPP != 1)
                uiDesiredStencilBPP = 8;
        }
        else
        {
            if (uiDesiredStencilBPP != 1)
            {
                uiDesiredStencilBPP = 8;
                uiDesiredDepthBPP = 24;
            }
            else
            {
                uiDesiredStencilBPP = 1;
                uiDesiredDepthBPP = 15;
            }
        }
    }

    return pkMatchFormatInfo->FindClosestDepthStencil(eFBFormat, 
        uiDesiredDepthBPP, uiDesiredStencilBPP);
}
//---------------------------------------------------------------------------
NiDX8AdapterDesc::ModeDesc::ModeDesc(D3DDISPLAYMODE& kD3DMode) :
    m_uiWidth(kD3DMode.Width),
    m_uiHeight(kD3DMode.Height),
    m_eD3DFormat(kD3DMode.Format)
{
    m_kRefreshRates.AddHead(kD3DMode.RefreshRate);
    m_uiBPP = NiDX8SystemDesc::GetBPPFromFormat(kD3DMode.Format);
}
//---------------------------------------------------------------------------
NiDX8AdapterDesc::NiDX8AdapterDesc(LPDIRECT3D8 pkD3D8, unsigned int uiAdapter)
:   m_kModeList(32,16),
    m_uiAdapter(uiAdapter)
{
    pkD3D8->GetAdapterIdentifier(m_uiAdapter, D3DENUM_NO_WHQL_LEVEL, 
        &m_kAdapterIdentifier);

    // Enumerate available size/format/refresh combinations
    D3DDISPLAYMODE kD3DMode;
    unsigned int uiTotalAdapterModes = pkD3D8->GetAdapterModeCount(
        m_uiAdapter);
    for (unsigned int i = 0; i < uiTotalAdapterModes; i++)
    {
        HRESULT eD3dRet = pkD3D8->EnumAdapterModes(m_uiAdapter, i, &kD3DMode);
        if (FAILED(eD3dRet))
            continue;

        ModeDesc* pkCurrentMode = NULL;

        for (unsigned int j = 0; j < m_kModeList.GetSize(); j++)
        {
            ModeDesc* pkMode = m_kModeList.GetAt(j);

            if (pkMode && (pkMode->m_eD3DFormat == kD3DMode.Format) &&
                (pkMode->m_uiWidth == kD3DMode.Width) &&
                (pkMode->m_uiHeight == kD3DMode.Height))
            {
                pkCurrentMode = pkMode;
                pkMode->m_kRefreshRates.AddTail(kD3DMode.RefreshRate);
            }
        }

        if (pkCurrentMode == NULL)
        {
            pkCurrentMode = new ModeDesc(kD3DMode);

            m_kModeList.Add(pkCurrentMode);
        }
    }

    D3DDISPLAYMODE kCurrDisplaymode;
    pkD3D8->GetAdapterDisplayMode(m_uiAdapter, &kCurrDisplaymode);

    m_pkHALDeviceDesc = new NiDX8DeviceDesc(pkD3D8, uiAdapter, 
        D3DDEVTYPE_HAL, kCurrDisplaymode.Format);
    m_pkREFDeviceDesc = new NiDX8DeviceDesc(pkD3D8, uiAdapter, 
        D3DDEVTYPE_REF, kCurrDisplaymode.Format);
}
//---------------------------------------------------------------------------
NiDX8AdapterDesc::~NiDX8AdapterDesc()
{
    for (unsigned int i = 0; i < m_kModeList.GetSize(); i++)
    {
        delete m_kModeList.GetAt(i);
    }

    delete m_pkHALDeviceDesc;
    delete m_pkREFDeviceDesc;
}
//---------------------------------------------------------------------------
NiDX8AdapterDesc::ModeDesc* NiDX8AdapterDesc::ValidateFullscreenMode(
    D3DFORMAT eFormat, unsigned uiWidth, unsigned uiHeight, 
    unsigned int& uiRefreshRate) const
{
    ModeDesc* pkBestMode = NULL;

    for (unsigned int i = 0; i < m_kModeList.GetSize(); i++)
    {
        ModeDesc* pkMode = m_kModeList.GetAt(i);

        if (pkMode && (pkMode->m_eD3DFormat == eFormat) &&
            (pkMode->m_uiWidth == uiWidth) &&
            (pkMode->m_uiHeight == uiHeight))
        {
            pkBestMode = pkMode;

            uiRefreshRate = pkMode->GetClosestRefreshRate(uiRefreshRate);
        }
    }

    return pkBestMode;
}
//---------------------------------------------------------------------------
NiDX8SystemDesc::NiDX8SystemDesc(LPDIRECT3D8 pkD3D8)
{
    m_uiAdapterCount = 0;

    FillAdapterInformation(pkD3D8);

#ifdef _DEBUG_DEVICE_INFO_
    Dump();
#endif
}
//---------------------------------------------------------------------------
NiDX8SystemDesc::~NiDX8SystemDesc()
{
    for (unsigned int i = 0; i < m_kAdapterList.GetSize(); i++)
    {
        NiDX8AdapterDesc* pkAdapter = m_kAdapterList.GetAt(i);
        delete pkAdapter;
    }
}
//---------------------------------------------------------------------------
void NiDX8SystemDesc::FillAdapterInformation(LPDIRECT3D8 pkD3D8)
{
    assert(pkD3D8);

    m_uiAdapterCount = pkD3D8->GetAdapterCount();
    m_kAdapterList.SetSize(m_uiAdapterCount);

    unsigned int ui;
    for (ui = 0; ui < m_uiAdapterCount; ui++)
    {
        NiDX8AdapterDesc* pAdapter = new NiDX8AdapterDesc(pkD3D8, ui);
        assert(pAdapter);

        m_kAdapterList.SetAt(ui, pAdapter);
    }
}
//---------------------------------------------------------------------------
char* NiDX8SystemDesc::GetD3D8FormatString(D3DFORMAT eD3DFmt)
{
    switch (eD3DFmt)
    {
    case D3DFMT_UNKNOWN:
        return "D3DFMT_UNKNOWN";
    case D3DFMT_A8R8G8B8:
        return "D3DFMT_A8R8G8B8";
    case D3DFMT_X8R8G8B8:
        return "D3DFMT_X8R8G8B8";
    case D3DFMT_R5G6B5:
        return "D3DFMT_R5G6B5";
    case D3DFMT_X1R5G5B5:
        return "D3DFMT_X1R5G5B5";
    case D3DFMT_A1R5G5B5:
        return "D3DFMT_A1R5G5B5";
    case D3DFMT_A4R4G4B4:
        return "D3DFMT_A4R4G4B4";
    case D3DFMT_A8:
        return "D3DFMT_A8";
    case D3DFMT_P8:
        return "D3DFMT_P8";
    case D3DFMT_L8:
        return "D3DFMT_L8";
    case D3DFMT_A8L8:
        return "D3DFMT_A8L8";
    case D3DFMT_V8U8:
        return "D3DFMT_V8U8";
    case D3DFMT_L6V5U5:
        return "D3DFMT_L6V5U5";
    case D3DFMT_Q8W8V8U8:
        return "D3DFMT_Q8W8V8U8";
    case D3DFMT_V16U16:
        return "D3DFMT_V16U16";
    case D3DFMT_UYVY:
        return "D3DFMT_UYVY";
    case D3DFMT_YUY2:
        return "D3DFMT_YUY2";
    case D3DFMT_DXT1:
        return "D3DFMT_DXT1";
    case D3DFMT_DXT2:
        return "D3DFMT_DXT2";
    case D3DFMT_DXT4:
        return "D3DFMT_DXT4";
    case D3DFMT_D16_LOCKABLE:
        return "D3DFMT_D16_LOCKABLE";
    case D3DFMT_D24S8:
        return "D3DFMT_D24S8";
    case D3DFMT_VERTEXDATA:
        return "D3DFMT_VERTEXDATA";
    case D3DFMT_INDEX16:
        return "D3DFMT_INDEX16";
    case D3DFMT_INDEX32:
        return "D3DFMT_INDEX32";
    case D3DFMT_R8G8B8:
        return "D3DFMT_R8G8B8";
    case D3DFMT_R3G3B2:
        return "D3DFMT_R3G3B2";
    case D3DFMT_A8R3G3B2:
        return "D3DFMT_A8R3G3B2";
    case D3DFMT_X4R4G4B4:
        return "D3DFMT_X4R4G4B4";
    case D3DFMT_A8P8:
        return "D3DFMT_A8P8";
    case D3DFMT_A4L4:
        return "D3DFMT_A4L4";
    case D3DFMT_X8L8V8U8:
        return "D3DFMT_X8L8V8U8";
    case D3DFMT_W11V11U10:
        return "D3DFMT_W11V11U10";
    case D3DFMT_DXT3:
        return "D3DFMT_DXT3";
    case D3DFMT_DXT5:
        return "D3DFMT_DXT5";
    case D3DFMT_D32:
        return "D3DFMT_D32";
    case D3DFMT_D15S1:
        return "D3DFMT_D15S1";
    case D3DFMT_D16:
        return "D3DFMT_D16";
    case D3DFMT_D24X8:
        return "D3DFMT_D24X8";
    case D3DFMT_D24X4S4:
        return "D3DFMT_D24X4S4";
    default:
        return "UNKNOWN";
    }
}
//---------------------------------------------------------------------------
unsigned int NiDX8SystemDesc::GetBPPFromFormat(D3DFORMAT eD3DFmt)
{
    switch (eD3DFmt)
    {
    case D3DFMT_UNKNOWN:
        return 0;

    case D3DFMT_VERTEXDATA:
        return 0;

    case D3DFMT_UYVY:
    case D3DFMT_YUY2:
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT4:
    case D3DFMT_DXT3:
    case D3DFMT_DXT5:
        return 0;

    case D3DFMT_A8:
    case D3DFMT_P8:
    case D3DFMT_L8:
    case D3DFMT_R3G3B2:
    case D3DFMT_A4L4:
        return 8;

    case D3DFMT_INDEX16:
    case D3DFMT_A8L8:
    case D3DFMT_V8U8:
    case D3DFMT_L6V5U5:
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_A8R3G3B2:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_A8P8:
    case D3DFMT_D15S1:
    case D3DFMT_D16:
        return 16;
    case D3DFMT_R8G8B8:
        return 24;
    case D3DFMT_INDEX32:
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
    case D3DFMT_Q8W8V8U8:
    case D3DFMT_V16U16:
    case D3DFMT_D24S8:
    case D3DFMT_X8L8V8U8:
    case D3DFMT_W11V11U10:
    case D3DFMT_D32:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
        return 32;
    
    default:
        return 0xFFFFFFFF;
    }
}
//---------------------------------------------------------------------------
#ifdef _DEBUG_DEVICE_INFO_
char g_szDump[1024];
class DX8DeviceLogfileInit
{
public:
    DX8DeviceLogfileInit()
    {
        m_pkFile = fopen("DX8DeviceLogfileInit.txt","w");
        fprintf(m_pkFile, "*** Start Log File ***\n");        
    }

    ~DX8DeviceLogfileInit()
    {
        fprintf(m_pkFile, "*** End Log File ***\n");
        fclose(m_pkFile);
    }

    FILE* m_pkFile;
};
//---------------------------------------------------------------------------
static DX8DeviceLogfileInit DX8DeviceLogfileInitObj;

//---------------------------------------------------------------------------
#define OutputToDebuggingLogDI(pcStr)                                   \
{                                                                       \
    fprintf(DX8DeviceLogfileInitObj.m_pkFile,"%s",pcStr);               \
    NiOutputDebugString(pcStr);                                         \
} 
#endif //#ifdef _DEBUG_DEVICE_INFO_
//---------------------------------------------------------------------------
void NiDX8DeviceDesc::DisplayFormatInfo::Dump()
{
#ifdef _DEBUG_DEVICE_INFO_
    sprintf(g_szDump, "\tDISPLAY FORMAT: %s -\n", 
        NiDX8SystemDesc::GetD3D8FormatString(m_eFormat));
    OutputToDebuggingLogDI(g_szDump);

    if (m_bWindowed)
    {
        if (m_bFullscreen)
        {
            sprintf(g_szDump, "\t\tFULLSCREEN and WINDOWED\n");
            OutputToDebuggingLogDI(g_szDump);
        }
        else
        {
            sprintf(g_szDump, "\t\tWINDOWED ONLY\n");
            OutputToDebuggingLogDI(g_szDump);
        }
    }
    else
    {
        if (m_bFullscreen)
        {
            sprintf(g_szDump, "\t\tFULLSCREEN ONLY\n");
            OutputToDebuggingLogDI(g_szDump);
        }
        else
        {
            assert(0);
        }
    }

    NiTMapIterator pkMapPos = m_kValidDepthStencils.GetFirstPos();

    while (pkMapPos)
    {
        D3DFORMAT eRenderFormat;
        NiTPointerList<unsigned int>* pkList;
        m_kValidDepthStencils.GetNext(pkMapPos, eRenderFormat, pkList);

        sprintf(g_szDump, "\t\tRENDER TARGET: %s\n", 
            NiDX8SystemDesc::GetD3D8FormatString(eRenderFormat));
        OutputToDebuggingLogDI(g_szDump);

        NiTListIterator kPos = pkList->GetHeadPos();
        while (kPos)
        {
            D3DFORMAT eDepthFormat = (D3DFORMAT)(pkList->GetNext(kPos));
            sprintf(g_szDump, "\t\t\tVALID DS: %s\n", 
                NiDX8SystemDesc::GetD3D8FormatString(eDepthFormat));
            OutputToDebuggingLogDI(g_szDump);
        }
    }
#endif  //#ifdef _DEBUG_DEVICE_INFO_
}
//---------------------------------------------------------------------------
void NiDX8DeviceDesc::Dump()
{
#ifdef _DEBUG_DEVICE_INFO_
    sprintf(g_szDump, "DEV DESC: kDevType %s\n",
        (m_kD3DDevType == D3DDEVTYPE_HAL) ? "HAL" : "REF");
    OutputToDebuggingLogDI(g_szDump);

    NiTListIterator kPos = m_kScreenFormats.GetHeadPos();
    while (kPos)
    {
        DisplayFormatInfo* pkFormatInfo = m_kScreenFormats.GetNext(kPos);
        if (pkFormatInfo)
            pkFormatInfo->Dump();
    }
#endif  //#ifdef _DEBUG_DEVICE_INFO_
}
//---------------------------------------------------------------------------
void NiDX8AdapterDesc::ModeDesc::Dump()
{
#ifdef _DEBUG_DEVICE_INFO_
    sprintf(g_szDump, "MODEDESC: %4dx%4d%4d - %s\n", m_uiWidth, m_uiHeight, 
        m_uiBPP, NiDX8SystemDesc::GetD3D8FormatString(m_d3dFormat));
    OutputToDebuggingLogDI(g_szDump);
#endif  //#ifdef _DEBUG_DEVICE_INFO_
}
//---------------------------------------------------------------------------
void NiDX8AdapterDesc::Dump()
{
#ifdef _DEBUG_DEVICE_INFO_
    sprintf(g_szDump, "ADPTDESC: Adapter %d\n", m_uiAdapter);
    OutputToDebuggingLogDI(g_szDump);

    sprintf(g_szDump, "          Modes %d\n", m_kModeList.GetSize());
    OutputToDebuggingLogDI(g_szDump);
    
    ModeDesc* pkMode;
    for (unsigned int i = 0; i < m_kModeList.GetSize(); i++)
    {
        pkMode = m_kModeList.GetAt(i);
        if (pkMode)
        {
            pkMode->Dump();
        }
    }

    m_pkHALDeviceDesc->Dump();
    m_pkREFDeviceDesc->Dump();
#endif  //#ifdef _DEBUG_DEVICE_INFO_
}
//---------------------------------------------------------------------------
void NiDX8SystemDesc::Dump()
{
#ifdef _DEBUG_DEVICE_INFO_
    NiDX8AdapterDesc* pkAdapter;
    for (unsigned int ui = 0; ui < m_uiAdapterCount; ui++)
    {
        pkAdapter = m_aAdapterList.GetAt(ui);
        pkAdapter->Dump();
        OutputToDebuggingLogDI("\n");
    }
#endif  //#ifdef _DEBUG_DEVICE_INFO_
}
//---------------------------------------------------------------------------
