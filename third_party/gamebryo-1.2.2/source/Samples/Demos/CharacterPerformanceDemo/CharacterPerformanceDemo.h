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

#ifndef CHARACTERPERFORMANCEDEMO_H
#define CHARACTERPERFORMANCEDEMO_H

#include <NiApplication.h>
#include <NiAccumulator.h>

#if defined(WIN32)
    #include "NiShaderLibrary.h"
    #include "NiShaderError.h"
#endif  //#if defined(WIN32)

class PerformanceOptimizing;
class CameraController;

class CharacterPerformanceDemo : public NiApplication
{
public:
    CharacterPerformanceDemo();

    virtual void Terminate();

    // Utilities
    static void PrecacheGeometryRecursive(NiAVObject* pkAVObject, bool bBLODOnly);
    static void RemoveLights(NiAVObject* pkObj);

    PerformanceOptimizing* GetPerfOpt() const;

protected:
    virtual bool CreateScene();
    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();
    virtual void OnIdle(void);
    virtual void ProcessInput();

    void HandleKeyboard();
    void HandleGamePad();

    void RenderScene();

    void ReadAnalogStick(NiInputGamePad::Sticks eStick, float& fHorz, 
        float& fVert);

#if defined(WIN32)
    // NiShader Testing Functions
    bool SetupShaderSystem();
    bool RunShaderParsers();
    bool RegisterShaderLibraries();

    static bool LibraryClassCreate(const char* pszLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* pszDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int RunParser(const char* pszLibFile, 
        NiRenderer* pkRenderer, const char* pszDirectory, 
        bool bRecurseSubFolders);
    static unsigned int ShaderErrorCallback(const char* pacError, 
        NiShaderError eError, bool bRecoverable);
    static bool CardMatchesShaderVersion();
#endif  //#if defined(WIN32)
    
    float m_fHorz;
    float m_fVert;
    float m_fZoomVel;

    PerformanceOptimizing* m_pkPerfOpt;
    NiAccumulatorPtr m_spAlphaSorter;
    CameraController* m_pkCameraController;
    char m_acFilename[256];

#if defined(WIN32)
    // Shader support
    static char* ms_apszShaderParsers[];
    static char* ms_apszShaderLibraries[];
#endif  //#if defined(WIN32)

};

#include "CharacterPerformanceDemo.inl"

#endif // #ifndef CHARACTERPERFORMANCEDEMO_H

