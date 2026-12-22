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

#include "NiShaderToolkit.h"
#include "NiWin32FileFinder.h"
#include <NiRenderer.h>
#include <NiShaderDesc.h>
#include <NiShaderAttributeDesc.h>
#include <NiShaderLibraryDesc.h>

#include <NiShaderFactory.h>
#include <NiShaderLibrary.h>

NiShaderToolkit* NiShaderToolkit::ms_pkThis = NULL;
//---------------------------------------------------------------------------
unsigned int ShaderErrorCallback(const char* pacError, 
    NiShaderError eError, bool bRecoverable)
{
    if (NiRenderer::GetRenderer() != NULL || 
        eError != NISHADERERR_SHADERNOTFOUND)
    {
        NiMessageBox(pacError, "Shader Error");
        NiOutputDebugString("ERROR: ");
        NiOutputDebugString(pacError);
    }
    else
    {
        NiOutputDebugString("ERROR: ");
        NiOutputDebugString(pacError);
    }
    return 0;
}
//---------------------------------------------------------------------------
NiShaderToolkit* NiShaderToolkit::CreateToolkit()
{
    if (ms_pkThis)
        return ms_pkThis;

    ms_pkThis = new NiShaderToolkit;

    NiShaderFactory::RegisterErrorCallback(ShaderErrorCallback);
    return ms_pkThis;
}
//---------------------------------------------------------------------------
void NiShaderToolkit::DestroyToolkit()
{
    delete ms_pkThis;
    ms_pkThis = NULL;
}
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderToolkit() :
    m_pcShaderPath(NULL),
    m_pcShaderProgramPath(NULL),
    m_bAppendSubdir(false),
    m_bUpdateShaderProgramDir(false)
{ /* */ }
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderToolkit(NiShaderToolkit& kToolkit) :
    m_pcShaderProgramPath(NULL),
    m_bAppendSubdir(false),
    m_bUpdateShaderProgramDir(false)
{
    m_pcShaderPath = new char[strlen(kToolkit.m_pcShaderPath) + 1];
    strcpy(m_pcShaderPath, kToolkit.m_pcShaderPath);
}
//---------------------------------------------------------------------------
NiShaderToolkit::~NiShaderToolkit()
{
    UnIndex();
    delete[] m_pcShaderPath;
    delete[] m_pcShaderProgramPath;
}
//---------------------------------------------------------------------------
NiShaderToolkit* NiShaderToolkit::GetToolkit()
{
    assert(ms_pkThis != NULL);
    return ms_pkThis;
}
//---------------------------------------------------------------------------
bool NiShaderToolkit::ParseNPShaders(const char* pcLibraryPath, 
    const char* pcShaderPath)
{
    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    assert (pkFactory);
    const char* pcExt = NULL;
    const char* pcRendererString = pkFactory->GetRendererString();

#ifdef _DEBUG
    if (strcmp(pcRendererString, "DX8") == 0)
        pcExt = ".dp8";
    else if (strcmp(pcRendererString, "DX9") == 0)
        pcExt = ".dp9";
#else
    if (strcmp(pcRendererString, "DX8") == 0)
        pcExt = ".np8";
    else if (strcmp(pcRendererString, "DX9") == 0)
        pcExt = ".np9";
#endif

    unsigned int uiNumDirs = 1;
    NiWin32FileFinder kFinder(pcLibraryPath, true, pcExt);

    bool bErrors = false;
    char strErrors[1024];
    sprintf(strErrors, "No shaders were parsed for the following shader "
        "libraries:\n");
    while(kFinder.HasMoreFiles())
    {
        NiWin32FoundFile* pkFoundFile = kFinder.GetNextFile();
        if (pkFoundFile)
        {
            unsigned int uiParsed = pkFactory->LoadAndRunParserLibrary(
                pkFoundFile->m_strPath, pcShaderPath, true);
            char strTemp[256];
            sprintf(strTemp, "Parsed %d shaders!\n", uiParsed);
            NiOutputDebugString(strTemp);
            if (uiParsed == 0)
            {
                bErrors = true;
                sprintf(strErrors, "%s%s\n", strErrors, pkFoundFile->m_strPath);
            }
        }
    }

    if (bErrors == true)
        NiMessageBox(strErrors, "Failure Parsing Files For Shader Libraries");

    return true;
}
//---------------------------------------------------------------------------
void NiShaderToolkit::LoadFromDLL(const char* pcShaderPath)
{
    assert(pcShaderPath && strlen(pcShaderPath) != 0);

    delete[] m_pcShaderPath;
    m_pcShaderPath = new char[strlen(pcShaderPath) + 1];
    strcpy(m_pcShaderPath, pcShaderPath);

    LoadShaders();
}
//---------------------------------------------------------------------------
void NiShaderToolkit::ReloadShaders()
{
    if (ms_pkThis)
    {
        ms_pkThis->LoadShaders();
        ms_pkThis->ReIndex();
    }
}
//---------------------------------------------------------------------------
void NiShaderToolkit::UnloadShaders()
{
    if (ms_pkThis)
    {
        ms_pkThis->UnIndex();

        NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
        pkFactory->UnregisterAllLibraries();
    }
}
//---------------------------------------------------------------------------
void NiShaderToolkit::UnIndex()
{
    NiTMapIterator kIter = m_kLibraries.GetFirstPos();

    unsigned int uiCount = 0;
    while (kIter != NULL)
    {
        char* pcValue;
        NiShaderLibraryContainer* pkContainer;
        m_kLibraries.GetNext(kIter, pcValue, pkContainer);
        if (pkContainer != NULL)
            delete pkContainer;
        uiCount++;
    }
    m_kLibraries.RemoveAll();

    uiCount = 0;
    kIter = m_kShaderDescCache.GetFirstPos();
    while (kIter != NULL)
    {
        char* pcValue;
        NiShaderDescContainer* pkContainer;
        m_kShaderDescCache.GetNext(kIter, pcValue, pkContainer);
        if (pkContainer != NULL)
            delete pkContainer;
        uiCount++;
    }

    m_kShaderDescCache.RemoveAll();
}
//---------------------------------------------------------------------------
void NiShaderToolkit::LoadShaders()
{
    char acLibraryPath[_MAX_PATH];
    strcpy(acLibraryPath, m_pcShaderPath);
#if _MSC_VER == 1200 //VC6.0
    strcat(acLibraryPath, "\\Lib\\VC6\\");
#elif _MSC_VER == 1300 //VC7.0
    strcat(acLibraryPath, "\\Lib\\VC7\\");
#elif _MSC_VER == 1310 //VC7.1
    strcat(acLibraryPath, "\\Lib\\VC71\\");
#endif

    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    if (pkFactory == NULL)
    {
        NiMessageBox("No shader-capable renderer libraries have been loaded", 
            "Failure Loading Shader Libraries");
        return;
    }

    ParseNPShaders(acLibraryPath, m_pcShaderPath);

    const char* pcExt = NULL;
    const char* pcRendererString = pkFactory->GetRendererString();

#ifdef _DEBUG
    if (strcmp(pcRendererString, "DX8") == 0)
        pcExt = ".dl8";
    else if (strcmp(pcRendererString, "DX9") == 0)
        pcExt = ".dl9";
#else
    if (strcmp(pcRendererString, "DX8") == 0)
        pcExt = ".nl8";
    else if (strcmp(pcRendererString, "DX9") == 0)
        pcExt = ".nl9";
#endif

    unsigned int uiNumDirs = 1;
    NiWin32FileFinder kFinder(acLibraryPath, true, pcExt);
    char* apszDirectories[1];
    apszDirectories[0] = (char*)m_pcShaderPath;
    
    bool bErrors = false;
    char strErrors[1024];
    sprintf(strErrors, 
        "The following Gamebryo Shader Libraries failed to load:\n");
    
    while(kFinder.HasMoreFiles())
    {
        NiWin32FoundFile* pkFoundFile = kFinder.GetNextFile();
        if (pkFoundFile)
        {
            if (!pkFactory->LoadAndRegisterShaderLibrary(
                pkFoundFile->m_strPath, uiNumDirs, apszDirectories, true))
            {
                NiOutputDebugString("Failed to load shader library!");
                bErrors = true;
                bErrors = true;
                sprintf(strErrors, "%s%s\n", strErrors,
                    pkFoundFile->m_strPath);
                continue;
            }           
        }
    }

    if (bErrors == true)
        NiMessageBox(strErrors, "Failure Loading Shader Libraries");
}
//---------------------------------------------------------------------------
void NiShaderToolkit::ReIndex()
{
    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    if (pkFactory == NULL)
        return;
    NiShaderLibrary* pkLibrary = pkFactory->GetFirstLibrary();

    while (pkLibrary)
    {
        NiShaderLibraryDesc* pkLibDesc = pkLibrary->GetShaderLibraryDesc();
        if (pkLibDesc)
        {
            NiShaderLibraryContainer* pkContainer = 
                new NiShaderLibraryContainer;

            pkContainer->m_pkLibraryDesc = pkLibDesc;

            const char* pcLibraryName = pkLibrary->GetName();

            NiShaderLibraryContainer* pkPreExistingContainer = NULL;
            bool bFound = m_kLibraries.GetAt(pcLibraryName, 
                pkPreExistingContainer);

            if (bFound)
            {
                char aNiString[1024];
                sprintf(aNiString, "Attempted to add a Shader Library"
                    " that is already registered:\n\n%s", pcLibraryName);
                NiMessageBox(aNiString, "Shader Name Collision Warning");
                continue;
            }
            else
            {
                m_kLibraries.SetAt(pcLibraryName, pkContainer);
            }
        }

        pkLibrary = (NiShaderLibrary*)pkFactory->GetNextLibrary();
    }
}
//---------------------------------------------------------------------------
const char* NiShaderToolkit::GetLibraryNameAt(unsigned int uiWhichLibrary)
{
    assert (uiWhichLibrary < GetLibraryDescCount());
    NiTMapIterator kIter = m_kLibraries.GetFirstPos();

    unsigned int uiCount = 0;
    while (kIter != NULL)
    {
        char* pcValue;
        NiShaderLibraryContainer* pkContainer;
        m_kLibraries.GetNext(kIter, pcValue, pkContainer);
        if (uiCount == uiWhichLibrary && pkContainer != NULL)
            return pcValue;
        else
            uiCount++;
    }

    return NULL;
}
//---------------------------------------------------------------------------
NiShaderLibraryDesc* NiShaderToolkit::GetLibraryDesc(const char* pcName)
{
    NiShaderLibraryContainer* pkContainer = NULL;
    m_kLibraries.GetAt(pcName, pkContainer);

    if (pkContainer)
        return pkContainer->m_pkLibraryDesc;
    else
        return NULL;
}
//---------------------------------------------------------------------------
NiShaderLibraryDesc* NiShaderToolkit::GetLibraryDescAt(
    unsigned int uiWhichLibrary)
{
    assert (uiWhichLibrary < GetLibraryDescCount());
    NiTMapIterator kIter = m_kLibraries.GetFirstPos();

    unsigned int uiCount = 0;
    while (kIter != NULL)
    {
        char* pcValue;
        NiShaderLibraryContainer* pkContainer;
        m_kLibraries.GetNext(kIter, pcValue, pkContainer);
        if (uiCount == uiWhichLibrary && pkContainer != NULL)
            return pkContainer->m_pkLibraryDesc;
        else
            uiCount++;

    }
    return NULL;
}
//---------------------------------------------------------------------------
unsigned int NiShaderToolkit::GetLibraryDescCount()
{
    return m_kLibraries.GetCount();
}
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderLibraryContainer::NiShaderLibraryContainer()
{
    m_pkLibraryDesc = 0;
}
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderLibraryContainer::~NiShaderLibraryContainer()
{
    m_pkLibraryDesc = 0;
}
//---------------------------------------------------------------------------
NiShaderDesc* NiShaderToolkit::GetShaderDesc(const char* pcName)
{
    NiShaderDescContainer* pkContainer = NULL;

    m_kShaderDescCache.GetAt(pcName, pkContainer);

    if (pkContainer)
    {
        return pkContainer->m_pkDesc;
    }

    for (unsigned int ui = 0; ui < GetLibraryDescCount(); ui++)
    {
        NiShaderLibraryDesc* pkIntf = GetLibraryDescAt(ui);
        if (pkIntf)
        {
            NiShaderDesc* pkDesc = pkIntf->GetShaderDesc(pcName);
            if (pkDesc)
            {
                pkContainer = new NiShaderDescContainer();
                pkContainer->m_pkDesc = pkDesc;
                m_kShaderDescCache.SetAt(pkDesc->GetName(), pkContainer);
                return pkDesc;
            }
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
const char* NiShaderToolkit::GetAppStringForShaderDesc(const char* pcName)
{
    NiShaderDescContainer* pkContainer = NULL;
    m_kShaderDescCache.GetAt(pcName, pkContainer);
    if (pkContainer)
    {
        return (const char*) pkContainer->m_pcApplicationDescription;
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------
bool NiShaderToolkit::SetAppStringForShaderDesc(const char* pcName,
    const char* pcAppDesc)
{
    NiShaderDescContainer* pkContainer = NULL;
    m_kShaderDescCache.GetAt(pcName, pkContainer);
    if (pkContainer && pcAppDesc && strlen(pcAppDesc) > 0)
    {
        delete [] pkContainer->m_pcApplicationDescription;
        
        int ilen = strlen(pcAppDesc);
        pkContainer->m_pcApplicationDescription = new char[ilen + 1];
        strcpy(pkContainer->m_pcApplicationDescription, pcAppDesc);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderDescContainer::NiShaderDescContainer()
{
    m_pkDesc = NULL;
    m_pcApplicationDescription = NULL;
}
//---------------------------------------------------------------------------
NiShaderToolkit::NiShaderDescContainer::~NiShaderDescContainer()
{
    delete [] m_pcApplicationDescription;
    m_pkDesc = NULL;
    m_pcApplicationDescription = NULL;
}
//---------------------------------------------------------------------------
void NiShaderToolkit::SetShaderDirectory(const char* pcDir, bool bAppend)
{
    delete[] m_pcShaderProgramPath;
    if (pcDir != NULL && *pcDir != '\0')
    {
        m_pcShaderProgramPath = new char[strlen(pcDir) + 1];
        strcpy(m_pcShaderProgramPath, pcDir);
    }
    else
    {
        m_pcShaderProgramPath = NULL;
    }

    m_bAppendSubdir = bAppend;

    m_bUpdateShaderProgramDir = true;
}
//---------------------------------------------------------------------------
void NiShaderToolkit::UpdateShaderDirectory()
{
    if (ms_pkThis->m_bUpdateShaderProgramDir)
    {
        if (ms_pkThis->m_bAppendSubdir)
        {
            NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
            char acNewDir[_MAX_PATH];
            sprintf(acNewDir, "%s\\%s", ms_pkThis->m_pcShaderProgramPath, 
                pkFactory->GetRendererString());
            NiShaderFactory::AddShaderProgramFileDirectory(acNewDir);
        }
        else
        {
            NiShaderFactory::AddShaderProgramFileDirectory(
                ms_pkThis->m_pcShaderProgramPath);
        }
    }
}
//---------------------------------------------------------------------------
