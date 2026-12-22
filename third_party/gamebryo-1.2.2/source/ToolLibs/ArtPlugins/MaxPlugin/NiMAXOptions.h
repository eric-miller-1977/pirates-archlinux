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

#ifndef NIMAXOPTIONS_H
#define NIMAXOPTIONS_H

#include "MaxImmerse.h"
#include <NiScriptInfoSet.h>

// persistent export options
#define NI_OPTIONS_SECTION "MAXIMMERSE"
#define MAXIMMERSE_VERSION_KEY "MIVersion"
#define NI_TEXTURES _T("Textures")
#define NI_USEOLDBEHAVIOR _T("UseOldBehavior")
#define NI_USEAREASUPERSPRAY _T("UseAreaSuperSpray")
#define NI_USEOLDSPINTIME _T("UseOldSpinTime")
#define NI_IMAGE_FILE_DIR _T("ImageFileDir")
#define NI_EXPORT_PLATFORM _T("ExportPlatform")
#define NI_VIEWER_TYPE _T("ViewerType")
#define NI_CONVERT_CAMERAS _T("ExportCams")
#define NI_CONVERT_LIGHTS _T("ExportLights")
//#define NI_CONVERT_VERTEX_WEIGHTS _T("ExportVertexWeights")
#define NI_USE_APPTIME _T("UseAppTime")
#define NI_CONVERT_CSASKEYFRAMES _T("ExportCSAsKeyframes")
#define NI_PER_TEXTURE_OVERRIDE _T("PerTextureOverride")
#define NI_PIXEL_LAYOUT _T("PixelLayout")
#define NI_EXTRACT_KEYFRAMES _T("ExtractKeyframes")
#define NI_EXTRACT_SEPERATE_SEQUENCES _T("ExtractToSepSequences")
#define NI_RESX _T("XRes")
#define NI_RESY _T("YRes")
#define NI_WINDOWED _T("Windowed")
#define NI_ORIGINAL_IMAGES _T("OriginalImages")
#define NI_SEPERATE_NIFS _T("SeparateNifs") 
#define NI_KEEP_IN_MAIN_NIF _T("MainNif")
#define NI_ORIGINAL_IMAGES_VRAM _T("OriginalImagesVRAM")
#define NI_VIEWER_STRIPIFY _T("ViewerStripify")
#define NI_VIEWPORT_MAX_INPUT_MODE _T("MiViewportMaxInputMode")
#define NI_VIEWPORT_MAX_ANIM_TIMING _T("MiViewportMaxAnimTiming")
#define NI_VIEWPORT_STRIPIFY _T("MiViewportStripify")
#define NI_VIEWPORT_MAX_UIMAP _T("MiViewportUIMap")
#define NI_FILENAME _T("NiFilename")
#define NI_SKINNING_THRESHOLD _T("SkinningThreshold")
#define NI_USE_TRUE_COLOR _T("TrueColor")
#define NI_USE_COMPRESSED_COLOR _T("CompressedColor")
#define NI_USE_PALETTED_COLOR _T("PalettedColor")
#define NI_USE_HIGH_COLOR _T("HighColor")
#define NI_LOG_ERRORS_PROMPT   _T("ShowErrorLogPrompt")
#define NI_LAST_ERROR_PROMPT_RETURN   _T("LastErrorLogPromptReturn")
#define NI_USE_OLD_PARTICLE_EXPORTER _T("UseOldParticleExporter")

// script-related options
#define NI_USE_TEMPLATE_FOR_SCRIPT  "USE_SCRIPT_TEMPLATES"
#define NI_PROCESS_SCRIPT_NAME      "PROCESS_SCRIPT_NAME"
#define NI_DX8_VIEWER_SCRIPT_NAME    "DX8_VIEWER_SCRIPT_NAME"
#define NI_DX9_VIEWER_SCRIPT_NAME    "DX9_VIEWER_SCRIPT_NAME"
#define NI_PS2_VIEWER_SCRIPT_NAME   "PS2_VIEWER_SCRIPT_NAME"
#define NI_XBOX_VIEWER_SCRIPT_NAME  "XBOX_VIEWER_SCRIPT_NAME"
#define NI_NGC_VIEWER_SCRIPT_NAME   "NGC_VIEWER_SCRIPT_NAME"
#define NI_CUSTOM_VIEWER_SCRIPT_NAME "CUSTOM_VIEWER_SCRIPT_NAME"
#define NI_ANIMATION_TOOL_SCRIPT_NAME   "ANIMATION_VIEWER_SCRIPT_NAME"
#define NI_VIEWPORT_SCRIPT_NAME     "VIEWPORT_SCRIPT_NAME"
#define NI_SCENEIMMERSE_SCRIPT_NAME "SCENEIMMERSE_VIEWER_SCRIPT_NAME"
#define NI_EXPORT_SCRIPT_NAME       "EXPORT_SCRIPT_NAME"
#define NI_DX8_VIEWER_SCRIPT         "DX8_VIEWER_SCRIPT"
#define NI_DX9_VIEWER_SCRIPT         "DX9_VIEWER_SCRIPT"
#define NI_PS2_VIEWER_SCRIPT        "PS2_VIEWER_SCRIPT"
#define NI_XBOX_VIEWER_SCRIPT       "XBOX_VIEWER_SCRIPT"
#define NI_NGC_VIEWER_SCRIPT        "NGC_VIEWER_SCRIPT"
#define NI_CUSTOM_VIEWER_SCRIPT     "CUSTOM_VIEWER_SCRIPT"
#define NI_VIEWPORT_SCRIPT          "VIEWPORT_SCRIPT"
#define NI_SCENEIMMERSE_SCRIPT      "SCENEIMMERSE_VIEWER_SCRIPT"
#define NI_EXPORT_SCRIPT            "EXPORT_SCRIPT"
#define NI_PROCESS_SCRIPT           "PROCESS_SCRIPT"
#define NI_ANIMATION_TOOL_SCRIPT    "ANIMATION_VIEWER_SCRIPT"

#define NI_NETWORK_SCRIPT_PATH      _T("NetworkScriptPath")

#include <NiString.h>
#include <NiCriticalSection.h>

class NiPluginInfo;

class NiMAXOptions
{
    public:
        static void CreateOptions();
        static void DestroyOptions();
        
        static bool MatchesCurrentVersion(Interface* pkInterface);
        static void SetDefaultOptions();
        static void ReadOptions(Interface* pkInterface);
        static void WriteOptions(Interface* pkInterface);

        static void RemoveOptionsExtraData(NiNode* pkNode);
        static void RemoveDeprecatedOptions(Interface* pkIntf);

        static NiString GetValue(const char* strKey);
        static void SetValue(const char* strKey, const char* strValue);

        static bool GetBool(const char* strKey);
        static void SetBool(const char* strKey, bool b);
        static void ToggleBool(const char* strKey);

        static int GetInt(const char* strKey);
        static void SetInt(const char* strKey, int iValue);

        static NiScriptInfoPtr GetExportScript();
        static NiScriptInfoPtr GetProcessScript();
        static NiScriptInfoPtr GetDX8ViewerScript();
        static NiScriptInfoPtr GetDX9ViewerScript();
        static NiScriptInfoPtr GetXboxViewerScript();
        static NiScriptInfoPtr GetPS2ViewerScript();
        static NiScriptInfoPtr GetGameCubeViewerScript();
        static NiScriptInfoPtr GetSceneImmerseViewerScript();
        static NiScriptInfoPtr GetCustomViewerScript();
        static NiScriptInfoPtr GetViewportScript();
        static NiScriptInfoPtr GetAnimationViewerScript();

        static void SetProcessScript(NiScriptInfo* pkScript);
        static void SetExportScript(NiScriptInfo* pkScript);
        static void SetDX8ViewerScript(NiScriptInfo* pkScript);
        static void SetDX9ViewerScript(NiScriptInfo* pkScript);
        static void SetXboxViewerScript(NiScriptInfo* pkScript);
        static void SetPS2ViewerScript(NiScriptInfo* pkScript);
        static void SetGameCubeViewerScript(NiScriptInfo* pkScript);
        static void SetSceneImmerseViewerScript(NiScriptInfo* pkScript);
        static void SetCustomViewerScript(NiScriptInfo* pkScript);
        static void SetViewportScript(NiScriptInfo* pkScript);
        static void SetAnimationViewerScript(NiScriptInfo* pkScript);

        static NiPluginToolkitRenderer
            ConvertDevImageToNiPluginToolkitRenderer(
            NiDevImageConverter::Platform ePlatform);

        static NiDevImageConverter::Platform
            ConvertNiPluginToolkitRendererToDevImage(
            NiPluginToolkitRenderer ePlatform);

        static bool IsPS2ViewerAvailable();
        static bool IsXboxViewerAvailable();
        static bool IsGameCubeViewerAvailable();
        static bool IsCustomViewerAvailable();
        static bool IsDX8ViewerAvailable();
        static bool IsDX9ViewerAvailable();
        static bool IsSceneImmerseViewerAvailable();
        static bool IsAnimationViewerAvailable();

        static NiScriptInfoSet* GenerateAvailableProcessScripts();
        static NiScriptInfoSet* GenerateAvailableExportScripts();

        static unsigned int GetOptionsCount();
        static NiString GetNameAt(unsigned int ui);
        static NiString GetValueAt(unsigned int ui);

        static NiCriticalSection g_kOptionsCS;

        static NiString GetNetworkScriptDirectory();
        static void HandleValue(NiString strKey, NiString strValue);
        
    protected:
        static NiPluginInfo* ms_pkDatabase;
        static void HandleDeprecatedNodeOptions(Interface* pkInterface);
        static void HandleDeprecatedINIOptions(Interface* pkInterface);
        static bool SaveInNode(NiString strKey);
        static bool ms_bFirst;

        static NiScriptInfoPtr ms_spLastExportScript;
        static NiScriptInfoPtr ms_spLastProcessScript;
        static NiScriptInfoPtr ms_spLastDX8ViewerScript;
        static NiScriptInfoPtr ms_spLastDX9ViewerScript;
        static NiScriptInfoPtr ms_spLastXboxViewerScript;
        static NiScriptInfoPtr ms_spLastPS2ViewerScript;
        static NiScriptInfoPtr ms_spLastGameCubeViewerScript;
        static NiScriptInfoPtr ms_spLastSceneImmerseViewerScript;
        static NiScriptInfoPtr ms_spLastCustomViewerScript;
        static NiScriptInfoPtr ms_spLastViewportScript;
        static NiScriptInfoPtr ms_spLastAnimationToolViewerScript;
};
#endif