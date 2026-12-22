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

#include "NiD3DShaderFactory.h"
#include "NiD3DShaderLibrary.h"
#include "NiD3DShaderLibraryInterface.h"
#include "NiD3DShaderProgramFactory.h"
#include "NiD3DShader.h"

unsigned int NiD3DShaderFactory::ms_uiNewShaderValue = 0;
NiD3DShaderFactory* NiD3DShaderFactory::ms_pkD3DShaderFactory = NULL;

//---------------------------------------------------------------------------
void NiD3DShaderFactory::_SDMInit()
{
    NiD3DShaderFactory* pkFactory = 
        (NiD3DShaderFactory*)NiD3DShaderFactory::Create();
    if (!pkFactory)
    {
        NiD3DRenderer::Error("Failed to create shader factory!");
    }

#if defined(_USRDLL)
    RegisterClassCreationCallback(DefaultDLLCreateClass);
    RegisterRunParserCallback(DefaultDLLRunParser);
#endif
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::_SDMShutdown()
{
    NiD3DShaderFactory::Destroy();
}
//---------------------------------------------------------------------------
NiShaderFactory* NiD3DShaderFactory::Create()
{
    if (ms_pkD3DShaderFactory == 0)
    {
        NiD3DShaderFactory* pkFactory = new NiD3DShaderFactory();
        assert(pkFactory);
        ms_pkD3DShaderFactory = pkFactory;

        ms_pkShaderFactory = (NiShaderFactory*)ms_pkD3DShaderFactory;
    }

    return ms_pkShaderFactory;
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::Destroy()
{
    if (ms_pkD3DShaderFactory)
    {
        if (ms_pkShaderFactory == ms_pkD3DShaderFactory)
            ms_pkShaderFactory = NULL;

        delete ms_pkD3DShaderFactory;
        ms_pkD3DShaderFactory = NULL;
    }
}
//---------------------------------------------------------------------------
NiD3DShaderFactory::NiD3DShaderFactory() :
    NiShaderFactory(), 
    m_pkRenderer(NULL)
{
    m_pkShaderMap = new NiTStringPointerMap<NiShader*>(59, true);
    assert(m_pkShaderMap);
    m_pkLibraryMap = 
        new NiTStringPointerMap<NiShaderLibraryPtr>(37, false);
    assert(m_pkLibraryMap);
}
//---------------------------------------------------------------------------
NiD3DShaderFactory::~NiD3DShaderFactory()
{
    // We could call the PurgeAllShaderRendererData() function here to 
    // guarantee that all renderer data is released. We will assume that if 
    // the renderer has been deleted this will have already occured, and if
    // it hasn't, the renderer will take care of it.

    RemoveAllShaders();
    RemoveAllLibraries();
    
    delete m_pkShaderMap;
    delete m_pkLibraryMap;

    // Remove all global constant map entries
    NiTMapIterator kIter = m_kGlobalConstantMap.GetFirstPos();
    while (kIter)
    {
        const char* pcName;
        NiD3DGlobalConstantEntry* pkEntry = NULL;
        m_kGlobalConstantMap.GetNext(kIter, pcName, pkEntry);
        if (pkEntry)
            ReleaseGlobalShaderConstant(pcName);
    }

#if defined(_USRDLL)
    // Release libraries
    kIter = m_kLoadedShaderLibDLLs.GetFirstPos();
    while (kIter)
    {
        const char* pcName;
        HMODULE hModule;
        m_kLoadedShaderLibDLLs.GetNext(kIter, pcName, hModule);
        if (hModule)
            FreeLibrary(hModule);
    }
#endif //#if defined(_USRDLL)

    m_pkRenderer = 0;
}
//---------------------------------------------------------------------------
#if defined(_USRDLL)
bool NiD3DShaderFactory::DefaultDLLCreateClass(const char* pcLibName, 
    NiRenderer* pkRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    *ppkLibrary = NULL;

    if (!ms_pkD3DShaderFactory)
        return false;

    NID3DSLI_LOADLIBRARY pfnLoad = NULL;
    HMODULE hLibrary = GetModuleHandle(pcLibName);
    if (hLibrary == NULL)
    {
        // Load the interface library
        hLibrary = LoadLibrary(pcLibName);
        if (hLibrary == NULL)
        {
#ifdef _DEBUG
            ReportError(NISHADERERR_UNKNOWN, false, 
                "LoadLibrary failed on %s\n", pcLibName);
            DWORD dwError = GetLastError();
            ReportError(NISHADERERR_UNKNOWN, false, 
                "Get last error returned 0x%08x\n", dwError);
#endif
            return false;
        }

        // Ensure library was built with the same compiler
        NIGETCOMPILERVERSIONFUNCTION pfnGetCompilerVersionFunc =
            (NIGETCOMPILERVERSIONFUNCTION)GetProcAddress(hLibrary, 
            "GetCompilerVersion");
        if (pfnGetCompilerVersionFunc)
        {
            unsigned int uiShaderVersion = pfnGetCompilerVersionFunc();
            if (uiShaderVersion != (_MSC_VER))
            {
                ReportError(NISHADERERR_UNKNOWN, false, 
                    "Shader Library %s\n"
                    "was built with different version of Visual Studio.\n\n"
                    "Library compiled with %s.\n"
                    "This application compiled with %s.", pcLibName,
                    GetCompilerName(uiShaderVersion), 
                    GetCompilerName(_MSC_VER));
                FreeLibrary(hLibrary);
                return false;
            }
        }
        else
        {
            // Older version - run it anyway
        }

        // Fetch the library creation function
        pfnLoad = (NID3DSLI_LOADLIBRARY)GetProcAddress(hLibrary, 
            "LoadShaderLibrary");
        if (pfnLoad == 0)
        {
            ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to retrieve 'LoadShaderLibrary' function from %s\n", 
                pcLibName);
            FreeLibrary(hLibrary);
            return false;
        }

        ms_pkD3DShaderFactory->m_kLoadedShaderLibDLLs.SetAt(
            pcLibName, hLibrary);
    }
    else
    {
        // It was found once; it damn well better be found again!
        pfnLoad = (NID3DSLI_LOADLIBRARY)GetProcAddress(hLibrary, 
            "LoadShaderLibrary");
        assert (pfnLoad);
    }

    NiShaderLibrary* pkLibrary;
    bool bSuccess = pfnLoad(pkRenderer, iDirectoryCount, 
        apcDirectories, bRecurseSubFolders, &pkLibrary);

    // This code should change if non-D3D NiShader libraries are supported.
    if (!bSuccess || pkLibrary == NULL)
    {
        ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to load library from %s\n", pcLibName);
        return false;
    }

    NiShaderLibrary* pkExistingLib = 
        ms_pkD3DShaderFactory->FindLibrary(pkLibrary->GetName());
    if (pkExistingLib)
    {
        NiOutputDebugString("Library ");
        NiOutputDebugString(pkLibrary->GetName());
        NiOutputDebugString(" has been reloaded!\n");
        NiOutputDebugString("REPLACING EXISTING SHADER LIBRARY!\n");

        ms_pkD3DShaderFactory->RemoveLibrary(pkLibrary->GetName());
        delete pkExistingLib;
    }

    *ppkLibrary = pkLibrary;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DShaderFactory::DefaultDLLRunParser(const char* pcLibName, 
    NiRenderer* pkRenderer, const char* pcDirectory, bool bRecurseSubFolders)
{
    if (!ms_pkD3DShaderFactory)
        return false;

    // Load the interface library
    HMODULE hLibrary = LoadLibrary(pcLibName);
    if (hLibrary == 0)
    {
        ReportError(NISHADERERR_UNKNOWN, false, 
            "LoadLibrary failed on %s\n", pcLibName);
        return 0;
    }

    // Ensure library was built with the same compiler
    NIGETCOMPILERVERSIONFUNCTION pfnGetCompilerVersionFunc =
        (NIGETCOMPILERVERSIONFUNCTION)GetProcAddress(hLibrary, 
        "GetCompilerVersion");
    if (pfnGetCompilerVersionFunc)
    {
        unsigned int uiShaderVersion = pfnGetCompilerVersionFunc();
        if (uiShaderVersion != (_MSC_VER))
        {
            ReportError(NISHADERERR_UNKNOWN, false, 
                "Shader Library %s\n"
                "was built with different version of Visual Studio.\n\n"
                "Library compiled with %s.\n"
                "This application compiled with %s.", pcLibName,
                GetCompilerName(uiShaderVersion), GetCompilerName(_MSC_VER));
            FreeLibrary(hLibrary);
            return 0;
        }
    }
    else
    {
        // Older version - run it anyway
    }

    // Fetch the library parse function
    NID3DSLI_RUNPARSER pfnParse = (NID3DSLI_RUNPARSER)GetProcAddress(
        hLibrary, "RunShaderParser");

    if (pfnParse == 0)
    {
        ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to retrieve 'RunShaderParser' function from %s\n", 
            pcLibName);
        FreeLibrary(hLibrary);
        return 0;
    }

    unsigned int uiCount = pfnParse(pcDirectory, bRecurseSubFolders);

    FreeLibrary(hLibrary);

    return uiCount;
}
#endif //#if defined(_USRDLL)
//---------------------------------------------------------------------------
void NiD3DShaderFactory::SetRenderer(NiD3DRenderer* pkRenderer)
{
    if (m_pkRenderer != pkRenderer)
    {
        m_pkRenderer = pkRenderer;

        NiD3DShaderLibrary* pkLibrary = 
            (NiD3DShaderLibrary*)GetFirstLibrary();
        while (pkLibrary)
        {
            pkLibrary->SetRenderer(pkRenderer);
            pkLibrary = (NiD3DShaderLibrary*)GetNextLibrary();
        }
    }
}
//---------------------------------------------------------------------------
NiShader* NiD3DShaderFactory::RetrieveShader(const char* pcName, 
    unsigned int uiImplementation, bool bReportNotFound)
{
    if (!m_pkRenderer)
    {
        OutputDebugString("Attempting to RetrieveShader w/out a valid "
            "renderer!\n");
        return 0;
    }

    if (!pcName || (strcmp(pcName, "") == 0))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Attempting to RetrieveShader w/out a valid name!\n");
        return 0;
    }

    NiShader* pkShader = FindShader(pcName, uiImplementation);
    if (pkShader == 0)
    {
        // The shader is not currently loaded...
        // Check the libraries for it.
        // NOTE: Since we iterate over the libraries, if more than one 
        // library contains a shader of the same name, the first one
        // found is the one returned. This means ALL SHADERS MUST HAVE
        // UNIQUE NAMES to avoid issues.
        NiShaderLibrary* pkLibrary = GetFirstLibrary();
        while (pkLibrary)
        {
            pkShader = pkLibrary->GetShader(m_pkRenderer, pcName, 
                uiImplementation);
            if (pkShader)
            {
                // Insert it into the map
                InsertShader(pkShader, uiImplementation);

                // Register the shader w/ the renderer
                NiD3DShaderInterface* pkD3DSI = 
                    (NiD3DShaderInterface*)pkShader;
                m_pkRenderer->RegisterD3DShader(pkD3DSI);
                pkD3DSI->SetD3DRenderer(m_pkRenderer);

                // Stop
                break;
            }

            pkLibrary = GetNextLibrary();
        }
    }

    if (bReportNotFound && pkShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to find shader %s, Implementation %d\n", 
            pcName, uiImplementation);
    }

    return pkShader;
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::Geometry_AttachShader(NiGeometry* pkGeometry, 
    const char* pcName, unsigned int uiImplementation)
{
    NiD3DShaderInterface* pkShader = 
        (NiD3DShaderInterface*)RetrieveShader(pcName, uiImplementation);
    if (!pkShader)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_SHADERNOTFOUND, false, 
            "Cannot find shader %s, Implementation %d\n", 
            pcName, uiImplementation);
        return false;
    }

    // Store the shader in a smart pointer to ensure it gets released if
    // it fails initialization/setup and doesn't get attached.
    NiD3DShaderInterfacePtr spShader = pkShader;

    if (uiImplementation == NiShader::DEFAULT_IMPLEMENTATION)
        pkShader->SetIsBestImplementation(true);

    // The assumption here is that when the streaming 
    // system calls this function, it is doing so from the
    // NiGeometry::PostLinkObject function. Therefore, loading
    // will be completed and we can initialize the shader w/out
    // fear of disrupting the file cache.
    if (!pkShader->Initialize(m_pkRenderer))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Initialize on %s failed\n", pkShader->GetName());
        return false;
    }

    // Process it
    if (!pkShader->SetupGeometry(pkGeometry))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "SetupGeometry on %s failed\n", pkShader->GetName());
        return false;
    }

    pkGeometry->SetShader(pkShader);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::Geometry_AttachShader(NiGeometry* pkGeometry, 
    NiShader* pkShader)
{
    const char* pcName = pkShader->GetName();
    if (pcName == NULL)
    {
        // Create a name manually
        char acNewName[32];
        sprintf(acNewName, "NiD3DShader%d", ms_uiNewShaderValue++);
        pkShader->SetName(acNewName);
        pcName = pkShader->GetName();
    }

    unsigned int uiImplementation = pkShader->GetImplementation();
    NiD3DShaderInterface* pkStoredShader = 
        (NiD3DShaderInterface*)RetrieveShader(pcName, uiImplementation, 
            false);
    if (pkStoredShader)
    {
        // Check if shader name already exists with a different shader
        if (pkStoredShader != pkShader)
            return false;
    }
    else
    {
        m_pkRenderer->RegisterD3DShader((NiD3DShaderInterface*)pkShader);

        if (((NiD3DShaderInterface*)pkShader)->GetIsBestImplementation())
            uiImplementation = NiShader::DEFAULT_IMPLEMENTATION;
        InsertShader(pkShader, uiImplementation);
    }

    return Geometry_AttachShader(pkGeometry, pcName, uiImplementation);
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::Geometry_DetachShader(NiGeometry* pkGeometry)
{
    if (!pkGeometry)
        return false;

    NiD3DShaderInterface* pkD3DShader = 
        (NiD3DShaderInterface*)(pkGeometry->GetShader());
    if (!pkD3DShader)
    {
        // There was no shader, so I guess it's ok!
        return true;
    }

    const char* pcShaderName = pkD3DShader->GetName();

    pkGeometry->SetShader(0);

    return true;
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::InsertShader(NiShader* pkShader, 
    unsigned int uiImplementation)
{
    if (!pkShader)
        return;

    assert (uiImplementation == NiShader::DEFAULT_IMPLEMENTATION ||
        uiImplementation == pkShader->GetImplementation());

    // We want to allow for the same shader, but different implementations.
    // So, we will tack the impelemtnation number on the end of the shader
    // name when we place it in the list.
    char acFullName[_MAX_PATH];
    sprintf(acFullName, "%s%d", pkShader->GetName(), uiImplementation);

    assert(m_pkShaderMap);
    m_pkShaderMap->SetAt(acFullName, pkShader);
}
//---------------------------------------------------------------------------
NiShader* NiD3DShaderFactory::FindShader(const char* pcName,
    unsigned int uiImplementation)
{
    assert(m_pkShaderMap);

    NiShader* pkShader = 0;

    char acFullName[_MAX_PATH];
    sprintf(acFullName, "%s%d", pcName, uiImplementation);

    if (m_pkShaderMap->GetAt(acFullName, pkShader))
        return pkShader;

    return 0;
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveShader(const char* pcName,
    unsigned int uiImplementation)
{
    assert(m_pkShaderMap);

    char acFullName[_MAX_PATH];
    sprintf(acFullName, "%s%d", pcName, uiImplementation);

    m_pkShaderMap->RemoveAt(acFullName);
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveAllShaders()
{
    assert(m_pkShaderMap);

    m_pkShaderMap->RemoveAll();
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::InsertLibrary(NiShaderLibrary* pkLibrary)
{
    if (!pkLibrary)
        return;

    assert(m_pkLibraryMap);

    m_pkLibraryMap->SetAt(pkLibrary->GetName(), pkLibrary);
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiD3DShaderFactory::FindLibrary(const char* pcName)
{
    assert(m_pkLibraryMap);

    NiShaderLibraryPtr spLibrary = 0;

    if (m_pkLibraryMap->GetAt(pcName, spLibrary))
        return spLibrary;

    return 0;
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveLibrary(const char* pcName)
{
    assert(m_pkLibraryMap);

    NiShaderLibraryPtr spLibrary = 0;

    if (m_pkLibraryMap->GetAt(pcName, spLibrary))
    {
        if (spLibrary->GetRefCount() == 2)
        {
            m_pkLibraryMap->RemoveAt(pcName);
            // This doesn't have to be here, as it will occur when the
            // function exits. For testing purposes, it is here.
            spLibrary = 0;
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveAllLibraries()
{
    assert(m_pkLibraryMap);

    NiD3DShaderLibrary* pkLibrary = 
        (NiD3DShaderLibrary*)NiD3DShaderFactory::GetFirstLibrary();
    while (pkLibrary)
    {
        m_pkLibraryMap->RemoveAt(pkLibrary->GetName());

        pkLibrary = 
            (NiD3DShaderLibrary*)NiD3DShaderFactory::GetNextLibrary();
    }

    m_pkLibraryMap->RemoveAll();
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiD3DShaderFactory::GetFirstLibrary()
{
    if (!m_pkLibraryMap)
        return 0;

    m_kLibraryIter = m_pkLibraryMap->GetFirstPos();
    if (m_kLibraryIter)
    {
        const char* pcName;
        NiShaderLibraryPtr spLibrary;
        m_pkLibraryMap->GetNext(m_kLibraryIter, pcName, spLibrary);
        return spLibrary;
    }

    return 0;
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiD3DShaderFactory::GetNextLibrary()
{
    if (!m_pkLibraryMap)
        return 0;

    if (m_kLibraryIter)
    {
        const char* pcName;
        NiShaderLibraryPtr spLibrary;
        m_pkLibraryMap->GetNext(m_kLibraryIter, pcName, spLibrary);
        return spLibrary;
    }
    return 0;
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::PurgeAllShaderRendererData()
{
    // PurgeAllShaderRendererData is called when the application wishes to
    // destroy the renderer, but retain the currently 'loaded' shader list.
    // This will call NiD3DRenderer::PurgeAllD3DShaders to destroy the
    // renderer specific data contained in them. However, the 'shell' of the
    // shader will still exist to allow for recreation of the data and reuse
    // of the shader.
    if (!m_pkRenderer)
        return;

    m_pkRenderer->PurgeAllD3DShaders();
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RestoreAllShaderRendererData()
{
    if (!m_pkRenderer || !m_pkShaderMap)
        return;

    // The shader map will be walked, with each shader being 'recreated'.
    NiShader* pkShader = 0;
    const char* pcName;
    NiTMapIterator kIter = m_pkShaderMap->GetFirstPos();
    while (kIter)
    {
        m_pkShaderMap->GetNext(kIter, pcName, pkShader);
        if (pkShader)
        {
            // Set the renderer pointer
            NiD3DShaderInterface* pkD3DShader = 
                (NiD3DShaderInterface*)pkShader;
            if (pkD3DShader->IsInitialized() == false)
            {
                pkD3DShader->SetD3DRenderer(m_pkRenderer);
                pkD3DShader->RecreateRendererData();
                m_pkRenderer->RegisterD3DShader(pkD3DShader);
            }
        }
    }
}
//---------------------------------------------------------------------------
// Global shader constant mappings
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::RegisterGlobalShaderConstant(const char* pcKey, 
    NiShaderAttributeDesc::AttributeType eType, 
    unsigned int uiDataSize, void* pvInitialData)
{
    if (!ms_pkD3DShaderFactory)
        return false;

    // See if the global is already registered...
    NiD3DGlobalConstantEntry* pkEntry = 
        ms_pkD3DShaderFactory->GetGlobalShaderConstantEntry(pcKey);

    if (pkEntry)
    {
        // Ensure that it is the same type!
        if (pkEntry->GetType() != eType)
        {
            assert(!"NiD3DRenderer::RegisterGlobalShaderConstant> Entry "
                "type conflict!");
            return false;
        }

        // Inc the ref count manually!
        pkEntry->IncRefCount();
        return true;
    }

    // Wasn't in the map, so create it!
    pkEntry = new NiD3DGlobalConstantEntry(pcKey, eType, uiDataSize, 
        pvInitialData);
    if (!pkEntry)
    {
        assert(!"NiD3DRenderer::RegisterGlobalShaderConstant> Failed to "
            "create entry!");
        return false;
    }

    // Hand increment the ref count
    pkEntry->IncRefCount();

    // Add it to the map
    ms_pkD3DShaderFactory->m_kGlobalConstantMap.SetAt(pkEntry->GetKey(), 
        pkEntry);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::ReleaseGlobalShaderConstant(const char* pcKey)
{
    if (!ms_pkD3DShaderFactory)
        return false;

    NiD3DGlobalConstantEntry* pkEntry = 
        ms_pkD3DShaderFactory->GetGlobalShaderConstantEntry(pcKey);

    if (!pkEntry)
        return false;

    if (pkEntry->GetRefCount() == 1)
        ms_pkD3DShaderFactory->m_kGlobalConstantMap.RemoveAt(pcKey);

    pkEntry->DecRefCount();

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::RetrieveGlobalShaderConstant(const char* pcKey,
    unsigned int& uiDataSize, void*& pvData)
{
    if (!ms_pkD3DShaderFactory)
        return false;

    NiD3DGlobalConstantEntry* pkEntry = 
        ms_pkD3DShaderFactory->GetGlobalShaderConstantEntry(pcKey);

    if (!pkEntry)
        return false;

    uiDataSize = pkEntry->GetDataSize();
    pvData = pkEntry->GetDataSource();

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::UpdateGlobalShaderConstant(const char* pcKey,
    unsigned int uiDataSize, void* pvData)
{
    if (!ms_pkD3DShaderFactory)
        return false;

    NiD3DGlobalConstantEntry* pkEntry = 
        ms_pkD3DShaderFactory->GetGlobalShaderConstantEntry(pcKey);

    if (!pkEntry)
        return false;

    pkEntry->SetData(uiDataSize, pvData);

    return true;
}
//---------------------------------------------------------------------------
NiD3DGlobalConstantEntry* NiD3DShaderFactory::GetGlobalShaderConstantEntry(
    const char* pcKey)
{
    NiD3DGlobalConstantEntry* pkEntry;
    
    if (ms_pkD3DShaderFactory->m_kGlobalConstantMap.GetAt(pcKey, pkEntry))
        return pkEntry;

    return 0;
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::GetMinorPixelShaderVersion(
    const unsigned int uiVersion)
{
    return D3DSHADER_VERSION_MINOR(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::GetMajorPixelShaderVersion(
    const unsigned int uiVersion)
{
    return D3DSHADER_VERSION_MAJOR(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::CreatePixelShaderVersion(
    const unsigned int uiMajorVersion, const unsigned int uiMinorVersion)
{
    return D3DPS_VERSION(uiMajorVersion, uiMinorVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::GetMinorVertexShaderVersion(
    const unsigned int uiVersion)
{
    return D3DSHADER_VERSION_MINOR(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::GetMajorVertexShaderVersion(
    const unsigned int uiVersion)
{
    return D3DSHADER_VERSION_MAJOR(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiD3DShaderFactory::CreateVertexShaderVersion(
    const unsigned int uiMajorVersion, const unsigned int uiMinorVersion)
{
    return D3DVS_VERSION(uiMajorVersion, uiMinorVersion);
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::IsActiveFactory()
{
    return (ms_pkShaderFactory == ms_pkD3DShaderFactory);
}
//---------------------------------------------------------------------------
bool NiD3DShaderFactory::SetAsActiveFactory()
{
    if (IsActiveFactory())
        return false;

    ms_pkShaderFactory->RemoveAllShaders();
    ms_pkShaderFactory->RemoveAllLibraries();

    ms_pkShaderFactory = ms_pkD3DShaderFactory;
    return true;
}
//---------------------------------------------------------------------------
NiD3DShaderFactory* NiD3DShaderFactory::GetD3DShaderFactory()
{
    return ms_pkD3DShaderFactory;
}
//---------------------------------------------------------------------------
const char* NiD3DShaderFactory::GetFirstProgramDirectory(
    NiTListIterator& kIter)
{
    NiD3DShaderProgramFactory* pkSPFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (!pkSPFactory)
        return 0;

    return pkSPFactory->GetFirstProgramDirectory(kIter);
}
//---------------------------------------------------------------------------
const char* NiD3DShaderFactory::GetNextProgramDirectory(
    NiTListIterator& kIter)
{
    NiD3DShaderProgramFactory* pkSPFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (!pkSPFactory)
        return 0;

    return pkSPFactory->GetNextProgramDirectory(kIter);
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::AddProgramDirectory(const char* pacDirectory)
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->AddProgramDirectory(pacDirectory);
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveProgramDirectory(const char* pacDirectory)
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->RemoveProgramDirectory(pacDirectory);
}
//---------------------------------------------------------------------------
void NiD3DShaderFactory::RemoveAllProgramDirectories()
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->RemoveAllProgramDirectories();
}
//---------------------------------------------------------------------------
const char* NiD3DShaderFactory::GetCompilerName(unsigned int uiVersion)
{
    if (uiVersion == 1200)
        return "VS 6.0";
    else if (uiVersion == 1300)
        return "VS 7.0";
    else if (uiVersion == 1310)
        return "VS 7.1";
    else
        return "Unknown version";
}
//---------------------------------------------------------------------------
const char* NiD3DShaderFactory::GetRendererString() const
{
#if defined(_DX8)
     return "DX8";
#elif defined(_DX9)
     return "DX9";
#elif defined(_XBOX)
     return "XBox";
#else
     return NULL;       
#endif
}
//---------------------------------------------------------------------------
