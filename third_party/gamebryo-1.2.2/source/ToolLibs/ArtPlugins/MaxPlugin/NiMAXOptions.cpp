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
#include "MaxImmerse.h"
#include "NiMAXOptions.h"
#include "MaxImmerse422Conversion.h"
#include <NiDefaultScriptWriter.h>
#include <NiDefaultScriptReader.h>

static bool ms_bUseOldBehaviorUserHasBeenWarned = false;
bool NiMAXOptions::ms_bFirst = true;
NiPluginInfo* NiMAXOptions::ms_pkDatabase = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastExportScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastProcessScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastDX8ViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastDX9ViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastXboxViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastPS2ViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastGameCubeViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastSceneImmerseViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastCustomViewerScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastViewportScript = NULL;
NiScriptInfoPtr NiMAXOptions::ms_spLastAnimationToolViewerScript = NULL;
NiCriticalSection NiMAXOptions::g_kOptionsCS;
 
#define MAX_VALUE_LENGTH 25000
#define SPACE_REPLACEMENT "_-_"
#define TAB_REPLACEMENT "_\\t_"
#define NEWLINE_REPLACEMENT "_\\n_"
//---------------------------------------------------------------------------
NiString ConvertFromSpacesAndTabs(NiString strIn)
{
    CHECK_MEMORY();
    strIn.Replace(" ", SPACE_REPLACEMENT);
    strIn.Replace("\t", TAB_REPLACEMENT);
    strIn.Replace("\n", NEWLINE_REPLACEMENT);
    CHECK_MEMORY();
    return strIn;
}

//---------------------------------------------------------------------------
NiString ConvertToSpacesAndTabs(NiString strIn)
{
    CHECK_MEMORY();
    strIn.Replace(SPACE_REPLACEMENT, " ");
    strIn.Replace(TAB_REPLACEMENT, "\t");
    strIn.Replace(NEWLINE_REPLACEMENT, "\n");
    CHECK_MEMORY();
    return strIn;
}

//---------------------------------------------------------------------------
//#define LOG_IT_ALL
void EchoNodeOptions(INode* pkNode)
{
    CHECK_MEMORY();
    if (!pkNode)
    {
        NILOGERROR("No INODE found in Echo Node Options");
        return;
    }
    TSTR tBuffer;
    pkNode->GetUserPropBuffer(tBuffer);
#ifdef LOG_IT_ALL
    NiOutputDebugString("***********************************\n");
    NiOutputDebugString("*    ECHOING NODE OPTIONS         *\n");
    NiOutputDebugString("***********************************\n");
    NiOutputDebugString(tBuffer);
    NiOutputDebugString("\n***********************************\n");
//#else
    NiMessageBox(tBuffer, "Echo Node Options");
#endif
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

void NiMAXOptions::CreateOptions()
{
    CHECK_MEMORY();
    if (ms_pkDatabase)
    {
        return;
    }
    else
    {
        ms_pkDatabase = new NiPluginInfo();
        ms_spLastExportScript = NULL;
        ms_spLastProcessScript = NULL;
        ms_spLastDX8ViewerScript = NULL;
        ms_spLastDX9ViewerScript = NULL;
        ms_spLastXboxViewerScript = NULL;
        ms_spLastPS2ViewerScript = NULL;
        ms_spLastGameCubeViewerScript = NULL;
        ms_spLastSceneImmerseViewerScript = NULL;
        ms_spLastCustomViewerScript = NULL;
        ms_spLastViewportScript = NULL;
        ms_spLastAnimationToolViewerScript = NULL;
        SetDefaultOptions();
        ReadOptions(GetCOREInterface());
        CHECK_MEMORY();
    }
}
//---------------------------------------------------------------------------

void NiMAXOptions::DestroyOptions()
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    WriteOptions(GetCOREInterface());
    ms_spLastExportScript = NULL;
    ms_spLastProcessScript = NULL;
    ms_spLastDX8ViewerScript = NULL;
    ms_spLastDX9ViewerScript = NULL;
    ms_spLastXboxViewerScript = NULL;
    ms_spLastPS2ViewerScript = NULL;
    ms_spLastGameCubeViewerScript = NULL;
    ms_spLastSceneImmerseViewerScript = NULL;
    ms_spLastCustomViewerScript = NULL;
    ms_spLastViewportScript = NULL;
    ms_spLastAnimationToolViewerScript = NULL;
    delete ms_pkDatabase;
    ms_pkDatabase = NULL;
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
bool NiMAXOptions::MatchesCurrentVersion(Interface* pkInterface)
{
    CHECK_MEMORY();
    INode* pkNode = pkInterface->GetRootNode();
    if (pkNode)
    {
        int i = 0;
        if(!pkNode->GetUserPropInt(MAXIMMERSE_VERSION_KEY, i))
            return false;

        if (i < LAST_VERSION_AFFECTING_OPTIONS)
            return false;
        else
            return true;
    }
    return false;
}
        
//---------------------------------------------------------------------------
void NiMAXOptions::SetDefaultOptions()
{
    g_kOptionsCS.Lock();
#ifdef LOG_IT_ALL
    NiOutputDebugString("***********************************\n");
    NiOutputDebugString("*    SETTING DEFAULT OPTIONS      *\n");
    NiOutputDebugString("***********************************\n");
#endif
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    SetInt(MAXIMMERSE_VERSION_KEY, MAXIMMERSEVERSIONINT );
    SetValue(NI_TEXTURES, NI_KEEP_IN_MAIN_NIF);
    SetBool(NI_USEOLDBEHAVIOR, false); 
    SetBool(NI_USEAREASUPERSPRAY, false); 
    SetBool(NI_USEOLDSPINTIME , false);
    SetValue(NI_IMAGE_FILE_DIR , "");
    SetInt(NI_EXPORT_PLATFORM , (int) RENDER_DX8);
    SetBool(NI_CONVERT_CAMERAS, true); 
    SetBool(NI_CONVERT_LIGHTS , true);
    //SetBool(NI_CONVERT_VERTEX_WEIGHTS, false); 
    SetBool(NI_USE_APPTIME , true);
    SetBool(NI_CONVERT_CSASKEYFRAMES, false); 
    SetBool(NI_PER_TEXTURE_OVERRIDE , false);
    SetInt(NI_PIXEL_LAYOUT , (int)NiTexture::FormatPrefs::PIX_DEFAULT);
    SetBool(NI_EXTRACT_KEYFRAMES, false); 
    SetBool(NI_EXTRACT_SEPERATE_SEQUENCES, false);
    SetInt(NI_VIEWER_TYPE, (int)MiViewerPlugin::MAX_DX9_VIEWER);
    SetInt(NI_RESX , 640);
    SetInt(NI_RESY, 480);
    SetInt(NI_SKINNING_THRESHOLD, 5);
    SetBool(NI_WINDOWED, true); 
    SetBool(NI_VIEWER_STRIPIFY, true);
    SetBool(NI_USE_TEMPLATE_FOR_SCRIPT, true);
    SetValue(NI_DX8_VIEWER_SCRIPT, "");
    SetValue(NI_DX9_VIEWER_SCRIPT, "");
    SetValue(NI_PS2_VIEWER_SCRIPT, "");
    SetValue(NI_XBOX_VIEWER_SCRIPT, "");
    SetValue(NI_NGC_VIEWER_SCRIPT, "");
    SetValue(NI_CUSTOM_VIEWER_SCRIPT, "");
    SetValue(NI_VIEWPORT_SCRIPT, "");
    SetValue(NI_ANIMATION_TOOL_SCRIPT, "");
    SetValue(NI_SCENEIMMERSE_SCRIPT, "");
    SetValue(NI_EXPORT_SCRIPT, "");
    SetValue(NI_PROCESS_SCRIPT, "");
    SetValue(NI_NETWORK_SCRIPT_PATH, "");
    SetBool(NI_LOG_ERRORS_PROMPT, true);
    SetBool(NI_LAST_ERROR_PROMPT_RETURN, true);
    SetBool(NI_USE_OLD_PARTICLE_EXPORTER, false);

    HandleValue(NI_DX8_VIEWER_SCRIPT_NAME, "Default DX8 Viewer Script");
    HandleValue(NI_DX9_VIEWER_SCRIPT_NAME, "Default DX9 Viewer Script");
    HandleValue(NI_EXPORT_SCRIPT_NAME, "Default Export Script");
    HandleValue(NI_PROCESS_SCRIPT_NAME, "Default Process Script");
    HandleValue(NI_PS2_VIEWER_SCRIPT_NAME, "Default PS2 Viewer Script");
    HandleValue(NI_XBOX_VIEWER_SCRIPT_NAME, "Default XBox Viewer Script");
    HandleValue(NI_NGC_VIEWER_SCRIPT_NAME, "Default NGC Viewer Script");
    HandleValue(NI_CUSTOM_VIEWER_SCRIPT_NAME, "Default Custom Viewer Script");
    HandleValue(NI_SCENEIMMERSE_SCRIPT_NAME, "Default SceneImmerse Viewer Script");
    HandleValue(NI_VIEWPORT_SCRIPT_NAME, "Default Viewport Script");
    HandleValue(NI_ANIMATION_TOOL_SCRIPT_NAME, "Default KFMViewer Script");
    SetValue(NI_FILENAME, "temp.nif");

#ifdef LOG_IT_ALL
    NiOutputDebugString("***********************************\n");
#endif
    CHECK_MEMORY();
    g_kOptionsCS.Unlock();
}
//---------------------------------------------------------------------------

void NiMAXOptions::ReadOptions(Interface* pkInterface)
{
    CHECK_MEMORY();
    g_kOptionsCS.Lock();

#ifndef _DEBUG 
    try
#endif
    {
    #ifdef LOG_IT_ALL
        NiOutputDebugString("-------------------------------------\n");
        NiOutputDebugString("|***********************************|\n");
        NiOutputDebugString("|*    READING OPTIONS              *|\n");
        NiOutputDebugString("|***********************************|\n");
        NiOutputDebugString("-------------------------------------\n");
    #endif
        TCHAR acInput[MAX_VALUE_LENGTH];
        assert(ms_pkDatabase);

        NiScriptTemplateManager* pkManager = 
            NiScriptTemplateManager::GetInstance();
    

        NiString strSection = NI_OPTIONS_SECTION;

        TCHAR acFilename[MAX_PATH];
        GetCfgFilename(pkInterface, acFilename);
    
        INode* pkNode = pkInterface->GetRootNode();

        GetPrivateProfileString(strSection, MAXIMMERSE_VERSION_KEY, "", acInput, 
            1024, acFilename); 
 
        if (acInput[0] == NULL)
        {
            #ifdef LOG_IT_ALL
            NiOutputDebugString("***********************************\n");
            NiOutputDebugString(" INI IS OUT OF DATE... CONVERTING OLD INI,,,\n");
            NiOutputDebugString("***********************************\n");
            #endif

            SetDefaultOptions();
            HandleDeprecatedINIOptions(pkInterface);
            HandleDeprecatedNodeOptions(pkInterface);
            ms_bFirst = false;
            CHECK_MEMORY();
    //        NiMessageBox("Converted old INI Options", "Message");

            // To enter this code block, the file mimmerse.ini did not
            // exist.  Create the file on disk.
            WriteOptions(pkInterface);
        }
    
        #ifdef LOG_IT_ALL
        NiOutputDebugString("***********************************\n");
        NiOutputDebugString("Reading the mimmerse.ini file settings....\n");
        NiOutputDebugString("***********************************\n");
        // Read values from the INI file
        #endif
        NiString strValue;

        unsigned int ui = 0;
        for (; ui < ms_pkDatabase->GetParameterCount(); ui++)
        {
            NiParameterInfo* pkParam = ms_pkDatabase->GetParameterAt(ui);
            if (pkParam)
            {
                NiString strKey = pkParam->GetKey();
            
                GetPrivateProfileString(strSection, strKey, "", acInput, 
                    MAX_VALUE_LENGTH, acFilename);

                if (acInput[0] != NULL)
                {
                    strValue = ConvertToSpacesAndTabs(acInput);
                    SetValue(strKey, strValue);
                    HandleValue(strKey, strValue);
                }
            }
        }

        NiOutputDebugString("Read INI Options\n");
        // Read deprecated node values
        if (!MatchesCurrentVersion(pkInterface))
        {
            #ifdef LOG_IT_ALL
            NiOutputDebugString("***********************************\n");
            NiOutputDebugString("The root node has deprecated tags.. converting...\n");
            NiOutputDebugString("***********************************\n");
            #endif

            HandleDeprecatedNodeOptions(pkInterface);
            ms_bFirst = false;
            CHECK_MEMORY();
            g_kOptionsCS.Unlock();
            NiOutputDebugString("Handled Deprecated Node Options\n");
            return;
        }

        #ifdef LOG_IT_ALL
        NiOutputDebugString("***********************************\n");
        NiOutputDebugString("Reading the MAX root node's settings....\n");
        NiOutputDebugString("***********************************\n");
        #endif

        TSTR strBuf;
        TSTR strNul = "\0";
        pkNode->GetUserPropBuffer(strBuf);
        strBuf[strBuf.length()-1] = '\0';
        NiOutputDebugString("Got user prop buffer from node.\n");
    
        strSection = "GamebryoTemp";
        NiString strData = (const char*)strBuf;
        assert(strBuf.length() == (int)strData.Length());
        NiString strFile = pkInterface->GetDir(APP_PLUGCFG_DIR);
        int iLen = strFile.Length();
        if (iLen)
        {
            if (strFile.GetAt(iLen - 1) != '\\')
                strFile += "\\";
        }
        strFile += "GamebryoTemp.ini";

        {
            NiFile tempFile((const char*)strFile, NiFile::WRITE_ONLY);
            NiString strTempBuf = "[GamebryoTemp]\n" + strData + "\n";
            tempFile.PutS(strTempBuf);
        }

        NiOutputDebugString("Wrote PrivateProfileSection.\n");
        NILOG(NIMESSAGE_GENERAL_0, "strData Length: %d\n", strData.Length());
        CHECK_MEMORY();

        NiOutputDebugString("GamebryoTemp.ini is created.\n");
        // Read values from the node itself
        for (ui = 0; ui < ms_pkDatabase->GetParameterCount(); ui++)
        {
            NiParameterInfo* pkParam = ms_pkDatabase->GetParameterAt(ui);
            if (pkParam)
            {
                NiString strKey = pkParam->GetKey();
                //NiString strOutput = "Key:" + strKey + "\t";

                if (pkNode && SaveInNode(strKey))
                {
                    GetPrivateProfileString(strSection, strKey, "", acInput, 
                        MAX_VALUE_LENGTH, strFile);

                    if (acInput[0] != NULL)
                    {
                        NiString strValue = ConvertToSpacesAndTabs(acInput);
                        SetValue(strKey, strValue);
                        HandleValue(strKey, strValue);
                    }
                }
            }
        }
    
        NiOutputDebugString("GamebryoTemp.ini is written.\n");
    

    #ifdef LOG_IT_ALL
        NiOutputDebugString("***********************************\n");
        NiOutputDebugString("-------------------------------------\n");
    #endif
        ms_bFirst = false;
        CHECK_MEMORY();
        NiOutputDebugString("End Read Options");
    }
#ifndef _DEBUG 
    catch (...)
    {
        g_kOptionsCS.Unlock();
        NiOutputDebugString("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        NiOutputDebugString("\nAn exception has occured during reading options.\n\n");
        NiLogger::FlushAllLogs();
        NiMessageBox("An exception has occured. Press OK to continue", 
            "Options Exception");
        return;
    }
#endif
    g_kOptionsCS.Unlock();

}
//---------------------------------------------------------------------------

void WriteScript(NiScriptInfo* pkInfo)
{
    CHECK_MEMORY();
    NiScriptTemplateManager* pkManager = 
        NiScriptTemplateManager::GetInstance();
    if (pkInfo && pkInfo->IsDirty() && 
        NiMAXOptions::GetValue(NI_USE_TEMPLATE_FOR_SCRIPT))
        pkManager->WriteScript(pkInfo, pkInfo->GetFile());
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void WriteScripts()
{
    CHECK_MEMORY();
    NiMAXOptions::g_kOptionsCS.Lock();
    NiScriptInfo* pkInfo = NiMAXOptions::GetDX8ViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetDX9ViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetPS2ViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetSceneImmerseViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetGameCubeViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetCustomViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetProcessScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetExportScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetXboxViewerScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetViewportScript();
    WriteScript(pkInfo);
    pkInfo = NiMAXOptions::GetAnimationViewerScript();
    WriteScript(pkInfo);
    NiMAXOptions::g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXOptions::WriteOptions(Interface* pkInterface)
{
    CHECK_MEMORY();
    g_kOptionsCS.Lock();
#ifndef _DEBUG 
    try 
#endif
    {

    #ifdef LOG_IT_ALL
        NiOutputDebugString("***********************************\n");
        NiOutputDebugString("*    WRITING OPTIONS              *\n");
        NiOutputDebugString("***********************************\n");
    #endif
        if (!MatchesCurrentVersion(pkInterface))
        {
            RemoveDeprecatedOptions(pkInterface);
            CHECK_MEMORY();
        }

        assert(ms_pkDatabase);
        NiString strSection = NI_OPTIONS_SECTION;

        TCHAR acFilename[MAX_PATH];
        GetCfgFilename(pkInterface, acFilename);
    
        INode* pkNode = pkInterface->GetRootNode();


        NiOutputDebugString("Begin Writing Scripts...\n");
        WriteScripts();
        NiOutputDebugString("End Writing Scripts...\n");

        for (unsigned int ui = 0; ui < ms_pkDatabase->GetParameterCount(); ui++)
        {
            NiParameterInfo* pkParam = ms_pkDatabase->GetParameterAt(ui);
            if (pkParam)
            {
                NiString strValue = ConvertFromSpacesAndTabs((const char*)
                    pkParam->GetValue());
                NiString strKey = pkParam->GetKey();
                WritePrivateProfileString(strSection, strKey, 
                    strValue, acFilename);
                TSTR kKey( (const char*)strKey);
                TSTR kValue((const char*) strValue);
                if (pkNode && SaveInNode((const char*) strKey))
                    pkNode->SetUserPropString(kKey, kValue);
            }
        }

    #ifdef LOG_IT_ALL
        NiOutputDebugString("***********************************\n");
    #endif
        CHECK_MEMORY();
    }
#ifndef _DEBUG 
    catch (...)
    {
        g_kOptionsCS.Unlock();
        NiOutputDebugString("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        NiOutputDebugString("\nAn exception has occured during writing options.\n\n");
        NiLogger::FlushAllLogs();
        NiMessageBox("An exception has occured. Press OK to continue", 
            "Options Exception");
        return;
    }
#endif

    g_kOptionsCS.Unlock();

}
//---------------------------------------------------------------------------

void NiMAXOptions::RemoveOptionsExtraData(NiNode* pkNode)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    if(pkNode != NULL)
    {
        pkNode = (NiNode*)pkNode->GetObjectByName("Scene Root");

        if(pkNode == NULL)
            return;

        NiTSet<const char*> kNames;
        unsigned int ui;
        for (ui = 0; ui < pkNode->GetExtraDataSize(); ui++)
        {
            NiExtraData* pkExtraData = pkNode->GetExtraDataAt(ui);
            if (pkExtraData && NiIsKindOf(NiStringExtraData, pkExtraData))
            {
                assert(pkExtraData->GetName());
                kNames.Add(pkExtraData->GetName());
            }
        }
        for (ui = 0; ui < kNames.GetSize(); ui++)
        {
            pkNode->RemoveExtraData(kNames.GetAt(ui));
        }
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

void NiMAXOptions::RemoveDeprecatedOptions(Interface* pkIntf)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    INode* pkRoot = pkIntf->GetRootNode();
    if (pkRoot)
    {
        TSTR strBuf = "\0";
        pkRoot->SetUserPropBuffer(strBuf);
    }
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

NiString NiMAXOptions::GetValue(const char* strKey)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);

    g_kOptionsCS.Lock();
    NiString strValue = ms_pkDatabase->GetValue(strKey);
#ifdef LOG_IT_ALL
    NiOutputDebugString("Getting Value: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(strValue);
    NiOutputDebugString("\n");
#endif
    CHECK_MEMORY();
    g_kOptionsCS.Unlock();
    return strValue;
}
//---------------------------------------------------------------------------

void NiMAXOptions::SetValue(const char* strKey, const char* strValue)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    
    g_kOptionsCS.Lock();
#ifdef LOG_IT_ALL
    NiOutputDebugString("Setting Value: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(strValue);
    NiOutputDebugString("\n");
#endif
    ms_pkDatabase->SetValue(strKey, strValue);
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

bool NiMAXOptions::GetBool(const char* strKey)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);

    g_kOptionsCS.Lock();
    bool b = ms_pkDatabase->GetBool(strKey);
#ifdef LOG_IT_ALL
    NiOutputDebugString("Getting Bool: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(NiString::FromBool(b));
    NiOutputDebugString("\n");
#endif
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
    return b;
}
//---------------------------------------------------------------------------

void NiMAXOptions::SetBool(const char* strKey, bool b)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);

    g_kOptionsCS.Lock();
#ifdef LOG_IT_ALL
    NiOutputDebugString("Setting Bool: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(b ? "TRUE" : "FALSE");
    NiOutputDebugString("\n");
#endif
    CHECK_MEMORY();

    g_kOptionsCS.Unlock();
    ms_pkDatabase->SetBool(strKey, b);
}
//---------------------------------------------------------------------------

void NiMAXOptions::ToggleBool(const char* strKey)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);
    bool b = GetBool(strKey);
    SetBool(strKey, !b);
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

int NiMAXOptions::GetInt(const char* strKey)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);

    g_kOptionsCS.Lock();
    int i = ms_pkDatabase->GetInt(strKey); 
#ifdef LOG_IT_ALL
    NiOutputDebugString("Getting Int: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(NiString::FromInt(i));
    NiOutputDebugString("\n");
#endif
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
    return i;
}
//---------------------------------------------------------------------------

void NiMAXOptions::SetInt(const char* strKey, int iValue)
{
    CHECK_MEMORY();
    assert(ms_pkDatabase);

    g_kOptionsCS.Lock();
#ifdef LOG_IT_ALL
    NiOutputDebugString("Setting Int: ");
    NiOutputDebugString(strKey);
    NiOutputDebugString(" = ");
    NiOutputDebugString(NiString::FromInt(iValue));
    NiOutputDebugString("\n");
#endif
    ms_pkDatabase->SetInt(strKey, iValue);

    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------

void NiMAXOptions::HandleDeprecatedINIOptions(Interface* pkInterface)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    if (MaxImmerse422Conversion::NeedsINIConversion(pkInterface))
        MaxImmerse422Conversion::ConvertINIOptions(pkInterface);
    SetSaveRequiredFlag(TRUE);
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}

//---------------------------------------------------------------------------
void NiMAXOptions::HandleDeprecatedNodeOptions(Interface* pkInterface)
{

    g_kOptionsCS.Lock();
    CHECK_MEMORY();
    if (MaxImmerse422Conversion::NeedsNodeConversion(pkInterface))
        MaxImmerse422Conversion::ConvertNodeOptions(pkInterface);
    SetSaveRequiredFlag(TRUE);
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
bool NiMAXOptions::SaveInNode(NiString strKey)
{

    CHECK_MEMORY();
    if (strKey == NI_USEOLDBEHAVIOR || strKey == NI_USEOLDSPINTIME ||
        strKey == NI_RESX || strKey == NI_RESY ||
        strKey == NI_USEAREASUPERSPRAY ||
        strKey == NI_VIEWER_TYPE ||
        strKey == NI_WINDOWED ||
        strKey == NI_VIEWER_STRIPIFY ||
        strKey == NI_DX8_VIEWER_SCRIPT_NAME || 
        strKey == NI_DX9_VIEWER_SCRIPT_NAME || 
        strKey == NI_PS2_VIEWER_SCRIPT_NAME ||
        strKey == NI_XBOX_VIEWER_SCRIPT_NAME ||
        strKey == NI_NGC_VIEWER_SCRIPT_NAME ||
        strKey == NI_CUSTOM_VIEWER_SCRIPT_NAME ||
        strKey == NI_VIEWPORT_SCRIPT_NAME ||
        strKey == NI_SCENEIMMERSE_SCRIPT_NAME ||
        strKey == NI_ANIMATION_TOOL_SCRIPT_NAME ||
        strKey == NI_DX8_VIEWER_SCRIPT || 
        strKey == NI_DX9_VIEWER_SCRIPT || 
        strKey == NI_PS2_VIEWER_SCRIPT ||
        strKey == NI_XBOX_VIEWER_SCRIPT ||
        strKey == NI_NGC_VIEWER_SCRIPT ||
        strKey == NI_CUSTOM_VIEWER_SCRIPT ||
        strKey == NI_VIEWPORT_SCRIPT ||
        strKey == NI_SCENEIMMERSE_SCRIPT ||
        strKey == NI_ANIMATION_TOOL_SCRIPT ||
        strKey == NI_NETWORK_SCRIPT_PATH ||
        strKey == NI_LOG_ERRORS_PROMPT || 
        strKey == NI_LAST_ERROR_PROMPT_RETURN ||
        strKey == NI_USE_OLD_PARTICLE_EXPORTER
        )
    {
        CHECK_MEMORY();
        return false;
    }
    else
    {
        CHECK_MEMORY();
        return true;
    }
}

//---------------------------------------------------------------------------
void NiMAXOptions::HandleValue(NiString strKey, NiString strValue)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    NiScriptTemplateManager* pkManager = NiScriptTemplateManager::GetInstance();
    NiScriptInfo* pkInfo = NULL;
    NiDefaultScriptReader kReader;
    NiString strErrors;

    if (strKey == NI_DX8_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetDX8ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_DX9_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetDX9ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_PS2_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetPS2ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_XBOX_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetXboxViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_NGC_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetGameCubeViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_CUSTOM_VIEWER_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetCustomViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_ANIMATION_TOOL_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetAnimationViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_VIEWPORT_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetViewportScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_SCENEIMMERSE_SCRIPT_NAME && 
        pkManager->GetScript(strValue) != NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);
         if (pkInfo)
             SetSceneImmerseViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);

    }
    else if (strKey == NI_EXPORT_SCRIPT_NAME)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);

         if (GetBool(NI_USE_TEMPLATE_FOR_SCRIPT) && pkInfo)
         {
             if (pkInfo->GetFile() != "")
                 SetExportScript(pkInfo);
             else
                 SetValue(strKey, strValue);
         }
         else
         {
             SetValue(strKey, strValue);
         }
    }
    else if (strKey == NI_PROCESS_SCRIPT_NAME)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = pkManager->GetScript(strValue);

         if (GetBool(NI_USE_TEMPLATE_FOR_SCRIPT) && pkInfo)
         {
             if (pkInfo->GetFile() != "")
                 SetProcessScript(pkInfo);
             else
                 SetValue(strKey, strValue);
         }
         else
         {
             SetValue(strKey, strValue);
         }

    }
    else if (strKey == NI_DX8_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetDX8ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_DX9_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetDX9ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }    
    else if (strKey == NI_PS2_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetPS2ViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_XBOX_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetXboxViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);

    }
    else if (strKey == NI_NGC_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetGameCubeViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_CUSTOM_VIEWER_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetCustomViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_ANIMATION_TOOL_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetAnimationViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_VIEWPORT_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetViewportScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_SCENEIMMERSE_SCRIPT && 
        pkManager->GetScript(strValue) == NULL)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (pkInfo)
             SetSceneImmerseViewerScript(pkInfo);
         else
             SetValue(strKey, strValue);
    }
    else if (strKey == NI_EXPORT_SCRIPT)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (GetBool(NI_USE_TEMPLATE_FOR_SCRIPT) && pkInfo)
         {
            NiScriptInfo* pkCachedInfo = pkManager->GetScript(pkInfo->GetName());
            if (pkCachedInfo && pkCachedInfo->GetFile() != "")
                SetExportScript(pkCachedInfo);
            else
                SetExportScript(pkInfo);
         }
         else if (pkInfo)
         {
             SetExportScript(pkInfo);
         }
         else
         {
             SetValue(strKey, strValue);
         }
    }
    else if (strKey == NI_PROCESS_SCRIPT)
    {
         NiString strOutput = "Handling: " + strKey;
         NiOutputDebugString(strOutput);
         pkInfo = kReader.Parse(strValue, strErrors);
         if (GetBool(NI_USE_TEMPLATE_FOR_SCRIPT) && pkInfo)
         {
            NiScriptInfo* pkCachedInfo = pkManager->GetScript(pkInfo->GetName());
            if (pkCachedInfo && pkCachedInfo->GetFile() != "")
                SetProcessScript(pkCachedInfo);
            else
                SetProcessScript(pkInfo);
         }
         else if (pkInfo)
         {
             SetProcessScript(pkInfo);
         }
         else
         {
             SetValue(strKey, strValue);
         }
    }
    CHECK_MEMORY();
    
    g_kOptionsCS.Unlock();
}

//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetExportScript()
{
    CHECK_MEMORY();
    if (ms_spLastExportScript && ms_spLastExportScript->GetName() != 
        GetValue(NI_EXPORT_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_EXPORT_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetExportScript(pkInfo);
        }
    }
    return ms_spLastExportScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetProcessScript()
{
    CHECK_MEMORY();
    if (ms_spLastProcessScript && ms_spLastProcessScript->GetName() != 
        GetValue(NI_PROCESS_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_PROCESS_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetProcessScript(pkInfo);
        }
    }
    return ms_spLastProcessScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetDX8ViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastDX8ViewerScript && ms_spLastDX8ViewerScript->GetName() != 
        GetValue(NI_DX8_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_DX8_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetDX8ViewerScript(pkInfo);
        }
    }
    return ms_spLastDX8ViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetDX9ViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastDX9ViewerScript && ms_spLastDX9ViewerScript->GetName() != 
        GetValue(NI_DX9_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_DX9_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetDX9ViewerScript(pkInfo);
        }
    }
    return ms_spLastDX9ViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetAnimationViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastAnimationToolViewerScript && ms_spLastAnimationToolViewerScript->GetName() != 
        GetValue(NI_ANIMATION_TOOL_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_ANIMATION_TOOL_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetAnimationViewerScript(pkInfo);
        }
    }
    return ms_spLastAnimationToolViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetXboxViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastXboxViewerScript && ms_spLastXboxViewerScript->GetName() != 
        GetValue(NI_XBOX_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_XBOX_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetXboxViewerScript(pkInfo);
        }
    }
    return ms_spLastXboxViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetPS2ViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastPS2ViewerScript && ms_spLastPS2ViewerScript->GetName() != 
        GetValue(NI_PS2_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_PS2_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetPS2ViewerScript(pkInfo);
        }
    }
    return ms_spLastPS2ViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetGameCubeViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastGameCubeViewerScript && ms_spLastGameCubeViewerScript->GetName() != 
        GetValue(NI_NGC_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_NGC_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetGameCubeViewerScript(pkInfo);
        }
    }
    return ms_spLastGameCubeViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetSceneImmerseViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastSceneImmerseViewerScript && ms_spLastSceneImmerseViewerScript->GetName() != 
        GetValue(NI_SCENEIMMERSE_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_SCENEIMMERSE_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetSceneImmerseViewerScript(pkInfo);
        }
    }
    return ms_spLastSceneImmerseViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetCustomViewerScript()
{
    CHECK_MEMORY();
    if (ms_spLastCustomViewerScript && ms_spLastCustomViewerScript->GetName() != 
        GetValue(NI_CUSTOM_VIEWER_SCRIPT_NAME))
    {
        NiString strScript = GetValue(NI_CUSTOM_VIEWER_SCRIPT);
        if (!strScript.IsEmpty())
        {
            NiString strErrors;
            NiDefaultScriptReader kReader;
    
            NiScriptInfo* pkInfo = kReader.Parse(strScript, strErrors);
            if (pkInfo)
                SetCustomViewerScript(pkInfo);
        }
    }
    return ms_spLastCustomViewerScript;
}
//---------------------------------------------------------------------------
NiScriptInfoPtr NiMAXOptions::GetViewportScript()
{
    CHECK_MEMORY();
    return ms_spLastViewportScript;
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetExportScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastExportScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_EXPORT_SCRIPT, strEncoding);
    SetValue(NI_EXPORT_SCRIPT_NAME, pkScript->GetName());   
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetProcessScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();
    
    g_kOptionsCS.Lock();
    ms_spLastProcessScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_PROCESS_SCRIPT, strEncoding);
    SetValue(NI_PROCESS_SCRIPT_NAME, pkScript->GetName());
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetDX8ViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastDX8ViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_DX8_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_DX8_VIEWER_SCRIPT_NAME, pkScript->GetName());

    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetDX9ViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastDX9ViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_DX9_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_DX9_VIEWER_SCRIPT_NAME, pkScript->GetName());

    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetAnimationViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastAnimationToolViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_ANIMATION_TOOL_SCRIPT, strEncoding);
    SetValue(NI_ANIMATION_TOOL_SCRIPT_NAME, pkScript->GetName());

    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetXboxViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastXboxViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_XBOX_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_XBOX_VIEWER_SCRIPT_NAME, pkScript->GetName());
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetPS2ViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastPS2ViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_PS2_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_PS2_VIEWER_SCRIPT_NAME, pkScript->GetName());

    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetGameCubeViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();
 
    g_kOptionsCS.Lock();
    ms_spLastGameCubeViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_NGC_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_NGC_VIEWER_SCRIPT_NAME, pkScript->GetName());
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetSceneImmerseViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastSceneImmerseViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_SCENEIMMERSE_SCRIPT, strEncoding);
    SetValue(NI_SCENEIMMERSE_SCRIPT_NAME, pkScript->GetName());
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetCustomViewerScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    ms_spLastCustomViewerScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_CUSTOM_VIEWER_SCRIPT, strEncoding);
    SetValue(NI_CUSTOM_VIEWER_SCRIPT_NAME, pkScript->GetName());
    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
void NiMAXOptions::SetViewportScript(NiScriptInfo* pkScript)
{
    CHECK_MEMORY();
    ms_spLastViewportScript = pkScript;
    NiDefaultScriptWriter kWriter;
    NiString strEncoding = kWriter.Encode(pkScript);
    SetValue(NI_VIEWPORT_SCRIPT, strEncoding);
    SetValue(NI_VIEWPORT_SCRIPT_NAME, pkScript->GetName());
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
NiPluginToolkitRenderer NiMAXOptions::
    ConvertDevImageToNiPluginToolkitRenderer(
    NiDevImageConverter::Platform ePlatform)
{
    CHECK_MEMORY();
    switch(ePlatform)
    {
        case NiDevImageConverter::ANY:
            return RENDER_DX9;
        case NiDevImageConverter::PLAYSTATION2:
            return RENDER_PS2;
        case NiDevImageConverter::XBOX :
            return RENDER_XBOX;
        case NiDevImageConverter::GAMECUBE :
            return RENDER_GAMECUBE;
        default:
            return RENDER_UNKNOWN;
    };
    CHECK_MEMORY();
}
//---------------------------------------------------------------------------
NiDevImageConverter::Platform NiMAXOptions::
ConvertNiPluginToolkitRendererToDevImage(NiPluginToolkitRenderer ePlatform)
{
    CHECK_MEMORY();
    switch(ePlatform)
    {
        case RENDER_DX8:
            return NiDevImageConverter::ANY;
        case RENDER_PS2:
            return NiDevImageConverter::PLAYSTATION2;
        case RENDER_XBOX:
            return NiDevImageConverter::XBOX;
        case RENDER_GAMECUBE :
            return NiDevImageConverter::GAMECUBE;
        default:
            return NiDevImageConverter::ANY;
    };
}

//---------------------------------------------------------------------------
bool NiMAXOptions::IsPS2ViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetPS2ViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
        return true;

    return false;
}
//---------------------------------------------------------------------------
bool NiMAXOptions::IsAnimationViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetAnimationViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
        return true;

    return false;
}
//---------------------------------------------------------------------------

bool NiMAXOptions::IsXboxViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetXboxViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
        return true;

    return false;
}
//---------------------------------------------------------------------------

bool NiMAXOptions::IsGameCubeViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetGameCubeViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
        return true;

    return false;
}

//---------------------------------------------------------------------------
bool NiMAXOptions::IsDX8ViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetDX8ViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
    {
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
bool NiMAXOptions::IsDX9ViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetDX9ViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
    {
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
bool NiMAXOptions::IsSceneImmerseViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetSceneImmerseViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
    {
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
bool NiMAXOptions::IsCustomViewerAvailable()
{
    CHECK_MEMORY();
    NiScriptInfo* pkInfo = GetCustomViewerScript();
    NiPluginManager* pkManager = NiPluginManager::GetInstance();
    if (pkManager && pkManager->VerifyScriptInfo(pkInfo))
    {
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------
NiScriptInfoSet* NiMAXOptions::GenerateAvailableExportScripts()
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    NiScriptTemplateManager* pkScriptManager = 
        NiScriptTemplateManager::GetInstance();
    NiScriptInfoSet* pkSet = new NiScriptInfoSet();
    pkSet->IgnorePluginClass("NiMFCPlugin");
    pkSet->Copy(&pkScriptManager->GetScriptInfoSet());

    NiTArray<NiScriptInfoPtr> kInvalidScripts;

    NiScriptInfo* pkCurrentScript = NiMAXOptions::GetExportScript();
    if (pkCurrentScript && 
        pkSet->GetScriptIndex(pkCurrentScript->GetName()) == INVALID_INDEX)
    {
        pkSet->AddScript(pkCurrentScript);
    }
    else if (pkCurrentScript)
    {
        NiScriptInfo* pkInfo = pkSet->GetScript(pkCurrentScript->GetName());
        if (pkInfo && pkInfo->Equals(pkCurrentScript))
        {
            NiOutputDebugString("Matching export script found as template.");
        }
        else if (pkInfo && NiMAXOptions::GetBool("USE_SCRIPT_TEMPLATES"))
        {
            NiOutputDebugString("Non-matching export script found as template.");
            NiMAXOptions::SetExportScript(pkInfo);
        }
        else
        {
            NiOutputDebugString("The export script doesn't match and we're "
                "not supposed to use script templates instead...");
            pkSet->ReplaceScript(pkCurrentScript);
        }
    }   
    
    unsigned int ui = 0;
    for (; ui < pkSet->GetScriptCount(); ui++)
    {
        NiScriptInfo* pkInfo = pkSet->GetScriptAt(ui);
        if (pkInfo)
        {
            NiString strType = pkInfo->GetType();
            if (!strType.EqualsNoCase("Export"))
                kInvalidScripts.Add(pkInfo);
        }
    }

    for (ui = 0; ui < kInvalidScripts.GetSize(); ui++)
    {
        NiScriptInfoPtr spInfo = kInvalidScripts.GetAt(ui);
        if (spInfo)
        {
            pkSet->RemoveScript(spInfo->GetName());
        }
    }


    CHECK_MEMORY();
    
    g_kOptionsCS.Unlock();
    return pkSet;
}

//---------------------------------------------------------------------------
NiScriptInfoSet* NiMAXOptions::GenerateAvailableProcessScripts()
{
    CHECK_MEMORY();

    g_kOptionsCS.Lock();
    NiScriptTemplateManager* pkScriptManager = 
        NiScriptTemplateManager::GetInstance();
    NiScriptInfoSet* pkSet = new NiScriptInfoSet();
    pkSet->IgnorePluginClass("NiMFCPlugin");
    pkSet->Copy(&pkScriptManager->GetScriptInfoSet());

    NiTArray<NiScriptInfoPtr> kInvalidScripts;

    NiScriptInfo* pkCurrentScript = NiMAXOptions::GetProcessScript();
    if (pkCurrentScript && 
        pkSet->GetScriptIndex(pkCurrentScript->GetName()) == INVALID_INDEX)
    {
        pkSet->AddScript(pkCurrentScript);
    }
    else if (pkCurrentScript)
    {
        NiScriptInfo* pkInfo = pkSet->GetScript(pkCurrentScript->GetName());
        if (pkInfo && pkInfo->Equals(pkCurrentScript))
        {
            NiOutputDebugString("Matching process script found as template.");
        }
        else if (pkInfo && NiMAXOptions::GetBool("USE_SCRIPT_TEMPLATES"))
        {
            NiOutputDebugString("Non-matching process script found as template.");
            NiMAXOptions::SetProcessScript(pkInfo);
        }
        else
        {
            NiOutputDebugString("The process script doesn't match and we're "
                "not supposed to use script templates instead...");
            pkSet->ReplaceScript(pkCurrentScript);
        }
    }   
    
    unsigned int ui = 0;
    for (; ui < pkSet->GetScriptCount(); ui++)
    {
        NiScriptInfo* pkInfo = pkSet->GetScriptAt(ui);
        if (pkInfo)
        {
            NiString strType = pkInfo->GetType();
            if (!strType.EqualsNoCase("Process"))
                kInvalidScripts.Add(pkInfo);
        }
    }

    for (ui = 0; ui < kInvalidScripts.GetSize(); ui++)
    {
        NiScriptInfoPtr spInfo = kInvalidScripts.GetAt(ui);
        if (spInfo)
        {
            pkSet->RemoveScript(spInfo->GetName());
        }
    }

    
    g_kOptionsCS.Unlock();
    CHECK_MEMORY();
    return pkSet;
}

//---------------------------------------------------------------------------
unsigned int NiMAXOptions::GetOptionsCount()
{
    CHECK_MEMORY();
    return ms_pkDatabase->GetParameterCount();
}
//---------------------------------------------------------------------------
NiString NiMAXOptions::GetNameAt(unsigned int ui)
{
    CHECK_MEMORY();
    NiParameterInfo* pkInfo = ms_pkDatabase->GetParameterAt(ui);
    if (pkInfo)
        return pkInfo->GetKey();
    else
        return "";
}
//---------------------------------------------------------------------------
NiString NiMAXOptions::GetValueAt(unsigned int ui)
{
    CHECK_MEMORY();

    NiParameterInfo* pkInfo = ms_pkDatabase->GetParameterAt(ui);
    if (pkInfo)
        return pkInfo->GetValue();
    else
        return "";
}
//---------------------------------------------------------------------------
NiString NiMAXOptions::GetNetworkScriptDirectory()
{
    NiString strValue = "";
    if (ms_pkDatabase)
        strValue = GetValue(NI_NETWORK_SCRIPT_PATH);
    
    if (strValue.IsEmpty())
    {
        TCHAR acFilename[MAX_PATH];
        GetCfgFilename(GetCOREInterface(), acFilename);
        NiString strSection = NI_OPTIONS_SECTION;
        NiString strKey = NI_NETWORK_SCRIPT_PATH;
        char acInput[MAX_VALUE_LENGTH + 1 ];
        GetPrivateProfileString(strSection, strKey, "", acInput, 
            MAX_VALUE_LENGTH, acFilename);
        strValue = acInput;
    }
    return strValue;
}