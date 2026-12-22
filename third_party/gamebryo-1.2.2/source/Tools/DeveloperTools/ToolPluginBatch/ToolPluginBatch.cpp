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

#include <NiAnimation.h>
#include <NiCollision.h>
#include <NiCommand.h>
#include <NiMain.h>
#include <NiPluginToolkit.h>
#include <NiPortal.h>
#include <NiStandardSharedData.h>
#include <NiSystem.h>
#include <NiVersion.h>


#if _MSC_VER >= 1300    // VC 7.0 or higher

#include <iostream>
#include <fstream>
using namespace std;

#else   // VC 6.0

#include <ostream.h>

#endif


static bool RunScripts(NiCommand& kCmdLine)
{
    // Retrieve the process script (if any - the process script is optional)
    char acProcessScriptName[256];
    NiString strProcessScript;
    if (kCmdLine.String("p", acProcessScriptName))
        strProcessScript = acProcessScriptName;


    // Retrieve the export script name (if any - the export script is optional)
    char acExportScriptName[256];
    NiString strExportScript;
    if (kCmdLine.String("e", acExportScriptName))
        strExportScript = acExportScriptName;

    // Retrieve the import script name (optional)
    NiString strImportScript;
    {
        char acImportScriptName[256];

        if (kCmdLine.String("i", acImportScriptName))
            strImportScript = acImportScriptName;
    }

    // Retrieve the input file name (required)
    NiString strImportFile;
    {
        char acImportFileName[_MAX_PATH];
        if (kCmdLine.Filename(acImportFileName))
        {
            strImportFile = acImportFileName;
        }
        else
        {
            cout << "ERROR: No input file specified" << endl;

            return false;
        }
    }

    // Retrieve the output file name (required)
    NiString strExportFile;
    {
        char acExportFileName[_MAX_PATH];
        if (kCmdLine.Filename(acExportFileName))
        {
            strExportFile = acExportFileName;
        }
        else
        {
            cout << "ERROR: No output file specified" << endl;

            return false;
        }
    }

    NiScriptInfoPtr spProcessScript;
    if (!strProcessScript.IsEmpty())
    {
        spProcessScript = NiScriptTemplateManager::OpenScript(
            strProcessScript, false);

        if (!spProcessScript)
        {
            cout << "ERROR: The process script \"" << strProcessScript 
                << "\" could not be found." << endl;

            return false;
        }
    }

    // Note that no PS2 data is added to the data list.  Unlike tool plugin
    // testbed, this tool does not directly support the bidirectional PS2
    // viewer.
    NiSharedDataList* pkDataList = NiSharedDataList::GetInstance();
    pkDataList->Lock();
    pkDataList->DeleteAll();
    pkDataList->Unlock();

    // Execute the specified scripts to import, process and export the data

    if (strImportScript.IsEmpty())
    {
        // Simply find a matching import plugin and generate a default 
        // Import script for the file.  All properties will be defaulted
        NiString strResult = NiPluginHelpers::ImportAndExecute(
            NiImportPluginInfo::REPLACE, strImportFile);

        if (strResult.IsEmpty())
        {
            cout << "ERROR: Could not import file: \"" << strImportFile << "\""
                << endl;

            return false;
        }
    }
    else
    {
        // Use the specified explicit Import script to allow the user to set
        // values for each of the Import plugin's properties
        NiScriptInfoPtr spImportScript;
        spImportScript = NiScriptTemplateManager::OpenScript(
            strImportScript, false);

        if (!spImportScript)
        {
            cout << "ERROR: The import script \"" << strImportScript 
                << "\" could not be found." << endl;

            return false;
        }

        NiImportPluginInfo* pkImport = NULL;

        // Find the Import plugin - the script _must_ contain _exactly_ one
        // Import plugin, or else the app will explicitly fail
        unsigned int i;
        for (i = 0; i < spImportScript->GetPluginSet().GetSize(); i++)
        {
            NiPluginInfo* pkPlugin = spImportScript->GetPluginSet().GetAt(i);

            if (pkPlugin && pkPlugin->GetType().EqualsNoCase("IMPORT"))
            {
                if (pkImport)
                {
                    cout << "ERROR: The import script contained more than"
                        "one import script." << endl;

                    return false;
                }

                pkImport = NiDynamicCast(NiImportPluginInfo, pkPlugin);
            }
        }

        if (!pkImport)
        {
            cout << "ERROR: The import script contained no import plugins"
                << endl;

            return false;
        }

        NiString strPath; 
        NiString strFile; 
        NiString strExtension;
        NiPluginHelpers::ParseFullPath(strImportFile, strPath, strFile, strExtension);

        pkImport->SetFile(strFile);
        pkImport->SetExtension(strExtension);
        pkImport->SetDirectory(strPath);
        pkImport->SetImportType(NiImportPluginInfo::REPLACE);

        NiBatchExecutionResultPtr spResult 
            = NiFramework::GetFramework().ExecuteScript(spImportScript);

        if (!spResult->WasSuccessful())
        {
            cout << "ERROR: The import script failed to execute successfully."
                << endl;

            return false;
        }
    }

    // Check if the file was imported correctly
    pkDataList = NiSharedDataList::GetInstance();
    pkDataList->Lock();
    NiSharedData* pkScene = pkDataList->Get(
        NiGetSharedDataType(NiSceneGraphSharedData));
    pkDataList->Lock();

    if (!pkScene)
    {
        cout << "ERROR: Imported file was empty: \"" << strImportFile << "\""
            << endl;

        return false;
    }

    // Process script (if selected).
    if (spProcessScript)
    {
        NiBatchExecutionResultPtr spResult 
            = NiFramework::GetFramework().ExecuteScript(spProcessScript);

        if (!spResult->WasSuccessful())
        {
            cout << "ERROR: The process script failed to execute successfully."
                << endl;

            return false;
        }
    }

    // Export script
    NiScriptInfoPtr spExportScript;
    if (strExportScript.IsEmpty())
    {
        // Simply find a matching export plugin and generate a default 
        // Export script for the file.  All properties will be defaulted
        NiString strResult = NiPluginHelpers::ExportAndExecute(strExportFile);

        if (strResult.IsEmpty())
        {
            cout << "ERROR: Could not export file: \"" << strExportFile << "\""
                << endl;

            return false;
        }
    }
    else
    {
        spExportScript 
            = NiScriptTemplateManager::OpenScript(strExportScript, false);

        if (!spExportScript)
        {
            cout << "ERROR: The export script \"" << strExportScript 
                << "\" could not be found." << endl;

            return false;
        }

        // Export script.
        NiScriptInfoDialogs::CompileImportExportInfo(
            strExportFile, spExportScript, false,
            false);
        NiBatchExecutionResultPtr spResult 
            = NiFramework::GetFramework().ExecuteScript(spExportScript);

        if (!spResult->WasSuccessful())
        {
            cout << "ERROR: The export script failed to execute successfully."
                << endl;
            
            return false;
        }
    }

    cout << "SUCCESS: \"" << strImportFile << "\" -> \"" 
        << strExportFile << "\"" << endl;

    return true;
}

//---------------------------------------------------------------------------
int main(int argc, char** argv)
{
    // Get plug-in directory.
    const char* pcPluginPath = getenv("NDL_TOOL_PLUGIN_PATH");
    if (!pcPluginPath)
    {
        cout << "ERROR: The environment variable NDL_TOOL_PLUGIN_PATH "
            "must be defined." << endl;
        return -1;
    }

    // Get the current application directory.
    char acAppPath[_MAX_PATH];
    GetModuleFileName(NULL, acAppPath, _MAX_PATH);
    char* pcPtr = strrchr(acAppPath, '\\');
    assert(pcPtr);
    pcPtr += 1;
    *pcPtr = '\0';

    // Initialize the tool plugin framework (including Gamebryo)
    NiFramework::InitFramework(acAppPath, "NiPluginToolkit Batch Tool",
        GAMEBRYO_SDK_VERSION_STRING);

    // Parse the plugin directory path(s)
    NiStringTokenizer strTok(pcPluginPath);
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

        NiPluginManager::GetInstance()->AddPluginDirectory(strPath, true, 
            true);
    }

    // Parse the command line
    NiCommand kCmdLine(argc, argv);

    // Run the scripts on the desired file
    bool bReturn = RunScripts(kCmdLine);

    // Shutdown the entire framework (including Gamebryo)
    NiFramework::ShutdownFramework();

    return bReturn ? 0 : -1;
}
//---------------------------------------------------------------------------
