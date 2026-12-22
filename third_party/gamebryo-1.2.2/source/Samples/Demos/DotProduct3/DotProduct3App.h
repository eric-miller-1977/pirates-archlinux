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
//---------------------------------------------------------------------------
#ifndef DOTPRODUCT3APP_H
#define DOTPRODUCT3APP_H

#include <NiApplication.h>
#include <NiD3DDefines.h>

class NiShaderLibrary;

class DotProduct3App : public NiApplication
{
public:
    DotProduct3App ();
    virtual ~DotProduct3App();

    virtual void ProcessInput();

    // idle processing
    virtual void OnIdle();

    virtual void Terminate ();

protected:
    virtual bool CreateScene ();

    void ToggleWireframe();

    void QuitDotProduct3();

    void SetupDotProduct3();

    NiGeometry* CreatePlane(float fSize, bool bTexCoords);

    void UpdateLightLocation(int iHorz, int iVert);

    // NiShader Testing Functions
    bool SetupShaderSystem();
    bool RunShaderParsers();
    bool RegisterShaderLibraries();
    bool CleanupShaderLibraries();
    void AttachShader(NiGeometry* pkGeometry, const char* pcShader);

    static bool LibraryClassCreate(const char* pcLibFile, 
        NiRenderer* pkRenderer, int iDirectoryCount, char* pcDirectories[], 
        bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary);
    static unsigned int RunParser(const char* pcLibFile, 
        NiRenderer* pkRenderer, const char* pcDirectory, 
        bool bRecurseSubFolders);

    NiNode* m_pkLightNode;

    NiWireframePropertyPtr m_spWireframe;

    NiAVObject* m_pCurrObject;
    NiGeometryPtr m_spPlane;

    NiTexturePtr m_spNormalMap;

    bool m_bBumpMapping;

    NiShaderPtr m_spBumpMappingShader;
    NiShaderPtr m_spNormalMapShader;

    float m_fLastFrameTime;
    float m_fHorz;
    float m_fVert;

    static char* ms_apcShaderParsers[];
    static char* ms_apcShaderLibraries[];

    static const char* ms_pcBumpMappingShader;
    static const char* ms_pcNormalMapShader;
};

#endif  //#ifndef DOTPRODUCT3APP_H
