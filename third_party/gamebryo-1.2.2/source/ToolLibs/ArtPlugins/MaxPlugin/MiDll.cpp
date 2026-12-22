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

/*
 * Standard DLL routines.
 */
#include "MaxImmerse.h"
#include "MiResource.h"
#include "MiUtils.h"
#include "MiViewerPlugin.h"
#include "MiExportPlugin.h"
#include "NiMaxShader.h"
#include "MiViewportPlugin.h"
#include <NiStringTokenizer.h>
#include "NiMAXPlatformMaterial.h"
#include <NiTAbstractPoolAllocator.h>

HINSTANCE hInstance;
static int giControlsInit = FALSE;

//---------------------------------------------------------------------------
BOOL WINAPI DllMain(HINSTANCE hinstDLL, ULONG fdwReason, LPVOID lpvReserved) 
{
    hInstance = hinstDLL;

    if (!giControlsInit) 
    {
        giControlsInit = TRUE;
        
#if MAX_RELEASE < 4000
        InitCustomControls(hInstance);
#endif
        InitCommonControls();
    }

    switch(fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        {
            char pcFileString[1024];
            sprintf(pcFileString, "%s%s", 
                GetCOREInterface()->GetDir(APP_MAXROOT_DIR),
                "plugins\\MaxImmerse\\");
            NiFramework::InitFramework(pcFileString, "Gamebryo Max Plugin", 
                MAXIMMERSEVERSION);
            char acScriptDir[1024];
        
            // Get plug-in directory.
            NiString strDllPath = getenv("NDL_TOOL_PLUGIN_PATH");
            NiString strShaderPath = getenv("NDL_SHADER_LIBRARY_PATH");

            if (strDllPath.IsEmpty())
            {
                MessageBox(NULL, 
                    "The environment variable NDL_TOOL_PLUGIN_PATH "
                    "must\nbe defined for this application to properly execute.",
                    "Missing Environment Variable", MB_OK | MB_ICONERROR);
            }

            if (strShaderPath.IsEmpty())
            {
                MessageBox(NULL, 
                    "The environment variable NDL_SHADER_LIBRARY_PATH "
                    "must\nbe defined for this application to properly execute.",
                    "Missing Environment Variable", MB_OK | MB_ICONERROR);
            }

            NiStringTokenizer strTok(strDllPath);
            while (!strTok.IsEmpty())
            {
                NiString strPath = strTok.GetNextToken(";");
                int iPtr = strPath.FindReverse('\\');
                assert(iPtr >= 0);
                if ((unsigned int) iPtr < strPath.Length() - 1)
                {
                    strPath += '\\';
                }

#if _MSC_VER == 1200 //VC6.0
                strPath += "Lib\\VC6\\";
#elif _MSC_VER == 1300 //VC7.0
                strPath += "Lib\\VC7\\";
#elif _MSC_VER == 1310 //VC7.1
                strPath += "Lib\\VC71\\";
#endif
                NiPluginManager::GetInstance()->AddPluginDirectory(strPath);
            }
            
            NiShaderToolkit* pkShaderKit = NiShaderToolkit::CreateToolkit();

            NiStringTokenizer strShaderTok(strShaderPath);
            bool bFirst = true;
            while (!strShaderTok.IsEmpty())
            {
                NiString strPath = strShaderTok.GetNextToken(";");
                int iPtr = strPath.FindReverse('\\');
                assert(iPtr >= 0);
                if ((unsigned int) iPtr < strPath.Length() - 1)
                {
                    strPath += '\\';
                }
    
                if (bFirst)
                {
                    NiString strFile = strPath + "Data";
                    pkShaderKit->SetShaderDirectory(strFile, true);
                    bFirst = false;
                }

                pkShaderKit->LoadFromDLL(strPath);
            }
            pkShaderKit->ReIndex();
            
            ReturnCode eNetworkReturnCode = SUCCESS;
            ReturnCode eLocalReturnCode = SUCCESS;

            NiString strNetworkPath = NiMAXOptions::GetNetworkScriptDirectory();
            if (!strNetworkPath.IsEmpty())
            {
                eNetworkReturnCode = NiScriptTemplateManager::GetInstance()->AddScriptDirectory(
                    strNetworkPath, true, false);
            }

            sprintf(acScriptDir, "%s%s", pcFileString,
                "Scripts\\");
            eLocalReturnCode = NiScriptTemplateManager::GetInstance()->AddScriptDirectory(
                acScriptDir, true, false);
            
            if (eLocalReturnCode != SUCCESS && eNetworkReturnCode != SUCCESS)
            {
                NiString strMessageBoxTxt = "Unable to load scripts from the following directories:\n";
                strMessageBoxTxt += acScriptDir;
                strMessageBoxTxt += "\n" + strNetworkPath;
                NiMessageBox(strMessageBoxTxt, "Gamebryo Art Script Loading Error");
            }

            NiMAXOptions::CreateOptions();
            NiTexture::SetMipmapByDefault(true);

            NiString strName = pcFileString;
            strName += "GamebryoMaxPlugin.log";
            int iLogID = NiLogger::OpenLog(strName, NiLogger::OPEN_OVERWRITE, 
#ifdef _DEBUG
               false, false);
#else
               false, false);
               //true, true);

#endif
            NiLogger::SetOutputToLogFile(NIMESSAGE_GENERAL_0, iLogID);
            SetLastError(0);

        }
        break;
    case DLL_PROCESS_DETACH:
        NiShaderToolkit::DestroyToolkit();
        NiMAXOptions::DestroyOptions();
        NiFramework::ShutdownFramework();
        break;
    };
    if(fdwReason == DLL_PROCESS_DETACH)
    {
        MiViewerPlugin::CleanUp();
    }

    return (TRUE);
}

//---------------------------------------------------------------------------
__declspec( dllexport ) const TCHAR* LibDescription() 
{ 
    return GetString(IDS_NI_LIB_DESC); 
}

//---------------------------------------------------------------------------
__declspec( dllexport ) int LibNumberClasses() 
{
    
#ifdef ALLOW_VIEWPORT_RENDERER
    return 5;
#else
    return 4;
#endif
}

//---------------------------------------------------------------------------
__declspec( dllexport ) ClassDesc* LibClassDesc(int i) 
{
    switch(i) 
    {
        case 0: return GetMAXViewerClassDesc();
        case 1: return GetMAXExportClassDesc();
        case 2: return GetGamebryoShaderDesc();
        case 3: return GetNiMAXPlatformMaterialDesc();
#ifdef ALLOW_VIEWPORT_RENDERER
        case 4: return GetMAXViewportClassDesc();
#endif
        default: return 0;
    }

}

//---------------------------------------------------------------------------
__declspec( dllexport ) ULONG LibVersion() 
{ 
    return VERSION_3DSMAX; 
}
//---------------------------------------------------------------------------


