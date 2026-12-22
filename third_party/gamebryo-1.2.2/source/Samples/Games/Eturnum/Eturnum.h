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

#ifndef ETURNUM_H
#define ETURNUM_H

#include <NiApplication.h>
#include <NiD3DDefines.h>

#include "Clock.h"

class CameraManager;
class NiShaderLibrary;
class PerspectiveMirror;
class SoundManager;
class Swoosh;

#define NUM_SKIN_LODS 2

class Eturnum : public NiApplication
{
public:
    Eturnum();

    //Overloaded methods from NiApplication
    virtual bool Initialize();
    virtual void ProcessInput();
    virtual void OnIdle();
    virtual void Terminate();

    float GetAppTime();  //Get application/simulation time.
    float GetSystemTime();  //Get real time that has passed.
    void RunTime();
    void StopTime();

    //Called by the camera manager to set up cloned cameras, etc..
    NiNode* GetScene();
    NiRenderer* GetRenderer();

protected:
    virtual bool CreateScene();
    virtual bool CreateRenderer();
    virtual bool CreateCamera();
    virtual bool CreateScreenSpaceCamera();
    bool CreateMirror();

    //Shader setup and update functions.
    void DriveWarpBarAnimation(NiAVObject* pkObject, float fUpdateTime);
    void SetGlobalAttributeControllers();

    //This function wraps any hardcoded time operations.
    void DoTimeSpecificTasks(float fTime);

    //Skin LOD switching.
    void RecursivePrepack(NiAVObject* pkObject);

    void SetSkinLODNodes(NiAVObject* pkAlien);
    void NextSkinLOD(int iSkinNumber = -1);
    void RecursiveClearCullFlags(NiNode* pkNode);


    void RecursiveAddToLights(NiNode* pkLitObject, 
        NiAVObject* pkSceneGraph);
    void RecursiveFindCameras(NiAVObject* pkSceneGraph);

    void ResetTime();
    void ToggleTime();

    //Input related functions.
    bool InputUpdate();
    void ProcessMouse();
    void ProcessGamepad(float fTime = 0.0f);
    void DoStep();
    bool m_bSampleSwoosh;

    bool ChangeCamera(int iDirection);

    void DisplaySplash(const char* pcName);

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

    //Screen Dimensions
    unsigned int m_uiScreenWidth;
    unsigned int m_uiScreenHeight;

    float m_fMouseScale;

    float m_fLastSystemTime;
    float m_fStopTime;
    
    //Managers, effects, etc.
    Clock m_kClock;
    CameraManager* m_pkCameraManager;
    SoundManager* m_pkSoundManager;
    PerspectiveMirror* m_pkMirror;
    Swoosh* m_pkSwoosh;

    static char* ms_apszShaderParsers[];
    static char* ms_apszShaderLibraries[];

    //Command line switch varaibles.
    bool m_bDebug;
    bool m_bCripple;
    bool m_bMediumModel;
    bool m_bNoFloorReflection;

    //Shader and effect setup variables.
    NiNode* m_pkWarpBars;
    NiSortAdjustNode* m_pkAlienNode;
    NiAVObject* m_pkStaffLight;
    NiNode* m_pkFloor;

    NiNode* m_apkSkinLODNodes[NUM_SKIN_LODS];
    int m_iCurrentSkinLOD;
};

#include "Eturnum.inl"

#endif // ETURNUM_H
