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

#ifndef NIBINARYSHADEREXTENSION_H
#define NIBINARYSHADEREXTENSION_H

#include <NiApplication.h>
#include <NiD3DDefines.h>
#include <NiFont.h>
#include <NiString2D.h>

class ShaderHelper;
class NiShaderLibrary;
class NiBinaryShader;

class NiBinaryShaderExtension : public NiApplication 
{
public:
    NiBinaryShaderExtension();

    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:

    virtual bool CreateScene();
    NiNodePtr CreateRoom();
    bool CreateFontAndLabel();

    void SceneTranslateX(float fFactor);
    void SceneTranslateY(float fFactor);
    void SceneTranslateZ(float fFactor);
    void SceneRotateX(float fAngle);
    void SceneRotateY(float fAngle);
    void SceneRotateZ(float fAngle);

    static void RemoveLights(NiAVObject* pObj);
    static void ResetAnimation(NiObjectNET *pObject);
    static void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot);

    void SetupNiBinaryShaderExtensionTest(void);

    // NiShader Testing Functions
    bool SetupShaderSystem();
    bool RunShaderParsers();
    bool RegisterShaderLibraries();
    bool CleanupShaderLibraries();
    void AttachShader(NiAVObject* pkObject);
    void DetachShader(NiAVObject* pkObject);

    bool ToggleShader();

public:
    static NiBinaryShader* MyCreateNiBinaryShaderCallback(
        const char* pacClassName);

protected:
    NiNodePtr m_spRoom;
    NiNodePtr m_spClown;

    NiTexturingPropertyPtr m_spTex;

    int m_iClicks;

    NiNodePtr m_spCameraNode;
    NiNodePtr m_spCameraFollowNode;
    bool m_bZoomMode;

    unsigned int m_uiWidth;
    unsigned int m_uiHeight;

    bool m_bUseIndexPal20;
    NiShaderPtr m_spIndexPal20Shader;
    NiShaderPtr m_spIndexPal20TextureShader;
    NiShaderPtr m_spNiBinaryShaderExtensionShader;
    NiShaderPtr m_spNiBinaryShaderExtensionTextureShader;

    NiFontPtr m_spFont;
    NiString2DPtr m_spLabel;

    ShaderHelper* m_pkShaderHelper;

    static const char* ms_pFilename;
    static char* ms_apszShaderParsers[];
    static char* ms_apszShaderLibraries[];
};

#endif  //#ifndef NIBINARYSHADEREXTENSION_H
