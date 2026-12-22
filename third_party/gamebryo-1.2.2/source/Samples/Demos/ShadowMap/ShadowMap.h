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

#ifndef SHADOWMAP_H
#define SHADOWMAP_H

#include <NiApplication.h>
#include <NiFont.h>
#include <NiString2D.h>

// This application only works under DX9!
#if defined(_DX9)
#include <NiDX9Renderer.h>
#endif //#if !defined(_DX9)

class ShaderEffect;
NiSmartPointer(ShaderOverrideSorter);

class ShadowMap : public NiApplication
{
public:
    ShadowMap();
    virtual ~ShadowMap();

    virtual void ProcessInput();
    virtual void Terminate();
    // idle processing
    virtual void OnIdle();

protected:
    virtual bool CreateScene();
    virtual bool CreateCamera();

    void HandleKeyboard();
    void HandleGamePad();

    void QuitShadowMap();

    void RenderFrame();

#if defined(_DX9)
    LPDIRECT3DTEXTURE9 CreateShadowMapTexture(LPDIRECT3DDEVICE9 pkDevice);
    NiDX9TextureRenderTarget* CreateShadowMapRenderTarget(
        LPDIRECT3DTEXTURE9 pkD3DShadowTexture, LPDIRECT3DDEVICE9 pkDevice);
#endif //#if defined(_DX9)

    static bool ResetNotificationFunction(bool bBeforeReset, void* pvData);
    bool HandleReset(bool bBeforeReset);

    void RecursiveModifyScene(NiAVObject* pkObject);

    bool RegisterShaderLibrary();
    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);

    void TranslateX(float fFactor, NiAVObject* pkTarget);
    void TranslateY(float fFactor, NiAVObject* pkTarget);
    void TranslateZ(float fFactor, NiAVObject* pkTarget);
    void RotateX(float fAngle, NiAVObject* pkTarget);
    void RotateY(float fAngle, NiAVObject* pkTarget);
    void RotateZ(float fAngle, NiAVObject* pkTarget);

    void SeparateUpDownMatrix(const NiMatrix3& kInMatrix, 
        NiMatrix3& kLeftRightMatrix, NiMatrix3& kUpDownMatrix);

    enum InputMode
    {
        CAMERALIGHT,
        CAMERA,
        LIGHT,
        NUM_INPUT_MODES
    };

    void SetCurrentMode(InputMode eMode);

    float m_fFrameTime;

    NiFontPtr m_spFont;
    NiString2DPtr m_spText;

    NiNode* m_pkCameraParent;
    NiNode* m_pkCameraNode;

    NiNode* m_pkLightParent;
    NiNode* m_pkLightNode;

    NiAVObject* m_pkLightCone;

    NiCamera* m_pkShadowLightCamera;

    InputMode m_eCurrentMode;
    NiAVObject* m_pkMotionTarget;
    NiAVObject* m_pkLookUpTarget;

    const unsigned int m_uiSMSize;
    NiTexturePtr m_spShadowMapTexture;
#if defined(_DX9)
    NiDX9TextureRenderTarget* m_pkShadowMapRenderTarget;
#endif //#if defined(_DX9)

    float m_fPerTexelWidth;
    float m_fPerTexelHeight;

    float m_fSpotLightAngle;

    NiShaderPtr m_spSceneShader;
    NiShaderPtr m_spSceneSkinnedShader;
    ShaderOverrideSorterPtr m_spOverrideSorter;
};

#endif  //#ifndef SHADOWMAP_H
