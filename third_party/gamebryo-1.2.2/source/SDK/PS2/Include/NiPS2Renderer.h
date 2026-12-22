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

#ifndef NIPS2RENDERER_H
#define NIPS2RENDERER_H

#include <eetypes.h>
#include <NiRenderer.h>
#include <NiAlphaProperty.h>
#include <NiSkinPartition.h>
#include <NiTexturingProperty.h>
#include "NiPS2CodeStitch.h"
#include "NiPS2Control.h"
#include "NiPS2GifDma.h"
#include "NiPS2VifDma.h"
#include "NiPS2PaletteData.h"
#include "NiPS2RenderData.h"
#include "NiPS2RendererSDM.h"
#include "NiPS2TransferArgs.h"
#include "NiPS2VramManager.h"
#include "NiPS2PaletteData8Bit.h"

class NiPS2PackStrips;
class NiPS2PrePackedBuffers;
class NiPS2PrePackedPass;
class NiPS2SourceVertexParams;
class NiPS2SourceTextureData;
class NiPS2TextureData;
class NiPS2VertexFormat;
class NiTriBasedGeom;
class NiTriBasedGeomData;

class NiPS2Renderer : public NiRenderer
{
    NiDeclareRTTI;
public:
    struct FrontBufferParams
    {
        unsigned int m_uiWidth;
        unsigned int m_uiHeight;
        unsigned int m_uiFBPSM;
        unsigned int m_uiFilter; // SCE_GS_NEAREST or SCE_GS_LINEAR
        float m_fAlphaBlur;
        bool m_bDither;
    };

    // construction and destruction
    NiPS2Renderer(unsigned int uiWidth, unsigned int uiHeight,
        unsigned int uiFBPSM, unsigned int uiZBPSM, bool bZBuffer,
        unsigned int uiMode, bool bFrame, bool b2CircuitBlend,
        unsigned int uiVifDmaSliceCount, unsigned int uiGifDmaSliceCount,
        unsigned int uiClut8MemPages, unsigned int uiClut4MemPages,
        const FrontBufferParams* pkFront);
    virtual ~NiPS2Renderer();

    // Buffer access methods
    virtual void SwapBuffers();
    virtual void ClearBuffer(const NiRect<float> *pkRect,
        unsigned int uiMode);
    virtual bool SetRenderTarget(NiRenderedTexture* pkTexture);
    void SetVSync(bool bVSync);
    bool GetVSync() const;
    void ConfigureVRAM(unsigned int uiWidth, unsigned int uiHeight,
        unsigned int uiFBPSM, unsigned int uiZBPSM, bool bZBuffer, bool bFrame,
        bool b2CircuitBlend, unsigned int uiClut8MemPages,
        unsigned int uiClut4MemPages, const FrontBufferParams* pkFront);
    bool GetFrameMode() const;

    // Front buffer parameters.
    // These functions should only be called if the front buffer's format 
    // differs from the backbuffer's. i.e. if the pkFront argument passed to 
    // the renderer constructor or ConfigureVRAM was not NULL. Calling these
    // functions when the frame buffers have the same format will cause 
    // undefined behavior (The Set functions will crash. The Get functions
    // will return junk).
    bool GetFrontBufferDither() const;
    void SetFrontBufferDither(bool bDither);
    unsigned int GetFrontBufferFilter() const;
    void SetFrontBufferFilter(unsigned int uiFilter);
    float GetFrontBufferAlphaBlur() const;
    void SetFrontBufferAlphaBlur(float fAlphaBlur);

    // Background color
    virtual void SetBackgroundColor(const NiColor &kColor);
    virtual void SetBackgroundColor(const NiColorA& kColor);
    virtual void GetBackgroundColor(NiColorA& kColor);

    // Camera state
    virtual void SetCameraData (const NiPoint3& kWorldLoc,
        const NiPoint3& kWorldDir, const NiPoint3& kWorldUp,
        const NiPoint3& kWorldRight, const NiFrustum& kFrustum,
        const NiRect<float>& kPort);

    // Primitive rendering
    virtual void RenderShape(NiTriShape* pkShape);
    virtual void RenderTristrips(NiTriStrips* pkStrips);
    virtual void RenderPoints(NiParticles* pkParticles);
    virtual void RenderLines(NiLines* pkLines);
    virtual void RenderScreenPoly(NiScreenPolygon* pkPoly);
    virtual void RenderScreenTexture(NiScreenTexture* pkScreenTexture);

    // batch rendering
    virtual void BatchRenderShape(NiTriShape* pkShape);
    virtual void BatchRenderStrips(NiTriStrips* pkStrips);

    // Texture and geometry memory management 
    virtual bool PrecacheTexture(NiTexture* pkTexture, 
        bool bForceLoad = false, bool bLocked = false);
    virtual bool PrecacheGeometry(NiGeometry* pkGeometry, unsigned int uiFlags,
        void* pvExtraData, unsigned int uiBonesPerPartition = 0,
        unsigned int uiBonesPerVertex = 0);
    static void ComputeTextureRange(NiGeometry* pkGeom);
    virtual bool PurgeAllTextures(bool bPurgeLocked);
    virtual bool PurgeTexture(NiTexture* pkTexture);
    virtual void PurgeMaterial(NiMaterialProperty* pkMaterial);
    virtual void PurgeEffect(NiDynamicEffect* pLight);
    virtual void PurgeGeometryData(NiGeometryData *pkData);
    virtual void PurgeScreenTextureRendererData(
        NiScreenTexture* pkScreenTexture);
    virtual void PurgeScreenPolygon(NiScreenPolygon* pkPoly);
    virtual void PurgeSkinPartitionRendererData(
        NiSkinPartition* pkSkinPartition);
    virtual void PurgeSkinInstance(NiSkinInstance* pkSkinInstance);

    // texture manager status -- uiTotal and uiAvail 
    // are in units of GS blocks (256 bytes)
    virtual bool GetTextureMemoryStats(unsigned int& uiTotal,
        unsigned int& uiAvail);
    virtual bool GetTextureStats(unsigned int& uiLoadedTextures,
        unsigned int& uiUsedTextures, unsigned int& uiStateChanges,
        unsigned int& uiNewTextures, unsigned int& uiEvictedTextures,
        unsigned int& uiBytesTransferred);

    // Number of textures that had to be transferred to VRAM.
    unsigned int GetTextureTransferCount() const;

    // Number of unique textures that had to be transferred to VRAM.
    // If not equal to value returned by previous function, sort by texture!
    unsigned int GetTextureTransferCountUnique() const;

    // Number of times VRAM has been purged. This is a good number to keep
    // track of and try to minimize.
    unsigned int GetTexturePurgeCount() const;

    // Resets all values returned by 5 previous functions.
    void ResetTextureStats();

    unsigned int GetFrameTimeEE() const;
    unsigned int GetFrameTimeVU1() const;

#ifdef NIPROFILE
    void GetClipStatistics(unsigned int& uiObjects, unsigned int& uiTriangles,
        unsigned int& uiVertices) const;
    void ResetClipStatistics();
#endif

    // Buffer access related methods
    virtual unsigned int GetBackbufferWidth();
    virtual unsigned int GetBackbufferHeight();
    unsigned int GetFrontBufferWidth();
    unsigned int GetFrontBufferHeight();
    virtual unsigned int GetBackbufferBitsPerPixel();
    virtual NiPixelData* TakeScreenShot(
        const NiRect<unsigned int>* pkScreenRect);
    NiPixelData* GetRenderedTexture(const NiRenderedTexture* pkTexture,
        NiPixelData* pkPixelData, unsigned int uiLeft, unsigned int uiTop);
    virtual void ImageBlt(NiBltSource* pkBlt,
        const NiRect<unsigned int>* pkSrc,
        unsigned int uiDestX, unsigned int uiDestY);
    bool BackBufferIs24Bit() const;
    unsigned int GetBackBufferPageAddress() const;
    unsigned int GetFrontBufferPageAddress() const;
    unsigned int GetBackBufferPageWidth() const;
    unsigned int GetFrontBufferPageWidth() const;
    unsigned int GetBackBufferPixelStorageFormat() const;
    unsigned int GetFrontBufferPixelStorageFormat() const;

    // String describing renderer
    virtual const char* GetDriverInfo(void);

    // Renderer capabilities
    virtual unsigned int GetFlags();
    virtual const NiPixelFormat* 
        FindClosestPixelFormat(NiTexture::FormatPrefs& kFmtPrefs);

    // Texture mipmap skip level
    virtual bool SetMipmapSkipLevel(unsigned int uiSkip);
    virtual unsigned int GetMipmapSkipLevel();

    // PS2 specific functions
    void RenderBlur(const NiRect<float> *pkRect, float fAlpha, 
        unsigned int uiEnlargeU, unsigned int uiEnlargeV);

    // For adjusting position of picture on screen:
    void GetDisplayPosition(unsigned short& usDX, unsigned short& usDY);
    void SetDisplayPosition(unsigned short usDX, unsigned short usDY);
    void ResetDisplayPosition();

    // Dither matrix (values calculated by SCE_GS_SET_DIMX)
    unsigned long GetDitherMatrix() const;
    void SetDitherMatrix(unsigned long ulDither);

    // For viewing VRAM:
    void GetDisplayFrameBuffers(unsigned int& uiFBP0, unsigned int& uiFBP1)
        const;
    void SetDisplayFrameBuffers(unsigned int uiFBP0, unsigned int uiFBP1);
    void ResetDisplayFrameBuffers();
    unsigned int GetTextureStartPage() const;

    void UseHalfPixelOffset(bool bEnable);

    // 2 Circuit Read Blend "Anti-Aliasing"
    void Set2CircuitBlend(bool b2Circuit);
    bool Get2CircuitBlend();

    // *** begin NDL internal use only ***

    bool CreateSourceTextureRendererData(NiSourceTexture* pkTexture);
    bool CreateRenderedTextureRendererData(NiRenderedTexture* pkTexture);
    void CreatePaletteRendererData(NiPalette* pkPalette);
    bool CreateBltSourceRendererData(NiBltSource* pkBlt);

    static void RemoveTextureData(NiPS2TextureData* pkTextureData);
    static void RemoveClut(NiPS2VramSrcTxfr* pkData);

    enum
    {
        VU1_BONE_MATRIX_QUADS = 32, // 2 4-matrix buffers
        DEFAULT_RENDERDATA_QUADS = 34
    };

    static void AllocatePasses(NiPS2TransferArgs& kArgs,
        NiPS2PrePackedBuffers* pkBuffers, bool bClip, unsigned int uiBase,
        const NiSkinPartition* pkSkinPartition);

    void GetVRAM(unsigned int uiLeft, unsigned int uiTop,
        unsigned int uiWidth, unsigned int uiHeight, unsigned int uiPSM,
        unsigned int uiSBP, unsigned int uiSBW, unsigned char* pucPixels);

    // *** end NDL internal use only ***

protected:
    static unsigned int GetPagesPerBuffer(unsigned int uiFBW,
        unsigned int uiFBPSM, unsigned int uiHeight);
    void CreateClearSprites(unsigned int uiWidth, unsigned int uiHeight);
    void CreateSwapSprites(unsigned int uiWidth, unsigned int uiHeight);
    void FillSwapSpriteSetup();
    static unsigned int PagePixelHeightLog(unsigned int uiFBPSM);
    static unsigned int GetMAGH(unsigned int uiWidth);
    static void ResetDMA();
    static bool VU1Busy();
    void MakeFrustumMatrix(const NiMatrix4& kWorldToCameraT,
        float fXRatio, float fYRatio, const NiFrustum& kFrustum,
        NiMatrix4& kFrustumMatrix);

    void CreateStripsMPG(bool bLightFog);
    void CreateLightFogMPG();
    void CreatePointMPG(float fWorldSize);
    void CreateLinesMPG(float fColorScale);
    void AddProjectMPG();
    void AddTextureEffectMPG();
    void CalcPointTransferArgs(bool bHaveColor);
    void CalcPointPacketSize();
    static void CalcTrianglePacketSize(NiPS2TransferArgs& kArgs,
        const NiPS2VertexFormat& kFormat, bool bClip,
        unsigned int uiRenderDataSpace);

    NiPS2PrePackedBuffers* PrecacheGeometry(NiTriBasedGeomData* pkData,
        NiSkinInstance* pkSkinInstance, unsigned int uiPrecacheFlags);

    void FlipDisplay();
    void RenderWait();
    void BeginFrame();
    void CopyDmaSetup();
    void RenderStripsInner(NiPS2PrePackedBuffers* pkBuffers,
        NiPS2PackStrips& kPack, unsigned int uiTexture);
    void RenderStrips(NiTriBasedGeom* pkGeom);
    void RenderPartitions(const NiSkinInstance* pkSkinInstance);
    void GetVRAM(unsigned int uiLeft, unsigned int uiTop,
        unsigned int uiWidth, unsigned int uiHeight, unsigned int uiPSM,
        unsigned int uiSBP, unsigned int uiSBW, unsigned char* pucPixels,
        unsigned int uiQWC);

    void ApplyProperties(bool bTriangles);
    void ApplyZBuffer(const NiZBufferProperty* pkZBuffer);
    void ApplyTest(const NiZBufferProperty* pkZBuffer,
        const NiAlphaProperty* pkAlpha);
    void ApplyWireTriangles(const NiZBufferProperty* pkZBuffer);
    void ApplyDither(const NiDitherProperty* pkDither);
    unsigned long GetScissor(const NiRect<float>& kPort);
    void ApplyScissor();

    // Texture preparation and management
    void PurgeTextureData(NiPS2TextureData* pkTextureData);
    void PrepareTexture(NiTexture* pkTexture,
        NiTexturingProperty::ApplyMode eApply, 
        NiTexturingProperty::ClampMode eClamp, 
        NiTexturingProperty::FilterMode eFilter, 
        int iL, int iK, bool bSmartMip);
    void ApplyClamp(NiTexturingProperty::ClampMode eClamp);
    unsigned int CalcMipSkip(const NiPS2TextureData* pkTextureData);
    static int TransferTexture(int iCa);

    // DMA channel 1 interrupt handler
    static int Dma1Handler(int iCh, void* pvArg, void* pvAddr);

    // VSync interrupt handler
    static int VSyncHandler(int iCa);

    // multi-pass rendering
    void MultiPassRender(const NiTriBasedGeomData* pkData,
        const NiSkinInstance* pkSkinInstance);
    void StaticPassSetup(const NiTexturingProperty::Map *pkMap,
        NiTexturingProperty::ApplyMode eApply, unsigned long ulAlpha);
    void DynamicPassSetup(NiTextureEffect* pkEffect, unsigned long ulAlpha);
    void DoSinglePass(const NiTriBasedGeomData* pkData,
        const NiSkinInstance* pkSkinInstance, bool bRGBPassValid,
        NiPS2TextureData* pkTD, bool bLightFog);

    bool NeedClip(const NiBound &kWorldBound) const;
    bool BatchCull(const NiBound &kWorldBound);
    unsigned long GetEmit(float fScale) const;

    void GetSourceArrays(NiPS2SourceVertexParams& kSource,
        const NiGeometryData* pkData, const NiSkinInstance* pkSkinInstance);
    void SoftSkin(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance);
    void HandleRevision(const NiTriBasedGeomData* pkData,
        NiPS2PackStrips& kPack, NiPS2PrePackedBuffers* pkBuffers,
        const NiPS2SourceVertexParams& kSource);
    void HandleRevision(NiTriBasedGeomData* pkData,
        const NiSkinInstance* pkSkinInstance,
        const NiSkinPartition* pkSkinPartition);
    void PackTags(NiPS2PrePackedBuffers* pkBuffers,
        const NiTriBasedGeomData* pkData,
        const NiSkinPartition* pkSkinPartition);

    void DeferredFree(bool bFreeAll);
    void CheckFrameCompletion();
    void Purge(u_long128 *pvFreeMem, unsigned int uiStamp);
    void Purge(NiPS2PrePackedBuffers *pkBuffers);

#ifdef _DEBUG
    static void MpgAssert();
    static void EnumAssert();
#endif

    static unsigned int ms_auiNiAlphaTestToSce[
        NiAlphaProperty::TEST_MAX_MODES];
    static unsigned int ms_aauiLightAddr[4][2];
    static unsigned int ms_auiFogAddr[2];

    NiPS2VifDma m_kVifDma;
    NiPS2GifDma m_kGifDma;
    unsigned int m_uiFlush;
    NiGeometry* m_pkGeom;
    NiPS2PrePackedBuffers* m_pkBuffers;
    NiPS2PrePackedPass* m_pkPass;
    const NiTextureTransform* m_pkTextureTransform;
    NiPoint2 m_kTexRangeInv;
    NiPS2TransferArgs m_kArgs;

    NiMatrix4 m_kCameraFrustumMatrix;
    NiMatrix4 m_kGuardFrustumMatrix;
    NiMatrix4 m_kNearFarMatrix;

    unsigned long m_ulDither;
    unsigned long m_ulBackground;
    NiPS2VramManager* m_pkMemoryManager;
    unsigned int m_uiTexturePurges;
    unsigned int m_uiTextureTransferCount;
    unsigned int m_uiTextureTransferCountUnique;

    // texture rendering state retention 
    bool m_bRenderToTexture;
    unsigned int m_auiOrigFBP[2];
    unsigned int m_uiOrigFBW;
    unsigned int m_uiOrigFBPSM;

    enum { MAX_GS_REGS = 13 };
    u_long128 m_auqGSRegs[MAX_GS_REGS];
    unsigned int m_uiRegIndex;
    void AddReg(unsigned long ulVal, unsigned long ulAddr);

    // texture
    bool m_bTexChange;
    NiPS2SourceTextureData* m_pkPrevTextureData;
    NiTexturingProperty::ClampMode m_eClampMode;

    // cached property pointers to minimize state changes
    const NiFogProperty* m_pkPrevFog;
    const NiZBufferProperty* m_pkPrevZ;
    const NiAlphaProperty* m_pkPrevAlpha;
    const NiTexturingProperty* m_pkPrevTexProp;
    const NiDitherProperty* m_pkDither;

    unsigned int m_uiRenderFrame;
    unsigned int m_uiBuildFrame;

    // alpha flags
    bool m_bAlphaBlend;

    // wireframe
    bool m_bWireframe;

    // zbuffer
    unsigned int m_uiZBP;
    unsigned int m_uiZPSM;
    bool m_bZBuffer; // was zbuffer allocated at renderer creation?

    NiPS2RenderData m_kRenderData;
    NiPS2Control m_kControl;
    NiRect<float> m_kPort;
    NiPS2CodeStitch m_kCode;

    NiTSet<NiPS2PrePackedBuffers*> m_kDeletedBuffers;
    struct FreeBuffer
    {
        void* m_pvFreeMem;
        unsigned int m_uiStamp;
    };
    NiTSet<FreeBuffer> m_kDeletedVoid;

    bool m_bVSync;
    unsigned long m_aaulDispFB[2][2];
    unsigned long m_aulFrame[2];
    unsigned long m_aulXYOffset[2];
    unsigned long m_ulScissor;
    unsigned int m_auiFBP[2];
    unsigned int m_uiBackFBPSM;
    unsigned int m_uiBackFBW, m_uiFrontFBW;
    unsigned int m_uiBackBuffer;
    unsigned int m_auiOffset[2];
    FrontBufferParams m_kFront;
    unsigned char m_ucField;
    u_long128* m_puqClear;
    u_long128* m_puqSwapSprites;

    unsigned int m_uiFrameTimeStart;
    unsigned int m_uiFrameTimeEE;
    unsigned int m_uiFrameTimeVU1;

    enum FrameState
    {
        FRAME_IDLE,
        FRAME_WAIT_DMA1,
        FRAME_WAIT_VSYNC,
    };

    FrameState m_eFrameState;
    int m_iVSyncThreadId;
    int m_iSemaDma1;

    // skinning
    NiPoint3* m_pkSkinVerts;
    NiPoint3* m_pkSkinNormals;
    unsigned int m_uiSkinVerts;
    unsigned int m_uiSkinNormals;

    unsigned long m_ulDisplay;
    bool m_b24BitRGB;
    bool m_bFrame;
    bool m_b2CircuitBlend;
    unsigned int m_uiMode;
    unsigned int m_uiMaxFrameDeltaTicks;

#ifdef NIPROFILE
    unsigned int m_uiClippedObjects;
    unsigned int m_uiClippedTriangles;
    unsigned int m_uiClippedVertices;
#endif

    // interrupt handler id's.
    int m_iVif1Hid;
    int m_iDma1Hid;
};

typedef NiPointer<NiPS2Renderer> NiPS2RendererPtr;

static NiPS2RendererSDM NiPS2RendererSDMObject;

#include "NiPS2Renderer.inl"

#endif // NIPS2RENDERER_H
