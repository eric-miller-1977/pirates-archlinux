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
#undef STRICT // Avoid a warning b/c Maxscrpt.h defines STRICT too
#include "Maxscrpt.h"
#include "Name.h"
#include "Numbers.h"    
#include "Arrays.h"
#include "Strings.h"
#include "definsfn.h"   // generate static instances from def_x macros for 
                        // MaxScript


//---------------------------------------------------------------------------
Value* GetExportFlag_cf(Value** arg_list, int count) 
{
    INode* pkNode = GetCOREInterface()->GetRootNode();
    Array* pkArray = new Array(25);
    Value* n_pkBoolValue = Integer::intern(0);
    Value* n_pkNameValue = NULL;
    Value* n_pkFloatValue = Float::intern(0.1f);
    Value* n_pkIntValue = Integer::intern(0);
    NiString strValue;

    NiMAXOptions::ReadOptions(GetCOREInterface());

    n_pkNameValue = Name::intern(NI_TEXTURES);
    pkArray->append(n_pkNameValue);
    NiString strTextures = NiMAXOptions::GetValue(NI_TEXTURES);
    char* pcString = new char[strTextures.Length() + 1];
    sprintf(pcString, "%s", (const char*) strTextures);
    pkArray->append(new String(pcString));
   
    n_pkNameValue = Name::intern(NI_EXPORT_PLATFORM);
    pkArray->append(n_pkNameValue);
    NiPluginToolkitRenderer ePlatform = (NiPluginToolkitRenderer)
        NiMAXOptions::GetInt(NI_EXPORT_PLATFORM);
    
    if(ePlatform == RENDER_DX8)
        pkArray->append(new String("PC"));
    else if(ePlatform == RENDER_PS2)
        pkArray->append(new String("PS2"));
    else if(ePlatform == RENDER_XBOX)
        pkArray->append(new String("XBOX"));
    else if(ePlatform == RENDER_GAMECUBE)
        pkArray->append(new String("GAMECUBE"));
    else
        pkArray->append(new String(""));
    
    n_pkNameValue = Name::intern(NI_IMAGE_FILE_DIR);
    pkArray->append(n_pkNameValue);
    NiString strImageFileDir = NiMAXOptions::GetValue(NI_IMAGE_FILE_DIR);
    char* pcDir = new char[strImageFileDir.Length() + 1];
    sprintf(pcDir, "%s", (const char*)strImageFileDir);
    pkArray->append(new String(pcDir));

    n_pkNameValue = Name::intern(NI_CONVERT_CAMERAS);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_CONVERT_CAMERAS) ? 
        &true_value : &false_value);

    n_pkNameValue = Name::intern(NI_CONVERT_LIGHTS);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_CONVERT_LIGHTS)?
        &true_value : &false_value);

    n_pkNameValue = Name::intern(NI_USE_APPTIME);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_USE_APPTIME) ? 
        &true_value : &false_value);

    n_pkNameValue = Name::intern(NI_CONVERT_CSASKEYFRAMES);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_CONVERT_CSASKEYFRAMES)? 
        &true_value : &false_value);
    
    n_pkNameValue = Name::intern(NI_PER_TEXTURE_OVERRIDE);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_PER_TEXTURE_OVERRIDE)? 
        &true_value : &false_value);

    n_pkNameValue = Name::intern(NI_PIXEL_LAYOUT);
    pkArray->append(n_pkNameValue);
    NiTexture::FormatPrefs::PixelLayout eLayout = 
        (NiTexture::FormatPrefs::PixelLayout) 
        NiMAXOptions::GetInt(NI_PIXEL_LAYOUT);
    if(eLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        pkArray->append(new String("HighColor16"));
    else if(eLayout ==  NiTexture::FormatPrefs::TRUE_COLOR_32)
        pkArray->append(new String("TrueColor32"));
    else if(eLayout ==  NiTexture::FormatPrefs::PIX_DEFAULT)
        pkArray->append(new String("PixDefault"));
    else if(eLayout ==  NiTexture::FormatPrefs::COMPRESSED)
        pkArray->append(new String("Compressed"));
    else if(eLayout ==  NiTexture::FormatPrefs::PALETTIZED_8)
        pkArray->append(new String("Palettized"));
    else
        pkArray->append(new String(""));

    n_pkNameValue = Name::intern(NI_EXTRACT_KEYFRAMES);
    pkArray->append(n_pkNameValue);
    if(!NiMAXOptions::GetBool(NI_EXTRACT_SEPERATE_SEQUENCES) &&
       !NiMAXOptions::GetBool(NI_EXTRACT_KEYFRAMES))
        pkArray->append(new String("KeepInNif"));
    else if(!NiMAXOptions::GetBool(NI_EXTRACT_SEPERATE_SEQUENCES) &&
             NiMAXOptions::GetBool(NI_EXTRACT_KEYFRAMES))
        pkArray->append(new String("SingleSequence"));
    else if(NiMAXOptions::GetBool(NI_EXTRACT_SEPERATE_SEQUENCES) &&
            NiMAXOptions::GetBool(NI_EXTRACT_KEYFRAMES))
        pkArray->append(new String("SeparateSequences"));
    else
    {
        throw RuntimeError ("Keyframe export setting must be: "
                "\"KeepInNif\", \"SingleSequence\", or"
                "\"SeparateSequences\"",
                n_pkNameValue);
    }
    
    n_pkNameValue = Name::intern(NI_USEOLDBEHAVIOR);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_USEOLDBEHAVIOR)? &true_value : &false_value);
    
    n_pkNameValue = Name::intern(NI_USEOLDSPINTIME);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_USEOLDSPINTIME)? &true_value : &false_value);
       
    n_pkNameValue = Name::intern(NI_RESX );
    pkArray->append(n_pkNameValue);
    pkArray->append(new Integer(NiMAXOptions::GetInt(NI_RESX)));
    
    n_pkNameValue = Name::intern(NI_RESY);
    pkArray->append(n_pkNameValue);
    pkArray->append(new Integer(NiMAXOptions::GetInt(NI_RESY)));
    
    n_pkNameValue = Name::intern(NI_SKINNING_THRESHOLD);
    pkArray->append(n_pkNameValue);
    pkArray->append(new Integer(NiMAXOptions::GetInt(NI_SKINNING_THRESHOLD)));
    
    n_pkNameValue = Name::intern(NI_WINDOWED);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_WINDOWED )? &true_value : &false_value);
    
    n_pkNameValue = Name::intern(NI_VIEWER_STRIPIFY);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_VIEWER_STRIPIFY)? &true_value : &false_value);
    
    n_pkNameValue = Name::intern(NI_USE_TEMPLATE_FOR_SCRIPT);
    pkArray->append(n_pkNameValue);
    pkArray->append(NiMAXOptions::GetBool(NI_USE_TEMPLATE_FOR_SCRIPT)? &true_value : &false_value);
    
    n_pkNameValue = Name::intern(NI_NETWORK_SCRIPT_PATH);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_NETWORK_SCRIPT_PATH);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));
    
    n_pkNameValue = Name::intern(NI_DX8_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_DX8_VIEWER_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_DX9_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_DX9_VIEWER_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));
    
    n_pkNameValue = Name::intern(NI_EXPORT_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_EXPORT_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));
    
    n_pkNameValue = Name::intern(NI_PROCESS_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_PROCESS_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_PS2_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_PS2_VIEWER_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_XBOX_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_XBOX_VIEWER_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));
   
    n_pkNameValue = Name::intern(NI_NGC_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_NGC_VIEWER_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_CUSTOM_VIEWER_SCRIPT_NAME);
    strValue = NiMAXOptions::GetValue(NI_CUSTOM_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_SCENEIMMERSE_SCRIPT_NAME);
    strValue = NiMAXOptions::GetValue(NI_SCENEIMMERSE_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_VIEWPORT_SCRIPT_NAME);
    strValue = NiMAXOptions::GetValue(NI_VIEWPORT_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_ANIMATION_TOOL_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_ANIMATION_TOOL_SCRIPT_NAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    n_pkNameValue = Name::intern(NI_FILENAME);
    pkArray->append(n_pkNameValue);
    strValue = NiMAXOptions::GetValue(NI_FILENAME);
    pcString = new char[strValue.Length() + 1];
    sprintf(pcString, "%s", (const char*) strValue);
    pkArray->append(new String(pcString));

    return pkArray;
}

def_visible_primitive( GetExportFlag,
                      "GetExport");

//---------------------------------------------------------------------------
Value* GetExportTags_cf(Value** arg_list, int count) 
{
    INode* pkNode = GetCOREInterface()->GetRootNode();
    Array* pkArray = new Array(25);
    Value* n_pkBoolValue = Integer::intern(0);
    Value* n_pkNameValue = NULL;
    Value* n_pkFloatValue = Float::intern(0.1f);
    Value* n_pkIntValue = Integer::intern(0);

    n_pkNameValue = Name::intern(NI_TEXTURES);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("\"OriginalImages\" || \"SeparateNifs\" "
        "|| \"MainNif\""));
   
    n_pkNameValue = Name::intern(NI_EXPORT_PLATFORM);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("\"PC\" || \"PS2\" || \"XBOX\" || \"GAMECUBE\""));
    
    n_pkNameValue = Name::intern(NI_IMAGE_FILE_DIR);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("ANY"));

    n_pkNameValue = Name::intern(NI_CONVERT_CAMERAS);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));

    n_pkNameValue = Name::intern(NI_CONVERT_LIGHTS);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));

    n_pkNameValue = Name::intern(NI_USE_APPTIME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));

    n_pkNameValue = Name::intern(NI_CONVERT_CSASKEYFRAMES);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_PER_TEXTURE_OVERRIDE);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));

    n_pkNameValue = Name::intern(NI_PIXEL_LAYOUT);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("\"HighColor16\" || \"TrueColor32\" || \"Compressed\" || \"Palettized\""));

    n_pkNameValue = Name::intern(NI_USEOLDBEHAVIOR);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_USEOLDSPINTIME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
       
    n_pkNameValue = Name::intern(NI_RESX );
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("INTEGER"));
    
    n_pkNameValue = Name::intern(NI_RESY);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("INTEGER"));
    
    n_pkNameValue = Name::intern(NI_SKINNING_THRESHOLD);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("INTEGER"));
    
    n_pkNameValue = Name::intern(NI_WINDOWED);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_VIEWER_STRIPIFY);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_USE_TEMPLATE_FOR_SCRIPT);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_NETWORK_SCRIPT_PATH);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("TRUE || FALSE"));
    
    n_pkNameValue = Name::intern(NI_DX8_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_DX9_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_EXPORT_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_PROCESS_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_PS2_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_XBOX_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_NGC_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_CUSTOM_VIEWER_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_SCENEIMMERSE_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_VIEWPORT_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));

    n_pkNameValue = Name::intern(NI_ANIMATION_TOOL_SCRIPT_NAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("SCRIPT"));
    
    n_pkNameValue = Name::intern(NI_FILENAME);
    pkArray->append(n_pkNameValue);
    pkArray->append(new String("ANY"));
    
    return pkArray;
}

def_visible_primitive( GetExportTags,
                      "GetExportTags");
//---------------------------------------------------------------------------
Value* SetExportFlag_cf(Value** arg_list, int count) 
{
    INode* pkNode = GetCOREInterface()->GetRootNode();
    Value* n_pkBoolValue = Integer::intern(0);
    Value* n_pkNameValue = NULL;
    Value* n_pkFloatValue = Float::intern(0.1f);
    Value* n_pkIntValue = Integer::intern(0);

    NiMAXOptions::ReadOptions(GetCOREInterface());

    n_pkNameValue = Name::intern(NI_USEOLDBEHAVIOR);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
         bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
         NiMAXOptions::SetBool(NI_USEOLDBEHAVIOR, bVal); 
    }

    n_pkNameValue = Name::intern(NI_USEAREASUPERSPRAY);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
         bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
         NiMAXOptions::SetBool(NI_USEAREASUPERSPRAY, bVal); 
    }
    
    n_pkNameValue = Name::intern(NI_USEOLDSPINTIME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_USEOLDSPINTIME , bVal);
    }

    n_pkNameValue = Name::intern(NI_RESX);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        int iVal = int_key_arg(pkNameValue, n_pkIntValue, 640);
        NiMAXOptions::SetInt(NI_RESX , iVal);
   
    }

    n_pkNameValue = Name::intern(NI_RESY);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        int iVal = int_key_arg(pkNameValue, n_pkIntValue, 480);
        NiMAXOptions::SetInt(NI_RESY, iVal);
    }

    n_pkNameValue = Name::intern(NI_SKINNING_THRESHOLD);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        int iVal = int_key_arg(pkNameValue, n_pkIntValue, 5);
        if (iVal > 0 && iVal < 50)
            NiMAXOptions::SetInt(NI_SKINNING_THRESHOLD, iVal);   
    }

    n_pkNameValue = Name::intern(NI_WINDOWED);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_WINDOWED, bVal); 
    }

    n_pkNameValue = Name::intern(NI_VIEWER_STRIPIFY);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_VIEWER_STRIPIFY, bVal);
        
    }

    n_pkNameValue = Name::intern(NI_USE_TEMPLATE_FOR_SCRIPT);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bVal = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_USE_TEMPLATE_FOR_SCRIPT, bVal);
            
    }

    n_pkNameValue = Name::intern(NI_NETWORK_SCRIPT_PATH);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::SetValue(NI_NETWORK_SCRIPT_PATH, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_EXPORT_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_EXPORT_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_PROCESS_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_PROCESS_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_PS2_VIEWER_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_PS2_VIEWER_SCRIPT_NAME, pcStr);
        
    }
    
    n_pkNameValue = Name::intern(NI_XBOX_VIEWER_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_XBOX_VIEWER_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_NGC_VIEWER_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_NGC_VIEWER_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_CUSTOM_VIEWER_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_CUSTOM_VIEWER_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_SCENEIMMERSE_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_SCENEIMMERSE_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_VIEWPORT_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_VIEWPORT_SCRIPT_NAME, pcStr);
        
    }

    n_pkNameValue = Name::intern(NI_ANIMATION_TOOL_SCRIPT_NAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::HandleValue(NI_ANIMATION_TOOL_SCRIPT_NAME, pcStr);
        
    }
    
    n_pkNameValue = Name::intern(NI_FILENAME);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {   
        char* pcStr = key_arg(pkNameValue)->to_string();
        NiMAXOptions::SetValue(NI_FILENAME, pcStr);
    }

    n_pkNameValue = Name::intern(NI_TEXTURES);
    if(key_arg(pkNameValue ) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        char* pcTexturesExport = key_arg(pkNameValue)->to_string();
        if(NiStricmp(pcTexturesExport, "OriginalImages") == 0)
        {
            NiMAXOptions::SetValue(NI_TEXTURES, NI_ORIGINAL_IMAGES);
        }
        else if(NiStricmp(pcTexturesExport, "OriginalImagesVRAM") == 0)
        {
            NiMAXOptions::SetValue(NI_TEXTURES, NI_ORIGINAL_IMAGES_VRAM);
        }
        else if(NiStricmp(pcTexturesExport, "SeparateNifs") == 0)
        {
            NiMAXOptions::SetValue(NI_TEXTURES, NI_SEPERATE_NIFS);
        }
        else if(NiStricmp(pcTexturesExport, "MainNif") == 0)
        {
            NiMAXOptions::SetValue(NI_TEXTURES, NI_KEEP_IN_MAIN_NIF);
        }
        else
        {
            throw RuntimeError ("Texture export setting must be: "
                    "\"OriginalImages\", \"SeparateNifs\", or \"MainNif\"", 
                    n_pkIntValue);

        }
    }
   
    n_pkNameValue = Name::intern(NI_EXPORT_PLATFORM);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        NiDevImageConverter::Platform ePlatform = 
            NiDevImageConverter::NUM_PLATFORMS;
        char* pcTexturesExport = key_arg(pkNameValue)->to_string();
        if(NiStricmp(pcTexturesExport, "PC") == 0 || 
           NiStricmp(pcTexturesExport, "ANY") == 0)
           NiMAXOptions::SetInt(NI_EXPORT_PLATFORM, RENDER_DX8);
        else if(NiStricmp(pcTexturesExport, "PS2") == 0)
           NiMAXOptions::SetInt(NI_EXPORT_PLATFORM, RENDER_PS2);
        else if(NiStricmp(pcTexturesExport, "XBOX") == 0)
           NiMAXOptions::SetInt(NI_EXPORT_PLATFORM, RENDER_XBOX);
        else if(NiStricmp(pcTexturesExport, "GAMECUBE") == 0)
           NiMAXOptions::SetInt(NI_EXPORT_PLATFORM, RENDER_GAMECUBE);
       else
        {
            throw RuntimeError ("Platform export setting must be: "
                    "ANY/PC,  PS2, XBOX , or GAMECUBE",
                    n_pkIntValue);
        }
    }
    
    n_pkNameValue = Name::intern(NI_IMAGE_FILE_DIR);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        NiMAXOptions::SetValue(NI_IMAGE_FILE_DIR, key_arg(pkNameValue)->to_string());
    }

    n_pkNameValue = Name::intern(NI_CONVERT_CAMERAS);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bCams = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_CONVERT_CAMERAS, bCams);
    }

    n_pkNameValue = Name::intern(NI_CONVERT_LIGHTS);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bLights = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_CONVERT_LIGHTS, bLights);
    }

    n_pkNameValue = Name::intern(NI_USE_APPTIME);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bAppTime = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ?
            true:false;
        NiMAXOptions::SetBool(NI_USE_APPTIME, bAppTime);
    }

    n_pkNameValue = Name::intern(NI_CONVERT_CSASKEYFRAMES);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bCSasKF = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ? 
            true:false;
        NiMAXOptions::SetBool(NI_CONVERT_CSASKEYFRAMES, bCSasKF);
    }

    n_pkNameValue = Name::intern(NI_PER_TEXTURE_OVERRIDE);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        bool bTexOverride = bool_key_arg(pkNameValue, n_pkBoolValue, 1) ?
            true:false;
        NiMAXOptions::SetBool(NI_PER_TEXTURE_OVERRIDE, bTexOverride);
    }

    n_pkNameValue = Name::intern(NI_PIXEL_LAYOUT);
    if(key_arg(pkNameValue) != &undefined && 
       key_arg(pkNameValue) != &unsupplied)
    {
        NiTexture::FormatPrefs::PixelLayout eLayout = 
            NiTexture::FormatPrefs::HIGH_COLOR_16;
        char* pcTexturesExport = key_arg(pkNameValue)->to_string();

        if(NiStricmp(pcTexturesExport, "HighColor16") == 0)
        {
            eLayout = NiTexture::FormatPrefs::HIGH_COLOR_16;
        }
        else if(NiStricmp(pcTexturesExport, "TrueColor32") == 0)
        {
            eLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
        }
        else if(NiStricmp(pcTexturesExport, "PixDefault") == 0)
        {
            eLayout = NiTexture::FormatPrefs::PIX_DEFAULT;
        }
        else if(NiStricmp(pcTexturesExport, "Compressed") == 0)
        {
            eLayout = NiTexture::FormatPrefs::COMPRESSED;
        }
        else if(NiStricmp(pcTexturesExport, "Palettized") == 0)
        {
            eLayout = NiTexture::FormatPrefs::PALETTIZED_8;
        }
        else
        {
            throw RuntimeError ("Platform export setting must be: "
                    "HIGHCOLOR16 ,TRUECOLOR32, COMPRESSED, or PALETTIZED",
                    n_pkIntValue);
        }

        NiMAXOptions::SetInt(NI_PIXEL_LAYOUT, eLayout);
    }


    NiMAXOptions::WriteOptions(GetCOREInterface());
    return &ok;
}

def_visible_primitive( SetExportFlag,
                      "SetExport");
//---------------------------------------------------------------------------
Value* GetExportValue_cf(Value** arg_list, int count) 
{
    one_typed_value_local(Value* result);
    // check we have 1 arg and that it's a string
    check_arg_count(openFile, 1, count);
    type_check(arg_list[0], String, "GetExportValue ValueName");
    char* pcName = arg_list[0]->to_string();
    Value* result;

    NiMAXOptions::ReadOptions(GetCOREInterface());
    NiString strValue = NiMAXOptions::GetValue(pcName);
    
    if (strValue.IsEmpty())
    {
        result = &undefined;
    }
    else
    {
        char* pcNewString = new char[strValue.Length() + 1];
        sprintf(pcNewString, "%s", (const char*) strValue);
        result = new String(pcNewString);
    }
    // pop value locals
    return_value(result);
}

def_visible_primitive( GetExportValue,
                      "GetExportValue");
//---------------------------------------------------------------------------
Value* DoRootNodeUserPropDialog_cf(Value** arg_list, int count) 
{
    // check we have 1 arg and that it's a string
    Interface* pkIntf = GetCOREInterface();
    NiMAXOptions::g_kOptionsCS.Lock();   
    INode* pkNode = pkIntf->GetRootNode();
    TSTR tBuffer;
    if (pkNode)
    {
        pkNode->GetUserPropBuffer(tBuffer);
        NiMessageBox((const char*)tBuffer, "Root Node User Properties");
    }

    NiMAXOptions::g_kOptionsCS.Unlock();
    return &ok;
}

def_visible_primitive( DoRootNodeUserPropDialog,
                      "DoRootNodeUserPropDialog");
//---------------------------------------------------------------------------
Value* DoINIFileUserPropDialog_cf(Value** arg_list, int count) 
{
    // check we have 1 arg and that it's a string
    Interface* pkIntf = GetCOREInterface();
    NiMAXOptions::g_kOptionsCS.Lock();   
    TCHAR acFilename[MAX_PATH];
    GetCfgFilename(pkIntf, acFilename);
    char acString[10000];
    FILE* pFile = fopen(acFilename, "r");
    if (pFile)
    {
        while (!feof(pFile))
        {
          int count = fread( acString, sizeof( char ), 10000, pFile );
          if (ferror(pFile))
          {
             return &ok;
          }
          acString[count+1] = '\0';
        }

        NiMessageBox((const char*)acString, "INI User Properties");
    }
    NiMAXOptions::g_kOptionsCS.Unlock();
    return &ok;
}

def_visible_primitive( DoINIFileUserPropDialog,
                      "DoINIFileUserPropDialog");
//---------------------------------------------------------------------------
