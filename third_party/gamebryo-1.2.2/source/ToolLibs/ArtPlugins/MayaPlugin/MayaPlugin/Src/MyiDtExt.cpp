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

//
// MyiDtExt.cpp
// ============
//
//      This module has functions that interface with the MDtAPI.  Most
// of these functions are end-all functions that set up an internal
// database that we will be using later.
//

// Precompiled Headers
#include "MayaPluginPCH.h"



MyiExportGlobals::
MyiExportGlobals(void)
{
    m_fLinearUnitMultiplier = 1.0f;
    m_fFramesPerSecond      = 24.0f;
    m_FilterType            = FILTER_BILERP;
    m_ShadingType           = SHADING_GOURAUD;
    m_bSaveExport           = true;
    m_bViewExport           = true;

    m_eExportForPlatform = RENDER_DX8;
    m_bStripifyForViewer = false;

    m_fRed                  = .6f;
    m_fGreen                = .6f;
    m_fBlue                 = .6f;
    m_bLightingOptimizeSceneRootLights = true;
    m_bExportDefaultMayaCameras = true;
    m_bDefaultAmbientInTextureMaterial = true;
    m_bUseCurrentWorkingUnits = false;
    m_bFullScreen = false;
    m_bAutoCenterLODs = false;
    m_bFlipTexturesInsteadOfUVs = true;
    m_bAddDefaultAmbientForMayaLights = true;
    m_bGuaranteeObjectNamesAreUnique = true;
    m_bUseOldParticleSystems = false;
    m_bUseOldParticleSystemFields = false;


    m_iWindowWidth = 640;
    m_iWindowHeight = 480;

    m_iPCTextureFormat = TEXTURE_QUALITY_DEFAULT;
    m_iPCTextureReduction = TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT;
    m_szPCTextureSaveDirectory = NULL;

    m_iPS2TextureFormat = TEXTURE_QUALITY_DEFAULT;
    m_iPS2TextureReduction = TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT;
    m_szPS2TextureSaveDirectory = NULL;

    m_iXBoxTextureFormat = TEXTURE_QUALITY_DEFAULT;
    m_iXBoxTextureReduction = TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT;
    m_szXBoxTextureSaveDirectory = NULL;

    m_iGameCubeTextureFormat = TEXTURE_QUALITY_DEFAULT;
    m_iGameCubeTextureReduction = TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT;
    m_szGameCubeTextureSaveDirectory = NULL;

    m_iHurricaneTextureFormat = TEXTURE_QUALITY_DEFAULT;
    m_iHurricaneTextureReduction = TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT;
    m_szHurricaneTextureSaveDirectory = NULL;


/*
    m_TextureForPlatform = 0;
    m_szTextureSaveDirectory = NULL;
    m_TextureQuality = TEXTURE_QUALITY_TRUE_COLOR;
*/

    m_bSaveTextureNameAsExtraData = false;
    m_iTextureSaveLocation = TEXTURE_SAVE_INTERNAL;

    m_bAnimationExportAnimationRange = false;
    m_bAnimationLoopOverRange = false;

    m_iAnimationMaximumFrameRate = 250;
    m_fMinimumBoneInfluence = 0.1f;

    m_bUseLastOrDefaultScript = false;

    // OBSOLETE
    m_iRenderer = 0; //NiRendererCreator::DX8;  

    m_bExportKeyFrames = false;
    m_bKeyFrameMultipleSequencesPerKeyFrame = false;
    m_bKeyFrameFileName = false;
    m_bKeyFrameCharacterName = false;

    m_bAnimationAutoReduceKeyFrames = true;
    m_fAnimationMaxReductionError = 0.0f;

    m_bUseDbgSt = false;
    m_pcPS2ViewerDbgStIPAddress = NULL;
    m_iPS2FieldMode = 0;
    m_bPS2TwoCircuitAntialiasing = false;
    m_iPS2VideoFormat = 0;
    m_iPS2ZBufferDepth = 0;

    m_iStripifyType = 3;
    m_bStripifyForPreview=false;



    char pcMayaLocation[MAX_PATH];

    // Get the location of maya and convert the directory seperators
    strcpy(pcMayaLocation, getenv("MAYA_LOCATION"));
    MyiTexture::ReplaceChar(pcMayaLocation, '/', '\\');

    m_pcScriptTemplatePath = new char[strlen(pcMayaLocation) + 
        strlen("\\bin\\Plug-ins\\Gamebryo Scripts") + 1];

    strcpy(m_pcScriptTemplatePath, pcMayaLocation);
    strcat(m_pcScriptTemplatePath, "\\bin\\Plug-ins\\Gamebryo Scripts");

    // Create the Script Path
    m_pcScriptPath = new char[strlen(m_pcScriptTemplatePath) + 1];
    strcpy(m_pcScriptPath, m_pcScriptTemplatePath);
}

MyiExportGlobals gExport;

//---------------------------------------------------------------------------
MyiExportGlobals::
~MyiExportGlobals(void)
{
    if (m_pcPS2ViewerDbgStIPAddress)
    {
        delete[] m_pcPS2ViewerDbgStIPAddress;
        m_pcPS2ViewerDbgStIPAddress = NULL;
    }

    if (m_pcScriptTemplatePath)
    {
        delete[] m_pcScriptTemplatePath;
        m_pcScriptTemplatePath = NULL;
    }

    if (m_pcScriptPath)
    {
        delete[] m_pcScriptPath;
        m_pcScriptPath = NULL;
    }

}
//---------------------------------------------------------------------------
void InitDtScene( const MFileObject& fileObject )
{
    MString extension;
    MString baseFileName;

    MString prevFileName = fileObject.name();

    for (int x=0; x<8; x++)
    {
        switch(x)
        {
            case 0: extension.set (".nif"); break;
            case 1: extension.set (".niF"); break;
            case 2: extension.set (".nIf"); break;
            case 3: extension.set (".nIF"); break;
            case 4: extension.set (".Nif"); break;
            case 5: extension.set (".NiF"); break;
            case 6: extension.set (".NIf"); break;
            case 7: extension.set (".NIF"); break;
        }
        int  extLocation = prevFileName.rindex ('.');

        if (extLocation > 0 && prevFileName.substring (extLocation,
                     prevFileName.length () - 1) == extension)
        {
            baseFileName = prevFileName.substring (0, extLocation - 1);
        }
        else
        {
            baseFileName = prevFileName;
            extension.clear ();
        }
        prevFileName = baseFileName;
    }


    // Check for .mb as an extension
    char szFileName[MAX_PATH];
    bool bRecursiveSave = false;

    strcpy(szFileName, baseFileName.asChar());

    char *szExt = strrchr(szFileName, '.');

    if((szExt != NULL) && (stricmp(szExt, ".mb") == 0))
    {
        // Chop off the Extension
        *szExt = '\0';
        baseFileName = MString(szFileName);

        bRecursiveSave = true;
    }

    DtExt_SceneInit( (char *)baseFileName.asChar() );

    if(bRecursiveSave)
    {
        gExport.m_bSaveExport = true;
    }
}
//---------------------------------------------------------------------------
void BuildDtDataBase( 
    const MString & options,
    MPxFileTranslator::FileAccessMode mode )
{    
    int TimeSlider  = 0;
    int AnimEnabled = 0;
    int i;

    DtExt_setTesselate( kTESSTRI );

    
    // SoftTextures set to true to prevent Maya from crashing (hopefully)
    // when 3D or environmental textures are used.
    DtExt_setSoftTextures ( true );


        // Check for a Directory from a previous run
    if(gExport.m_szPCTextureSaveDirectory != NULL)
    {
        delete gExport.m_szPCTextureSaveDirectory;
        gExport.m_szPCTextureSaveDirectory = NULL;
    }

    if(gExport.m_szPS2TextureSaveDirectory != NULL)
    {
        delete gExport.m_szPS2TextureSaveDirectory;
        gExport.m_szPS2TextureSaveDirectory = NULL;
    }

    if(gExport.m_szXBoxTextureSaveDirectory != NULL)
    {
        delete gExport.m_szXBoxTextureSaveDirectory;
        gExport.m_szXBoxTextureSaveDirectory = NULL;
    }

    if(gExport.m_szGameCubeTextureSaveDirectory != NULL)
    {
        delete gExport.m_szGameCubeTextureSaveDirectory;
        gExport.m_szGameCubeTextureSaveDirectory = NULL;
    }

    if(gExport.m_szHurricaneTextureSaveDirectory != NULL)
    {
        delete gExport.m_szHurricaneTextureSaveDirectory;
        gExport.m_szHurricaneTextureSaveDirectory = NULL;
    }

    // Lets see how we entered this plug-in, either with the export all
    // or export selection flag set.
    if ( mode == MPxFileTranslator::kExportActiveAccessMode )
    { 
        DtExt_setWalkMode ( ACTIVE_Nodes );
    }
    else
    {
        DtExt_setWalkMode ( ALL_Nodes );
    }


    // Lets now do all of the option processing
    int iOptionsLength = options.length();
    const char *pszBigString;
    pszBigString = options.asChar();
    if (iOptionsLength > 0)
    {
        //Start parsing.
        MStringArray optionList;
        MStringArray theOption;

        options.split (';', optionList);

        //break out all the options.
        int iOptionListLength = optionList.length();
        for ( i = 0; i < iOptionListLength; ++i)
        {
            theOption.clear ();
            optionList[i].split ('=', theOption);

            char mss2[256];
            
            int iTheOptionLength = theOption.length();
            if (iTheOptionLength >=1)
                strcpy(mss2,theOption[0].asChar());


            if (iTheOptionLength > 1)
            {
                char mss[256];
                strcpy(mss,theOption[0].asChar());

                if (theOption[0] == MString ("MayaNifTextureSaveLocation"))
                {
                    gExport.m_iTextureSaveLocation = (int)(theOption[1].asInt() - 1);

                }
                else if (theOption[0] == MString ("ScriptDirectoryText"))
                {
                    delete[] gExport.m_pcScriptPath;
                    gExport.m_pcScriptPath = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_pcScriptPath, theOption[1].asChar());
                    MyiTexture::ReplaceChar(gExport.m_pcScriptPath, '/', '\\');

                }
                else if (theOption[0] == MString ("ScriptTemplateDirectoryText"))
                {
                    delete[] gExport.m_pcScriptTemplatePath;
                    gExport.m_pcScriptTemplatePath = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_pcScriptTemplatePath, theOption[1].asChar());
                    MyiTexture::ReplaceChar(gExport.m_pcScriptTemplatePath, '/', '\\');
                }
                else if (theOption[0] == MString ("Red"))
                    gExport.m_fRed = (float)(theOption[1].asInt() / 256.0f );
                else if (theOption[0] == MString ("Green"))
                {
                    int val = theOption[1].asInt();
                    gExport.m_fGreen = (float)(theOption[1].asInt() / 256.0f );
                }
                else if (theOption[0] == MString ("Blue"))
                {
                    int val = theOption[1].asInt();
                    gExport.m_fBlue = (float)(theOption[1].asInt() / 256.0f );
                }
                else if (theOption[0] == MString ("FilterType"))
                {
                    switch(theOption[1].asInt())
                    {
                        case 1: gExport.m_FilterType = FILTER_NEAREST;             break;
                        case 2: gExport.m_FilterType = FILTER_BILERP;              break;
                        case 3: gExport.m_FilterType = FILTER_NEAREST_MIPNEAREST;  break;
                        case 4: gExport.m_FilterType = FILTER_BILERP_MIPNEAREST;   break;
                        case 5: gExport.m_FilterType = FILTER_NEAREST_MIPLERP;     break;
                        case 6: gExport.m_FilterType = FILTER_TRILERP;             break;
                    }

                }
                else if (theOption[0] == MString ("ShadingType"))
                {
                    switch ( theOption[1].asInt ())
                    {
                        case 1: gExport.m_ShadingType = SHADING_FLAT;      break;
                        case 2: gExport.m_ShadingType = SHADING_GOURAUD;   break;
                    }
                }
                else if (theOption[0] == MString ("SaveDisplayExport"))
                {
                    int i = theOption[1].asInt();
                    switch(i)
                    {
                        case 1:
                            gExport.m_bSaveExport    = true;
                            gExport.m_bViewExport    = false;
                            break;
                        case 2:
                            gExport.m_bSaveExport    = false;
                            gExport.m_bViewExport    = true;
                            break;          
                        default:
                            gExport.m_bSaveExport    = true;
                            gExport.m_bViewExport    = true;
                            break;
                    }
                }
                else if (theOption[0] == MString ("MayaNifExportForPlatformType"))
                {
                    gExport.m_eExportForPlatform = (NiPluginToolkitRenderer)(theOption[1].asInt() - 1);
                }
                else if (theOption[0] == MString ("MayaNifExportStripifyForViewer"))
                {
                    gExport.m_bStripifyForViewer = theOption[1].asInt() ? true : false;
                }
                else if (theOption[0] == MString ("ExportNonVisible"))
                { 
                    // Allow user to specify if the hierarchy should include
                    // NULL geometry nodes - usually joints 
                    
                    DtExt_setExportNonVisible( theOption[1].asInt() );
                }
                else if (theOption[0] == MString ("Xtexres"))
                {
                    // Set the X size of the texture swatches to use  
                      DtExt_setXTextureRes ( theOption[1].asInt () );
                } 
                else if (theOption[0] == MString ("Ytexres"))
                {
                    // Set the Y size of the texture swatches to use  
                    DtExt_setYTextureRes ( theOption[1].asInt () );
                } 
                else if (theOption[0] == MString ("MaxXtexres"))
                {
                    // Set the Max X size of the texture swatches to use  
                    DtExt_setMaxXTextureRes( theOption[1].asInt () );
                }
                else if (theOption[0] == MString ("MaxYtexres"))
                {
                    // Set the Max Y size of the texture swatches to use  
                    DtExt_setMaxYTextureRes( theOption[1].asInt () );
                } 
                    // Lighting Options
                else if(theOption[0] == MString("LightingOptimizeSceneRoot"))
                    gExport.m_bLightingOptimizeSceneRootLights = theOption[1].asInt() ? true : false;

                    // EXPORT DEFAULT CAMERA OPTIONS
                else if(theOption[0] == MString("MayaNifExportDefaultCameras"))
                    gExport.m_bExportDefaultMayaCameras = (theOption[1].asInt() > 0);

                    // EXPORT WORKING UNITS
                else if(theOption[0] == MString("MayaNifExportWorkingUnits"))
                    gExport.m_bUseCurrentWorkingUnits = (theOption[1].asInt() > 0);

                    // EXPORT FLIP TEXTURES INSTEAD OF UV
                else if(theOption[0] == MString("MayaNifExportFlipTexturesInsteadOfUVs"))
                    gExport.m_bFlipTexturesInsteadOfUVs = (theOption[1].asInt() > 0);

                    // EXPORT ADD DEFAULT AMBIENT FOR MAYA LIGHTS
                else if(theOption[0] == MString("MayaNifExportAddDefaultAmbientForMayaLights"))
                    gExport.m_bAddDefaultAmbientForMayaLights = (theOption[1].asInt() > 0);

                    // EXPORT GUARANTEE OBJECT NAMES ARE UNIQUE
                else if(theOption[0] == MString("MayaNifExportGuaranteeObjectNamesAreUnique"))
                    gExport.m_bGuaranteeObjectNamesAreUnique = (theOption[1].asInt() > 0);

                    // EXPORT USE OLD PARTICLE SYSTEMS
                else if(theOption[0] == MString("MayaNifExportUseOldParticleSystems"))
                    gExport.m_bUseOldParticleSystems = (theOption[1].asInt() > 0);

                    // EXPORT USE OLD PARTICLE SYSTEM FIELDS
                else if(theOption[0] == MString("MayaNifExportUseOldParticleSystemFields"))
                    gExport.m_bUseOldParticleSystemFields = (theOption[1].asInt() > 0);

                    // WINDOW SIZE
                else if(theOption[0] == MString("MayaNifWindowSize"))
                {
                    switch(theOption[1].asInt())
                    {
                    case 1:
                        gExport.m_iWindowWidth = 640;
                        gExport.m_iWindowHeight = 480;
                        break;
                    case 2:
                        gExport.m_iWindowWidth = 800;
                        gExport.m_iWindowHeight = 600;
                        break;
                    case 3:
                        gExport.m_iWindowWidth = 1024;
                        gExport.m_iWindowHeight = 768;
                        break;
                    case 4:
                        gExport.m_iWindowWidth = 1280;
                        gExport.m_iWindowHeight = 1024;
                        break;
                    default:
                        DtExt_Err("Error:: Invalid Window Size:%d Reset to default 640/480\n", 
                            theOption[1].asInt());
                        gExport.m_iWindowWidth = 640;
                        gExport.m_iWindowHeight = 480;
                        break;
                    }
                }

                    // EXPORT FULL SCREEN
                else if(theOption[0] == MString("MayaNifExportFullScreen"))
                    gExport.m_bFullScreen = (theOption[1].asInt() > 0);


                    // EXPORT AUTO CENTER LODS
                else if(theOption[0] == MString("MayaNifExportAutoCenterLODs"))
                    gExport.m_bAutoCenterLODs = (theOption[1].asInt() > 0);

                    // Viewer
                else if(theOption[0] == MString("MayaNifSceneViewerType"))
                {
                    gExport.m_iViewer = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifExportTextureAmbientDefault"))
                {
                    gExport.m_bDefaultAmbientInTextureMaterial = (theOption[1].asInt() > 0);
                }
                else if(theOption[0] == MString("MayaNifPCTextureType"))
                {
                    gExport.m_iPCTextureFormat = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifPCTextureReduction"))
                {
                    gExport.m_iPCTextureReduction = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifPCTextureDirectory"))
                {
                    gExport.m_szPCTextureSaveDirectory  = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_szPCTextureSaveDirectory, theOption[1].asChar());
                }
                else if(theOption[0] == MString("MayaNifPS2TextureType"))
                {
                    gExport.m_iPS2TextureFormat = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifPS2TextureReduction"))
                {
                    gExport.m_iPS2TextureReduction = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifPS2TextureDirectory"))
                {
                    gExport.m_szPS2TextureSaveDirectory  = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_szPS2TextureSaveDirectory, theOption[1].asChar());
                }
                else if(theOption[0] == MString("MayaNifXBoxTextureType"))
                {
                    gExport.m_iXBoxTextureFormat = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifXBoxTextureReduction"))
                {
                    gExport.m_iXBoxTextureReduction = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifXBoxTextureDirectory"))
                {
                    gExport.m_szXBoxTextureSaveDirectory  = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_szXBoxTextureSaveDirectory, theOption[1].asChar());
                }
                else if(theOption[0] == MString("MayaNifGameCubeTextureType"))
                {
                    gExport.m_iGameCubeTextureFormat = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifGameCubeTextureReduction"))
                {
                    gExport.m_iGameCubeTextureReduction = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifGameCubeTextureDirectory"))
                {
                    gExport.m_szGameCubeTextureSaveDirectory  = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_szGameCubeTextureSaveDirectory, theOption[1].asChar());
                }
                else if(theOption[0] == MString("MayaNifHurricaneTextureType"))
                {
                    gExport.m_iHurricaneTextureFormat = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifHurricaneTextureReduction"))
                {
                    gExport.m_iHurricaneTextureReduction = theOption[1].asInt() - 1;
                }
                else if(theOption[0] == MString("MayaNifHurricaneTextureDirectory"))
                {
                    gExport.m_szHurricaneTextureSaveDirectory  = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_szHurricaneTextureSaveDirectory, theOption[1].asChar());
                }
                else if (theOption[0] == MString ("saveTextureNameAsExtraData"))
                {
                    gExport.m_bSaveTextureNameAsExtraData = theOption[1].asInt() ? true : false;
                }

// **************
// Animation Options
// ************** 
                else if (theOption[0] == MString ("AnimationExportAnimationRange"))
                {
                    if( theOption[1].asInt() == 1)
                        gExport.m_bAnimationExportAnimationRange = false;
                    else
                        gExport.m_bAnimationExportAnimationRange = true;
                }
                else if (theOption[0] == MString ("MayaNifAnimationLoopOverRange"))
                {
                    gExport.m_bAnimationLoopOverRange = theOption[1].asInt() ? true : false;
                }
                else if (theOption[0] == MString ("AnimationMaxFrameRate"))
                {
                    gExport.m_iAnimationMaximumFrameRate = theOption[1].asInt();
                }
                else if (theOption[0] == MString ("MayaNifAnimationMinimumBoneInfluence"))
                {
                    gExport.m_fMinimumBoneInfluence = (float)theOption[1].asInt() / 100.0f;
                    NiOptGeometry::SetMinSkinVertexWeight(gExport.m_fMinimumBoneInfluence);
                }


// **************
// OBSOLETE OPTIONS
// ************** 

                // **************
                // Key Frame Extractor Options
                // ************** 
                else if (theOption[0] == MString ("MayaNifExportExtractedKeyFrames"))
                {
                    gExport.m_bExportKeyFrames = theOption[1].asInt() ? true : false;
                }
                else if (theOption[0] == MString ("KeyFrameSequencesPerKF"))
                {
                    gExport.m_bKeyFrameMultipleSequencesPerKeyFrame = (theOption[1].asInt() == 2) ? true : false;
                }
                else if (theOption[0] == MString ("KeyFrameExtractorFrameFileNameOptionsFile"))
                {
                    gExport.m_bKeyFrameFileName = theOption[1].asInt() ? true : false;
                }
                else if (theOption[0] == MString ("KeyFrameExtractorFrameFileNameOptionsCharacter"))
                {
                    gExport.m_bKeyFrameCharacterName = theOption[1].asInt() ? true : false;
                }


                // **************
                // PS2 Viewer Options
                // ************** 
                else if (theOption[0] == MString ("PS2ViewerDbgStIPAddress"))
                {
                    gExport.m_pcPS2ViewerDbgStIPAddress = new char[strlen(theOption[1].asChar()) + 1];
                    strcpy(gExport.m_pcPS2ViewerDbgStIPAddress, theOption[1].asChar());
                }
                else if (theOption[0] == MString ("PS2StationType"))
                {
                    gExport.m_bUseDbgSt = (theOption[1].asInt() - 1) > 0;
                    assert(gExport.m_bUseDbgSt == 0 || gExport.m_bUseDbgSt == 1);
                }
                else if (theOption[0] == MString ("MayaNifPS2VideoFormat"))
                {
                    gExport.m_iPS2VideoFormat = theOption[1].asInt() - 1;
                }
                else if (theOption[0] == MString ("MayaNifPS2ZBufferDepth"))
                {
                    gExport.m_iPS2ZBufferDepth = theOption[1].asInt() - 1;
                }
                else if (theOption[0] == MString ("PS2ViewerFieldMode"))
                {
                    gExport.m_iPS2FieldMode = theOption[1].asInt();
                }
                else if (theOption[0] == MString ("PS2ViewerTwoCircuitAntialiasing"))
                {
                    gExport.m_bPS2TwoCircuitAntialiasing = theOption[1].asInt() ? true : false;;
                }
                
                // Animation Options
                else if (theOption[0] == MString ("AnimationAutoReduceKeyFrames"))
                {
                    gExport.m_bAnimationAutoReduceKeyFrames = theOption[1].asInt() ? true : false;
                }
                else if (theOption[0] == MString ("AnimationMaxReductionError"))
                {
                    gExport.m_fAnimationMaxReductionError = theOption[1].asFloat();
                }
                // Stripify Options
                else if (theOption[0] == MString("MayaNifStripifyType"))
                {
                    gExport.m_iStripifyType = theOption[1].asInt()-1;
                }
                else if (theOption[0] == MString ("MayaNifStripifyForPreview"))
                {
                    gExport.m_bStripifyForPreview = theOption[1].asInt() ? true : false;
                }

                else if (theOption[0] == MString ("debug"))
                { 
                    int levelG = DtExt_Debug();
                    if ( (int) (theOption[1].asInt () ) )
                        levelG |= DEBUG_GEOMAT;
                    else 
                        levelG &= ~DEBUG_GEOMAT;
                        
                    DtExt_setDebug( levelG );
                    
                }
                else if (theOption[0] == MString ("debugC"))
                { 
                    int levelC = DtExt_Debug();
                    if ( (int) (theOption[1].asInt () ) )
                        levelC |= DEBUG_CAMERA;
                    else 
                        levelC &= ~DEBUG_CAMERA;

                    DtExt_setDebug( levelC );
                }
                else if (theOption[0] == MString ("debugL"))
                { 
                    int levelL = DtExt_Debug();
                    if ( (int) (theOption[1].asInt () ) )
                        levelL |= DEBUG_LIGHT;
                    else 
                        levelL &= ~DEBUG_LIGHT;
                        
                    DtExt_setDebug( levelL );
                } 
                else if (theOption[0] == MString ("reversed"))
                {
                    DtExt_setWinding( theOption[1].asInt() );
                } 
                else if (theOption[0] == MString ("tesselation"))
                {
                    if ( theOption[1].asInt() == 2 )
                        DtExt_setTesselate( kTESSQUAD );
                    else 
                        DtExt_setTesselate( kTESSTRI );

                    // Now come the translator specific options
                }


                else if (theOption[0] == MString ("hrcType"))
                {
                    switch ( theOption[1].asInt () - 1)
                    {
                        case VRHRC_FLAT:
                            DtExt_setOutputTransforms (kTRANSFORMMINIMAL);
                            DtExt_setParents (0);
                            break;
                            
                        case VRHRC_WORLD:
                            DtExt_setOutputTransforms (kTRANSFORMNONE);
                            DtExt_setParents (0);
                            break;
                            
                        case VRHRC_FULL:
                        default:
                            DtExt_setOutputTransforms (kTRANSFORMALL);
                            DtExt_setParents (1);
                            break;
                    }       
                }
                else if (theOption[0] == MString ("joints"))
                { 
                    // Allow user to specify if the hierarchy should include
                    // NULL geometry nodes - usually joints 
                    
                    DtExt_setJointHierarchy( theOption[1].asInt() );
                } 
                else if (theOption[0] == MString ("exportSel"))
                {
                    switch ( theOption[1].asInt () - 1)
                    {
                        case VRSEL_ALL:
                            DtExt_setWalkMode (ALL_Nodes);
                            break;
                        case VRSEL_ACTIVE:
                            DtExt_setWalkMode (ACTIVE_Nodes);
                            break;
                        case VRSEL_PICKED:
                            DtExt_setWalkMode (PICKED_Nodes);
                            break;
                    }      
                }
                else if (theOption[0] == MString ("timeslider"))
                    TimeSlider = (int) (theOption[1].asInt ());
                else if (theOption[0] == MString ("animEnabled"))
                    AnimEnabled = (int) (theOption[1].asInt ());
                else if (theOption[0] == MString ("animStart"))
                    DtFrameSetStart( (int) (theOption[1].asInt ()) );
                else if (theOption[0] == MString ("animEnd"))
                    DtFrameSetEnd( (int) (theOption[1].asInt ()) );
                else if (theOption[0] == MString ("animStep"))
                    DtFrameSetBy( (int) (theOption[1].asInt ()) );

            }
        }
    }

    // Initialize our Linear and Time Units
    if(gExport.m_bUseCurrentWorkingUnits)
        gExport.m_fLinearUnitMultiplier = (float)gMDtGetLinearUnitMultiplier();
    else
        gExport.m_fLinearUnitMultiplier = 1.0f;

    gExport.m_fFramesPerSecond = (float)gAnimControlGetFramesPerSecond();


    // Lets check the TimeSlider control now:
    if ( TimeSlider )
    {
        MTime start( MAnimControl::minTime().value(), MTime::uiUnit() );
        DtFrameSetStart( (int) start.value() );

        MTime end( MAnimControl::maxTime().value(), MTime::uiUnit() );
        DtFrameSetEnd( (int) end.value() );
    }

    // Now see if the animation is really enabled.
    // Else we will set the end frame to the beginning frame automatically
    if ( !AnimEnabled )
    {
        DtFrameSetEnd( DtFrameGetStart() );
    }

        // overide the m_bSaveExport and m_bViewExport if we are doing a NIF Viewer
    char *pcSceneName;
    DtSceneGetName(&pcSceneName);
    if(strcmp(pcSceneName,"NifViewerMode")==0)
    {
        gExport.m_bSaveExport = false;
        gExport.m_bViewExport = true;
    }

    // Reset the Script Template Manager so we are using only these directories
    NiScriptTemplateManager::GetInstance()->RemoveAllScripts();
    NiScriptTemplateManager::GetInstance()->AddScriptDirectory(gExport.m_pcScriptTemplatePath, true, true);

    // check for duplicates and add the other path6
    if(stricmp(gExport.m_pcScriptPath, gExport.m_pcScriptTemplatePath) != 0)
        NiScriptTemplateManager::GetInstance()->AddScriptDirectory(gExport.m_pcScriptPath, true, true);




    // Check for Running Silently
    int iValue = 0;
    MGlobal::executeCommand("optionVar -q GamebryoLastOrDefaultExport", iValue);
    gExport.m_bUseLastOrDefaultScript = (iValue == 1);


}
//---------------------------------------------------------------------------
void SetDtTextureSearchPaths( void )
{
    // Now lets setup some paths to do basic texture file searching
    // for those textures with relative paths

    MStringArray wSpacePaths;
    MStringArray rPaths;
    MString      usePath;
    MString      separator;
    
    MGlobal::executeCommand( "workspace -q -rd", wSpacePaths );
    MGlobal::executeCommand( "workspace -q -rtl", rPaths );
    
    if ( DtExt_getTextureSearchPath() )
        separator.set( "|" );
    else
        separator.set( "" );

    unsigned int i;
    for (i = 0; i < wSpacePaths.length (); ++i)
    {   
        for ( unsigned int j = 0; j < rPaths.length(); j++ )
        {   
            usePath = usePath + separator + wSpacePaths[i] + MString( "/" ) + rPaths[j];    
            separator.set( "|" );
            
            if ( rPaths[j] == MString( "sourceImages" ) )
                usePath = usePath + separator + wSpacePaths[i] + MString( "/" )
                + MString( "sourceimages" );
        }
    }
    
    DtExt_addTextureSearchPath( (char *)usePath.asChar() );
}
//---------------------------------------------------------------------------
char *MDt_GetPathName (char *LFullStr, char *LRet, int LMaxLen)
{
    register int    LC;
    register int    LLen,
                    LLastSlashPos;

    LLastSlashPos = -1;
    for (LC = 0; LFullStr[LC] != '\0'; LC++)
    {
        if (LFullStr[LC] == '/')
            LLastSlashPos = LC;
    }

    LLen = LLastSlashPos + 1;

    if (LRet == NULL)
        return (NULL);

    LC = 0;
    if ((LRet != NULL) && ((LLen + 1) <= LMaxLen))
    {
        for (; LC < LLen; LC++)
            LRet[LC] = LFullStr[LC];
    }
    LRet[LC] = '\0';

    return (LRet);
}
//---------------------------------------------------------------------------
bool DtImageLibFileSave(int iTextureID, char *szPath)
{
    char    cmd[2048];

    unsigned char *pImage;
    DtTextureGetImageByID( iTextureID, &pImage );

    char *szName;
    DtTextureGetNameID( iTextureID, &szName);

    int iW, iH, iD;
    DtTextureGetImageSizeByID( iTextureID, &iW, &iH, &iD);
    
    MStatus Status;
    IFFimageWriter Writer;

    
    char    TmpFile[1024];
    strcpy(TmpFile,szPath);
    strcat(TmpFile,"TMPGARBAGE");

    // The below line does not work.
    // If it had, this would be very eloquent, but as it is,
    // we have to create a temporary file and do a system call.
    Writer.outFilter("imgcvt -t tga");
    Status = Writer.open( TmpFile );

    if ( Status != MS::kSuccess )
    {
        assert(0);
        return false;
    }

    Writer.setSize( iW, iH );
    Writer.setBytesPerChannel( 1 );
    Writer.setType( ILH_RGBA );
 
    float zBuffer[1024];
    Status = Writer.writeImage( (byte *)pImage, zBuffer, 0 );                        
               
    if ( Status != MS::kSuccess )
    {
        assert(0);
        return false;
    }
                               
    Writer.close();
    
    // Below is needed because MDtAPI filter call does not work.
    int iFormat = 0;

    switch ( iFormat )
    {
        case 1:
            sprintf(cmd, "imgcvt -t sgi %s %s",TmpFile,szPath );
            break;
        case 2:
            sprintf(cmd, "imgcvt -t als %s %s",TmpFile,szPath );
            break;
        case 3:
            sprintf(cmd, "imgcvt -t jpg %s %s",TmpFile,szPath );
        default:
            sprintf(cmd, "imgcvt -t tga %s %s",TmpFile,szPath );

    }

    system( cmd );

    unlink( TmpFile );

    return true;
}
//---------------------------------------------------------------------------
