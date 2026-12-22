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

#ifndef CUBEMAP_H
#define CUBEMAP_H

#include <NiApplication.h>
#include <NiD3DDefines.h>

class CubeMapCamera;
class NiShaderLibrary;

class CubeMap : public NiApplication 
{
public:
    CubeMap();

    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

protected:

    virtual bool CreateScene();
    NiNodePtr CreateRoom();

    void ToggleCubeMapSource();
    void ToggleCubeMapMethod();
    void IncrementBumpiness(float fIncrement);
    void ToggleBumpMap();

    void CreateDynamicMultitextureEffects();

    void SetupShaderSphere();
    void SetupDefPipeSphere();

    static void RemoveLights(NiAVObject* pObj);
    static void ResetAnimation(NiObjectNET *pObject);
    static void RotateModelXToVector(const NiPoint3& vec, NiMatrix3& rot);

    // NiShader Functions
    bool SetupShaderSystem();
    bool RunShaderParsers();
    bool RegisterShaderLibraries();
    bool RecreateRenderer();
    static bool LibraryClassCreate(const char* pszLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* pszDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int RunParser(const char* pszLibFile, 
        NiRenderer* pkRenderer, const char* pszDirectory, 
        bool bRecurseSubFolders);
    static unsigned int ShaderErrorCallback(const char* pacError, 
        NiShaderError eError, bool bRecoverable);

    NiNodePtr m_spClown;

    NiTexturingPropertyPtr m_spTex;

    int m_iClicks;

    NiNodePtr m_spCameraNode;

    NiTexturePtr m_spFileCube;
    NiRenderedCubeMapPtr m_spRenderedCube;
    CubeMapCamera* m_pkCubeCamera;
    NiNodePtr m_spSphere;

    NiNodePtr m_spShaderSphere;
    NiNodePtr m_spDefPipeSphere;

    NiTexturingPropertyPtr m_spRenderedCubeProperty;
    NiTexturingPropertyPtr m_spSourceCubeProperty;
    NiTexturingPropertyPtr m_spCurrentProperty;

    NiFloatExtraData* m_pkBumpScale;
    bool m_bShaderSupport;
    bool m_bDefaultPipe;

    NiTextureEffectPtr m_spCubeMap;

    static const char* ms_pFilename;

    static char* ms_apszShaderParsers[];
    static char* ms_apszShaderLibraries[];
};

#endif
