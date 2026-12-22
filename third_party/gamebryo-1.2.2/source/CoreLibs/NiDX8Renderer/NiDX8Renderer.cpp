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
#include "NiDX8Renderer.h"
#include "NiDX8VBManager.h"
#include "NiDX8IBManager.h"
#include "NiDX8TextureManager.h"
#include "NiDX8LightManager.h"
#include "NiDX8PixelFormat.h"
#include "NiDX8PropertyData.h"
#include "NiDX8TextureData.h"
#include "NiDX8BltSourceData.h"
#include "NiDX8Direct3DTexture.h"
#include "NiDX8Direct3DTextureData.h"
#include "NiDX8SourceCubeMapData.h"
#include "NiDX8SourceTextureData.h"
#include "NiDX8RenderedCubeMapData.h"
#include "NiDX8RenderedTextureData.h"
#include "NiRendererExtraData.h"
#include "NiD3DGeometryGroupManager.h"
#include "NiDynamicGeometryGroup.h"
#include "NiUnsharedGeometryGroup.h"
#include "NiVBChip.h"
#include "NiVBBlock.h"
#include "NiD3DShaderInterface.h"
#include "NiD3DDefaultShader.h"
#include "NiD3DUtils.h"
#include "NiD3DController.h"

#include <NiAVObject.h>
#include <NiBound.h>
#include <NiPoint3.h>
#include <NiPoint2.h>
#include <NiPlane.h>
#include <NiCamera.h>
#include <NiFogProperty.h>
#include <NiGeometry.h>
#include <NiGeometryData.h>
#include <NiLight.h>
#include <NiLines.h>
#include <NiParticles.h>
#include <NiRenderedCubeMap.h>
#include <NiRenderedTexture.h>
#include <NiSourceCubeMap.h>
#include <NiScreenTexture.h>
#include <NiSkinInstance.h>
#include <NiSkinPartition.h>
#include <NiSystem.h>
#include <NiTexturingProperty.h>
#include <NiTriShape.h>
#include <NiTriShapeData.h>
#include <NiTriStrips.h>
#include <NiTriStripsData.h>
#include <NiVersion.h>

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED = 
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiDX8);
//---------------------------------------------------------------------------

NiImplementRTTI(NiDX8Renderer,NiRenderer);

HINSTANCE NiDX8Renderer::ms_hDXLib = NULL;
LPDIRECT3D8 NiDX8Renderer::ms_pkD3D8 = NULL;
NILPD3DCREATE NiDX8Renderer::ms_pfnD3DCreate8 = NULL;
bool NiDX8Renderer::ms_bUseWBuffer = false;
NiDX8Renderer::AddressSettings NiDX8Renderer::ms_akD3DAddressMapping[
    NiTexturingProperty::CLAMP_MAX_MODES];
NiDX8Renderer::FilterSettings NiDX8Renderer::ms_akD3DFilterMapping[
    NiTexturingProperty::FILTER_MAX_MODES];
unsigned int NiDX8Renderer::ms_uiProjectedTextureFlags = D3DTTFF_DISABLE;
unsigned char NiDX8Renderer::ms_aucD3DFormatSizes[
    NiDX8Renderer::D3DFORMATSIZECOUNT];

static NiDX8RendererSDM NiDX8RendererSDMObject;

const NiDX8SystemDesc* NiDX8Renderer::ms_pkSystemDesc = NULL;

#if (defined(_DEBUG) && defined(DEBUG_INTERFACE_POINTERS))
//  These are to do reference count checking during debug development
//  char buffer defined in NiDX8Renderer.cpp
char g_szIFDebugBuff[1024];
int g_iDeviceRefCount = 0;
LPDIRECT3DDEVICE8 g_pkD3DDevice = NULL;
#endif  //#if (defined(_DEBUG) && defined(DEBUG_INTERFACE_POINTERS))

//---------------------------------------------------------------------------
void NiDX8Renderer::InitToDefault()
{
    m_pkD3DDevice8 = NULL;
    memset(&m_kD3DCaps8, 0, sizeof(m_kD3DCaps8));
    m_kWndDevice = 0;
    strcpy(m_acDriverDesc, "");
    m_uiAdapter = D3DADAPTER_DEFAULT;
    m_eDevType = D3DDEVTYPE_HAL;
    m_kWndFocus = 0;
    m_uiBehaviorFlags = 0;
    m_eAdapterFormat = D3DFMT_UNKNOWN;
    m_bSWVertexCapable = false;
    m_bSWVertexSwitchable = false;

    m_uiHWBones = 0;
    m_uiMaxStreams = 0;
    m_uiMaxPixelShaderVersion = 0;
    m_uiMaxVertexShaderVersion = 0;
    m_bMipmapCubeMaps = false;

    m_uiResetCounter = 0;
    m_bDeviceLost = false;

    m_uiBackground = D3DCOLOR_XRGB(128, 128, 128);
    m_fZClear = 1.0;
    m_uiStencilClear = 0;
    m_uiRendFlags = 0;
    strcpy(m_acBehavior, "");

    m_kCamRight = NiPoint3::UNIT_X;
    m_kCamUp = NiPoint3::UNIT_Y;
    m_kModelCamRight = NiPoint3::UNIT_X;
    m_kModelCamUp = NiPoint3::UNIT_Y;

    m_fNearDepth = 0.1f;
    m_fDepthRange = 100.0f;

    m_kScreenPolyView._11 = 1.0f;
    m_kScreenPolyView._21 = 0.0f;
    m_kScreenPolyView._31 = 0.0f;
    m_kScreenPolyView._12 = 0.0f;
    m_kScreenPolyView._22 = 1.0f;
    m_kScreenPolyView._32 = 0.0f;
    m_kScreenPolyView._13 = 0.0f;
    m_kScreenPolyView._23 = 0.0f;
    m_kScreenPolyView._33 = 1.0f;
    m_kScreenPolyView._41 = 0.0f;
    m_kScreenPolyView._42 = 0.0f;
    m_kScreenPolyView._43 = 0.0f;
    m_kScreenPolyView._14 = 0.0f;
    m_kScreenPolyView._24 = 0.0f;
    m_kScreenPolyView._34 = 0.0f;
    m_kScreenPolyView._44 = 1.0f;

    m_kScreenGeomView._11 = 1.0f;
    m_kScreenGeomView._21 = 0.0f;
    m_kScreenGeomView._31 = 0.0f;
    m_kScreenGeomView._12 = 0.0f;
    m_kScreenGeomView._22 = 1.0f;
    m_kScreenGeomView._32 = 0.0f;
    m_kScreenGeomView._13 = 0.0f;
    m_kScreenGeomView._23 = 0.0f;
    m_kScreenGeomView._33 = 1.0f;
    m_kScreenGeomView._41 = 0.0f;
    m_kScreenGeomView._42 = 0.0f;
    m_kScreenGeomView._43 = 0.0f;
    m_kScreenGeomView._14 = 0.0f;
    m_kScreenGeomView._24 = 0.0f;
    m_kScreenGeomView._34 = 0.0f;
    m_kScreenGeomView._44 = 1.0f;

    m_kScreenPolyProj._11 = 2.0f;
    m_kScreenPolyProj._21 = 0.0f;
    m_kScreenPolyProj._31 = -1.0f;
    m_kScreenPolyProj._41 = 0.0f;
    m_kScreenPolyProj._12 = 0.0f;
    m_kScreenPolyProj._22 = 2.0f;
    m_kScreenPolyProj._32 = -1.0f;
    m_kScreenPolyProj._42 = 0.0f;
    m_kScreenPolyProj._13 = 0.0f;
    m_kScreenPolyProj._23 = 0.0f;
    m_kScreenPolyProj._33 = 1.0f;
    m_kScreenPolyProj._43 = 0.0f;
    m_kScreenPolyProj._14 = 0.0f;
    m_kScreenPolyProj._24 = 0.0f;
    m_kScreenPolyProj._34 = 1.0f;
    m_kScreenPolyProj._44 = 0.0f;

    memset(&m_kD3DIdentity, 0, sizeof(D3DMATRIX));
    m_kD3DIdentity._11 = m_kD3DIdentity._22 
        = m_kD3DIdentity._33 = m_kD3DIdentity._44 = 1.0f;

    m_pkBatchHead = 0;
    m_pkBatchTail = 0;

    memset(&m_kD3dPort, 0, sizeof(D3DVIEWPORT8));
    m_kD3dPort.X = 0;
    m_kD3dPort.Y = 0;
    m_kD3dPort.Width = 1; // placeholder
    m_kD3dPort.Height = 1; // placeholder
    m_kD3dPort.MinZ = 0.0f;     
    m_kD3dPort.MaxZ = 1.0f;

    m_bSceneOpen = false;

    unsigned int i, j;
    for (j = 0; j < TEXUSE_NUM; j++)
    {
        for (i = 0; i < TEX_NUM; i++)
            m_aapkTextureFormats[j][i] = NULL;

        m_apkDefaultTextureFormat[j] = NULL;
        m_aspDefaultTextureData[j] = 0;
    }
    
    m_eReplacementDataFormat = TEX_DEFAULT;

    for (i = 0; i < TEX_NUM; i++)
        m_aeTextureDepthStencil[i] = DSFMT_UNKNOWN;

    m_pkCurrRenderTarget = NULL;
    m_pkCurrOnscreenRenderTarget = NULL;

    m_pkVBManager = NULL;
    m_pkIBManager = NULL;
    m_pkTextureManager = NULL;
    m_pkRenderState = NULL;
    m_pkLightManager = NULL;

    m_pkGeometryGroupManager = NULL;
    m_pkDefaultGroup = NULL;
    m_pkDynamicGroup = NULL;

    m_pkScreenTextureVerts = NULL;
    m_pkScreenTextureColors = NULL;
    m_pkScreenTextureTexCoords = NULL;
    m_pusScreenTextureIndices = NULL;
    m_usNumScreenTextureVerts = 0;
    m_uiNumScreenTextureIndices = 0;

    m_spDefaultShader = 0;

    m_kD3dMat._14 = 0.0f;
    m_kD3dMat._24 = 0.0f;
    m_kD3dMat._34 = 0.0f;
    m_kD3dMat._44 = 1.0f;

    memset(ms_aucD3DFormatSizes, 0, sizeof(ms_aucD3DFormatSizes));
    ms_aucD3DFormatSizes[D3DFMT_R8G8B8] = 24;
    ms_aucD3DFormatSizes[D3DFMT_A8R8G8B8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_X8R8G8B8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_R5G6B5] = 16;
    ms_aucD3DFormatSizes[D3DFMT_X1R5G5B5] = 16;
    ms_aucD3DFormatSizes[D3DFMT_A1R5G5B5] = 16;
    ms_aucD3DFormatSizes[D3DFMT_A4R4G4B4] = 16;
    ms_aucD3DFormatSizes[D3DFMT_R3G3B2] = 8;
    ms_aucD3DFormatSizes[D3DFMT_A8] = 8;
    ms_aucD3DFormatSizes[D3DFMT_A8R3G3B2] = 16;
    ms_aucD3DFormatSizes[D3DFMT_X4R4G4B4] = 16;
    ms_aucD3DFormatSizes[D3DFMT_A2B10G10R10] = 32;
    ms_aucD3DFormatSizes[D3DFMT_G16R16] = 32;
    ms_aucD3DFormatSizes[D3DFMT_A8P8] = 16;
    ms_aucD3DFormatSizes[D3DFMT_P8] = 8;
    ms_aucD3DFormatSizes[D3DFMT_L8] = 8;
    ms_aucD3DFormatSizes[D3DFMT_A8L8] = 16;
    ms_aucD3DFormatSizes[D3DFMT_A4L4] = 8;
    ms_aucD3DFormatSizes[D3DFMT_V8U8] = 16;
    ms_aucD3DFormatSizes[D3DFMT_L6V5U5] = 16;
    ms_aucD3DFormatSizes[D3DFMT_X8L8V8U8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_Q8W8V8U8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_V16U16] = 32;
    ms_aucD3DFormatSizes[D3DFMT_W11V11U10] = 32;
    ms_aucD3DFormatSizes[D3DFMT_A2W10V10U10] = 32;
    ms_aucD3DFormatSizes[D3DFMT_D16_LOCKABLE] = 16;
    ms_aucD3DFormatSizes[D3DFMT_D32] = 32;
    ms_aucD3DFormatSizes[D3DFMT_D15S1] = 16;
    ms_aucD3DFormatSizes[D3DFMT_D24S8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_D16] = 16;
    ms_aucD3DFormatSizes[D3DFMT_D24X8] = 32;
    ms_aucD3DFormatSizes[D3DFMT_D24X4S4] = 32;

}
//---------------------------------------------------------------------------
bool NiDX8Renderer::IsD3D8Create()
{
    if (ms_pfnD3DCreate8)
        return true;

#if defined(_DEBUG)
    ms_hDXLib = LoadLibrary("D3D8D.DLL");
    if (ms_hDXLib == NULL)
        ms_hDXLib = LoadLibrary("D3D8.DLL");
#else //#if defined(_DEBUG)
    ms_hDXLib = LoadLibrary("D3D8.DLL");
#endif //#if defined(_DEBUG)

    if (ms_hDXLib)
    {
        // Find the D3D Create function, and call it
        // This function is statically linked into DX8 and above, but
        // not on NT4.0.  So, we need to query it
        ms_pfnD3DCreate8 = (NILPD3DCREATE)
            GetProcAddress(ms_hDXLib, "Direct3DCreate8");

        if (ms_pfnD3DCreate8)
            return true;
    }

    return false;
}
//---------------------------------------------------------------------------
int NiDX8Renderer::CreateDirect3D8()
{
    int iRet = 0;

    if (ms_pkD3D8 == 0)
    {
        if (IsD3D8Create())
        {
            ms_pkD3D8 = (*ms_pfnD3DCreate8)(D3D_SDK_VERSION);
            if (ms_pkD3D8 == 0)
            {
                Message("Create D3D8 instance...FAILED\n");
                iRet = -1;
            }
            else
            {
                Message("Create D3D8 instance...SUCCESSFUL\n");
            }
        }
        else
        {
            Message("Create D3D8 instance...FAILED\n");
            iRet = -1;
        }
    }

    return iRet;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::_SDMShutdown()
{
    if (ms_pkD3D8)
    {
        D3D_POINTER_RELEASE(ms_pkD3D8);
        ms_pkD3D8 = 0;
    }

    delete ms_pkSystemDesc;
    ms_pkSystemDesc = NULL;

    if (ms_hDXLib)
        FreeLibrary(ms_hDXLib);
    ms_pfnD3DCreate8 = 0;
}
//---------------------------------------------------------------------------
NiDX8Renderer::NiDX8Renderer()
{
    InitToDefault();
}
//---------------------------------------------------------------------------
NiDX8Renderer::~NiDX8Renderer()
{
    if (m_pkD3DDevice8)
    {
        //  Set ALL stage texture to 0
        unsigned int ui;
        if (m_pkRenderState)
        {
            for (ui = 0; ui < NiD3DPass::ms_uiMaxTextureBlendStages; ui++)
            {
                m_pkRenderState->SetTexture(ui,0);
            }
        }

        // Set ALL streams to 0
        for (ui = 0; ui < m_uiMaxStreams; ui++)
        {
            m_pkD3DDevice8->SetStreamSource(ui, 0, 0);
        }
        m_pkD3DDevice8->SetIndices(0, 0);
    }

    for (unsigned int j = 0; j < TEXUSE_NUM; j++)
    {
        for (unsigned int i = 0; i < TEX_NUM; i++)
            delete m_aapkTextureFormats[j][i];

        m_aspDefaultTextureData[j] = 0;
    }

    EmptyBatch();
    BatchedObject::Purge();
    
    NiTMapIterator kIter = m_kPrePackObjects.GetFirstPos();
    while (kIter)
    {
        NiVBBlock* pkBlock;
        PrePackObject* pkObject;
        m_kPrePackObjects.GetNext(kIter, pkBlock, pkObject);
        while (pkObject)
        {
            PrePackObject* pkNext = pkObject->m_pkNext;
            delete pkObject;
            pkObject = pkNext;
        }
    }

    // Purge the D3DShaders
    PurgeAllD3DShaders();
    // Shut down the shader system
    NiD3DShaderInterface::ShutdownShaderSystem();

    m_kRenderedTextures.RemoveAll();
    m_kRenderedCubeMaps.RemoveAll();
    
    NiDX8TextureData::ClearTextureData(this);
    NiDX8BltSourceData::ClearBltData(this);

    // loop for each onscreen buffer
    NiTMapIterator pkIter = m_kOnscreenRenderTargets.GetFirstPos();
    while (pkIter)
    {
        NiWindowRef kHWND;
        NiDX8OnscreenRenderTarget* pkTarget;

        m_kOnscreenRenderTargets.GetNext(pkIter, kHWND, pkTarget);

        delete pkTarget;
    }

    m_kOnscreenRenderTargets.RemoveAll();

    // Explicitly delete this so the Screen Texture CTD is released before
    // the Direct3DDevice8 is released.
    m_spScreenTexturePropertyState = 0;

    if (m_pkVBManager)
    {
        delete m_pkVBManager;
        m_pkVBManager = NULL;
    }
    if (m_pkIBManager)
    {
        delete m_pkIBManager;
        m_pkIBManager = NULL;
    }

    if (m_pkGeometryGroupManager)
    {
        m_pkGeometryGroupManager->DestroyGroup(m_pkDefaultGroup);
        m_pkGeometryGroupManager->DestroyGroup(m_pkDynamicGroup);
        delete m_pkGeometryGroupManager;
    }

    if (m_pkRenderState)
    {
        delete m_pkRenderState;
        m_pkRenderState = NULL;
    }

    if (m_pkTextureManager)
    {
        delete m_pkTextureManager;
        m_pkTextureManager = NULL;
    }

    if (m_pkLightManager)
    {
        delete m_pkLightManager;
        m_pkLightManager = NULL;
    }

    if (m_pkD3DDevice8)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice8);
        m_pkD3DDevice8 = 0;
    }

    delete[] m_pkScreenTextureVerts;
    delete[] m_pkScreenTextureColors;
    delete[] m_pkScreenTextureTexCoords;
    delete[] m_pusScreenTextureIndices;

    RemoveAllResetNotificationFuncs();
    RemoveAllLostDeviceNotificationFuncs();
}
//---------------------------------------------------------------------------
NiDX8Renderer* NiDX8Renderer::Create(unsigned int uiWidth, 
    unsigned int uiHeight, FlagType eFlags, NiWindowRef kWndDevice, 
    NiWindowRef kWndFocus, unsigned int uiAdapter, DeviceDesc eDesc, 
    FrameBufferFormat eFBFormat, DepthStencilFormat eDSFormat, 
    PresentationInterval ePresentationInterval, SwapEffect eSwapEffect, 
    unsigned int uiFBMode, unsigned int uiBackBufferCount, 
    unsigned int uiRefreshRate)
{
    if (CreateDirect3D8() == -1)
    {
        SetLastErrorString("Creation failed: Could not initialize DirectX8");
        Error("NiDX8Renderer::Create> Invalid device ID specified "
            "- FAILING\n");
        return NULL;
    }

    NiDX8Renderer* pkR = new NiDX8Renderer;
    assert(pkR);

    bool bSuccess = pkR->Initialize(uiWidth, uiHeight, eFlags, kWndDevice, 
        kWndFocus, uiAdapter, eDesc, eFBFormat, eDSFormat, 
        ePresentationInterval, eSwapEffect, uiFBMode, uiBackBufferCount, 
        uiRefreshRate);

    if (bSuccess == false)
    {
        delete pkR;
        pkR = NULL;
    }

    return pkR;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::Initialize(unsigned int uiWidth, unsigned int uiHeight, 
    FlagType eFlags, NiWindowRef kWndDevice, NiWindowRef kWndFocus, 
    unsigned int uiAdapter, DeviceDesc eDesc, FrameBufferFormat eFBFormat, 
    DepthStencilFormat eDSFormat, PresentationInterval ePresentationInterval, 
    SwapEffect eSwapEffect, unsigned int uiFBMode, 
    unsigned int uiBackBufferCount, unsigned int uiRefreshRate)
{
    m_uiCreationWidth = uiWidth;
    m_uiCreationHeight = uiHeight;
    m_eCreationFlags = eFlags;
    m_kCreationWndDevice = kWndDevice;
    m_kCreationWndFocus = kWndFocus;
    m_uiCreationAdapter = uiAdapter;
    m_eCreationDesc = eDesc;
    m_eCreationFBFormat = eFBFormat;
    m_eCreationDSFormat = eDSFormat;
    m_eCreationPresentationInterval = ePresentationInterval;
    m_eCreationSwapEffect = eSwapEffect;
    m_uiCreationFBMode = uiFBMode;
    m_uiCreationBackBufferCount = uiBackBufferCount;
    m_uiCreationRefreshRate = uiRefreshRate;

    const NiDX8SystemDesc* pkSystemDesc = GetSystemDesc();
    assert (pkSystemDesc);

    //  Adapter
    m_uiAdapter = uiAdapter;

    m_kWndDevice = kWndDevice;
    m_kWndFocus = kWndFocus;

    if (!ExpandDeviceType(eDesc, m_eDevType, m_uiBehaviorFlags))
    {
        SetLastErrorString("Creation failed: Invalid 3D device type");
        Error("NiDX8Renderer::Initialize> Invalid device ID specified - "
            "FAILING\n");

        return false;
    }

    if (eFlags & USE_FPU_PRESERVE)
        m_uiBehaviorFlags |= D3DCREATE_FPU_PRESERVE;

    if (eFlags & USE_MULTITHREADED)
        m_uiBehaviorFlags |= D3DCREATE_MULTITHREADED;

    m_pkAdapterDesc = ms_pkSystemDesc->GetAdapter(m_uiAdapter);

    if (!m_pkAdapterDesc)
    {
        SetLastErrorString("Creation failed: Invalid Adapter");
        Error("NiDX8Renderer::Initialize> Invalid Adapter specified - "
            "FAILING\n");

        return false;
    }

    m_pkDeviceDesc = m_pkAdapterDesc->GetDevice(m_eDevType);

    if (!m_pkDeviceDesc)
    {
        SetLastErrorString("Creation failed: Invalid 3D device type");
        Error("NiDX8Renderer::Initialize> Invalid device ID specified - "
            "FAILING\n");

        return false;
    }

    HRESULT eD3dRet;

    D3DPRESENT_PARAMETERS kD3DPresentParams;
    memset(&kD3DPresentParams, 0, sizeof(kD3DPresentParams));

    while (1)
    {
        Message("NiDX8Renderer::Initialize> Attempting to create "
            "rendering device\n");

        if (!ms_pkSystemDesc->GetAdapter(m_uiAdapter)->GetDevice(m_eDevType))
        {
            SetLastErrorString("Creation failed: Requested device not valid");
            Warning("NiDX8Renderer::Initialize> No device of specified "
                "type \n");
        }
        else
        {
            if (InitializePresentParams(m_kWndDevice, uiWidth, uiHeight, 
                eFlags, uiFBMode, eFBFormat, eDSFormat, uiBackBufferCount, 
                eSwapEffect, uiRefreshRate, ePresentationInterval, 
                kD3DPresentParams))
            {
                // Cache the backbuffer count (Validate may change it)
                uiBackBufferCount = kD3DPresentParams.BackBufferCount;

                //  Create the device
                eD3dRet = ms_pkD3D8->CreateDevice(m_uiAdapter, m_eDevType, 
                    m_kWndFocus, m_uiBehaviorFlags, &kD3DPresentParams, 
                    &m_pkD3DDevice8);
                
                if (SUCCEEDED(eD3dRet))
                    break;

                // If the call failed and D3D changed the backbuffer count 
                // for us in the creation call, then we should try again with
                // the new (valid) backbuffer count
                if (uiBackBufferCount != kD3DPresentParams.BackBufferCount)
                {
                    Warning("NiDX8Renderer::Initialize> Specified number of "
                        "backbuffers was invalid - trying fewer "
                        "backbuffers\n");

                    eD3dRet = ms_pkD3D8->CreateDevice(m_uiAdapter, m_eDevType, 
                        m_kWndFocus, m_uiBehaviorFlags, &kD3DPresentParams, 
                        &m_pkD3DDevice8);

                    if (SUCCEEDED(eD3dRet))
                        break;
                }
            }
        }

        if (eDesc == DEVDESC_REF)
        {
            SetLastErrorString("Creation failed: Could not create reference "
                "device");
            Error("NiDX8Renderer::Initialize> Could not create requested "
                "reference device - FAILING\n");

            return false;
        }

        // Try the next "lower" device type
        // this is safe, as the ExpandDeviceType call above will catch
        // bogus values and simply exit
        DeviceDesc ePrevDevice = eDesc;

        eDesc = (DeviceDesc)(((unsigned int)eDesc) + 1);
        
        // We do _not_ fall back to the reference device automatically -
        // an app must request it specifically
        if (eDesc == DEVDESC_REF)
        {
            // do not change error string - earlier functions set better
            // error messages
            Error("NiDX8Renderer::Initialize> Could not create hardware "
                "device of any type - FAILING\n");

            return false;
        }

        Warning("NiDX8Renderer::Initialize> Could not create device of "
            "desired type - trying next-lower device type\n");

        if (!ExpandDeviceType(eDesc, m_eDevType, m_uiBehaviorFlags))
        {
            SetLastErrorString("Creation failed: Invalid 3D device type");
            Error("NiDX8Renderer::Initialize> Invalid device ID specified - "
                "FAILING\n");

            return false;
        }
    }

    if (!m_pkD3DDevice8)
    {
        SetLastErrorString("Creation failed: Could not create hardware "
            "device");
        Error("NiDX8Renderer::Initialize> Could not create device of any "
            "type - FAILING\n");

        return false;
    }

#if (defined(_DEBUG) && defined(DEBUG_INTERFACE_POINTERS))
    g_pkD3DDevice = m_pkD3DDevice8;
#endif  //#if (defined(_DEBUG) && defined(DEBUG_INTERFACE_POINTERS))

    if (!InitializeDeviceCaps(kD3DPresentParams))
    {
        // do not set error string - InitializeDeviceCaps will set it
        return false;
    }

    // Store info about software vertex processing
    m_bSWVertexCapable = 
        ((m_uiBehaviorFlags & D3DCREATE_HARDWARE_VERTEXPROCESSING) == 0);
    m_bSWVertexSwitchable = 
        ((m_uiBehaviorFlags & D3DCREATE_MIXED_VERTEXPROCESSING) != 0);

    // Add info to the current onscreen render target
    m_pkCurrOnscreenRenderTarget = NiDX8ImplicitRenderTarget::Create(
        m_pkD3DDevice8, kD3DPresentParams);
    m_kOnscreenRenderTargets.SetAt(kWndDevice, m_pkCurrOnscreenRenderTarget);

    m_eAdapterFormat = GetCompatibleAdapterFormat(GetNiFBFormat(
        m_pkCurrOnscreenRenderTarget->GetPixelFormat().GetD3DFormat()));

    //  Make it the current target
    m_pkCurrRenderTarget = m_pkCurrOnscreenRenderTarget;

    if (!InitializeTextureDefaults())
    {
        // do not set error string - InitializeTextureDefaults will set it
        Error("NiDX8Renderer::Initialize> Could not initialize texture "
            "defaults - FAILING\n");

        return false;
    }

    // Create render state manager
    m_pkRenderState = NiDX8RenderState::Create(this, m_kD3DCaps8, true, true, 
        ms_bUseWBuffer, (m_uiRendFlags & CAPS_STENCIL) ? true : false);

    // Initialize the shader system
    NiD3DShaderInterface::InitializeShaderSystem(this);

    m_spDefaultShader = new NiD3DDefaultShader();
    assert(m_spDefaultShader != NULL);
    m_spDefaultShader->Initialize(this);

    //  Create the vertex buffer manager
    m_pkVBManager = new NiDX8VertexBufferManager(m_pkD3DDevice8);
    assert(m_pkVBManager);

    //  Create the index buffer manager
    m_pkIBManager = new NiDX8IndexBufferManager(m_pkD3DDevice8);
    assert(m_pkIBManager);

    //  Create the texture manager
    m_pkTextureManager = new NiDX8TextureManager(this);
    assert(m_pkTextureManager);

    ms_bUseWBuffer = Is16BitDepthFormat(GetNiDSFormat(
        m_pkCurrOnscreenRenderTarget->GetPresentParams().
        AutoDepthStencilFormat));

    // Create NiGeometryGroupManager
    m_pkGeometryGroupManager = NiD3DGeometryGroupManager::Create(
        m_pkD3DDevice8, m_pkVBManager);
    m_pkGeometryGroupManager->SetHWSkinning(
        (GetFlags() & CAPS_HARDWARESKINNING) != 0);

    // Create default groups
    m_pkDefaultGroup = (NiUnsharedGeometryGroup*)m_pkGeometryGroupManager->
        CreateGroup(NiGeometryGroupManager::UNSHARED, 0);
    m_pkDynamicGroup = (NiDynamicGeometryGroup*)m_pkGeometryGroupManager->
        CreateGroup(NiGeometryGroupManager::DYNAMIC, 0);

    // Lights initialization
    m_pkLightManager = new NiDX8LightManager(m_pkRenderState, m_pkD3DDevice8);

    if (m_pkCurrOnscreenRenderTarget->GetPresentParams().
        MultiSampleType != D3DMULTISAMPLE_NONE)
    {
        m_pkRenderState->SetAntiAlias(true);
    }

    // Camera initialization
    NiFrustum kFrust;
    kFrust.m_fLeft = kFrust.m_fBottom = -1.0f;
    kFrust.m_fRight = kFrust.m_fTop = 1.0f;
    kFrust.m_fNear = 0.1f;
    kFrust.m_fFar = 1.0f;
    SetCameraData(NiPoint3::ZERO, NiPoint3::UNIT_X, 
        NiPoint3::UNIT_Y, NiPoint3::UNIT_Z, kFrust, 
        NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::Recreate()
{
    // Release non-managed resources
    m_pkLightManager->ReleaseLights();

    m_pkIBManager->DestroyDefaultBuffers();
    m_pkVBManager->DestroyDefaultBuffers();

    NiTMapIterator pkIter = m_kOnscreenRenderTargets.GetFirstPos();
    while (pkIter)
    {
        NiWindowRef kHWND;
        NiDX8OnscreenRenderTarget* pkTarget;

        m_kOnscreenRenderTargets.GetNext(pkIter, kHWND, pkTarget);

        pkTarget->Shutdown();
    }

    NiTMapIterator kPos = m_kRenderedTextures.GetFirstPos();
    while (kPos)
    {
        NiRenderedTexture* pkRenderedTex;
        NiDX8RenderedTextureData* pkTexData;
        m_kRenderedTextures.GetNext(kPos, pkRenderedTex, pkTexData);

        pkRenderedTex->SetRendererData(NULL);
        delete pkTexData;

        m_kRenderedTextures.SetAt(pkRenderedTex, 0);
    }

    kPos = m_kRenderedCubeMaps.GetFirstPos();
    while (kPos)
    {
        NiRenderedCubeMap* pkRenderedCubeMap;
        NiDX8RenderedCubeMapData* pkCubeMapData;
        m_kRenderedCubeMaps.GetNext(kPos, pkRenderedCubeMap, pkCubeMapData);
        
        pkRenderedCubeMap->SetRendererData(NULL);
        delete pkCubeMapData;

        m_kRenderedCubeMaps.SetAt(pkRenderedCubeMap, 0);
    }

    NiTListIterator kShaderPos = m_kD3DShaders.GetHeadPos();
    while (kShaderPos)
    {
        NiD3DShaderInterface* pkD3DShader = 
            m_kD3DShaders.GetNext(kShaderPos);
        pkD3DShader->HandleLostDevice();
    }

    m_pkDynamicGroup->Purge();

    // Notify any application-set functions about device reset
    unsigned int uiFuncCount = m_kResetNotifyFuncs.GetSize();
    unsigned int i = 0;
    for (; i < uiFuncCount; i++)
    {
        RESETNOTIFYFUNC pfnFunc = m_kResetNotifyFuncs.GetAt(i);
        void* pvData = m_kResetNotifyFuncData.GetAt(i);
        if (pfnFunc)
        {
            bool bResult = (*pfnFunc)(true, pvData);

            if (bResult == false)
            {
                Error("NiDX8Renderer::Recreate> Reset notification function "
                    "failed before device reset - FAILING\n");
                return false;
            }
        }
    }

    HRESULT eD3dRet = m_pkD3DDevice8->Reset((D3DPRESENT_PARAMETERS*)
        &m_pkCurrOnscreenRenderTarget->GetPresentParams());
    
    if (FAILED(eD3dRet))
        return false;

    m_uiResetCounter++;

    // Re-create NiDX8Renderer settings

    // Recreate all of the onscreen buffers - be careful when dealing with
    // the current onscreen buffer, as it will already have been created
    // again when the device
    pkIter = m_kOnscreenRenderTargets.GetFirstPos();
    while (pkIter)
    {
        NiWindowRef kHWND;
        NiDX8OnscreenRenderTarget* pkTarget;

        m_kOnscreenRenderTargets.GetNext(pkIter, kHWND, pkTarget);

        // This call may fail if the window is iconified, etc
        pkTarget->Recreate(m_pkD3DDevice8);
    }

    //  Make the current onscreen target the current target
    m_pkCurrRenderTarget = m_pkCurrOnscreenRenderTarget;

    if (!InitializeTextureDefaults())
    {
        // do not set error string - InitializeTextureDefaults will set it
        Error("NiDX8Renderer::Recreate> Could not initialize texture defaults "
            "- FAILING\n");
        return false;
    }

    kPos = m_kRenderedTextures.GetFirstPos();
    while (kPos)
    {
        NiRenderedTexture* pkRenderedTex;
        NiDX8RenderedTextureData* pkTexData;
        m_kRenderedTextures.GetNext(kPos, pkRenderedTex, pkTexData);

        CreateRenderedTextureRendererData(pkRenderedTex);
    }

    kPos = m_kRenderedCubeMaps.GetFirstPos();
    while (kPos)
    {
        NiRenderedCubeMap* pkRenderedCubeMap;
        NiDX8RenderedCubeMapData* pkCubeMapData;
        m_kRenderedCubeMaps.GetNext(kPos, pkRenderedCubeMap, pkCubeMapData);

        CreateRenderedCubeMapRendererData(pkRenderedCubeMap);
    }

    kShaderPos = m_kD3DShaders.GetHeadPos();
    while (kShaderPos)
    {
        NiD3DShaderInterface* pkD3DShader = 
            m_kD3DShaders.GetNext(kShaderPos);
        pkD3DShader->HandleResetDevice();
    }

    m_pkRenderState->InitRenderModes();
    m_pkLightManager->InitRenderModes();

    // Notify any application-set functions about device reset
    for (i = 0; i < uiFuncCount; i++)
    {
        RESETNOTIFYFUNC pfnFunc = m_kResetNotifyFuncs.GetAt(i);
        void* pvData = m_kResetNotifyFuncData.GetAt(i);
        if (pfnFunc)
        {
            bool bResult = (*pfnFunc)(false, pvData);

            if (bResult == false)
            {
                Error("NiDX8Renderer::Recreate> Reset notification function "
                    "failed after device reset - FAILING\n");
                return false;
            }
        }
    }

    return true;
}
//---------------------------------------------------------------------------
NiDX8Renderer::RecreateStatus NiDX8Renderer::Recreate(unsigned int uiWidth, 
    unsigned int uiHeight, FlagType eFlags, NiWindowRef kWndDevice, 
    FrameBufferFormat eFBFormat, DepthStencilFormat eDSFormat, 
    PresentationInterval ePresentationInterval, SwapEffect eSwapEffect, 
    unsigned int uiFBMode, unsigned int uiBackBufferCount, 
    unsigned int uiRefreshRate)
{
    D3DPRESENT_PARAMETERS& kPrimaryPresent = 
        m_pkCurrOnscreenRenderTarget->GetPresentParams();
    D3DPRESENT_PARAMETERS kTempBackup;
    memcpy(&kTempBackup, &kPrimaryPresent, sizeof(kTempBackup));

    // Get present parameters
    if (!InitializePresentParams(kWndDevice, uiWidth, uiHeight, eFlags, 
        uiFBMode, eFBFormat, eDSFormat, uiBackBufferCount, eSwapEffect, 
        uiRefreshRate, ePresentationInterval, kPrimaryPresent))
    {
        memcpy(&kPrimaryPresent, &kTempBackup, sizeof(kTempBackup));
        return RECREATESTATUS_FAILED;
    }

    if (kWndDevice)
    {
        kPrimaryPresent.hDeviceWindow = kWndDevice;
    }

    if (!Recreate())
    {
        Warning("NiDX8Renderer::Recreate> Could not reset device to "
            "desired parameters - trying to recover original values\n");
        memcpy(&kPrimaryPresent, &kTempBackup, sizeof(kTempBackup));
        if (!Recreate())
        {
            Error("NiDX8Renderer::Recreate> Could not recover original "
                "presentation parameters\n");

            return RECREATESTATUS_FAILED;
        }
        else
        {
            return RECREATESTATUS_RESTORED;
        }
    }

    return RECREATESTATUS_OK;
}
//---------------------------------------------------------------------------
NiDX8Renderer::RecreateStatus NiDX8Renderer::Recreate(unsigned int uiWidth, 
    unsigned int uiHeight)
{
    D3DPRESENT_PARAMETERS& kPrimaryPresent = 
        m_pkCurrOnscreenRenderTarget->GetPresentParams();
    D3DPRESENT_PARAMETERS kTempBackup;
    memcpy(&kTempBackup, &kPrimaryPresent, sizeof(kTempBackup));

    // Change just width and height
    kPrimaryPresent.BackBufferWidth = uiWidth;
    kPrimaryPresent.BackBufferHeight = uiHeight;

    if (!Recreate())
    {
        Warning("NiDX8Renderer::Recreate> Could not reset device to "
            "desired parameters - trying to recover original values\n");
        memcpy(&kPrimaryPresent, &kTempBackup, sizeof(kTempBackup));
        if (!Recreate())
        {
            Error("NiDX8Renderer::Recreate> Could not recover original "
                "presentation parameters\n");

            return RECREATESTATUS_FAILED;
        }
        else
        {
            return RECREATESTATUS_RESTORED;
        }
    }

    return RECREATESTATUS_OK;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::GetCreationParameters(unsigned int& uiWidth, 
    unsigned int& uiHeight, FlagType& eFlags, NiWindowRef& kWndDevice, 
    NiWindowRef& kWndFocus, unsigned int& uiAdapter, DeviceDesc& eDesc, 
    FrameBufferFormat& eFBFormat, DepthStencilFormat& eDSFormat, 
    PresentationInterval& ePresentationInterval, SwapEffect& eSwapEffect,
    unsigned int& uiFBMode, unsigned int& uiBackBufferCount, 
    unsigned int& uiRefreshRate) const
{
    uiWidth = m_uiCreationWidth;
    uiHeight = m_uiCreationHeight;
    eFlags = m_eCreationFlags;
    kWndDevice = m_kCreationWndDevice;
    kWndFocus = m_kCreationWndFocus;
    uiAdapter = m_uiCreationAdapter;
    eDesc = m_eCreationDesc;
    eFBFormat = m_eCreationFBFormat;
    eDSFormat = m_eCreationDSFormat;
    ePresentationInterval = m_eCreationPresentationInterval;
    eSwapEffect = m_eCreationSwapEffect;
    uiFBMode = m_uiCreationFBMode;
    uiBackBufferCount = m_uiCreationBackBufferCount;
    uiRefreshRate = m_uiCreationRefreshRate;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateWindowedFramebuffer(FlagType eFlags,
    NiWindowRef kWndDevice, FrameBufferFormat eFBFormat, 
    DepthStencilFormat eDSFormat, PresentationInterval ePresentationInterval,
    SwapEffect eSwapEffect, unsigned int uiFBMode, 
    unsigned int uiBackBufferCount, unsigned int uiRefreshRate)
{
    // Does the framebuffer already exist?
    if (!kWndDevice)
    {
        return true;
    }
    else
    {
        NiDX8OnscreenRenderTarget* pkTarget;

        // Does the framebuffer exist?
        if (m_kOnscreenRenderTargets.GetAt(kWndDevice, pkTarget))
        {
            return true;
        }
    }

    D3DPRESENT_PARAMETERS kD3DPresentParams;

    if (!InitializePresentParams(kWndDevice, 0, 0, eFlags, 
        uiFBMode, eFBFormat, eDSFormat, uiBackBufferCount, 
        eSwapEffect, uiRefreshRate, ePresentationInterval,
        kD3DPresentParams))
    {
        return false;
    }

    NiDX8SwapChainRenderTarget* pkNewTarget = 
        NiDX8SwapChainRenderTarget::Create(m_pkD3DDevice8, 
        kD3DPresentParams);

    if (pkNewTarget)
        m_kOnscreenRenderTargets.SetAt(kWndDevice, pkNewTarget);
    else
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::DestroyWindowedFramebuffer(NiWindowRef kWndDevice)
{
    // Does the framebuffer exist?
    if (!kWndDevice)
    {
        return;
    }
    else
    {
        NiDX8OnscreenRenderTarget* pkTarget;

        // Does the framebuffer exist?
        if (!m_kOnscreenRenderTargets.GetAt(kWndDevice, pkTarget))
        {
            return;
        }

        // can only delete non-primary buffers that are not current targets
        if (pkTarget != m_pkCurrOnscreenRenderTarget)
        {
            delete pkTarget;

            m_kOnscreenRenderTargets.RemoveAt(kWndDevice);
        }
        else
        {
            Error("NiDX8Renderer::DestroyWindowedFramebuffer - destroying "
                "swap chain that is a current render target\n");
        }
    }
}
//---------------------------------------------------------------------------
NiDX8Renderer::FramebufferStatus NiDX8Renderer::UseWindowedFramebuffer(
    NiWindowRef kWndDevice)
{
    // Does the framebuffer exist?
    NiDX8OnscreenRenderTarget* pkTarget;
    if (!m_kOnscreenRenderTargets.GetAt(kWndDevice, pkTarget))
    {
        return FBSTATUS_NOT_FOUND;
    }

    if (pkTarget->SetRenderTarget(m_pkD3DDevice8))
    {
        m_pkCurrRenderTarget = pkTarget;
        m_pkCurrOnscreenRenderTarget = pkTarget;
        return FBSTATUS_OK;
    }
    else
    {
        return FBSTATUS_NEEDS_RESET;
    }
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::InitializePresentParams(NiWindowRef kWndDevice,
    unsigned int uiWidth, unsigned int uiHeight, FlagType eFlags, 
    unsigned int uiFBMode, FrameBufferFormat eFBFormat, 
    DepthStencilFormat eDSFormat, unsigned int uiBackBufferCount, 
    SwapEffect eSwapEffect, unsigned int uiRefreshRate, 
    PresentationInterval ePresentationInterval, 
    D3DPRESENT_PARAMETERS& kD3DPresentParams) const
{
    // Assumes that the following members are valid at call time:
    // m_pkDeviceInfo
    // m_uiAdapter, m_eDevType
    // m_kWndDevice

    bool bWindowed = (eFlags & USE_FULLSCREEN) ? false : true;

    const D3DCAPS8& kD3dCaps8 = m_pkDeviceDesc->GetCaps();

    unsigned int uiBitDepth = 32;
    if (eFlags & USE_16BITBUFFERS)
        uiBitDepth = 16;

    // If eFBFormat is UNKNOWN, then the renderer must come up with the best
    // format, based on supported formats in the hardware
    if (eFBFormat == FBFMT_UNKNOWN)
    {
        eFBFormat = m_pkDeviceDesc->GetNearestFrameBufferFormat(bWindowed, 
            uiBitDepth);
    }

    if (eFBFormat == FBFMT_UNKNOWN)
    {
        SetLastErrorString("Creation failed: Could not find desired "
            "framebuffer format");
        NiDX8Renderer::Warning("NiDX8Renderer::Initialize> No matching "
            "framebuffer format available\n");

        return false;
    }

    D3DFORMAT eD3DFBFormat = GetD3DFormat(eFBFormat);
    D3DFORMAT eAdapterFormat = GetCompatibleAdapterFormat(eFBFormat);

    // If eDSFormat is UNKNOWN, then the renderer must come up with the best
    // format, based on supported formats in the hardware
    if (eDSFormat == DSFMT_UNKNOWN)
    {
        eDSFormat = m_pkDeviceDesc->GetNearestDepthStencilFormat(
            eAdapterFormat, eD3DFBFormat, 
            uiBitDepth, (eFlags & USE_STENCIL) ? 8 : 0);
    }

    if (eDSFormat == DSFMT_UNKNOWN)
    {
        SetLastErrorString("Creation failed: Could not find desired "
            "depth/stencil format");
        NiDX8Renderer::Warning("NiDX8Renderer::Initialize> No matching "
            "depth/stencil format available\n");

        return false;
    }

    memset((void*)&kD3DPresentParams, 0, sizeof(kD3DPresentParams));

    kD3DPresentParams.BackBufferWidth = uiWidth;
    kD3DPresentParams.BackBufferHeight = uiHeight;

    kD3DPresentParams.BackBufferFormat = eD3DFBFormat;

    kD3DPresentParams.MultiSampleType = GetMultiSampleType(uiFBMode);

    kD3DPresentParams.AutoDepthStencilFormat = GetD3DFormat(eDSFormat);
    
    kD3DPresentParams.EnableAutoDepthStencil = 
        (eFlags & USE_MANUALDEPTHSTENCIL) ? false : true;
    
    kD3DPresentParams.BackBufferCount = uiBackBufferCount;

    kD3DPresentParams.Windowed = bWindowed;

    kD3DPresentParams.SwapEffect = GetSwapEffect(eSwapEffect, uiFBMode, 
        eFlags);
    kD3DPresentParams.Flags = (uiFBMode == FBMODE_LOCKABLE) 
        ? D3DPRESENTFLAG_LOCKABLE_BACKBUFFER : 0;

    kD3DPresentParams.hDeviceWindow = kWndDevice;

    kD3DPresentParams.FullScreen_RefreshRateInHz = 
        GetRefreshRate(uiRefreshRate);
    kD3DPresentParams.FullScreen_PresentationInterval = 
        GetPresentInterval(ePresentationInterval);

    ///////////////////////
    // Multisample Validate
    HRESULT eD3dRet = ms_pkD3D8->CheckDeviceMultiSampleType(m_uiAdapter,
        m_eDevType, kD3DPresentParams.BackBufferFormat,
        kD3DPresentParams.Windowed, kD3DPresentParams.MultiSampleType);

    // If the selected mode can't be supported, default to NONE
    if (FAILED(eD3dRet))
    {
        Warning("NiDX8Renderer::Initialize> Could not support "
            "requested antialiasing mode - disabling\n");
        kD3DPresentParams.MultiSampleType = D3DMULTISAMPLE_NONE;
    }

    ///////////////////////////////////
    // Backbuffer number validate
    // This cannot be fully validated until we create the device, but we'll
    // avoid at least one iteration by validating the basic range
    if (kD3DPresentParams.BackBufferCount == 0)
        kD3DPresentParams.BackBufferCount = 1;
    else if (kD3DPresentParams.BackBufferCount > 3)
        kD3DPresentParams.BackBufferCount = 3;
    
    unsigned int uiRequestedRefresh 
        = kD3DPresentParams.FullScreen_RefreshRateInHz;

    ///////////////////////////////////
    // Fullscreen display mode validate (including refresh rate)
    // Iterate over all modes, looking for a match - will return a
    // valid refresh rate if everything but the refresh match
    if (kD3DPresentParams.Windowed)
    {
        kD3DPresentParams.FullScreen_RefreshRateInHz = 0;
    }
    else
    {
        if (!m_pkAdapterDesc->ValidateFullscreenMode(
            GetCompatibleAdapterFormat(GetNiFBFormat(
            kD3DPresentParams.BackBufferFormat)),
            kD3DPresentParams.BackBufferWidth,
            kD3DPresentParams.BackBufferHeight, 
            kD3DPresentParams.FullScreen_RefreshRateInHz))
        {
            SetLastErrorString("Creation failed: Could not match desired "
                "fullscreen mode");
            Warning("NiDX8Renderer::Initialize> Could not find "
                "matching fullscreen display mode\n");

            return false;
        }

        if (uiRequestedRefresh 
            != kD3DPresentParams.FullScreen_RefreshRateInHz)
        {
            Warning("NiDX8Renderer::Initialize> Could not match "
                "requested fullscreen refresh rate - using closest\n");
        }
    }

    ////////////////////////////
    // Present Interval Validate
    if (kD3DPresentParams.Windowed)
    {
        kD3DPresentParams.FullScreen_PresentationInterval
            = D3DPRESENT_INTERVAL_DEFAULT;
    }
    else if (!(kD3DPresentParams.FullScreen_PresentationInterval &
        kD3dCaps8.PresentationIntervals))
    {
        kD3DPresentParams.FullScreen_PresentationInterval
            = D3DPRESENT_INTERVAL_ONE;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::InitializeTextureDefaults() 
{
    // Texture initialization
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_TEX], 0, 
        D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_TEX], 
        D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_CUBE], 0, 
        D3DRTYPE_CUBETEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_CUBE], 
        D3DUSAGE_RENDERTARGET, D3DRTYPE_CUBETEXTURE);
    GenerateDefaultTextureData();

    for (unsigned int ui = 0; ui < TEX_NUM; ui++)
    {
        NiDX8PixelFormat* pkFmt 
            = m_aapkTextureFormats[TEXUSE_RENDERED_TEX][ui];

        if (pkFmt)
        {
            m_aeTextureDepthStencil[ui] 
                = m_pkDeviceDesc->GetNearestDepthStencilFormat(
                m_eAdapterFormat, pkFmt->GetD3DFormat(), 32, 8);

            // If format is RGB or RGBA, set it as the Texture Replacement
            // Data type - let later formats replace earlier ones
            if (pkFmt->GetFormat() == NiPixelFormat::RGB ||
                pkFmt->GetFormat() == NiPixelFormat::RGBA)
            {
                NiTexture::RendererData::SetTextureReplacementFormat(*pkFmt);
                m_eReplacementDataFormat = (TexFormat)ui;
            }
        }
        else
        {
            m_aeTextureDepthStencil[ui] = DSFMT_UNKNOWN; 
        }
    }

    // Create default "clipper" texture
    NiD3DPixelFormat* pkDefault = m_apkDefaultTextureFormat[TEXUSE_TEX];

    NiPixelDataPtr spRaw = new NiPixelData(2, 1, *pkDefault);
    unsigned char* pkData = spRaw->GetPixels();
    if (pkDefault->GetBitsPerPixel() == 16)
    {
        pkData[0] = pkData[1] = 0;
        pkData[2] = pkData[3] = 255;
    }
    else if (pkDefault->GetBitsPerPixel() == 32)
    {
        pkData[0] = pkData[1] = pkData[2] = pkData[3] = 0;
        pkData[4] = pkData[5] = pkData[6] = pkData[7] = 255;
    }

    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    m_spClipperImage = NiSourceTexture::Create(spRaw, kPrefs);

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::InitializeDeviceCaps(
    const D3DPRESENT_PARAMETERS& kPresentParams) 
{
    // Device capability initialization
    HRESULT hr = m_pkD3DDevice8->GetDeviceCaps(&m_kD3DCaps8);

    if (FAILED(hr))
    {
        SetLastErrorString("Creation failed: Could not query device caps");
        Error("NiDX8Renderer::Initialize> Could not query device caps "
            "- FAILING\n");
     
        return false;
    }

    // The device must be able to handle 2-texture, 2-stage multitexture for
    // now, as we assume it.
    if ((m_kD3DCaps8.MaxTextureBlendStages < 2) || 
        (m_kD3DCaps8.MaxSimultaneousTextures < 2))
    {
        SetLastErrorString("Creation failed: Device does not support "
            "single-pass multi-texture");
        Error("NiDX8Renderer::Initialize> Device does not support single-pass "
            "multi-texture - FAILING\n");
     
        return false;
    }

    m_uiRendFlags = CAPS_MIPMAP | CAPS_HARDWARE | CAPS_ALPHA
        | CAPS_POW2_TEXT | CAPS_PALETTIZED;

    if (kPresentParams.EnableAutoDepthStencil)
    {
        if ((kPresentParams.AutoDepthStencilFormat == 
            D3DFMT_D15S1) ||
            (kPresentParams.AutoDepthStencilFormat == 
            D3DFMT_D24X4S4) ||
            (kPresentParams.AutoDepthStencilFormat == 
            D3DFMT_D24S8))
        {
            m_uiRendFlags |= CAPS_STENCIL;
        }
    }

    if (m_kD3DCaps8.RasterCaps & D3DPRASTERCAPS_WBUFFER)
        m_uiRendFlags |= CAPS_WBUFFER;

    if (m_kD3DCaps8.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
        m_uiRendFlags |= CAPS_SQ_TEXT;

    m_uiHWBones = m_kD3DCaps8.MaxVertexBlendMatrices;

    // Software vertex processing allows 4 "HW" bones
    if (m_bSWVertexCapable && !m_bSWVertexSwitchable)
        m_uiHWBones = 4;

    if (m_uiHWBones >= HW_BONE_LIMIT)
        m_uiRendFlags |= CAPS_HARDWARESKINNING;

    m_uiMaxStreams = m_kD3DCaps8.MaxStreams;
    m_uiMaxPixelShaderVersion = m_kD3DCaps8.PixelShaderVersion;
    m_uiMaxVertexShaderVersion = m_kD3DCaps8.VertexShaderVersion;
    m_bMipmapCubeMaps = 
        (m_kD3DCaps8.TextureCaps & D3DPTEXTURECAPS_MIPCUBEMAP) != 0; 

    // Setup the default shader version information
    m_kShaderLibraryVersion.SetSystemPixelShaderVersion(
        m_uiMaxPixelShaderVersion);
    m_kShaderLibraryVersion.SetMinPixelShaderVersion(0, 0);
    m_kShaderLibraryVersion.SetPixelShaderVersionRequest(
        m_uiMaxPixelShaderVersion);
    m_kShaderLibraryVersion.SetSystemVertexShaderVersion(
        m_uiMaxVertexShaderVersion);
    m_kShaderLibraryVersion.SetMinVertexShaderVersion(0, 0);
    m_kShaderLibraryVersion.SetVertexShaderVersionRequest(
        m_uiMaxVertexShaderVersion);
    m_kShaderLibraryVersion.SetSystemUserVersion(0, 0);
    m_kShaderLibraryVersion.SetMinUserVersion(0, 0);
    m_kShaderLibraryVersion.SetUserVersionRequest(0, 0);
    m_kShaderLibraryVersion.SetPlatform(NiShader::NISHADER_DX8);

    NiD3DPass::SetMaxTextureBlendStages(
        m_kD3DCaps8.MaxTextureBlendStages);
    NiD3DPass::SetMaxSimultaneousTextures(
        m_kD3DCaps8.MaxSimultaneousTextures);
    NiD3DPass::SetMaxSamplers(m_kD3DCaps8.MaxTextureBlendStages);

    //  Address mappings
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_WRAP_T].m_eU = 
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_WRAP_T].m_eV = 
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_CLAMP_T].m_eU = 
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_CLAMP_T].m_eV = 
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_WRAP_T].m_eU = 
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_WRAP_T].m_eV = 
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_CLAMP_T].m_eU = 
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_CLAMP_T].m_eV = 
        D3DTADDRESS_CLAMP;

        //  FILTER_NEAREST
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMag = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMin = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMip = 
        D3DTEXF_NONE;
    //  FILTER_BILERP
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMag = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMin = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMip = 
        D3DTEXF_NONE;
    //  FILTER_TRILERP
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMag = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMin = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMip = 
        D3DTEXF_LINEAR;
    //  FILTER_NEAREST_MIPNEAREST
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMag = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMin = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMip = 
        D3DTEXF_POINT;
    //  FILTER_NEAREST_MIPLERP
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMag = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMin = 
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMip = 
        D3DTEXF_LINEAR;
    //  FILTER_BILERP_MIPNEAREST
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMag = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMin = 
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[
        NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMip = 
        D3DTEXF_POINT;

    //  Projected
    if (m_kD3DCaps8.TextureCaps & D3DPTEXTURECAPS_PROJECTED)
    {
        ms_uiProjectedTextureFlags = D3DTTFF_COUNT3 | D3DTTFF_PROJECTED;
    }
    else
    {
        ms_uiProjectedTextureFlags = D3DTTFF_COUNT2;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::ExpandDeviceType(DeviceDesc eDesc, D3DDEVTYPE& eDevType,
    unsigned int& uiBehaviorFlags)
{
    // Remove VP/pure flags from uiBehaviorFlags
    uiBehaviorFlags &= ~(D3DCREATE_HARDWARE_VERTEXPROCESSING | 
        D3DCREATE_MIXED_VERTEXPROCESSING |
        D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_PUREDEVICE);

    switch (eDesc)
    {
        case DEVDESC_PURE:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING |
                D3DCREATE_PUREDEVICE;
            break;
        case DEVDESC_HAL_HWVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
            break;
        case DEVDESC_HAL_MIXEDVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_MIXED_VERTEXPROCESSING;
            break;
        case DEVDESC_HAL_SWVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
            break;
        case DEVDESC_REF:
            eDevType = D3DDEVTYPE_REF;
            uiBehaviorFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
            break;
        default:
            return false;
    };

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::GenerateDefaultTextureData()
{
    const unsigned int uiDefaultFormatNum = 6;
    TexFormat aeFormats[uiDefaultFormatNum] =
    {
        TEX_RGB565,
        TEX_RGB555,
        TEX_RGB888,
        TEX_RGBA4444,
        TEX_RGBA5551,
        TEX_RGBA8888
    };

    unsigned int uiFmtIndex, uiUsage;
    for (uiUsage = 0; uiUsage < TEXUSE_NUM; uiUsage++)
    {
        m_apkDefaultTextureFormat[uiUsage] = NULL;

        for (uiFmtIndex = 0; uiFmtIndex < uiDefaultFormatNum; uiFmtIndex++)
        {
            TexFormat eFmt = aeFormats[uiFmtIndex];

            if (m_aapkTextureFormats[uiUsage][eFmt])
            {
                m_apkDefaultTextureFormat[uiUsage] 
                    = m_aapkTextureFormats[uiUsage][eFmt];
                break;
            }
        }

        if (m_apkDefaultTextureFormat[uiUsage])
        {
            m_aspDefaultTextureData[uiUsage] = new NiPixelData(4, 4, 
                *m_apkDefaultTextureFormat[uiUsage], 1);

            unsigned char* pkPixels 
                = m_aspDefaultTextureData[uiUsage]->GetPixels();
            memset(pkPixels, 0xff, 
                4 * 4 * m_aspDefaultTextureData[uiUsage]->GetPixelStride());
        }
    }

    // Must find a nonrendered, flat texture format (other types such
    // as cubes and rendered textures are optional)
    if (!m_apkDefaultTextureFormat[TEXUSE_TEX])
        return false;

    return true;
}
//---------------------------------------------------------------------------
const char* NiDX8Renderer::GetDriverInfo()
{
    D3DADAPTER_IDENTIFIER8 kD3DAdapterIdentifier8;

    m_acDriverDesc[0] = 0;
    memset((void*)&kD3DAdapterIdentifier8, 0, sizeof(kD3DAdapterIdentifier8));

    if (SUCCEEDED(ms_pkD3D8->GetAdapterIdentifier(m_uiAdapter, 0, 
        &kD3DAdapterIdentifier8)))
    {
        sprintf(m_acDriverDesc, "%s (%s-%s)", 
            kD3DAdapterIdentifier8.Description, GetDevTypeString(), 
            GetBehaviorString());
    }

    return m_acDriverDesc;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiDX8Renderer::FindClosestPixelFormat(
    NiTexture::FormatPrefs& kFmtPrefs)
{
    return NiDX8TextureData::FindClosestPixelFormat(this, kFmtPrefs,
        m_aapkTextureFormats[TEXUSE_TEX]);
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::IsTextureFormatAvailable(NiPixelFormat& kPixelFmt)
{
    return false;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::SetRenderTarget(NiRenderedTexture* pkBuffer)
{
    if (m_bSceneOpen)
        return false;

    NiDX8RenderTarget* pkTarget;

    if (!pkBuffer)
    {
        //  Resetting to the current windowed render target!
        pkTarget = m_pkCurrOnscreenRenderTarget;
    }
    else
    {
        NiDX8RenderedTextureData* pkData = 
            (NiDX8RenderedTextureData*)pkBuffer->GetRendererData();

        if (!pkData)
            return false;

        pkTarget = pkData->GetTarget();
        assert(pkTarget);
    }

    return SetRenderDepthTarget(pkTarget);
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::SetRenderDepthTarget(NiDX8RenderTarget* pkRenderTarget)
{
    if (!pkRenderTarget)
    {
        //  Resetting to the current windowed render target!
        pkRenderTarget = m_pkCurrOnscreenRenderTarget;
    }

    if (pkRenderTarget->SetRenderTarget(m_pkD3DDevice8))
    {
        m_pkCurrRenderTarget = pkRenderTarget;
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SwapBuffers()
{
    if (LostDeviceRestore())
    {
        m_pkCurrRenderTarget->Swap();

        m_pkVBManager->EndFrame();
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::ClearBuffer(const NiRect<float>* pkR, 
    unsigned int uiMode)
{
    if (LostDeviceRestore())
    {
        //  
        D3DRECT kClear;
        DWORD dwFlags = 0;

        //  If a rect is passed in, use it
        unsigned int uiBuffW = m_pkCurrRenderTarget->GetWidth();
        unsigned int uiBuffH = m_pkCurrRenderTarget->GetHeight();
        if (pkR)
        {
            float fW = (float)uiBuffW;
            float fH = (float)uiBuffH;
            // Clear the Back buffer
            kClear.x1 = (long)(fW * pkR->m_left);
            kClear.y1 = (long)(fH * (1.0f - pkR->m_top));
            kClear.x2 = (long)(fW * pkR->m_right); // Full window
            kClear.y2 = (long)(fH * (1.0f - pkR->m_bottom));
        }
        else
        {
            kClear.x1 = 0;
            kClear.y1 = 0;
            kClear.x2 = (long)uiBuffW;
            kClear.y2 = (long)uiBuffH;
        }

        dwFlags |= ((uiMode & NiRenderer::CLEAR_BACKBUFFER) ? 
            D3DCLEAR_TARGET : 0);
        dwFlags |= (((uiMode & NiRenderer::CLEAR_ZBUFFER) && 
            m_pkCurrRenderTarget->HasDepthStencil()) ? D3DCLEAR_ZBUFFER : 0);
        dwFlags |= (((uiMode & NiRenderer::CLEAR_STENCIL) && 
            (m_uiRendFlags & CAPS_STENCIL) && 
            m_pkCurrRenderTarget->HasDepthStencil()) ? D3DCLEAR_STENCIL : 0);

        m_kD3dPort.Width = m_pkCurrRenderTarget->GetWidth();
        m_kD3dPort.Height = m_pkCurrRenderTarget->GetHeight();
        m_pkD3DDevice8->SetViewport(&m_kD3dPort);

        m_pkD3DDevice8->Clear(1, &kClear, dwFlags, m_uiBackground, 
            m_fZClear, m_uiStencilClear);
    }
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::GetLeftRightSwap() 
{ 
    return m_pkRenderState->GetLeftHanded(); 
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::SetLeftRightSwap(bool bSwap)
{
    m_pkRenderState->SetLeftHanded(bSwap); 
    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::SetUseWBuffer(bool bWBuffer)
{
    m_pkRenderState->SetWBuffer(bWBuffer);

    if (!bWBuffer || (m_uiRendFlags & CAPS_WBUFFER))
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetBackbufferWidth()
{
    return m_pkCurrRenderTarget->GetWidth();
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetBackbufferHeight()
{
    return m_pkCurrRenderTarget->GetHeight();
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetBackbufferBitsPerPixel()
{
    return m_pkCurrRenderTarget->GetPixelFormat().GetBitsPerPixel();
}
//---------------------------------------------------------------------------
NiPixelData* NiDX8Renderer::TakeScreenShot(
    const NiRect<unsigned int>* pkScreenRect)
{
    assert (m_pkCurrOnscreenRenderTarget->IsValid());

    unsigned int uiXOrigin, uiYOrigin, uiWidth, uiHeight;

    if (pkScreenRect)
    {
        unsigned int uiFBWidth = m_pkCurrOnscreenRenderTarget->GetWidth();
        unsigned int uiFBHeight 
            = m_pkCurrOnscreenRenderTarget->GetHeight();

        uiXOrigin = pkScreenRect->m_left;
        if (uiXOrigin >= uiFBWidth)
            return NULL;

        uiYOrigin = pkScreenRect->m_top;
        if (uiYOrigin >= uiFBHeight)
            return NULL;

        uiWidth = pkScreenRect->m_right + 1 - pkScreenRect->m_left;
        if ((uiWidth + uiXOrigin) > uiFBWidth)
            uiWidth -= (uiWidth + uiXOrigin - uiFBWidth);

        uiHeight = pkScreenRect->m_bottom + 1 - pkScreenRect->m_top;
        if ((uiHeight + uiYOrigin) > uiFBHeight)
            uiHeight -= (uiHeight + uiYOrigin - uiFBHeight);
    }
    else
    {
        uiXOrigin = 0;
        uiYOrigin = 0;

        uiWidth = m_pkCurrOnscreenRenderTarget->GetWidth();
        uiHeight = m_pkCurrOnscreenRenderTarget->GetHeight();
    }

    LPDIRECT3DSURFACE8 pkShotSurf = 
        m_pkCurrOnscreenRenderTarget->GetTargetSurface();

    // Get the surface description. Make sure it's a 32-bit format
    D3DSURFACE_DESC kDesc;
    pkShotSurf->GetDesc(&kDesc);

    // Lock the surface
    D3DLOCKED_RECT kLock;
    RECT kRect = { uiXOrigin, uiYOrigin, uiWidth, uiHeight };

    if (pkShotSurf->LockRect(&kLock, &kRect, D3DLOCK_READONLY) != 0)
        return NULL;

    // Create an NiPixelData object that matches the backbuffer in format and
    // size
    NiPixelData* pkPixelData = new NiPixelData(uiWidth, uiHeight, 
        m_pkCurrOnscreenRenderTarget->GetPixelFormat(), 1);

    if (pkPixelData == NULL)
    {
        pkShotSurf->UnlockRect();
        return NULL;
    }

    unsigned int uiRowSize 
        = pkPixelData->GetWidth(0) * pkPixelData->GetPixelStride();
    unsigned char* pucDest = pkPixelData->GetPixels(0);
    const unsigned char* pucSrc = (unsigned char*)kLock.pBits;

    for (unsigned int i = 0; i < uiHeight; i++)
    {
        memcpy(pucDest, pucSrc, uiRowSize);

        pucDest += uiRowSize;
        pucSrc += kLock.Pitch;
    }

    // Cleanup and return
    pkShotSurf->UnlockRect();

    return pkPixelData;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::ImageBlt(NiBltSource* pkBlt, 
    const NiRect<unsigned int>* pkSrc, unsigned int uiDestX, 
    unsigned int uiDestY)
{
    if (!pkBlt)
        return;

    LPDIRECT3DSURFACE8 pkD3DDest = 
        m_pkCurrRenderTarget->GetTargetSurface();

    assert(pkD3DDest);

    NiDX8BltSourceData* pkBltData = (NiDX8BltSourceData*)
        pkBlt->GetRendererData();

    if (!pkBltData)
    {
        CreateBltSourceRendererData(pkBlt);
        pkBltData = (NiDX8BltSourceData*)pkBlt->GetRendererData();
    }

    LPDIRECT3DSURFACE8 pkD3DSrc = pkBltData->GetSurface();

    if (!pkD3DSrc)
        return;

    RECT kSrcRect;
    POINT kDestPoint;

    if (pkSrc)
    {
        kSrcRect.left = pkSrc->m_left;
        kSrcRect.right = pkSrc->m_right;
        kSrcRect.top = pkSrc->m_top;
        kSrcRect.bottom = pkSrc->m_bottom;

        unsigned int uiWidth = pkBlt->GetWidth();
        unsigned int uiHeight = pkBlt->GetHeight();

        if ((unsigned int)kSrcRect.left > uiWidth)
            kSrcRect.left = uiWidth;
        if ((unsigned int)kSrcRect.right > uiWidth)
            kSrcRect.right = uiWidth;
        if ((unsigned int)kSrcRect.top > uiHeight)
            kSrcRect.top = uiHeight;
        if ((unsigned int)kSrcRect.bottom > uiHeight)
            kSrcRect.bottom = uiHeight;
    }
    else
    {
        kSrcRect.left = kSrcRect.top = 0;
        kSrcRect.right = pkBlt->GetWidth();
        kSrcRect.bottom = pkBlt->GetHeight();
    }

    kDestPoint.x = (unsigned long)uiDestX;
    kDestPoint.y = (unsigned long)uiDestY;
    
    int iOverhang = uiDestX + (kSrcRect.right - kSrcRect.left) 
        - m_pkCurrOnscreenRenderTarget->GetWidth();
    if (iOverhang > 0)
        kSrcRect.right -= iOverhang;

    iOverhang = uiDestY + (kSrcRect.bottom - kSrcRect.top) 
        - m_pkCurrOnscreenRenderTarget->GetHeight();
    if (iOverhang > 0)
        kSrcRect.bottom -= iOverhang;

    m_pkD3DDevice8->CopyRects(pkD3DSrc, &kSrcRect, 1, 
        pkD3DDest, &kDestPoint);
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetZBias()
{
    return m_pkRenderState->GetZBias();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SetZBias(unsigned int uiZBias)
{
    m_pkRenderState->SetZBias(uiZBias);
}
//---------------------------------------------------------------------------
float NiDX8Renderer::GetMaxFogValue()
{
    return m_pkRenderState->GetMaxFogValue();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SetMaxFogValue(float fFogVal)
{
    m_pkRenderState->SetMaxFogValue(fFogVal);
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PrecacheTexture(NiTexture* pkIm, bool bForceLoad, 
    bool bLocked)
{
    return m_pkTextureManager->PrecacheTexture(pkIm, bForceLoad, bLocked);
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PurgeAllTextures(bool bPurgeLocked)
{
    NiDX8TextureData::ClearTextureData(this);
    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PurgeTexture(NiTexture* pkIm)
{
    NiDX8TextureData* pkData = (NiDX8TextureData*)
        (pkIm->GetRendererData());

    if (pkData)
    {
        pkIm->SetRendererData(NULL);
        delete pkData;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::GetTextureMemoryStats(unsigned int& uiTotal,
    unsigned int& uiAvail)
{
    return false;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::GetTextureStats(unsigned int& uiLoadedTextures,
    unsigned int& uiUsedTextures,
    unsigned int& uiStateChanges,
    unsigned int& uiNewTextures,
    unsigned int& uiEvictedTextures)
{
    return false;
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetTextureManagerStatus()
{
    return 0;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::SetMipmapSkipLevel(unsigned int uiSkip)
{
    return NiDX8SourceTextureData::SetMipmapSkipLevel(uiSkip);
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetMipmapSkipLevel()
{
    return NiDX8SourceTextureData::GetMipmapSkipLevel();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::FreeGeometricData(unsigned int uiFlags, 
    NiGeometryData* pkData, NiSkinInstance* pkSkin, 
    NiSkinPartition::Partition* pkPartition)
{
    if (!pkData)
        return;

    if (pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        unsigned short usVerts = pkData->GetVertexCount();

        //  Quick-out if they want to toss everything...
        unsigned int uiKeepFlags = pkData->GetKeepFlags();
        if (uiKeepFlags == 0)
        {
            pkData->Replace(usVerts, 0, 0, 0, 0, 0,
                pkData->GetNormalBinormalTangentMethod());
        }
        else
        {
            NiPoint3* pkVertex = 0;
            NiPoint3* pkNormal = 0;
            NiColorA* pkColor = 0;
            NiPoint2* pkTexture = 0;
            unsigned int uiTextureSets = 0;

            if (uiKeepFlags & NiGeometryData::KEEP_XYZ)
                pkVertex = pkData->GetVertices();
            if (uiKeepFlags & NiGeometryData::KEEP_NORM)
                pkNormal = pkData->GetNormals();
            if (uiKeepFlags & NiGeometryData::KEEP_COLOR)
                pkColor = pkData->GetColors();
            if (uiKeepFlags & NiGeometryData::KEEP_UV)
            {
                pkTexture = pkData->GetTextures();
                uiTextureSets = pkData->GetTextureSets();
            }

            pkData->Replace(usVerts, pkVertex, pkNormal, pkColor, pkTexture, 
                uiTextureSets, pkData->GetNormalBinormalTangentMethod());
        }

        if (pkPartition)
        {
            if ((uiKeepFlags & NiGeometryData::KEEP_BONEDATA) == 0)
            {
                pkSkin->GetSkinData()->FreeBoneVertData();
            }
        }
        else
        {
            if ((uiKeepFlags & NiGeometryData::KEEP_INDICES) == 0)
            {
                // if TriShape...
                if (NiIsKindOf(NiTriShapeData, pkData))
                {
                    NiTriShapeData* pkTriShapeData = (NiTriShapeData*)pkData;
                    pkTriShapeData->Replace(
                        pkTriShapeData->GetTriangleCount(), 0);
                }

                // if TriStrips...
                else if (NiIsKindOf(NiTriStripsData, pkData))
                {
                    NiTriStripsData* pkTriStripsData = 
                        (NiTriStripsData*)pkData;
                    pkTriStripsData->Replace(pkTriStripsData->GetStripCount(), 
                        (unsigned short*)(pkTriStripsData->GetStripLengths()),
                        0);
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PrecacheGeometry(NiGeometry* pkGeometry, 
    unsigned int uiFlags, void* pvExtraData, 
    unsigned int uiBonesPerPartition, unsigned int uiBonesPerVertex)
{
    if (pkGeometry == 0 || !NiIsKindOf(NiTriBasedGeom, pkGeometry))
        return false;

    // Ignore passed-in flags
    uiFlags = 0;

    NiGeometryData* pkGeometryData = pkGeometry->GetModelData(); 
    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();

    // Check for skinned objects on hardware that cannot skin
    bool bHWSkinned = IsHardwareSkinned(pkGeometry);

    if (pkSkinInstance && !bHWSkinned)
        pkGeometryData->SetConsistency(NiGeometryData::VOLATILE);

    // Volatile data cannot be precached.
    if (pkGeometryData->GetConsistency() == NiGeometryData::VOLATILE)
        return true;

    m_kPrecacheCriticalSection.Lock();

    NiD3DShaderDeclaration* pkShaderDecl = 0;
    NiRendererExtraData* pkExtraData = 0;

    NiD3DShaderInterface* pkShader = 
        NiDynamicCast(NiD3DShaderInterface, pkGeometry->GetShader());
    if (pkShader)
    {
        pkShaderDecl = pkShader->GetShaderDecl();
    }

    // Check for NiDX8PropertyData in case an NiRendererExtraData is needed
    if (pkShaderDecl != NULL)
    {
        if (pvExtraData)
        {
            NiRendererSpecificProperty* pkRSProp = 
                (NiRendererSpecificProperty*)pvExtraData;

            NiDX8PropertyData* pkRenderData = 
                (NiDX8PropertyData*)pkRSProp->GetRendererData(
                NI_DX8_RENDER_ID);

            if (pkRenderData)
                pkExtraData = pkRenderData->GetExtraData();
        }
    }

    // Default geometry group
    // (not volatile - check for multiple streams only)
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, 
        pkGeometryData, pkSkinInstance, uiFlags, bHWSkinned,
        uiBonesPerPartition, uiBonesPerVertex);

    bool bSuccess = false;
    if (bHWSkinned)
    {
        //  It's a HW skinned geometric object
        assert ((GetFlags() & CAPS_HARDWARESKINNING) != 0 || 
            m_bSWVertexSwitchable);
        bSuccess = PrePackSkinnedGeometryBuffer(pkGeometry, pkGeometryData, 
            pkSkinInstance, uiFlags, pvExtraData, pkShaderDecl, pkExtraData, 
            uiBonesPerPartition, uiBonesPerVertex);
    }
    else
    {
        if (NiIsKindOf(NiTriShape, pkGeometry))
        {
            NiTriShapeData* pkTriShapeData = (NiTriShapeData*)pkGeometryData;

            unsigned short usTriCount = 
                pkTriShapeData->GetActiveTriangleCount();
            unsigned short usMaxTriCount = 
                pkTriShapeData->GetTriangleCount();
            const unsigned short* pusIndexArray = 
                pkTriShapeData->GetTriList();

            bSuccess = PrePackGeometryBuffer(pkGeometry, pkGeometryData, 
                usTriCount, usMaxTriCount, pusIndexArray, NULL, 1, uiFlags, 
                pvExtraData, pkShaderDecl, pkExtraData);
        }
        else if (NiIsKindOf(NiTriStrips, pkGeometry))
        {
            NiTriStripsData* pkTriStripsData = 
                (NiTriStripsData*)pkGeometryData;

            unsigned short usTriCount = 
                pkTriStripsData->GetActiveTriangleCount();
            unsigned short usMaxTriCount = 
                pkTriStripsData->GetTriangleCount();
            const unsigned short* pusIndexArray = 
                pkTriStripsData->GetStripLists();
            const unsigned short* pusArrayLengths = 
                pkTriStripsData->GetStripLengths();
            unsigned short usArrayCount = pkTriStripsData->GetStripCount();

            bSuccess = PrePackGeometryBuffer(pkGeometry, pkGeometryData, 
                usTriCount, usMaxTriCount, pusIndexArray, pusArrayLengths, 
                usArrayCount, uiFlags, pvExtraData, pkShaderDecl, pkExtraData);
        }
    }

    m_kPrecacheCriticalSection.Unlock();
    return bSuccess;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PerformPrecache()
{
    m_kPrecacheCriticalSection.Lock();
    NiTMapIterator kIter = m_kPrePackObjects.GetFirstPos();
    PrePackObject* pkDeleteList = NULL;

    while (kIter)
    {
        NiVBBlock* pkVBBlock;
        PrePackObject* pkPrePack;
        m_kPrePackObjects.GetNext(kIter, pkVBBlock, pkPrePack);
        if (pkPrePack == NULL)
            continue;
        
        if (pkVBBlock)
        {
            // Pack entire block in one fell swoop

            // Get size of lock
            unsigned int uiLockBegin = 0xffffffff;
            unsigned int uiLockEnd = 0;
            PrePackObject* pkIterator = pkPrePack;
            NiVBChip* pkChip = NULL;

            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                pkChip = pkIterator->m_pkBuffData->GetVBChip(
                    pkIterator->m_uiStream);

                if (pkChip->GetOffset() < uiLockBegin)
                {
                    uiLockBegin = pkChip->GetOffset();
                }
                if (pkChip->GetSize() + pkChip->GetOffset() > uiLockEnd)
                {
                    uiLockEnd = pkChip->GetSize() + pkChip->GetOffset();
                }

                pkIterator = pkNext;
            }

            assert (uiLockEnd <= pkVBBlock->GetSize());

            if (uiLockEnd <= uiLockBegin)
                continue;

            unsigned int uiLockSize = uiLockEnd - uiLockBegin;

            // Lock buffer
            void* pvLockedBuff = m_pkVBManager->LockVB(
                pkChip->GetVB(), uiLockBegin, uiLockSize, 
                pkChip->GetLockFlags());

            // Pack each object
            pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                NiGeometryBufferData* pkBuffData = pkIterator->m_pkBuffData;
                pkChip = pkBuffData->GetVBChip(pkIterator->m_uiStream);

                NiVBChip* pkNewChip = NULL;
                void* pvDest = (unsigned char*)pvLockedBuff + 
                    pkChip->GetOffset();

                if (pkIterator->m_pkShaderDecl)
                {
                    pkNewChip = pkIterator->m_pkShaderDecl->
                        PackUntransformedVB(pkIterator->m_pkData, 
                        pkIterator->m_pkSkin, pkIterator->m_pkPartition, 
                        pkIterator->m_pkExtraData, 
                        NiGeometryData::DIRTY_MASK, pkChip, 
                        pkIterator->m_uiStream, pvDest);

                    assert (pkNewChip == NULL || pkNewChip == pkChip);
                }

                if (pkNewChip == NULL)
                {
                    // Can only pack one stream without shader declaration
                    assert (pkIterator->m_uiStream == 0);

                    // Caps have already been checked for HW skinning
                    if (pkIterator->m_pkPartition)
                    {
                        pkNewChip = m_pkVBManager->PackSkinnedVB(
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            pkIterator->m_pkPartition, 
                            NiGeometryData::DIRTY_MASK, pkChip, pvDest);
                    }
                    else
                    {
                        pkNewChip = m_pkVBManager->PackUntransformedVB(
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            NiGeometryData::DIRTY_MASK, pkChip, pvDest);
                    }

                    assert (pkNewChip == pkChip);
                }

                // Pack index array on stream 0
                if (pkIterator->m_uiStream == 0)
                {
                    const unsigned short* pusIndexArray = 
                        pkBuffData->GetIndexArray();
                    if (pusIndexArray)
                    {
                        const unsigned short* pusIndexCount = 
                            pkBuffData->GetArrayLengths();
                        unsigned int uiIndexCount = 0;
                        unsigned int uiMaxIndexCount = 0;
                        if (pusIndexCount)
                        {
                            unsigned int uiNumArrays = 
                                pkBuffData->GetNumArrays();
                            while (uiNumArrays--)
                                uiIndexCount += pusIndexCount[uiNumArrays];
                            uiMaxIndexCount = uiIndexCount;
                        }
                        else
                        {
                            D3DPRIMITIVETYPE eType = pkBuffData->GetType();
                            if (eType == D3DPT_TRIANGLELIST)
                            {
                                uiIndexCount = 3 * pkBuffData->GetTriCount();
                                uiMaxIndexCount = 
                                    3 * pkBuffData->GetMaxTriCount();
                            }
                            else if (eType == D3DPT_TRIANGLESTRIP)
                            {
                                uiIndexCount = pkBuffData->GetTriCount() + 2;
                                uiMaxIndexCount = 
                                    pkBuffData->GetMaxTriCount() + 2;
                            }
                            else
                            {
                                assert(false);
                            }
                        }

                        unsigned int uiIBSize = pkBuffData->GetIBSize();
                        LPDIRECT3DINDEXBUFFER8 pkIB = 
                            m_pkIBManager->PackBuffer(pusIndexArray, 
                            uiIndexCount, uiMaxIndexCount, pkBuffData->GetIB(),
                            uiIBSize, D3DPOOL_MANAGED, 
                            (pkBuffData->GetSoftwareVP() ? 
                            D3DUSAGE_SOFTWAREPROCESSING : 0));
                        pkBuffData->SetIB(pkIB, uiIndexCount, uiIBSize);
                        assert(pkIB);
                    }
                }

                // Put object on delete list
                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }

            // Unlock
            m_pkVBManager->UnlockVB(pkChip->GetVB());
        }
        else
        {
            // Each chip will be packed separately

            // Pack each object - VB and IB at the same time
            PrePackObject* pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;

                // Only pack when encountering first stream, since
                // packing here will fill in all streams.
                if (pkIterator->m_uiStream == 0)
                {
                    // Caps have already been checked for HW skinning
                    if (pkIterator->m_pkPartition)
                    {
                        PackSkinnedGeometryBuffer(pkIterator->m_pkBuffData, 
                            pkIterator->m_pkData, pkIterator->m_pkSkin,
                            pkIterator->m_pkPartition, 
                            pkIterator->m_pkShaderDecl,
                            pkIterator->m_pkExtraData, true);
                    }
                    else
                    {
                        PackGeometryBuffer(pkIterator->m_pkBuffData, 
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            pkIterator->m_pkShaderDecl, 
                            pkIterator->m_pkExtraData, true);
                    }
                }

                // Put object on delete list
                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }
        }
    }
    m_kPrePackObjects.RemoveAll();

    // Delete prepack lists and destroy data if requested
    while (pkDeleteList)
    {
        PrePackObject* pkNext = pkDeleteList->m_pkNext;

        if (pkDeleteList->m_pkData->GetConsistency() == 
            NiGeometryData::STATIC)
        {
            // Only deal with this when encountering first stream
            if (pkDeleteList->m_uiStream == 0)
            {
                NiGeometryData* pkData = pkDeleteList->m_pkData;
                pkData->ClearRevisionID();

                //  Free it if they requested it freed...
                FreeGeometricData(pkDeleteList->m_uiFlags, pkData,
                    pkDeleteList->m_pkSkin, pkDeleteList->m_pkPartition);
            }
        }

        delete pkDeleteList;
        pkDeleteList = pkNext;
    }
    m_kPrecacheCriticalSection.Unlock();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BeginPaint()
{
    NiRenderer::BeginPaint();

    // BeginPaint should never be called within a BeginPaint/EndPaint pair
    assert (!m_bSceneOpen);

    if (LostDeviceRestore())
    {
        PerformPrecache();

        m_pkLightManager->NextFrame();
        m_spDefaultShader->NextFrame();

        // Reset any states we are tracking frame-by-frame
        // BeginScene
        if (FAILED(m_pkD3DDevice8->BeginScene()))
        {
#ifdef _DEBUG
            Warning("NiDX8Renderer::BeginPaint> FAILED "
                "- probably alt-tabbed away from app");
#endif
        }
        else
        {
            m_bSceneOpen = true;
        }
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::EndPaint()
{
    NiRenderer::EndPaint();

    if (m_bSceneOpen)
    {
        if (FAILED(m_pkD3DDevice8->EndScene()))
        {
#ifdef _DEBUG
            Warning("NiDX8Renderer::EndPaint> FAILED - Lost Device?");
#endif
        }
        m_bSceneOpen = false;
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SetCameraData(const NiPoint3& kLoc,
    const NiPoint3& kDir, const NiPoint3& kUp, const NiPoint3& kRight,
    const NiFrustum& kFrustum, const NiRect<float>& kPort)
{
    if (LostDeviceRestore())
    {
        // View matrix update
        m_kD3dView._11 = kRight.x;    
        m_kD3dView._12 = kUp.x;    
        m_kD3dView._13 = kDir.x;
        m_kD3dView._14 = 0.0f;
        m_kD3dView._21 = kRight.y; 
        m_kD3dView._22 = kUp.y;    
        m_kD3dView._23 = kDir.y;
        m_kD3dView._24 = 0.0f;
        m_kD3dView._31 = kRight.z; 
        m_kD3dView._32 = kUp.z;    
        m_kD3dView._33 = kDir.z;
        m_kD3dView._34 = 0.0f;
        m_kD3dView._41 = -(kRight * kLoc);
        m_kD3dView._42 = -(kUp * kLoc);
        m_kD3dView._43 = -(kDir * kLoc);
        m_kD3dView._44 = 1.0f;

        m_kInvView._11 = kRight.x;
        m_kInvView._12 = kRight.y;
        m_kInvView._13 = kRight.z;
        m_kInvView._14 = 0.0f;
        m_kInvView._21 = kUp.x;
        m_kInvView._22 = kUp.y;
        m_kInvView._23 = kUp.z;
        m_kInvView._24 = 0.0f;
        m_kInvView._31 = kDir.x;
        m_kInvView._32 = kDir.y;
        m_kInvView._33 = kDir.z;
        m_kInvView._34 = 0.0f;
        m_kInvView._41 = kLoc.x;
        m_kInvView._42 = kLoc.y;
        m_kInvView._43 = kLoc.z;
        m_kInvView._44 = 1.0f;

        m_pkD3DDevice8->SetTransform(D3DTS_VIEW, &m_kD3dView);

        m_kModelCamRight = kRight;
        m_kCamRight = kRight;
        m_kModelCamUp = kUp;
        m_kCamUp = kUp;

        m_fNearDepth = kFrustum.m_fNear;
        m_fDepthRange = kFrustum.m_fFar - kFrustum.m_fNear;

        // Projection matrix update
        float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
        float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
        float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
        float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
        float fInvFmN = 1.0f/m_fDepthRange;

        if (kFrustum.m_bOrtho)
        {
            if (m_pkRenderState->GetLeftHanded())
            {
                m_kD3dProj._11 = -2.0f/fRmL;
                m_kD3dProj._21 = 0.0f;
                m_kD3dProj._31 = 0.0f;      
                m_kD3dProj._41 = fRpL/fRmL; 
            }
            else
            {
                m_kD3dProj._11 = 2.0f/fRmL;
                m_kD3dProj._21 = 0.0f;
                m_kD3dProj._31 = 0.0f; 
                m_kD3dProj._41 = -fRpL/fRmL; 
            }

            m_kD3dProj._12 = 0.0f;
            m_kD3dProj._22 = 2.0f/fTmB;
            m_kD3dProj._32 = 0.0f; 
            m_kD3dProj._42 = -fTpB/fTmB;
            m_kD3dProj._13 = 0.0f;
            m_kD3dProj._23 = 0.0f;
            m_kD3dProj._33 = fInvFmN; 
            m_kD3dProj._43 = -(kFrustum.m_fNear * fInvFmN); 

            // A "w-friendly" projection matrix to make fog and w-buffering work
            m_kD3dProj._14 = 0.0f;
            m_kD3dProj._24 = 0.0f;
            m_kD3dProj._34 = 0.0f;
            m_kD3dProj._44 = 1.0f;               

            m_kScreenPolyProj._33 = kFrustum.m_fFar * m_kD3dProj._33;
            m_kScreenPolyProj._43 = kFrustum.m_fFar * m_kD3dProj._43;
        }
        else
        {
            if (m_pkRenderState->GetLeftHanded())
            {
                m_kD3dProj._11 = -2.0f/fRmL;
                m_kD3dProj._21 = 0.0f;
                m_kD3dProj._31 = fRpL/fRmL;
                m_kD3dProj._41 = 0.0f;
            }
            else
            {
                m_kD3dProj._11 = 2.0f/fRmL;
                m_kD3dProj._21 = 0.0f;
                m_kD3dProj._31 = -fRpL/fRmL;
                m_kD3dProj._41 = 0.0f;
            }
            m_kD3dProj._12 = 0.0f;
            m_kD3dProj._22 = 2.0f/fTmB;
            m_kD3dProj._32 = -fTpB/fTmB;
            m_kD3dProj._42 = 0.0f;
            m_kD3dProj._13 = 0.0f;
            m_kD3dProj._23 = 0.0f;
            m_kD3dProj._33 = kFrustum.m_fFar * fInvFmN;
            m_kD3dProj._43 = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);

            // A "w-friendly" projection matrix to make fog and w-buffering work
            m_kD3dProj._14 = 0.0f;
            m_kD3dProj._24 = 0.0f;
            m_kD3dProj._34 = 1.0f;
            m_kD3dProj._44 = 0.0f;

            m_kScreenPolyProj._33 = m_kD3dProj._33;
            m_kScreenPolyProj._43 = m_kD3dProj._43;
        }

        m_pkD3DDevice8->SetTransform(D3DTS_PROJECTION, &m_kD3dProj);

        // Viewport update
        float fWidth = (float)m_pkCurrRenderTarget->GetWidth();
        float fHeight = (float)m_pkCurrRenderTarget->GetHeight();

        D3DVIEWPORT8 kD3dport;
 
        memset((void*)&kD3dport, 0, sizeof(D3DVIEWPORT8));

        kD3dport.X = (unsigned int)(kPort.m_left * fWidth);
        kD3dport.Y = (unsigned int)((1.0f - kPort.m_top) * fHeight);
        kD3dport.Width = 
            (unsigned int)((kPort.m_right - kPort.m_left) * fWidth);
        kD3dport.Height = 
            (unsigned int)((kPort.m_top - kPort.m_bottom) * fHeight);
        kD3dport.MinZ = 0.0f;     
        kD3dport.MaxZ = 1.0f;

        m_pkD3DDevice8->SetViewport(&kD3dport);

        m_kScreenGeomView._11 = 1.0f / fWidth;
        m_kScreenGeomView._22 = -1.0f / fHeight;

        m_kScreenGeomView._41 = -0.5f * m_kScreenGeomView._11;
        m_kScreenGeomView._42 = 1.0f - 0.5f * m_kScreenGeomView._22;

        // Fog information to the camera
        if (m_pkRenderState)
        {
            m_pkRenderState->SetCameraNearAndFar(kFrustum.m_fNear, 
                kFrustum.m_fFar);
        }
    }
}
//---------------------------------------------------------------------------
inline void GetD3DFromNi(D3DMATRIX& kD3D, const NiTransform& kNi)
{
    assert(kD3D._14 == 0.0f && kD3D._24 == 0.0f &&
        kD3D._34 == 0.0f && kD3D._44 == 1.0f);

    kD3D._11 = kNi.m_Rotate.GetEntry(0, 0) * kNi.m_fScale;
    kD3D._12 = kNi.m_Rotate.GetEntry(1, 0) * kNi.m_fScale;
    kD3D._13 = kNi.m_Rotate.GetEntry(2, 0) * kNi.m_fScale;
    kD3D._21 = kNi.m_Rotate.GetEntry(0, 1) * kNi.m_fScale;
    kD3D._22 = kNi.m_Rotate.GetEntry(1, 1) * kNi.m_fScale;
    kD3D._23 = kNi.m_Rotate.GetEntry(2, 1) * kNi.m_fScale;
    kD3D._31 = kNi.m_Rotate.GetEntry(0, 2) * kNi.m_fScale;
    kD3D._32 = kNi.m_Rotate.GetEntry(1, 2) * kNi.m_fScale;
    kD3D._33 = kNi.m_Rotate.GetEntry(2, 2) * kNi.m_fScale;
    kD3D._41 = kNi.m_Translate.x;
    kD3D._42 = kNi.m_Translate.y;
    kD3D._43 = kNi.m_Translate.z;
}
//---------------------------------------------------------------------------
inline void GetD3DTransposeFromNi(D3DMATRIX& kD3D, const NiTransform& kNi)
{
    kD3D._11 = kNi.m_Rotate.GetEntry(0, 0) * kNi.m_fScale;
    kD3D._12 = kNi.m_Rotate.GetEntry(0, 1) * kNi.m_fScale;
    kD3D._13 = kNi.m_Rotate.GetEntry(0, 2) * kNi.m_fScale;
    kD3D._21 = kNi.m_Rotate.GetEntry(1, 0) * kNi.m_fScale;
    kD3D._22 = kNi.m_Rotate.GetEntry(1, 1) * kNi.m_fScale;
    kD3D._23 = kNi.m_Rotate.GetEntry(1, 2) * kNi.m_fScale;
    kD3D._31 = kNi.m_Rotate.GetEntry(2, 0) * kNi.m_fScale;
    kD3D._32 = kNi.m_Rotate.GetEntry(2, 1) * kNi.m_fScale;
    kD3D._33 = kNi.m_Rotate.GetEntry(2, 2) * kNi.m_fScale;
    kD3D._14 = kNi.m_Translate.x;
    kD3D._24 = kNi.m_Translate.y;
    kD3D._34 = kNi.m_Translate.z;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SetModelTransform(const NiTransform& kXform,
    bool bPushToDevice)
{
    GetD3DFromNi(m_kD3dMat, kXform);

    if (bPushToDevice)
        m_pkD3DDevice8->SetTransform(D3DTS_WORLD, &m_kD3dMat);

    m_pkRenderState->SetModelTransform(kXform);

    NiMatrix3 kRotScale = kXform.m_Rotate*kXform.m_fScale;
    m_kModelCamRight = m_kCamRight*kRotScale;
    m_kModelCamUp = m_kCamUp*kRotScale;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::CalculateBoneMatrices(
    const NiSkinInstance* pkSkinInstance, const NiTransform& kWorld, 
    bool bTranspose, unsigned int uiBoneMatrixRegisters, 
    bool bPalettizedBones)
{
    if (pkSkinInstance->GetFrameID() == m_pkVBManager->GetFrameID())
        return;

    ((NiSkinInstance*)pkSkinInstance)->SetFrameID(m_pkVBManager->GetFrameID());

    const NiSkinData* pkSkinData = pkSkinInstance->GetSkinData();
    unsigned int uiBones = pkSkinData->GetBoneCount();

    unsigned int uiNumStoredBoneMatrices = 
        pkSkinInstance->GetNumBoneMatrices();
    float* pfBoneMatrices = (float*)pkSkinInstance->GetBoneMatrices();

    unsigned int uiNumStoredBoneMatrixRegisters = 
        pkSkinInstance->GetBoneMatrixRegisters();

    // If only using 3 registers, matrices must be transposed.
    if (uiBoneMatrixRegisters == 3)
        bTranspose = true;

    if ((uiBones > uiNumStoredBoneMatrices) ||
        (uiBoneMatrixRegisters != uiNumStoredBoneMatrixRegisters))
    {
        delete[] pfBoneMatrices;
        if (uiBoneMatrixRegisters == 4)
            pfBoneMatrices = (float*)(new D3DMATRIX[uiBones]);
        else
            pfBoneMatrices = new float[uiBones * 12];

        assert(pfBoneMatrices != NULL);

        // Initialize constant elements of each new matrix:
        if (uiBoneMatrixRegisters == 4)
        {
            for (unsigned int i = 0; i < uiBones; i++)
            {
                unsigned int uiIndex = 16 * i;
                if (bTranspose)
                {
                    pfBoneMatrices[uiIndex + 12] =
                        pfBoneMatrices[uiIndex + 13] =
                        pfBoneMatrices[uiIndex + 14] = 0.0f;
                }
                else
                {
                    pfBoneMatrices[uiIndex + 3] =
                        pfBoneMatrices[uiIndex + 7] =
                        pfBoneMatrices[uiIndex + 11] = 0.0f;
                }
                pfBoneMatrices[uiIndex + 15] = 1.0f;
            }
        }

        ((NiSkinInstance*)pkSkinInstance)->SetBoneMatrices(
            pfBoneMatrices, uiBones, uiBoneMatrixRegisters);
    }

    NiTransform kSkinFromWorld, kWorldFromSkinFromWorld;
    pkSkinInstance->GetWorldToSkinTransform(kSkinFromWorld);
    kWorldFromSkinFromWorld = kWorld * kSkinFromWorld;

    bool bSetNormalizeNormals = false;

    if ((kSkinFromWorld.m_fScale < 0.99f) && 
        (kSkinFromWorld.m_fScale > 1.01f))
    {
        bSetNormalizeNormals = true;
    }

    if (bPalettizedBones)
    {
        D3DMATRIX* pkSkin2World_World2Skin = 
            (D3DMATRIX*)pkSkinInstance->GetSkinToWorldWorldToSkinMatrix();
        if (!pkSkin2World_World2Skin)
        {
            pkSkin2World_World2Skin = new D3DMATRIX;
            assert(pkSkin2World_World2Skin);
            ((NiSkinInstance*)pkSkinInstance)->SetSkinToWorldWorldToSkinMatrix(
                pkSkin2World_World2Skin);
            pkSkin2World_World2Skin->_14 = 0.0f;
            pkSkin2World_World2Skin->_24 = 0.0f;
            pkSkin2World_World2Skin->_34 = 0.0f;
            pkSkin2World_World2Skin->_44 = 1.0f;
        }

        GetD3DFromNi(*pkSkin2World_World2Skin, kWorldFromSkinFromWorld);
    }

    NiAVObject*const* ppkBones = pkSkinInstance->GetBones();
    const NiSkinData::BoneData* pkBoneData = pkSkinData->GetBoneData();

    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiTransform kBoneMatrix = 
            ppkBones[i]->GetWorldTransform() *
            pkBoneData[i].m_kSkinToBone;

        if ((ppkBones[i]->GetWorldScale() < 0.99f) && 
            (ppkBones[i]->GetWorldScale() > 1.01f))
        {
            bSetNormalizeNormals = true;
        }

        if (bPalettizedBones == false)
            kBoneMatrix = kWorldFromSkinFromWorld * kBoneMatrix;

        if (uiBoneMatrixRegisters == 4)
        {
            D3DMATRIX* pkD3DMat = &(((D3DMATRIX*)pfBoneMatrices)[i]);
            if (bTranspose)
                GetD3DTransposeFromNi(*pkD3DMat, kBoneMatrix);
            else
                GetD3DFromNi(*pkD3DMat, kBoneMatrix);
        }
        else
        {
            unsigned int uiIndex = 4 * 3 * i;
            //  Store it... directly in the 'shader constant' map
            pfBoneMatrices[uiIndex + 0] = 
                kBoneMatrix.m_Rotate.GetEntry(0,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 4] = 
                kBoneMatrix.m_Rotate.GetEntry(1,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 8] = 
                kBoneMatrix.m_Rotate.GetEntry(2,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 1] = 
                kBoneMatrix.m_Rotate.GetEntry(0,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 5] = 
                kBoneMatrix.m_Rotate.GetEntry(1,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 9] = 
                kBoneMatrix.m_Rotate.GetEntry(2,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 2] = 
                kBoneMatrix.m_Rotate.GetEntry(0,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 6] = 
                kBoneMatrix.m_Rotate.GetEntry(1,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex +10] = 
                kBoneMatrix.m_Rotate.GetEntry(2,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 3] = kBoneMatrix.m_Translate.x;
            pfBoneMatrices[uiIndex + 7] = kBoneMatrix.m_Translate.y;
            pfBoneMatrices[uiIndex + 11] = kBoneMatrix.m_Translate.z;
        }
    }

    // Set the normalize normals flag in the render state
    m_pkRenderState->SetInternalNormalizeNormals(bSetNormalizeNormals);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::CalculatePalettizedBoneMatrices(
    const NiSkinInstance* pkSkinInstance, const NiTransform& kWorld,
    unsigned int uiBoneMatrixRegisters)
{
    // Deprecated; use new CalculateBoneMatrices instead.
    CalculateBoneMatrices(pkSkinInstance, kWorld, true, 
        uiBoneMatrixRegisters, true);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::SetSkinnedModelTransforms(const NiSkinInstance* pkSkin,
    const NiSkinPartition::Partition* pkPartition, const NiTransform& kWorld)
{
    assert(pkPartition->m_usBones == HW_BONE_LIMIT);

    m_pkRenderState->SetModelTransform(kWorld);

    GetD3DFromNi(m_kD3dMat, kWorld);

    D3DMATRIX* pkBoneMatrics = (D3DMATRIX*)pkSkin->GetBoneMatrices();
    for (unsigned int i = 0; i < HW_BONE_LIMIT; i++)
    {
        unsigned int uiBone = pkPartition->m_pusBones[i];

        m_pkD3DDevice8->SetTransform(D3DTS_WORLDMATRIX(i),
            &pkBoneMatrics[uiBone]);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderShape(NiTriShape* pkTriShape)
{
    NiTriShapeData* pkData = (NiTriShapeData*)pkTriShape->GetModelData();
    NiSkinInstance* pkSkinInstance = pkTriShape->GetSkinInstance();
    NiTransform kWorld = pkTriShape->GetWorldTransform();
    NiBound kWorldBound = pkTriShape->GetWorldBound();

    assert(pkData);

    if (!m_bSceneOpen)
        return;

    if (pkData->GetActiveVertexCount() == 0)
        return;

    bool bHWSkinned = IsHardwareSkinned(pkTriShape);

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE ||
        (pkSkinInstance != NULL && !bHWSkinned))
    {
        // Dynamic geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, 
            pkData, pkSkinInstance, 0, bHWSkinned, 0, 0);
    }
    else
    {
        // Default geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, pkData, 
            pkSkinInstance, 0, bHWSkinned, 0, 0);
    }

    if (bHWSkinned)
    {
        DrawSkinnedPrimitive(pkTriShape, pkData, pkSkinInstance, kWorld, 
            kWorldBound);
    }
    else
    {
        DrawPrimitive(pkTriShape, pkData, pkSkinInstance, kWorld, 
            kWorldBound, pkData->GetRendererData());
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderTristrips(NiTriStrips* pkTriStrips)
{
    NiTriStripsData* pkData = (NiTriStripsData*)pkTriStrips->GetModelData();
    NiSkinInstance* pkSkinInstance = pkTriStrips->GetSkinInstance();
    NiTransform kWorld = pkTriStrips->GetWorldTransform();
    NiBound kWorldBound = pkTriStrips->GetWorldBound();

    assert(pkData);

    if (!m_bSceneOpen)
        return;

    if (pkData->GetActiveVertexCount() == 0)
        return;

    bool bHWSkinned = IsHardwareSkinned(pkTriStrips);

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE ||
        (pkSkinInstance != NULL && !bHWSkinned))
    {
        // Dynamic geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, 
            pkData, pkSkinInstance, 0, bHWSkinned, 0, 0);
    }
    else
    {
        // Default geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, 
            pkData, pkSkinInstance, 0, bHWSkinned, 0, 0);
    }

    if (bHWSkinned)
    {
        DrawSkinnedPrimitive(pkTriStrips, pkData, pkSkinInstance, kWorld, 
            kWorldBound);
    }
    else
    {
        DrawPrimitive(pkTriStrips, pkData, pkSkinInstance, kWorld, 
            kWorldBound, pkData->GetRendererData());
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderPoints(NiParticles* pkParticles)
{
    NiParticlesData* pkData = (NiParticlesData*)pkParticles->GetModelData();
    NiTransform kWorld = pkParticles->GetWorldTransform();
    NiBound kWorldBound = pkParticles->GetWorldBound();

    assert(pkData);

    assert(m_pkCurrProp);

    if (!m_bSceneOpen)
        return;

    if (pkData->GetActiveVertexCount() == 0)
        return;

    // Place object in dynamic group if it is not already in a group
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, pkData, NULL,
        0, false, 0, 0);

    unsigned short usP = pkData->GetActiveVertexCount();

    if (!usP)
        return;

    unsigned short usMaxP = pkData->GetVertexCount();

    // for now, we need to use 4 times as many verts as points
    unsigned int uiVerts = usP<<2;
    unsigned int uiMaxVerts = usMaxP << 2;

    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    pkBuffData->SetStreamCount(1);
    pkBuffData->SetVertCount(uiVerts, uiMaxVerts);
    pkBuffData->SetIndices(usP * 2, usMaxP * 2, NULL, NULL, 1);
    m_kWorldBound = kWorldBound;

    // Enforce a single UV set on particles!
    unsigned int uiFlags = pkBuffData->GetFlags();
    SetNumUVsInFlags(1, uiFlags);
    pkBuffData->SetFlags(uiFlags);

    // a static array of connectivities: 0,1,2,3,4,5,6,7...
    LPDIRECT3DINDEXBUFFER8 pkSrcIB = 
        m_pkIBManager->ResizeTempPointConnectivity(uiVerts);
    if (pkSrcIB == 0)
        return;

    // now, pack the incoming data into the D3D vertices
    NiColorA* pkC = pkData->GetColors();
    float* pfR = pkData->GetRadii();
    float* pfS = pkData->GetSizes();
    NiPoint3* pkP = pkData->GetVertices();
    // ignore particle normals!

    // Manually set the transforms (geometry and camera) before making sprites
    m_pkRenderState->SetBoneCount(0);
    SetModelTransform(kWorld);

    // Top left and top right corner offset vectors - the others are
    // just + and - of these.  NOTE these are pre-scaled by the particle
    // global world scale, so we need to un-scale them in order to have the
    // scale applied only once (by the model transform).
    float fScale = 1.0f / kWorld.m_fScale;
    const NiPoint3 kModelTopLeft = fScale * 
        (m_kModelCamUp - m_kModelCamRight);
    const NiPoint3 kModelTopRight = fScale * 
        (m_kModelCamUp + m_kModelCamRight);
    const NiPoint3 kModelNormal = m_kModelCamRight.Cross(m_kModelCamUp);

    NiVBChip* pkChip = NULL;

    // Grab dynamic chip
    pkBuffData->SetFVF(SourceNormalVertexFVF);
    pkBuffData->SetVertexStride(0, sizeof(SourceNormalVertex));
    m_pkVBManager->AllocateBufferSpace(pkBuffData, 0);
    pkChip = pkBuffData->GetVBChip(0);

    if (!pkChip->GetVB())
        return;

    unsigned int uiSize = sizeof(SourceNormalVertex) * uiVerts;
    assert (uiSize <= pkChip->GetSize());

    SourceNormalVertex* pkVerts = (SourceNormalVertex*)m_pkVBManager->LockVB(
        pkChip->GetVB(), pkChip->GetOffset(), uiSize, 
        pkChip->GetLockFlags());

    if (pkVerts == NULL)
        return;

    if (pkC)
    {
        unsigned int i;
        for (i = 0; i < usP; i++)
        {
            unsigned int uiColor = 
                (FastFloatToInt(pkC->a*255.0f) << 24) |
                (FastFloatToInt(pkC->r*255.0f) << 16) |
                (FastFloatToInt(pkC->g*255.0f) << 8) |
                FastFloatToInt(pkC->b*255.0f);

            float fSize = (*pfR) * (*pfS);
            const NiPoint3 kV0 = fSize * kModelTopRight;
            const NiPoint3 kV1 = fSize * kModelTopLeft;

            const NiPoint3 kCorner00 = *pkP - kV0;
            pkVerts->x = kCorner00.x;
            pkVerts->y = kCorner00.y;
            pkVerts->z = kCorner00.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = uiColor;
            pkVerts->tu = 0.0f;
            pkVerts->tv = 1.0f;
            pkVerts++;

            const NiPoint3 kCorner01 = *pkP - kV1;
            pkVerts->x = kCorner01.x;
            pkVerts->y = kCorner01.y;
            pkVerts->z = kCorner01.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = uiColor;
            pkVerts->tu = 1.0f;
            pkVerts->tv = 1.0f;
            pkVerts++;
        
            const NiPoint3 kCorner10 = *pkP + kV0;
            pkVerts->x = kCorner10.x;
            pkVerts->y = kCorner10.y;
            pkVerts->z = kCorner10.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = uiColor;
            pkVerts->tu = 1.0f;
            pkVerts->tv = 0.0f;
            pkVerts++;
        
            const NiPoint3 kCorner11 = *pkP + kV1;
            pkVerts->x = kCorner11.x;
            pkVerts->y = kCorner11.y;
            pkVerts->z = kCorner11.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = uiColor;
            pkVerts->tu = 0.0f;
            pkVerts->tv = 0.0f;
            pkVerts++;
        
            pkP++;
            pkC++;
            pfR++;
            pfS++;
        }
    }
    else
    {
        unsigned int i;
        for (i = 0; i < usP; i++)
        {
            float fSize = (*pfR) * (*pfS);
            const NiPoint3 kV0 = fSize * kModelTopRight;
            const NiPoint3 kV1 = fSize * kModelTopLeft;

            const NiPoint3 kCorner00 = *pkP - kV0;
            pkVerts->x = kCorner00.x;
            pkVerts->y = kCorner00.y;
            pkVerts->z = kCorner00.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = 0xffffffff;
            pkVerts->tu = 0.0f;
            pkVerts->tv = 1.0f;
            pkVerts++;

            const NiPoint3 kCorner01 = *pkP - kV1;
            pkVerts->x = kCorner01.x;
            pkVerts->y = kCorner01.y;
            pkVerts->z = kCorner01.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = 0xffffffff;
            pkVerts->tu = 1.0f;
            pkVerts->tv = 1.0f;
            pkVerts++;
        
            const NiPoint3 kCorner10 = *pkP + kV0;
            pkVerts->x = kCorner10.x;
            pkVerts->y = kCorner10.y;
            pkVerts->z = kCorner10.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = 0xffffffff;
            pkVerts->tu = 1.0f;
            pkVerts->tv = 0.0f;
            pkVerts++;
        
            const NiPoint3 kCorner11 = *pkP + kV1;
            pkVerts->x = kCorner11.x;
            pkVerts->y = kCorner11.y;
            pkVerts->z = kCorner11.z;
            pkVerts->nx = kModelNormal.x;
            pkVerts->ny = kModelNormal.y;
            pkVerts->nz = kModelNormal.z;
            pkVerts->color = 0xffffffff;
            pkVerts->tu = 0.0f;
            pkVerts->tv = 0.0f;
            pkVerts++;
        
            pkP++;
            pfR++;
            pfS++;
        }
    }

    m_pkVBManager->UnlockVB(pkChip->GetVB());

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spDefaultShader->PreProcessPipeline(NULL, NULL, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        return;
    }

    // Update the pipeline
    uiRet = m_spDefaultShader->UpdatePipeline(NULL, NULL, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = m_spDefaultShader->FirstPass();

    // Prepare the geometry for rendering manually
    m_pkD3DDevice8->SetStreamSource(0, pkChip->GetVB(), 
        pkBuffData->GetVertexStride(0));
    m_pkD3DDevice8->SetIndices(pkSrcIB, 
        pkBuffData->GetBaseVertexIndex());

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = m_spDefaultShader->SetupRenderingPass(NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, 
            kWorldBound);

        // Transforms and geometry set earlier.

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = m_spDefaultShader->SetupShaderPrograms(NULL, NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        assert (pkSrcIB);

        m_pkRenderState->CommitShaderConstants();

        m_pkD3DDevice8->DrawIndexedPrimitive(pkBuffData->GetType(), 
            0, pkBuffData->GetVertCount(), 0, 
            pkBuffData->GetTriCount());

        // Perform any post-rendering steps
        uiRet = m_spDefaultShader->PostRender(NULL, NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spDefaultShader->NextPass();
    }

    // PostProcess the pipeline
    m_spDefaultShader->PostProcessPipeline(NULL, NULL, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderLines(NiLines* pkLines)
{
    NiLinesData* pkData = (NiLinesData*)pkLines->GetModelData();
    NiTransform kWorld = pkLines->GetWorldTransform();
    NiBound kWorldBound = pkLines->GetWorldBound();
    assert(pkData);

    if (!m_bSceneOpen)
        return;

    if (pkData->GetActiveVertexCount() == 0)
        return;

    // Place object in dynamic group if it is not already in a group
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, pkData, NULL,
        0, false, 0, 0);

    m_kWorldBound = kWorldBound;

    unsigned short usP = pkData->GetVertexCount();

    NiBool* pkL = pkData->GetFlags();    
    NiPoint3* pkP = pkData->GetVertices();    
    NiPoint2* pkT = pkData->GetTextures();    
    NiColorA* pkC = pkData->GetColors();    

    unsigned int uiConn = 0;
    //  Pack the index buffer
    LPDIRECT3DINDEXBUFFER8 pkSrcIB = 
        m_pkIBManager->ResizeTempLineConnectivity(usP, pkL, uiConn);
    if (pkSrcIB == 0 || uiConn == 0)
        return;
    unsigned int uiVertexFVF = D3DFVF_XYZ;
    unsigned int uiVertexStride = sizeof(float) * 3;

    if (pkT)
    {
        uiVertexFVF |= D3DFVF_TEXCOORDSIZE2(0) | D3DFVF_TEX1;
        uiVertexStride += sizeof(float) * 2;
    }
    if (pkC)
    {
        uiVertexFVF |= D3DFVF_DIFFUSE;
        uiVertexStride += sizeof(unsigned int);
    }

    unsigned long ulSize = usP * uiVertexStride;
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();

    // Grab dynamic chip
    pkBuffData->SetStreamCount(1);
    pkBuffData->SetVertCount(usP, usP);
    pkBuffData->SetFVF(uiVertexFVF);
    pkBuffData->SetVertexStride(0, uiVertexStride);
    m_pkVBManager->AllocateBufferSpace(pkBuffData, 0);
    NiVBChip* pkChip = pkBuffData->GetVBChip(0);

    if (!pkChip->GetVB())
        return;

    // Now, we need to lock the buffer and fill it...
    if (pkT && pkC)
    {
        SourceVertex* pkVerts =(SourceVertex*)m_pkVBManager->LockVB(
            pkChip->GetVB(), pkChip->GetOffset(), pkChip->GetSize(), 
            pkChip->GetLockFlags());

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->color = 
                (FastFloatToInt(pkC->a * 255.0f) << 24) |
                (FastFloatToInt(pkC->r * 255.0f) << 16) |
                (FastFloatToInt(pkC->g * 255.0f) <<  8) |
                 FastFloatToInt(pkC->b * 255.0f);
            pkVerts->tu = pkT->x;
            pkVerts->tv = pkT->y;

            pkVerts++;
            pkP++;
            pkC++;
            pkT++;
        }

        m_pkVBManager->UnlockVB(pkChip->GetVB());
    }
    else if (pkT)
    {
        TexturedLineVertex* pkVerts = 
            (TexturedLineVertex*)m_pkVBManager->LockVB(pkChip->GetVB(), 
            pkChip->GetOffset(), pkChip->GetSize(), pkChip->GetLockFlags());

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->tu = pkT->x;
            pkVerts->tv = pkT->y;

            pkVerts++;
            pkP++;
            pkT++;
        }

        m_pkVBManager->UnlockVB(pkChip->GetVB());
    }
    else if (pkC)
    {
        ColoredLineVertex* pkVerts = 
            (ColoredLineVertex*)m_pkVBManager->LockVB(pkChip->GetVB(), 
            pkChip->GetOffset(), pkChip->GetSize(), pkChip->GetLockFlags());

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->color = 
                (FastFloatToInt(pkC->a * 255.0f) << 24) |
                (FastFloatToInt(pkC->r * 255.0f) << 16) |
                (FastFloatToInt(pkC->g * 255.0f) <<  8) |
                 FastFloatToInt(pkC->b * 255.0f);

            pkVerts++;
            pkP++;
            pkC++;
        }

        m_pkVBManager->UnlockVB(pkChip->GetVB());
    }
    else
    {
        SimpleLineVertex* pkVerts = 
            (SimpleLineVertex*)m_pkVBManager->LockVB(pkChip->GetVB(), 
            pkChip->GetOffset(), pkChip->GetSize(), pkChip->GetLockFlags());

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;

            pkVerts++;
            pkP++;
        }

        m_pkVBManager->UnlockVB(pkChip->GetVB());
    }

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spDefaultShader->PreProcessPipeline(NULL, NULL, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        return;
    }

    // Update the pipeline
    uiRet = m_spDefaultShader->UpdatePipeline(NULL, NULL, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = m_spDefaultShader->FirstPass();

    // Prepare the geometry for rendering manually
    m_pkD3DDevice8->SetStreamSource(0, pkChip->GetVB(), 
        pkBuffData->GetVertexStride(0));
    m_pkD3DDevice8->SetIndices(pkSrcIB, 
        pkBuffData->GetBaseVertexIndex());

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = m_spDefaultShader->SetupRenderingPass(NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, 
            kWorldBound);

        // Set the transformations
        uiRet = m_spDefaultShader->SetupTransformations(NULL, NULL, 
            NULL, pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, 
            kWorldBound);

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = m_spDefaultShader->SetupShaderPrograms(NULL, NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        assert (pkSrcIB);

        m_pkRenderState->CommitShaderConstants();

        m_pkD3DDevice8->DrawIndexedPrimitive(D3DPT_LINELIST, 0, 
            pkBuffData->GetVertCount(), 0, uiConn / 2);

        // Perform any post-rendering steps
        uiRet = m_spDefaultShader->PostRender(NULL, NULL, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spDefaultShader->NextPass();
    }

    // PostProcess the pipeline
    m_spDefaultShader->PostProcessPipeline(NULL, NULL, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderScreenPoly(NiScreenPolygon* pkPoly)
{
    if (!m_bSceneOpen)
        return;

    if (pkPoly->GetVertexCount() == 0)
        return;

    // Screen polygons are not in world-space, so they cannot be lit or
    // affected by dynamic effects
    assert(!m_pkCurrEffects);

    m_kWorldBound = m_kDefaultBound;

    // Default geometry group
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, pkPoly);

    // Ensure screen polygon is packed
    PackScreenPolyGeomBuffer(pkPoly, m_fNearDepth, m_fDepthRange);

    // set new transforms designed to map screen polygons
    m_pkD3DDevice8->SetTransform(D3DTS_VIEW, &m_kScreenPolyView);
    m_pkD3DDevice8->SetTransform(D3DTS_PROJECTION, &m_kScreenPolyProj);

    NiTransform kWorld;
    kWorld.m_Rotate = NiMatrix3::IDENTITY;
    kWorld.m_Translate = NiPoint3::ZERO;
    kWorld.m_fScale = 1.0f;
    NiBound kWorldBound;

    NiGeometryBufferData* pkBuffData = pkPoly->GetRendererData();
    assert (pkBuffData);

    DrawPrimitive(NULL, NULL, NULL, kWorld, kWorldBound, pkBuffData);

    // restore the existing projection and view
    m_pkD3DDevice8->SetTransform(D3DTS_VIEW, &m_kD3dView);
    m_pkD3DDevice8->SetTransform(D3DTS_PROJECTION, &m_kD3dProj);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RenderScreenTexture(NiScreenTexture* pkScreenTexture)
{
    if (!m_bSceneOpen || pkScreenTexture == 0 || 
        pkScreenTexture->GetNumScreenRects() == 0)
    {
        return;
    }

    // Grab current set of properties
    NiPropertyState* pkOldProp = m_pkCurrProp;
    NiDynamicEffectState* pkOldEffects = m_pkCurrEffects;

    // Set up special set of properties (with CTD) for screen textures
    if (m_spScreenTexturePropertyState == 0)
    {
        m_spScreenTexturePropertyState = new NiPropertyState;

        // use vertex colors
        NiVertexColorProperty* pkVertex = new NiVertexColorProperty;
        pkVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        pkVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        m_spScreenTexturePropertyState->SetProperty(pkVertex);

        // use alpha blending
        NiAlphaProperty* pkAlpha = new NiAlphaProperty;
        pkAlpha->SetAlphaBlending(true);
        pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        m_spScreenTexturePropertyState->SetProperty(pkAlpha);

        // disable z-buffering
        NiZBufferProperty* pkZBuf = new NiZBufferProperty;
        pkZBuf->SetZBufferTest(false);
        pkZBuf->SetZBufferWrite(false);
        m_spScreenTexturePropertyState->SetProperty(pkZBuf);
    }

    m_spScreenTexturePropertyState->SetProperty(
        pkScreenTexture->GetTexturingProperty()); 

    // Set property state
    m_pkCurrProp = m_spScreenTexturePropertyState;
    m_pkCurrEffects = NULL;

    // Default geometry group
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, 
        pkScreenTexture);

    PackScreenTextureGeomBuffer(pkScreenTexture);

    NiTransform kWorld;
    kWorld.m_Rotate = NiMatrix3::IDENTITY;
    kWorld.m_Translate = NiPoint3::ZERO;
    kWorld.m_fScale = 1.0f;
    NiBound kWorldBound;

    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    assert (pkBuffData);

    DrawPrimitive(NULL, NULL, NULL, kWorld, kWorldBound, pkBuffData);

    // Allow for freeing of screen texture
    m_spScreenTexturePropertyState->SetProperty(
        NiTexturingProperty::GetDefault());

    // Reset original set of properties and effects
    m_pkCurrProp = pkOldProp;
    m_pkCurrEffects = pkOldEffects;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Batch rendering
//---------------------------------------------------------------------------
NiDX8Renderer::BatchedObject* NiDX8Renderer::BatchedObject::ms_pkFreeList 
    = NULL;
//---------------------------------------------------------------------------
NiDX8Renderer::BatchedObject* NiDX8Renderer::BatchedObject::GetNextAvailable()
{
    if (ms_pkFreeList == 0)
    {
        return new BatchedObject;
    }
    else
    {
        BatchedObject* pkBatchedObject = ms_pkFreeList;
        ms_pkFreeList = pkBatchedObject->m_pkNext;
        pkBatchedObject->m_pkNext = NULL;
        return pkBatchedObject;
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BatchedObject::Release()
{
    BatchedObject* pkOldFreeList = ms_pkFreeList;
    ms_pkFreeList = this;
    m_pkNext = pkOldFreeList;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BatchedObject::Purge()
{
    BatchedObject* pkIterator = ms_pkFreeList;
    while (pkIterator)
    {
        BatchedObject* pkNext = pkIterator->m_pkNext;
        delete pkIterator;
        pkIterator = pkNext;
    }
    ms_pkFreeList = NULL;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BeginBatch(NiPropertyState* pkPropertyState,
    NiDynamicEffectState* pkEffectState)
{
    assert (m_pkBatchHead == 0);

    m_bBatchRendering = true;
    m_pkBatchedPropertyState = pkPropertyState;
    m_pkBatchedEffectState = pkEffectState;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::EndBatch()
{
    if (m_pkBatchHead == 0)
    {
        m_spBatchedShader = 0;
        m_pkBatchedPropertyState = 0;
        m_pkBatchedEffectState = 0;
        return;
    }
    
    // Batched objects are expected to have the _same_ render states -
    //   including number of texture passes, skinning, presence of 
    //   normals/colors, etc.  Essentially, transforms and actual vertex
    //   data values are all that can be different.

    // Set up render state for first batched object
    BatchedObject* pkCurrObject = m_pkBatchHead;
    NiGeometryBufferData* pkBuffData = pkCurrObject->m_pkBuffData;
    NiGeometry* pkGeometry = pkCurrObject->m_pkGeometry;
    const NiGeometryData* pkData = pkGeometry->GetModelData();
    const NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    const NiTransform* pkWorld = &pkGeometry->GetWorldTransform();
    const NiBound* pkWorldBound = &pkGeometry->GetWorldBound();

    assert(m_pkBatchedPropertyState);

    if (m_spBatchedShader == NULL)
        return;

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spBatchedShader->PreProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
        *pkWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        m_spBatchedShader = 0;
        m_pkBatchedPropertyState = 0;
        m_pkBatchedEffectState = 0;
        return;
    }

    // Update the pipeline
    uiRet = m_spBatchedShader->UpdatePipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
        *pkWorldBound);

    unsigned int uiRemainingPasses = m_spBatchedShader->FirstPass();
    bool bFirstBoneMatrixUpdate = true;

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        pkCurrObject = m_pkBatchHead;
        pkBuffData = pkCurrObject->m_pkBuffData;
        pkGeometry = pkCurrObject->m_pkGeometry;
        pkData = pkGeometry->GetModelData();
        pkSkinInstance = pkGeometry->GetSkinInstance();
        pkWorld = &pkGeometry->GetWorldTransform();
        pkWorldBound = &pkGeometry->GetWorldBound();

        // Setup the rendering pass
        uiRet = m_spBatchedShader->SetupRenderingPass(pkGeometry, 
            pkSkinInstance, pkBuffData, m_pkBatchedPropertyState, 
            m_pkBatchedEffectState, *pkWorld, *pkWorldBound);

        // For each batched object (or partition)
        while (pkCurrObject)
        {
            pkBuffData = pkCurrObject->m_pkBuffData;
            pkGeometry = pkCurrObject->m_pkGeometry;
            NiSkinPartition::Partition* pkPartition = 
                pkCurrObject->m_pkCurrPartition;
            pkData = pkGeometry->GetModelData();
            pkSkinInstance = pkGeometry->GetSkinInstance();
            pkWorld = &pkGeometry->GetWorldTransform();
            pkWorldBound = &pkGeometry->GetWorldBound();

            if (m_spBatchedShader == m_spDefaultShader && pkPartition &&
                pkPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("NiDX8Renderer::EndBatch> Cannot render "
                    "partition with %d bones without a shader!\n", 
                    pkPartition->m_usBones);

                continue;
            }

            // Set the transformations
            uiRet = m_spBatchedShader->SetupTransformations(pkGeometry, 
                pkSkinInstance, pkPartition, pkBuffData, 
                m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
                *pkWorldBound);

            // Prepare the geometry for rendering
            pkBuffData = m_spBatchedShader->PrepareGeometryForRendering(
                pkGeometry, pkPartition, pkBuffData, m_pkBatchedPropertyState);

            // Set the shader programs
            // This is to give the shader final 'override' authority
            uiRet = m_spBatchedShader->SetupShaderPrograms(pkGeometry, 
                pkSkinInstance, pkPartition, pkBuffData, 
                m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
                *pkWorldBound);

            m_pkRenderState->CommitShaderConstants();

            if (pkBuffData->GetIB())
            {
                unsigned int uiStartIndex = 0;
                for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
                {
                    unsigned int uiPrimitiveCount;
                    if (pkBuffData->GetArrayLengths())
                    {
                        // Assumes multiple arrays mean strips
                        uiPrimitiveCount = 
                            pkBuffData->GetArrayLengths()[i] - 2;
                    }
                    else
                    {
                        assert (pkBuffData->GetNumArrays() == 1);
                        uiPrimitiveCount = pkBuffData->GetTriCount();
                    }

                    m_pkD3DDevice8->DrawIndexedPrimitive(pkBuffData->GetType(), 
                        0, pkBuffData->GetVertCount(), uiStartIndex, 
                        uiPrimitiveCount);

                    uiStartIndex += uiPrimitiveCount + 2;
                }
            }
            else
            {
                m_pkD3DDevice8->DrawPrimitive(pkBuffData->GetType(), 
                    pkBuffData->GetBaseVertexIndex(), 
                    pkBuffData->GetTriCount());
            }

            // Perform any post-rendering steps
            uiRet = m_spBatchedShader->PostRender(pkGeometry, pkSkinInstance, 
                pkPartition, pkBuffData, m_pkBatchedPropertyState, 
                m_pkBatchedEffectState, *pkWorld, *pkWorldBound);

            pkCurrObject = pkCurrObject->m_pkNext;
        }

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spBatchedShader->NextPass();
    }

    // Make sure batched data objects are current
    pkCurrObject = m_pkBatchHead;
    while (pkCurrObject)
    {
        pkCurrObject->m_pkGeometry->GetModelData()->ClearRevisionID();
        pkCurrObject = pkCurrObject->m_pkNext;
    }

    // PostProcess the pipeline
    m_spBatchedShader->PostProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
        *pkWorldBound);

    m_spBatchedShader = 0;

    m_pkBatchedPropertyState = 0;
    m_pkBatchedEffectState = 0;

    m_bBatchRendering = false;

    EmptyBatch();

    // NOTE: This could lead to an issue where is a single object in the
    // batch requires this flag, all objects rendered after it will also
    // normalize the normals!
    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BatchRenderShape(NiTriShape* pkTriShape)
{
    AddToBatch(pkTriShape);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::BatchRenderStrips(NiTriStrips* pkTriStrips)
{
    AddToBatch(pkTriStrips);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::AddToBatch(NiGeometry* pkGeometry)
{
    assert(pkGeometry);

    NiGeometryData* pkData = pkGeometry->GetModelData();
    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    const NiTransform& kWorld = pkGeometry->GetWorldTransform();
    const NiBound& kWorldBound = pkGeometry->GetWorldBound();

    if (m_spBatchedShader == NULL)
    {
        m_spBatchedShader = 
            NiDynamicCast(NiD3DShaderInterface, pkGeometry->GetShader());

        if (m_spBatchedShader == NULL)
            m_spBatchedShader = m_spDefaultShader;
    }

    if (!m_bSceneOpen)
        return;

    if (pkData->GetActiveVertexCount() == 0)
        return;

    bool bHWSkinned = IsHardwareSkinned(pkGeometry, m_spBatchedShader);

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE ||
        (pkSkinInstance != NULL && !bHWSkinned))
    {
        // Dynamic geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, 
            pkData, pkSkinInstance, 0, bHWSkinned, 0, 0);
    }
    else
    {
        // Default geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, 
            pkData, pkSkinInstance, 0, bHWSkinned, 0, 0);
    }

    if (bHWSkinned)
    {
        // Place partitions in batch
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        assert (pkSkinPartition);

        NiSkinPartition::Partition* pkPartitionArray = 
            pkSkinPartition->GetPartitions();
        assert (pkPartitionArray);
    
        unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();
        for (unsigned int i = 0; i < uiNumPartitions; i++)
        {
            BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
            pkBatch->m_pkGeometry = pkGeometry;
            pkBatch->m_pkCurrPartition = &pkPartitionArray[i];
            pkBatch->m_pkBuffData = pkPartitionArray[i].m_pkBuffData;

            pkBatch->m_pkNext = 0;

            if (m_pkBatchTail)
            {
                assert (m_pkBatchHead);
                m_pkBatchTail->m_pkNext = pkBatch;
            }
            else
            {
                assert (!m_pkBatchTail);
                m_pkBatchHead = pkBatch;
            }

            m_pkBatchTail = pkBatch;
        }
    }
    else
    {
        // Place object in batch
        BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
        pkBatch->m_pkGeometry = pkGeometry;
        pkBatch->m_pkCurrPartition = 0;
        pkBatch->m_pkBuffData = pkData->GetRendererData();

        pkBatch->m_pkNext = 0;

        if (m_pkBatchTail)
        {
            assert (m_pkBatchHead);
            m_pkBatchTail->m_pkNext = pkBatch;
        }
        else
        {
            assert (!m_pkBatchTail);
            m_pkBatchHead = pkBatch;
        }

        m_pkBatchTail = pkBatch;
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::EmptyBatch()
{
    BatchedObject* pkBatch = m_pkBatchHead;
    while (pkBatch)
    {
        BatchedObject* pkNextBatch = pkBatch->m_pkNext;
        pkBatch->Release();
        pkBatch = pkNextBatch;
    }
    m_pkBatchHead = 0;
    m_pkBatchTail = 0;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::DrawPrimitive(NiGeometry* pkGeometry, 
    NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, 
    const NiTransform& kWorld, const NiBound& kWorldBound, 
    NiGeometryBufferData* pkBuffData)
{
    NiD3DShaderInterface* pkShader = NULL;
    if (pkGeometry)
    {
        pkShader = 
            NiDynamicCast(NiD3DShaderInterface, pkGeometry->GetShader());
    }
    if (pkShader == 0)
        pkShader = m_spDefaultShader;

    assert(m_pkCurrProp);

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = pkShader->PreProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        return;
    }

    // Update the pipeline
    uiRet = pkShader->UpdatePipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = pkShader->FirstPass();

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = pkShader->SetupRenderingPass(pkGeometry, pkSkinInstance, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, 
            kWorldBound);

        // Set the transformations
        uiRet = pkShader->SetupTransformations(pkGeometry, pkSkinInstance, 
            NULL, pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, 
            kWorldBound);

        // Prepare the geometry for rendering
        pkBuffData = pkShader->PrepareGeometryForRendering(pkGeometry, NULL, 
            pkBuffData, m_pkCurrProp);

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = pkShader->SetupShaderPrograms(pkGeometry, pkSkinInstance, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        m_pkRenderState->CommitShaderConstants();

        if (pkBuffData->GetIB())
        {
            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                if (pkBuffData->GetArrayLengths())
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount = pkBuffData->GetArrayLengths()[i] - 2;
                }
                else
                {
                    assert (pkBuffData->GetNumArrays() == 1);
                    uiPrimitiveCount = pkBuffData->GetTriCount();
                }

                m_pkD3DDevice8->DrawIndexedPrimitive(pkBuffData->GetType(), 
                    0, pkBuffData->GetVertCount(), uiStartIndex, 
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;
            }
        }
        else
        {
            m_pkD3DDevice8->DrawPrimitive(pkBuffData->GetType(), 
                pkBuffData->GetBaseVertexIndex(), pkBuffData->GetTriCount());
        }

        // Perform any post-rendering steps
        uiRet = pkShader->PostRender(pkGeometry, pkSkinInstance, NULL, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = pkShader->NextPass();
    }

    // PostProcess the pipeline
    pkShader->PostProcessPipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::DrawSkinnedPrimitive(NiGeometry* pkGeometry, 
    NiGeometryData* pkData, const NiSkinInstance* pkSkinInstance, 
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    if (!pkSkinInstance)
        return;

    //  Setup the texture coordinate count and normals flag
    //  Do this by checking the first partition
    NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
    assert(pkSkinPartition);

    NiSkinPartition::Partition* pkPartitionArray = 
        pkSkinPartition->GetPartitions();
    assert(pkPartitionArray);

    D3DPRIMITIVETYPE eType = (pkPartitionArray[0].m_usStrips == 0) ? 
        D3DPT_TRIANGLELIST : D3DPT_TRIANGLESTRIP;

    NiD3DShaderInterface* pkShader = NULL;
    if (pkGeometry)
    {
        pkShader = 
            NiDynamicCast(NiD3DShaderInterface, pkGeometry->GetShader());
    }
    if (pkShader == 0)
        pkShader = m_spDefaultShader;

    NiGeometryBufferData* pkBuffData = pkPartitionArray->m_pkBuffData;
    assert(pkBuffData);

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = pkShader->PreProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        return;
    }

    uiRet = pkShader->UpdatePipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();

    unsigned int uiRemainingPasses = pkShader->FirstPass();

    while (uiRemainingPasses != 0)
    {
        uiRet = pkShader->SetupRenderingPass(pkGeometry, pkSkinInstance, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        m_kWorldBound = kWorldBound;

        for (unsigned int uiPartition = 0; uiPartition < uiPartitionCount; 
            uiPartition++)
        {
            NiSkinPartition::Partition* pkCurrPartition = 
                &pkPartitionArray[uiPartition];

            if (pkShader == m_spDefaultShader &&
                pkCurrPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("NiDX8Renderer::DrawSkinnedPrimitive> Cannot render "
                    "partition with %d bones without a shader!\n", 
                    pkCurrPartition->m_usBones);

                continue;
            }

            pkBuffData = pkCurrPartition->m_pkBuffData;

            uiRet = pkShader->SetupTransformations(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);

            pkBuffData = pkShader->PrepareGeometryForRendering(pkGeometry, 
                pkCurrPartition, pkBuffData, m_pkCurrProp);
            if (!pkBuffData)
            {
                assert(0);
                return;
            }

            uiRet = pkShader->SetupShaderPrograms(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);

            m_pkRenderState->CommitShaderConstants();

            //  Render
            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                if (pkBuffData->GetArrayLengths())
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount = pkBuffData->GetArrayLengths()[i] - 2;
                }
                else
                {
                    assert (pkBuffData->GetNumArrays() == 1);
                    uiPrimitiveCount = pkBuffData->GetTriCount();
                }

                m_pkD3DDevice8->DrawIndexedPrimitive(eType, 0, 
                    pkCurrPartition->m_usVertices, uiStartIndex, 
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;
            }

            uiRet = pkShader->PostRender(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);
        }

        pkData->ClearRevisionID();

        uiRemainingPasses = pkShader->NextPass();
    }
    
    pkShader->PostProcessPipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeEffect(NiDynamicEffect* pkEffect)
{
    NiLight* pkLight = NiDynamicCast(NiLight, pkEffect);

    if (pkLight)
        m_pkLightManager->RemoveLight(*pkLight);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeGeometryData(NiGeometryData* pkData)
{
    if (pkData)
    {
        NiGeometryBufferData* pkBuffData = pkData->GetRendererData();

        if (!pkBuffData)
            return;

        // Remove any PrePackObjects using this data
        if (pkBuffData->GetVBChip(0))
        {
            m_kPrecacheCriticalSection.Lock();
            for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
            {
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                PrePackObject* pkPrePack = NULL;
                if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                {
                    PrePackObject* pkPreviousPrePack = NULL;
                    while (pkPrePack != NULL)
                    {
                        if (pkPrePack->m_pkData == pkData)
                        {
                            PrePackObject* pkDelete = pkPrePack;
                            PrePackObject* pkNext = NULL;
                            if (pkPreviousPrePack)
                            {
                                pkPreviousPrePack->m_pkNext = 
                                    pkPrePack->m_pkNext;
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else if (pkPrePack->m_pkNext)
                            {
                                m_kPrePackObjects.SetAt(pkBlock, 
                                    pkPrePack->m_pkNext);
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else
                            {
                                m_kPrePackObjects.RemoveAt(pkBlock);
                            }

                            pkDelete->m_pkNext = NULL;
                            delete pkDelete;

                            pkPrePack = pkNext;
                        }
                        else
                        {
                            pkPreviousPrePack = pkPrePack;
                            pkPrePack = pkPrePack->m_pkNext;
                        }
                    }
                }
            }
            m_kPrecacheCriticalSection.Unlock();
        }

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkData);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    m_pkRenderState->PurgeMaterial(pkMaterial);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeScreenTextureRendererData(
    NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture)
    {
        NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();

        if (!pkBuffData)
            return;

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkScreenTexture);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeScreenPolygon(NiScreenPolygon* pkScreenPolygon)
{
    if (pkScreenPolygon)
    {
        NiGeometryBufferData* pkBuffData = pkScreenPolygon->GetRendererData();

        if (!pkBuffData)
            return;

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkScreenPolygon);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeSkinPartitionRendererData(
    NiSkinPartition* pkSkinPartition)
{
    if (pkSkinPartition)
    {
        NiSkinPartition::Partition* pkPartitions = 
            pkSkinPartition->GetPartitions();

        if (pkPartitions == NULL)
            return;

        NiGeometryBufferData* pkBuffData = pkPartitions->m_pkBuffData;

        if (!pkBuffData)
            return;

        unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();

        // Remove any PrePackObjects using this data
        for (unsigned int ui = 0; ui < uiPartitionCount; ui++)
        {
            pkBuffData = pkPartitions[ui].m_pkBuffData;
            if (pkBuffData->GetVBChip(0))
            {
                m_kPrecacheCriticalSection.Lock();
                for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
                {
                    NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                    PrePackObject* pkPrePack = NULL;
                    if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                    {
                        PrePackObject* pkPreviousPrePack = NULL;
                        while (pkPrePack != NULL)
                        {
                            if (pkPrePack->m_pkPartition == &pkPartitions[ui])
                            {
                                PrePackObject* pkDelete = pkPrePack;
                                PrePackObject* pkNext = NULL;
                                if (pkPreviousPrePack)
                                {
                                    pkPreviousPrePack->m_pkNext = 
                                        pkPrePack->m_pkNext;
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else if (pkPrePack->m_pkNext)
                                {
                                    m_kPrePackObjects.SetAt(pkBlock, 
                                        pkPrePack->m_pkNext);
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else
                                {
                                    m_kPrePackObjects.RemoveAt(pkBlock);
                                }

                                pkDelete->m_pkNext = NULL;
                                delete pkDelete;

                                pkPrePack = pkNext;
                            }
                            else
                            {
                                pkPreviousPrePack = pkPrePack;
                                pkPrePack = pkPrePack->m_pkNext;
                            }
                        }
                    }
                }
                m_kPrecacheCriticalSection.Unlock();
            }
        }

        m_pkGeometryGroupManager->RemoveSkinPartitionFromGroup(
            pkSkinPartition);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeSkinInstance(NiSkinInstance* pkSkinInstance)
{
    D3DMATRIX* pkMatrices = (D3DMATRIX*)pkSkinInstance->GetBoneMatrices();
    delete[] pkMatrices;
    pkSkinInstance->SetBoneMatrices(NULL, 0);

    float* pfS2WW2S = 
        (float*)pkSkinInstance->GetSkinToWorldWorldToSkinMatrix();
    delete [] pfS2WW2S;
    pkSkinInstance->SetSkinToWorldWorldToSkinMatrix(NULL);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeVertexShader(NiD3DVertexShader* pkShader)
{
    if (pkShader->GetShaderHandle() != NULL)
    {
        m_pkRenderState->SetVertexShader(D3DFVF_XYZ);

        m_pkD3DDevice8->DeleteVertexShader(pkShader->GetShaderHandle());
        pkShader->SetShaderHandle(NULL);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgePixelShader(NiD3DPixelShader* pkShader)
{
    if (pkShader->GetShaderHandle() != NULL)
    {
        m_pkRenderState->SetPixelShader(NULL);

        m_pkD3DDevice8->DeletePixelShader(pkShader->GetShaderHandle());
        pkShader->SetShaderHandle(NULL);
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RegisterD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    m_kD3DShaders.AddHead(pkD3DShader);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::ReleaseD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    pkD3DShader->DestroyRendererData();
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PrepareForStreaming(NiObjectNET* pkRoot)
{
    NiD3DController::RemoveBeforeStreaming(pkRoot);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RestoreAfterStreaming()
{
    NiD3DController::AddAfterStreaming();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PurgeAllD3DShaders()
{
    while (!m_kD3DShaders.IsEmpty())
        PurgeD3DShader(m_kD3DShaders.GetHead());
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::LostDeviceRestore()
{
    HRESULT eD3dRet = m_pkD3DDevice8->TestCooperativeLevel();
    if (eD3dRet == D3DERR_DEVICENOTRESET)
    {
        bool bSuccess = Recreate();
        m_bDeviceLost = !bSuccess;
        return bSuccess;
    }
    else if (eD3dRet == D3DERR_DEVICELOST)
    {
        if (m_bDeviceLost == false)
        {
            m_bDeviceLost = true;

            unsigned int uiFuncCount = m_kLostDeviceNotifyFuncs.GetSize();
            for (unsigned int i = 0; i < uiFuncCount; i++)
            {
                LOSTDEVICENOTIFYFUNC pfnFunc = 
                    m_kLostDeviceNotifyFuncs.GetAt(i);
                void* pvData = m_kLostDeviceNotifyFuncData.GetAt(i);
                if (pfnFunc)
                {
                    bool bResult = (*pfnFunc)(pvData);

                    if (bResult == false)
                    {
                        Error("NiDX9Renderer::LostDeviceRestore> "
                            "Lost device notification function failed\n");
                        return false;
                    }
                }
            }
        }
        return false;
    }
    else
    {
        assert (SUCCEEDED(eD3dRet));
        return true;
    }
}
//---------------------------------------------------------------------------
void NiDX8Renderer::Message(const char* pcFormat, ...)
{
#ifdef _DEBUG
    char acMessage[1024];

    strcpy(acMessage, "DX8 MESSAGE: ");

    int iIndex = strlen(acMessage);

    va_list kArgs;
    va_start(kArgs, pcFormat);
    vsprintf(&acMessage[iIndex], pcFormat, kArgs);
    va_end(kArgs);

    NiOutputDebugString(acMessage);
#endif  //#ifdef _DEBUG
}
//---------------------------------------------------------------------------
void NiDX8Renderer::Warning(const char* pcFormat, ...)
{
#ifdef _DEBUG
    char acWarning[1024];

    strcpy(acWarning, "DX8 WARNING: ");

    int iIndex = strlen(acWarning);

    va_list kArgs;
    va_start(kArgs, pcFormat);
    vsprintf(&acWarning[iIndex], pcFormat, kArgs);
    va_end(kArgs);

    NiOutputDebugString(acWarning);
#endif  //#ifdef _DEBUG
}
//---------------------------------------------------------------------------
void NiDX8Renderer::Error(const char* pcFormat, ...)
{
#ifdef _DEBUG
    char acError[1024];

    strcpy(acError, "DX8 ERROR: ");

    int iIndex = strlen(acError);

    va_list kArgs;
    va_start(kArgs, pcFormat);
    vsprintf(&acError[iIndex], pcFormat, kArgs);
    va_end(kArgs);

    NiOutputDebugString(acError);
#endif  //#ifdef _DEBUG
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PackGeometryBuffer(NiGeometryBufferData* pkBuffData,
    NiGeometryData* pkData, NiSkinInstance* pkSkinInstance,
    NiD3DShaderDeclaration* pkShaderDecl, NiRendererExtraData* pkExtraData,
    bool bForce)
{
    assert (pkSkinInstance == 0 || 
        pkSkinInstance->GetSkinPartition() == 0 ||
        (GetFlags() & CAPS_HARDWARESKINNING) == 0 ||
        m_bSWVertexSwitchable); 

    if (!pkBuffData || !pkData)
        return false;

    bool bVBChipsValid = pkBuffData->IsVBChipValid();

    if (!bForce && bVBChipsValid && 
        pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        return true;
    }

    unsigned int uiT = pkData->GetTextureSets();
    bool bNorms = (pkData->GetNormals() != NULL);

    unsigned int uiFlags = pkBuffData->GetFlags();
    SetHasNormalsFromFlags(bNorms, uiFlags);
    SetNumUVsInFlags(uiT, uiFlags);
    pkBuffData->SetFlags(uiFlags);
    
    unsigned short usVertexCount = pkData->GetActiveVertexCount();
    unsigned short usMaxVertexCount = pkData->GetVertexCount();
    unsigned short usTriCount;
    unsigned short usMaxTriCount;
    unsigned int uiIndexCount;
    unsigned int uiMaxIndexCount;
    const unsigned short* pusIndexArray = NULL;
    const unsigned short* pusArrayLengths = NULL;
    unsigned short usArrayCount;

    if (NiIsKindOf(NiTriShapeData, pkData))
    {
        NiTriShapeData* pkTSData = (NiTriShapeData*)pkData;

        usTriCount = pkTSData->GetActiveTriangleCount();
        usMaxTriCount = pkTSData->GetTriangleCount();

        pusIndexArray = pkTSData->GetTriList();
        pusArrayLengths = NULL;
        usArrayCount = 1;

        uiIndexCount = 3 * usTriCount;
        uiMaxIndexCount = 3 * usMaxTriCount;
    }
    else if (NiIsKindOf(NiTriStripsData, pkData))
    {
        NiTriStripsData* pkTSData = (NiTriStripsData*)pkData;

        usTriCount = pkTSData->GetActiveTriangleCount();
        usMaxTriCount = pkTSData->GetTriangleCount();

        pusIndexArray = pkTSData->GetStripLists();
        pusArrayLengths = pkTSData->GetStripLengths();
        usArrayCount = pkTSData->GetStripCount();

        uiIndexCount = usTriCount + 2 * usArrayCount;
        uiMaxIndexCount = usMaxTriCount + 2 * usArrayCount;
    }
    else
    {
        assert (false);
    }

    unsigned int uiNumStreams = 
        (pkShaderDecl ? pkShaderDecl->GetStreamCount() : 1);

    // Handle software skinning case
    unsigned short usDirtyFlags = pkData->GetRevisionID();
    if (pkSkinInstance != NULL &&
        (pkSkinInstance->GetFrameID() != m_pkVBManager->GetFrameID()))
    {
        // This is the first time this software-skinned object has been 
        // rendered this frame, so ensure vertices and normals get packed. 
        // This way, if the object is rendered in the first pass as a 
        // shadow map, we won't have to redeform for the second rendering 
        // pass.
        usDirtyFlags |= 
            (NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK);

        pkSkinInstance->SetFrameID(m_pkVBManager->GetFrameID());
    }

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE || bForce)
        usDirtyFlags = NiGeometryData::DIRTY_MASK;

    if (bVBChipsValid)
    {
        // Packed buffer already exists - check stream count
        if (uiNumStreams != pkBuffData->GetStreamCount())
        {
            pkBuffData->SetStreamCount(uiNumStreams);
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }
    }
    else
    {
        // Packed buffer does not yet exist
        for (unsigned int i = 0; i < uiNumStreams; i++)
            pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, i);

        pkBuffData->SetStreamCount(uiNumStreams);
        pkBuffData->SetBaseVertexIndex(0);
        usDirtyFlags = NiGeometryData::DIRTY_MASK;
    }

    pkBuffData->SetVertCount(usVertexCount, usMaxVertexCount);
    pkBuffData->SetIndices(usTriCount, usMaxTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);

    // Vertex buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer triangles
    // are used.
    if ((usDirtyFlags & ~NiTriBasedGeomData::TRIANGLE_INDEX_MASK) != 0)
    {
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(i);
            NiVBChip* pkSrcVBChip = NULL;

            if (pkShaderDecl)
            {
                pkSrcVBChip = pkShaderDecl->PackUntransformedVB(pkData, 
                    pkSkinInstance, 0, pkExtraData, usDirtyFlags, 
                    pkExistingVBChip, i);
            }

            //  Pack via the standard method on failure
            if (pkSrcVBChip == NULL && uiNumStreams == 1)
            {
                pkSrcVBChip = m_pkVBManager->PackUntransformedVB(pkData,
                    pkSkinInstance, usDirtyFlags, pkExistingVBChip);
            }

            if (pkSrcVBChip == NULL)
            {
                // Packing VB failed for some reason
                return false;
            }
        }
    }

    // Index buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer triangles
    // are used.
    if (pusIndexArray != NULL && 
        (usDirtyFlags & (NiTriBasedGeomData::TRIANGLE_INDEX_MASK | 
        NiTriBasedGeomData::TRIANGLE_COUNT_MASK)) != 0)
    {
        LPDIRECT3DINDEXBUFFER8 pkExistingIB = pkBuffData->GetIB();
        unsigned int uiIBSize = pkBuffData->GetIBSize();

        LPDIRECT3DINDEXBUFFER8 pkSrcIB = m_pkIBManager->PackBuffer(
            pusIndexArray, uiIndexCount, uiMaxIndexCount, pkExistingIB, 
            uiIBSize, D3DPOOL_MANAGED, 
            (pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0));

        if (pkSrcIB == NULL)
        {
            // Packing IB failed for some reason
            return false;
        }

        if (pkExistingIB != pkSrcIB)
        {
            pkBuffData->RemoveIB();
            pkBuffData->SetIB(pkSrcIB, uiIndexCount, uiIBSize);
        }
    }
    
    pkData->ClearRevisionID();

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PackSkinnedGeometryBuffer(
    NiGeometryBufferData* pkBuffData, NiGeometryData* pkData,
    const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition,
    NiD3DShaderDeclaration* pkShaderDecl, NiRendererExtraData* pkExtraData,
    bool bForce)
{
    assert (pkSkin && pkPartition);

    if (!pkBuffData || !pkData)
        return false;

    bool bVBChipsValid = pkBuffData->IsVBChipValid();

    if (!bForce && bVBChipsValid && 
        pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        return true;
    }

    unsigned int uiT = pkData->GetTextureSets();
    bool bNorms = (pkData->GetNormals() != NULL);

    unsigned int uiFlags = pkBuffData->GetFlags();
    SetHasNormalsFromFlags(bNorms, uiFlags);
    SetNumUVsInFlags(uiT, uiFlags);
    pkBuffData->SetFlags(uiFlags);
    
    unsigned short usVertexCount = pkPartition->m_usVertices;
    unsigned short usTriCount = pkPartition->m_usTriangles;
    unsigned int uiIndexCount;
    const unsigned short* pusIndexArray = pkPartition->m_pusTriList;
    const unsigned short* pusArrayLengths = pkPartition->m_pusStripLengths;
    unsigned short usArrayCount = pkPartition->m_usStrips;
    assert (pusIndexArray);

    if (usArrayCount == 0)
    {
        uiIndexCount = 3 * usTriCount;
        usArrayCount = 1;
        assert (pusArrayLengths == NULL);
    }
    else // (usArrayCount != 0)
    {
        uiIndexCount = usTriCount + 2 * usArrayCount;
        assert (pusArrayLengths);
    }

    unsigned int uiNumStreams = 
        (pkShaderDecl ? pkShaderDecl->GetStreamCount() : 1);

    unsigned short usDirtyFlags = pkData->GetRevisionID();
    NiGeometryData::Consistency eConst = pkData->GetConsistency();
    if (eConst == NiGeometryData::VOLATILE || bForce)
        usDirtyFlags = NiGeometryData::DIRTY_MASK;

    if (bVBChipsValid)
    {
        // Packed buffer already exists - check stream count
        if (uiNumStreams != pkBuffData->GetStreamCount())
        {
            pkBuffData->SetStreamCount(uiNumStreams);
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }
    }
    else
    {
        // Packed buffer does not yet exist
        for (unsigned int i = 0; i < uiNumStreams; i++)
            pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, i);

        pkBuffData->SetStreamCount(uiNumStreams);
        pkBuffData->SetBaseVertexIndex(0);
        usDirtyFlags = NiGeometryData::DIRTY_MASK;
    }
    
    pkBuffData->SetVertCount(usVertexCount, usVertexCount);
    pkBuffData->SetIndices(usTriCount, usTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);

    // Vertex buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer triangles
    // are used.
    if ((usDirtyFlags & ~NiTriBasedGeomData::TRIANGLE_INDEX_MASK) != 0)
    {
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(i);
            NiVBChip* pkSrcVBChip = NULL;

            if (pkShaderDecl)
            {
                pkSrcVBChip = pkShaderDecl->PackUntransformedVB(pkData, 
                    (NiSkinInstance*)pkSkin, pkPartition, pkExtraData, 
                    usDirtyFlags, pkExistingVBChip, i);
            }
        
            //  Pack via the standard method on failure
            if (pkSrcVBChip == NULL && uiNumStreams == 1)
            {
                pkSrcVBChip = m_pkVBManager->PackSkinnedVB(pkData, 
                    pkSkin, pkPartition, usDirtyFlags, pkExistingVBChip);
            }

            if (pkSrcVBChip == NULL)
            {
                // Packing VB failed for some reason
                return false;
            }
        }
    }

    // Index buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer triangles
    // are used.
    if ((usDirtyFlags & (NiTriBasedGeomData::TRIANGLE_INDEX_MASK | 
        NiTriBasedGeomData::TRIANGLE_COUNT_MASK)) != 0)
    {
        LPDIRECT3DINDEXBUFFER8 pkExistingIB = pkBuffData->GetIB();
        unsigned int uiIBSize = pkBuffData->GetIBSize();

        LPDIRECT3DINDEXBUFFER8 pkSrcIB = m_pkIBManager->PackBuffer(
            pusIndexArray, uiIndexCount, uiIndexCount, pkExistingIB, 
            uiIBSize, D3DPOOL_MANAGED, 
            (pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0));

        if (pkSrcIB == NULL)
        {
            // Packing IB failed for some reason
            return false;
        }

        if (pkExistingIB != pkSrcIB)
        {
            pkBuffData->RemoveIB();
            pkBuffData->SetIB(pkSrcIB, uiIndexCount, uiIBSize);
        }
    }

    // Don't clear revision ID, since other partitions will need to be packed
    // as well, using the same geometry data object

    return true;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PackScreenPolyGeomBuffer(NiScreenPolygon* pkScreenPoly,
    float fDepthMin, float fDepthRange)
{
    if (pkScreenPoly == NULL)
        return;

    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    assert (pkBuffData);

    bool bVBChipsValid = pkBuffData->IsVBChipValid();

    unsigned int uiFlags = pkBuffData->GetFlags();
    SetHasNormalsFromFlags(false, uiFlags);
    SetNumUVsInFlags(pkScreenPoly->GetTextures() ? 1 : 0, uiFlags);

    pkBuffData->SetStreamCount(1);
    pkBuffData->SetFlags(uiFlags);

    unsigned short usVertexCount = pkScreenPoly->GetVertexCount();

    unsigned short usDirtyFlags = pkScreenPoly->GetRevisionID();

    if (!bVBChipsValid)
    {
        pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, 0);

        pkBuffData->SetBaseVertexIndex(0);

        usDirtyFlags = NiScreenPolygon::VERTEX_MASK | 
            NiScreenPolygon::COLOR_MASK | 
            NiScreenPolygon::TEXTURE_MASK;
    }
    else if (pkBuffData->GetGeometryGroup()->IsDynamic())
    {
        usDirtyFlags = NiScreenPolygon::VERTEX_MASK | 
            NiScreenPolygon::COLOR_MASK | 
            NiScreenPolygon::TEXTURE_MASK;
    }

    // Vertex buffers
    pkBuffData->SetVertCount(usVertexCount, usVertexCount);
    pkBuffData->SetIndices(usVertexCount - 2, usVertexCount - 2, 
        NULL, NULL, 1);

    if (usDirtyFlags != 0)
    {
        NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(0);

        //  We need to create them...
        NiVBChip* pkSrcVBChip = m_pkVBManager->PackScreenPolyVB(pkScreenPoly, 
            fDepthMin, fDepthRange, usDirtyFlags, pkExistingVBChip);

        if (pkSrcVBChip == NULL)
        {
            // Packing VB failed for some reason
            return;
        }
    }

    pkScreenPoly->ClearRevisionID();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PackScreenTextureGeomBuffer(
    NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture == NULL)
        return;

    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    assert (pkBuffData);

    bool bVBChipsValid = pkBuffData->IsVBChipValid();

    unsigned int uiFlags = pkBuffData->GetFlags();
    SetHasNormalsFromFlags(false, uiFlags);
    SetNumUVsInFlags(1, uiFlags);

    pkBuffData->SetStreamCount(1);
    pkBuffData->SetFlags(uiFlags);

    unsigned short usDirtyFlags = pkScreenTexture->GetRevisionID();

    if (!bVBChipsValid)
    {
        pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, 0);

        pkBuffData->SetBaseVertexIndex(0);

        usDirtyFlags = NiScreenTexture::EVERYTHING_MASK;
    }
    else if (pkBuffData->GetGeometryGroup()->IsDynamic())
    {
        usDirtyFlags = NiScreenTexture::EVERYTHING_MASK;
    }

    // Vertex buffers and index buffers
    if (usDirtyFlags != 0)
    {
        PackScreenTextureBuffers(pkScreenTexture, usDirtyFlags);
    }

    pkScreenTexture->ClearRevisionID();
}
//---------------------------------------------------------------------------
void NiDX8Renderer::PackScreenTextureBuffers(
    NiScreenTexture* pkScreenTexture, unsigned short usDirtyFlags)
{
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    assert (pkBuffData);

    const unsigned short usNumScreenRects = 
        pkScreenTexture->GetNumScreenRects();
    const unsigned short usVertexCount = 4 * usNumScreenRects;
    const unsigned int uiIndexCount = usVertexCount * 3 / 2;

    bool bNumRectsDirty = 
        (usDirtyFlags & NiScreenTexture::RECTANGLE_COUNT_MASK) != 0;
    
    pkBuffData->SetVertCount(usVertexCount, usVertexCount);
    pkBuffData->SetIndices(2 * usNumScreenRects, 2 * usNumScreenRects, 
        NULL, NULL, 1);

    // Vertex buffers
    NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(0);
    if (bNumRectsDirty)
    {
        if (usVertexCount > m_usNumScreenTextureVerts)
        {
            delete[] m_pkScreenTextureVerts;
            delete[] m_pkScreenTextureColors;
            delete[] m_pkScreenTextureTexCoords;
            m_pkScreenTextureVerts = new NiPoint2[usVertexCount];
            m_pkScreenTextureColors = new NiColorA[usVertexCount];
            m_pkScreenTextureTexCoords = new NiPoint2[usVertexCount];
            m_usNumScreenTextureVerts = usVertexCount;
        }

        if (pkExistingVBChip && (usVertexCount > 
            pkExistingVBChip->GetSize() / pkBuffData->GetVertexStride(0)))
        {
            // Need to repack everything - don't know what's in the new rects
            usDirtyFlags = NiScreenTexture::EVERYTHING_MASK;
        }
    }

    if ((usDirtyFlags | ~NiScreenTexture::RECTANGLE_COUNT_MASK) != 0)
    {
        // Fill screen texture arrays
        unsigned short i = 0;
        for (; i < usNumScreenRects; i++)
        {
            const NiScreenTexture::ScreenRect& kScreenRect = 
                pkScreenTexture->GetScreenRect(i);
            unsigned short usTexWidth = 
                pkScreenTexture->GetTexture()->GetWidth();
            unsigned short usTexHeight = 
                pkScreenTexture->GetTexture()->GetHeight();

            // Ensure screen location is on screen
            int iScreenWidth = m_pkCurrRenderTarget->GetWidth();
            short sPixLeft = kScreenRect.m_sPixLeft;
            while (sPixLeft < 0)
                sPixLeft += iScreenWidth;
            while (sPixLeft >= iScreenWidth)
                sPixLeft -= iScreenWidth;

            int iScreenHeight = m_pkCurrRenderTarget->GetHeight();
            short sPixTop = kScreenRect.m_sPixTop;
            while (sPixTop < 0)
                sPixTop += iScreenHeight;
            while (sPixTop >= iScreenHeight)
                sPixTop -= iScreenHeight;

            float fScreenLeft = (float)sPixLeft - 0.5f;
            float fScreenTop = (float)sPixTop - 0.5f;
            float fScreenRight = fScreenLeft + 
                (float)kScreenRect.m_usPixWidth;
            float fScreenBottom = fScreenTop + 
                (float)kScreenRect.m_usPixHeight;
            float fInverseU = 1.0f / (float)usTexWidth;
            float fInverseV = 1.0f / (float)usTexHeight;
            float fTexLeft = fInverseU * ((float)kScreenRect.m_usTexLeft);
            float fTexTop = fInverseV * ((float)kScreenRect.m_usTexTop);
            float fTexRight = fTexLeft + 
                fInverseU * (float)kScreenRect.m_usPixWidth;
            float fTexBottom = fTexTop + 
                fInverseV * (float)kScreenRect.m_usPixHeight;

            for (unsigned short j = 0; j < 4; j++)
            {
                unsigned short usIndex = i * 4 + j;
                m_pkScreenTextureVerts[usIndex].x = 
                    (j / 2 == 0 ? fScreenLeft : fScreenRight);
                m_pkScreenTextureVerts[usIndex].y = 
                    (j % 2 == 0 ? fScreenTop : fScreenBottom);
                m_pkScreenTextureColors[usIndex] = kScreenRect.m_kColor;
                m_pkScreenTextureTexCoords[usIndex].x = 
                    (j / 2 == 0 ? fTexLeft : fTexRight);
                m_pkScreenTextureTexCoords[usIndex].y = 
                    (j % 2 == 0 ? fTexTop : fTexBottom);
            }
        }

        //  Grab a screen poly vertex buffer and pack it...

        NiVBChip* pkSrcChip = m_pkVBManager->PackTransformedVB(pkBuffData, 
            usVertexCount, m_pkScreenTextureVerts, m_pkScreenTextureColors, 
            m_pkScreenTextureTexCoords, usDirtyFlags, pkExistingVBChip);

        if (pkSrcChip == NULL)
        {
            // Packing VB failed for some reason
            return;
        }
    }

    // Index buffers
    if (bNumRectsDirty)
    {
        if (uiIndexCount > m_uiNumScreenTextureIndices)
        {
            delete[] m_pusScreenTextureIndices;
            m_pusScreenTextureIndices = new unsigned short[uiIndexCount];
            m_uiNumScreenTextureIndices = uiIndexCount;

            unsigned short usIndex = 0;
            for (unsigned int i = 0; i < usVertexCount; i += 4)
            {
                m_pusScreenTextureIndices[usIndex++] = i;
                m_pusScreenTextureIndices[usIndex++] = i + 1;
                m_pusScreenTextureIndices[usIndex++] = i + 2;
                m_pusScreenTextureIndices[usIndex++] = i + 2;
                m_pusScreenTextureIndices[usIndex++] = i + 1;
                m_pusScreenTextureIndices[usIndex++] = i + 3;
            }
        }

        LPDIRECT3DINDEXBUFFER8 pkExistingIB = pkBuffData->GetIB();
        unsigned int uiIBSize = pkBuffData->GetIBSize();

        LPDIRECT3DINDEXBUFFER8 pkSrcIB = m_pkIBManager->PackBuffer(
            m_pusScreenTextureIndices, uiIndexCount, uiIndexCount, 
            pkExistingIB, uiIBSize, D3DPOOL_MANAGED, 
            (pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0));

        if (pkExistingIB != pkSrcIB)
        {
            pkBuffData->RemoveIB();
            pkBuffData->SetIB(pkSrcIB, uiIndexCount, uiIBSize);
        }
    }
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PrePackGeometryBuffer(NiGeometry* pkGeom, 
    NiGeometryData* pkData, unsigned short usTriCount, 
    unsigned short usMaxTriCount, const unsigned short* pusIndexArray, 
    const unsigned short* pusArrayLengths, unsigned short usArrayCount,
    unsigned int uiFlags, void* pvExtraData, 
    NiD3DShaderDeclaration* pkShaderDecl, NiRendererExtraData* pkExtraData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    assert (pkBuffData);
    if (pkBuffData->IsVBChipValid())
    {
        //  Already packed?
        return true;
    }

    unsigned short usVertexCount = pkData->GetActiveVertexCount();
    unsigned short usMaxVertexCount = pkData->GetVertexCount();

    pkBuffData->SetVertCount(usVertexCount, usMaxVertexCount);
    pkBuffData->SetIndices(usTriCount, usMaxTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);
    
    bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, NULL, 
        pkShaderDecl, uiFlags);

    if (bSuccess)
    {
        unsigned int uiNumStreams = pkBuffData->GetStreamCount();
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            // Each stream gets its own PrePack object
            NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

            PrePackObject* pkPrePack = new PrePackObject;
            pkPrePack->m_pkData = pkData;
            pkPrePack->m_pkSkin = NULL;
            pkPrePack->m_pkPartition = NULL;
            pkPrePack->m_uiFlags = uiFlags;
            pkPrePack->m_pvExtraData = pvExtraData;
            pkPrePack->m_pkShaderDecl = pkShaderDecl;
            pkPrePack->m_pkExtraData = pkExtraData;
            pkPrePack->m_uiBonesPerPartition = 0;
            pkPrePack->m_uiBonesPerVertex = 0;

            pkPrePack->m_pkBuffData = pkBuffData;
            pkPrePack->m_uiStream = i;

            PrePackObject* pkCurrentPrePack;
            if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                pkPrePack->m_pkNext = pkCurrentPrePack;
            else
                pkPrePack->m_pkNext = NULL;

            m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
        }
    }

    return bSuccess;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::PrePackSkinnedGeometryBuffer(NiGeometry* pkGeom,
    NiGeometryData* pkData, NiSkinInstance* pkSkin, unsigned int uiFlags, 
    void* pvExtraData, NiD3DShaderDeclaration* pkShaderDecl, 
    NiRendererExtraData* pkExtraData, unsigned int uiBonesPerPartition, 
    unsigned int uiBonesPerVertex)
{
    // Check for hardware skinning - should not prepack skinned if software
    assert (IsHardwareSkinned(pkGeom));

    // The assertion should prevent non-hardware skinned code from coming
    // down this path, but add a quick-out just in case
    if (pkSkin == NULL || pkSkin->GetSkinPartition() == NULL || 
        ((GetFlags() & CAPS_HARDWARESKINNING) == 0 &&
        m_bSWVertexSwitchable == false))
    {
        return false;
    }

    //  Check partition for packing
    NiSkinPartition* pkSkinPartition = pkSkin->GetSkinPartition();
    assert (pkSkinPartition);
    NiSkinPartition::Partition* pkPartitionArray = 
        pkSkinPartition->GetPartitions();
    unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();

    bool bReturn = true;
    for (unsigned int uiPartition = 0; uiPartition < uiNumPartitions; 
        uiPartition++)
    {
        NiSkinPartition::Partition* pkCurrPartition = 
            &pkPartitionArray[uiPartition];
        assert(pkCurrPartition);

        NiGeometryBufferData* pkBuffData = pkCurrPartition->m_pkBuffData;
        if (pkBuffData->IsVBChipValid())
        {
            //  Already packed?
            continue;
        }

        unsigned short usVertexCount = pkCurrPartition->m_usVertices;
        unsigned short usTriCount = pkCurrPartition->m_usTriangles;
        const unsigned short* pusIndexArray = 
            pkCurrPartition->m_pusTriList;
        const unsigned short* pusArrayLengths = 
            pkCurrPartition->m_pusStripLengths;
        unsigned short usArrayCount = pkCurrPartition->m_usStrips;

        pkBuffData->SetVertCount(usVertexCount, usVertexCount);
        pkBuffData->SetIndices(usTriCount, usTriCount, pusIndexArray, 
            pusArrayLengths, (usArrayCount == 0 ? 1 : usArrayCount));

        bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, 
            pkCurrPartition, pkShaderDecl, uiFlags);

        if (bSuccess)
        {
            unsigned int uiNumStreams = pkBuffData->GetStreamCount();
            for (unsigned int i = 0; i < uiNumStreams; i++)
            {
                // Each stream gets its own PrePack object
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

                PrePackObject* pkPrePack = new PrePackObject;
                pkPrePack->m_pkData = pkData;
                pkPrePack->m_pkSkin = pkSkin;
                pkPrePack->m_pkPartition = pkCurrPartition;
                pkPrePack->m_uiFlags = uiFlags;
                pkPrePack->m_pvExtraData = pvExtraData;
                pkPrePack->m_pkShaderDecl = pkShaderDecl;
                pkPrePack->m_pkExtraData = pkExtraData;
                pkPrePack->m_uiBonesPerPartition = uiBonesPerPartition;
                pkPrePack->m_uiBonesPerVertex = uiBonesPerVertex;
                pkPrePack->m_pkNext = NULL;

                pkPrePack->m_pkBuffData = pkBuffData;
                pkPrePack->m_uiStream = i;

                PrePackObject* pkCurrentPrePack;
                if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                    pkPrePack->m_pkNext = pkCurrentPrePack;
                else
                    pkPrePack->m_pkNext = NULL;

                m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
            }
        }
        else
        {
            bReturn = false;
        }
    }

    return bReturn;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::ReservePrepackedBufferSpace(
    NiGeometryBufferData* pkBuffData, NiGeometryData* pkData, 
    NiSkinPartition::Partition* pkPartition, 
    NiD3DShaderDeclaration* pkShaderDecl, unsigned int uiFlags)
{
    assert (pkBuffData && pkData);

    unsigned int uiFVF = 0;
    NiD3DVertexDeclaration hDeclaration = NULL;
    unsigned int uiNumStreams = 0;
    unsigned int uiVertexStride = 0;
    unsigned int uiPosOffset, uiWeightOffset, uiNormOffset, uiColorOffset, 
        uiTexOffset;

    bool bValid = false;
    if (pkShaderDecl)
    {
        bValid = pkShaderDecl->GenerateVertexParameters(hDeclaration, 
            uiNumStreams);
    }

    if (!bValid)
    {
        if (pkPartition)
        {
            // Ensure partition doesn't have too many bones
            if (pkPartition->m_usBones > HW_BONE_LIMIT)
                return false;
        }

        uiNumStreams = 1;
        m_pkVBManager->GenerateVertexParameters(pkData, pkPartition, uiFVF, 
            uiVertexStride, uiPosOffset, uiWeightOffset, uiNormOffset, 
            uiColorOffset, uiTexOffset);
    }

    pkBuffData->SetStreamCount(uiNumStreams);
    if (uiFVF)
    {
        pkBuffData->SetFVF(uiFVF);
        pkBuffData->SetVertexStride(0, uiVertexStride);
    }
    else
    {
        pkBuffData->SetVertexDeclaration(hDeclaration);
        for (unsigned int i = 0; i < uiNumStreams; i++)
            pkBuffData->SetVertexStride(i, pkShaderDecl->GetVertexStride(i));
    }

    unsigned int uiBufferFlags = pkBuffData->GetFlags();
    unsigned int uiT = pkData->GetTextureSets();
    bool bNorms = (pkData->GetNormals() != NULL);

    SetHasNormalsFromFlags(bNorms, uiBufferFlags);
    SetNumUVsInFlags(uiT, uiBufferFlags);
    pkBuffData->SetFlags(uiBufferFlags);
    
    if (pkShaderDecl && m_bSWVertexCapable)
        pkBuffData->SetSoftwareVP(pkShaderDecl->GetSoftwareVertexProcessing());

    for (unsigned int i = 0; i < uiNumStreams; i++)
    {
        if (!m_pkVBManager->AllocateBufferSpace(pkBuffData, i))
        {
            // Clear out existing chips
            while (i > 0)
                pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, i--);

            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateSourceTextureRendererData(
    NiSourceTexture* pkTexture)
{
    m_kSourceDataCriticalSection.Lock();
    NiDX8TextureData* pkData = 
        (NiDX8TextureData*)(pkTexture->GetRendererData());

    if (!pkData)
        pkData = NiDX8SourceTextureData::Create(pkTexture, this); 
    m_kSourceDataCriticalSection.Unlock();

    if (!pkData)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateRenderedTextureRendererData(
    NiRenderedTexture* pkTexture)
{
    NiDX8RenderedTextureData* pkData = 
        (NiDX8RenderedTextureData*)pkTexture->GetRendererData();
    if (pkData)
        return true;

    pkData = NiDX8RenderedTextureData::Create(pkTexture, this); 
    if (!pkData)
        return false;

    m_kRenderedTextures.SetAt(pkTexture, pkData);

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateRenderedCubeMapRendererData(
    NiRenderedCubeMap* pkTexture)
{
    NiDX8RenderedCubeMapData* pkData = 
        (NiDX8RenderedCubeMapData*)pkTexture->GetRendererData();
    if (pkData)
        return true;

    pkData = NiDX8RenderedCubeMapData::Create(pkTexture, this); 
    if (!pkData)
        return false;

    m_kRenderedCubeMaps.SetAt(pkTexture, pkData);

    return true;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateSourceCubeMapRendererData(
    NiSourceCubeMap* pkTexture)
{
    m_kSourceDataCriticalSection.Lock();
    NiDX8TextureData* pkData 
        = (NiDX8TextureData*)pkTexture->GetRendererData();

    if (pkData)
        return true;

    pkData = NiDX8SourceCubeMapData::Create(pkTexture, this); 
    m_kSourceDataCriticalSection.Unlock();
    if (!pkData)
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::CreatePaletteRendererData(NiPalette* pkPalette)
{
    // Palettes not supported directly due to poor support in DX8 (one pal
    // per device, rather than one per texture stage)
    /* */
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::CreateBltSourceRendererData(NiBltSource* pkBlt)
{
    NiDX8BltSourceData* pkBltData;
        
    m_kSourceDataCriticalSection.Lock();
    pkBltData = (NiDX8BltSourceData*)pkBlt->GetRendererData();
    if (!pkBltData)
        pkBltData = NiDX8BltSourceData::Create(pkBlt, this);
    m_kSourceDataCriticalSection.Unlock();

    if (pkBltData)
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RemoveRenderedCubeMapData(NiRenderedCubeMap* pkCubeMap)
{
    pkCubeMap->SetRendererData(NULL);
    m_kRenderedCubeMaps.RemoveAt(pkCubeMap);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::RemoveRenderedTextureData(NiRenderedTexture* pkTexture)
{
    pkTexture->SetRendererData(NULL);
    m_kRenderedTextures.RemoveAt(pkTexture);
}
//---------------------------------------------------------------------------
void NiDX8Renderer::CreatePixelFormatArray(NiDX8PixelFormat** ppkFormatArray,
    unsigned int uiUsage, D3DRESOURCETYPE eType)
{
    assert(m_pkCurrOnscreenRenderTarget);

    NiPixelFormat* pkPixFmt;
    NiDX8PixelFormat* pkDX8PixFmt;
    for (unsigned int ui = 0; ui < TEX_NUM; ui++)
    {
        switch (ui)
        {
        case TEX_RGB555:
            {
                pkPixFmt = new NiPixelFormat(0x7C00, 0x03E0, 0x001F, 0, 16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_RGB565:
            {
                pkPixFmt = new NiPixelFormat(0xF800, 0x07E0, 0x001F, 0, 16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_RGBA5551:
            {
                pkPixFmt = new NiPixelFormat(0x7C00, 0x03E0, 0x001F, 0x8000, 
                    16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_RGBA4444:
            {
                pkPixFmt = new NiPixelFormat(0x0F00, 0x00F0, 0x000F, 0xF000, 
                    16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_RGBA8888:
            {
                pkPixFmt = new NiPixelFormat(0x00ff0000, 0x0000ff00, 
                    0x000000ff, 0xff000000, 32);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_PAL8:
        case TEX_PALA8:
            {
                // We do not support palettes in HW on DX8, as the DX8 
                // support for them is not good - only one per device,
                // rather than one per texture stage
                pkPixFmt = NULL;
                pkDX8PixFmt = NULL;
            }
            break;
        case TEX_COMPRESS1:
            {
                pkPixFmt = new NiPixelFormat(NiPixelFormat::COMPRESS1);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_COMPRESS3:
            {
                pkPixFmt = new NiPixelFormat(NiPixelFormat::COMPRESS3);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_COMPRESS5:
            {
                pkPixFmt = new NiPixelFormat(NiPixelFormat::COMPRESS5);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_BUMP88:
            {
                pkPixFmt = new NiPixelFormat(0x00ff, 0xff00, 0x0000, 16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_BUMPLUMA556:
            {
                pkPixFmt = new NiPixelFormat(0x001f, 0x03e0, 0xfc00, 16);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_BUMPLUMA888:
            {
                pkPixFmt = new NiPixelFormat(0x000000ff, 0x0000ff00, 
                    0x00ff0000, 32);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        case TEX_RGB888:
        case TEX_DEFAULT:
            {
                pkPixFmt = new NiPixelFormat(0x00ff0000, 0x0000ff00, 
                    0x000000ff, 0, 32);
                assert(pkPixFmt);
                pkDX8PixFmt = new NiDX8PixelFormat(*pkPixFmt);
                assert(pkDX8PixFmt);
                pkDX8PixFmt->SetExtraData(ui);
            }
            break;
        }

        if (pkPixFmt && pkDX8PixFmt)
        {
            delete ppkFormatArray[ui];

            if (ms_pkD3D8->CheckDeviceFormat(m_uiAdapter, m_eDevType,
                m_eAdapterFormat, 0, eType, pkDX8PixFmt->GetD3DFormat()))
            {
                delete pkDX8PixFmt;
                pkDX8PixFmt = NULL;
            }

            ppkFormatArray[ui] = pkDX8PixFmt;
            delete pkPixFmt;
        }
    }
}
//---------------------------------------------------------------------------
unsigned char NiDX8Renderer::GetD3DFormatSize(D3DFORMAT eFormat)
{
    unsigned int uiValue = (unsigned int)eFormat;
    if (uiValue >= D3DFORMATSIZECOUNT)
        return 0;
    else
        return ms_aucD3DFormatSizes[uiValue];
}
//---------------------------------------------------------------------------
const NiDX8SystemDesc* NiDX8Renderer::GetSystemDesc()
{
    if (ms_pkSystemDesc)
        return ms_pkSystemDesc;

    NiDX8SystemDesc* pkInfo = NULL;

    if (IsD3D8Create())
    {
        LPDIRECT3D8 pkD3D8 = (*ms_pfnD3DCreate8)(D3D_SDK_VERSION);

        if (pkD3D8)
        {
            ms_pkSystemDesc = new NiDX8SystemDesc(pkD3D8);

            D3D_POINTER_RELEASE(pkD3D8);
        }
    }

    return ms_pkSystemDesc;
}
//---------------------------------------------------------------------------
const NiDX8PixelFormat* NiDX8Renderer::GetBackbufferPixelFormat()
{
    return &m_pkCurrOnscreenRenderTarget->GetPixelFormat();
}
//---------------------------------------------------------------------------
LPDIRECT3D8 NiDX8Renderer::GetDirect3D()
{
    return ms_pkD3D8;
}
//---------------------------------------------------------------------------
NiDX8Renderer::AddressSettings NiDX8Renderer::GetD3DClampMode(
    NiTexturingProperty::ClampMode eClamp)
{
    return ms_akD3DAddressMapping[eClamp];
}
//---------------------------------------------------------------------------
NiDX8Renderer::FilterSettings NiDX8Renderer::GetD3DFilterMode(
    NiTexturingProperty::FilterMode eFilter)
{
    return ms_akD3DFilterMapping[eFilter];
}
//---------------------------------------------------------------------------
unsigned int NiDX8Renderer::GetProjectedTextureFlags()
{
    return ms_uiProjectedTextureFlags;
}
//---------------------------------------------------------------------------
const D3DCAPS8* NiDX8Renderer::GetDeviceCaps() const
{
    return &m_kD3DCaps8;
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::IsHardwareSkinned(const NiGeometry* pkGeometry, 
    const NiD3DShaderInterface* pkShader)
{
    // Check if geometry has already been packed as non-HW skinning
    assert (pkGeometry->GetModelData());
    if (pkGeometry->GetModelData()->GetRendererData() != NULL)
        return false;

    // Check if geometry is skinned
    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
    if (pkSkinInstance == 0)
        return false;

    // Check if skin is partitioned
    NiSkinPartition* pkPartition = pkSkinInstance->GetSkinPartition();
    if (pkPartition == 0)
        return false;

    // Check if geometry has already been packed as HW skinning
    assert (pkPartition->GetPartitions());
    if (pkPartition->GetPartitions()->m_pkBuffData != NULL)
        return true;

    // Check if device is HW skinning-capable
    if ((GetFlags() & CAPS_HARDWARESKINNING) != 0)
        return true;

    // Ensure pkShader is valid
    if (pkShader == NULL)
    {
        pkShader = NiDynamicCast(NiD3DShaderInterface, 
            pkGeometry->GetShader());
    }

    // Check for a shader that does the skinning
    // (assuming any shader attached that uses vertex shaders
    // will handle skinning)
    if (m_uiMaxVertexShaderVersion > D3DVS_VERSION(0,0) &&
        pkShader && pkShader->GetVSPresentAllPasses())
    {
        return true;
    }

    // Check if device is SW-switchable
    if (m_bSWVertexSwitchable == false)
        return false;

    // Check if shader is SW-skinning capable
    if (pkShader && pkShader->GetShaderDecl() && 
        pkShader->GetShaderDecl()->GetSoftwareVertexProcessing())
    {
        return true;
    }

    // No more tricks
    return false;
}
//---------------------------------------------------------------------------
NiTexturePtr NiDX8Renderer::CreateNiTextureFromD3DTexture(
    LPDIRECT3DBASETEXTURE8 pkD3DTexture)
{
    if (pkD3DTexture == NULL)
        return NULL;

    NiDX8Direct3DTexturePtr spTexture = NiDX8Direct3DTexture::Create(this);

    NiDX8Direct3DTextureData::Create(spTexture, this, pkD3DTexture);

    return NiSmartPointerCast(NiTexture, spTexture);
}
//---------------------------------------------------------------------------
bool NiDX8Renderer::RecreateNiTextureFromD3DTexture(NiTexture* pkTexture,
    LPDIRECT3DBASETEXTURE8 pkD3DTexture)
{
    if (pkTexture == NULL || pkD3DTexture == NULL ||
        !NiIsKindOf(NiDX8Direct3DTexture, pkTexture))
    {
        return false;
    }

    NiDX8Direct3DTextureData* pkData = NiDX8Direct3DTextureData::Create(
        (NiDX8Direct3DTexture*)pkTexture, this, pkD3DTexture);

    return (pkData != NULL);
}
//---------------------------------------------------------------------------

