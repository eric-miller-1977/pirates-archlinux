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

//
// MyiPlugin.cpp
// =============
//
//      Handles the plugin entrant code.  Also creates a database using the
// MDtAPI which is built on Maya's more general API.  This latter part is
// done via functions which are defined in MyiDtExt.cpp.
//
// NOTE:
// The MDtAPI has been included as a separate project because specific changes
// either have or will be made for the MyImmerse application.
//

// Precompiled Headers
#include "MayaPluginPCH.h"


#ifdef WIN32
#define MAXPATHLEN 512
#endif


// Initialize our static magic "number"
MString NifExportPlugin::magic ("HEADER_TITLE");

//---------------------------------------------------------------------------
NifExportPlugin::NifExportPlugin()
{ 
    NiSourceTexture::SetDestroyAppDataFlag(false);

    char pcMayaLocation[MAX_PATH];

    // Get the location of maya and convert the directory seperators
    strcpy(pcMayaLocation, getenv("MAYA_LOCATION"));
    MyiTexture::ReplaceChar(pcMayaLocation, '/', '\\');


    // Initialize the Framework
    NiFramework::InitFramework(pcMayaLocation, "Gamebryo Maya Plugin", "4.1");

    char pcPluginPath[MAX_PATH];
    strcpy(pcPluginPath, getenv("NDL_TOOL_PLUGIN_PATH"));
#if _MSC_VER == 1200 //VC6.0
    strcat(pcPluginPath, "\\Lib\\VC6\\");
#elif _MSC_VER == 1300 //VC7.0
    strcat(pcPluginPath, "\\Lib\\VC7\\");
#elif _MSC_VER == 1310 //VC7.1
    strcat(pcPluginPath, "\\Lib\\VC71\\");
#endif

    NiPluginManager::GetInstance()->AddPluginDirectory(pcPluginPath, true);

    // Create the MyImmerseShelf if it does not exists
    MStatus MayaStatus = MGlobal::executeCommand("MyImmerseShelf",false,true);

    // Create the Script Job for Reseting Base Map Only
    MayaStatus = MGlobal::executeCommand("scriptJob -e SceneOpened MyImmerseResetAllNiMultiShaderBaseMapOnly",false,true);

    // Create load the shader template so we access to the Pixel Shader Mel commands
    MayaStatus = MGlobal::executeCommand("source AENiMultiShaderTemplate.mel",false,true);

    // Create a script job to verify the Pixel Shaders of all the NiMultiShaders
    MayaStatus = MGlobal::executeCommand("scriptJob -e SceneOpened MyImmersePixelShaderVerifyAllNiMultiShaders",false,true);

    // Create a script job to Auto Convert ABV
    MayaStatus = MGlobal::executeCommand("scriptJob -e SceneOpened MyImmerseUpgradeABVAttributes",false,true);

    // Create a script job to Unload the Plug-in when the application quits
    MayaStatus = MGlobal::executeCommand("scriptJob -e quitApplication (\"unloadPlugin -f \" + MyImmerseGetPluginName())",false,true);

    // Clear The Run Silently flag just in case
    MayaStatus = MGlobal::executeCommand("optionVar -rm GamebryoLastOrDefaultExport");

    // Load some default MEL script
    MayaStatus = MGlobal::executeCommand("source MyImmerseCreatekeyFrameReductionDialog.mel");


    // Starup the Pixel Shaders
    NiShaderToolkit::CreateToolkit();

    char pcShaderPath[MAX_PATH];
    strcpy(pcShaderPath, getenv("NDL_SHADER_LIBRARY_PATH"));
    NiShaderToolkit::GetToolkit()->LoadFromDLL(pcShaderPath);

    strcat(pcShaderPath, "\\Data");
    NiShaderToolkit::GetToolkit()->SetShaderDirectory(pcShaderPath, true);

    NiShaderToolkit::GetToolkit()->ReIndex();

    LoadPixelShaderData();

    SetAvaiableViewers();
}
//---------------------------------------------------------------------------
NifExportPlugin::~NifExportPlugin()
{
    NiShaderToolkit::DestroyToolkit();

    // Shutdown the framework
    NiFramework::ShutdownFramework();

}
//---------------------------------------------------------------------------
void* NifExportPlugin::creator()
{
    return new NifExportPlugin();
}
//---------------------------------------------------------------------------
MStatus NifExportPlugin::
reader (const MFileObject & file,
        const MString & options,
        MPxFileTranslator::FileAccessMode mode)
{
    // The reader is not implemented yet.
    MStatus rval (MS::kSuccess);
    return rval;
}
//---------------------------------------------------------------------------

MStatus NifExportPlugin::
writer ( const MFileObject & fileObject,
         const MString & options,
         MPxFileTranslator::FileAccessMode mode)
{
    // Write method of the MayaNif translator / file exporter   

    printf("------------------------------------------------------------------------------\n");
    printf("Exporting Process Started...\n");
    

    if(DestinationFileReadOnly(fileObject))
    {
        printf("ERROR:: Destination File is READ ONLY\n");
        return MS::kFailure;
    }


    // Lets strip off the known extension of .Nif if it is there.
    InitDtScene( fileObject );
    BuildDtDataBase( options, mode );


    // Find out where the file is supposed to end up.
    int LN;
    char            LTmpStr[MAXPATHLEN];
    const MString   fname = fileObject.fullName ();
    MDt_GetPathName ((char *) (fname.asChar ()), LTmpStr, MAXPATHLEN);
    LN = strlen (LTmpStr);
    if (LTmpStr[LN - 1] == '/')
        LTmpStr[LN - 1] = '\0';

    DtSetDirectory (LTmpStr);

    SetDtTextureSearchPaths();

    MStatus MayaStatus;
    MString MayaScriptString2;
    MayaScriptString2 = "undoInfo -state 1";
    MayaStatus = MGlobal::executeCommand(MayaScriptString2,false,true);
    if ( MayaStatus != MS::kSuccess )
    {
        assert(0);
    }
    MayaScriptString2 = "undoInfo -infinity 1";
    MayaStatus = MGlobal::executeCommand(MayaScriptString2,false,false);
    if ( MayaStatus != MS::kSuccess )
    {
        assert(0);
    }

    // Maya may give us polys of arbitary vertices.
    // So we need to ensure that what we work with
    // is in tri's.  The easiest way to do this is
    // to use Maya's own triangulation functions.
    // The solution I have used is as follows:
    //
    //      1. Set Maya's "undo" queue to infinite
    //      2. Triangulate the scene
    //      3. Build a database from the scene
    //      4. undo the Triangulation
    //
    // Note: This solution, while the easiest,
    // also relys on Maya to properly undo the
    // scene...


    MCommandResult MayaCommandResult;

    // Triangulate all of the shapes
    MayaStatus = MGlobal::executeCommand(MString("MyImmerseTriangulateScene()"),MayaCommandResult,true,true);
    if ( MayaStatus != MS::kSuccess )
    {
        DtExt_Err( "Error:: Failed to ployTriangulate objects\n");
        return MS::kFailure;
    }

    // Now we can setup the database from the wire file geometry.
    // This is where all the Maya data are retrieved, cached, and processed.
    //
    // Say that we want to have camera info
    DtExt_setOutputCameras( 1 );

    //Now we can setup the database from the wire file geometry
    DtExt_dbInit();

    DtExt_setVertexAnimation(false);
    DtFrameSet( DtFrameGetStart() );

    // Now do the export
    MyImmerse* pkMyImmerse = new MyImmerse();
    
    bool bresult = pkMyImmerse->Export();
    
    
    delete pkMyImmerse;
    pkMyImmerse = NULL;


    // Clean house.
    DtExt_CleanUp();

    // Undo for the triangulate
    MayaStatus = MGlobal::executeCommand(MString("undo"),MayaCommandResult,true,true);
    if ( MayaStatus != MS::kSuccess )
    {
        char szError[512];
        sprintf(szError, "Error:: Failed to undo ployTriangulate\n");
        DtExt_Err(szError);
    }

    return MS::kSuccess;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::haveReadMethod () const
{
    return false;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::haveWriteMethod () const
{
    return true;
}
//---------------------------------------------------------------------------
MString NifExportPlugin::defaultExtension () const
{
    // Whenever Maya needs to know the preferred extension of this file format,
    // it calls this method.  For example, if the user tries to save a file called
    // "test" using the Save As dialog, Maya will call this method and actually
    // save it as "test.wrl2".  Note that the period should * not * be included in
    // the extension.

    return "Nif";
}

//---------------------------------------------------------------------------
bool NifExportPlugin::canBeOpened () const
{
    // This method tells Maya whether the translator can open and import files
    // (returns true) or only import  files (returns false)
    return true;
}
//---------------------------------------------------------------------------
MPxFileTranslator::MFileKind 
NifExportPlugin::identifyFile (
          const MFileObject & fileName,
          const char *buffer,
          short size) const
{
    //Check the buffer for the "Nif" magic number, the
    // string "HEADER_TITLE"

    MFileKind rval = kNotMyFileType;

    if ((size >= (short)magic.length ()) &&
        (0 == strncmp (buffer, magic.asChar (), magic.length ())))
    {
        rval = kIsMyFileType;
    }
    return rval;
}
//---------------------------------------------------------------------------
bool NifExportPlugin::DestinationFileReadOnly(const MFileObject& file)
{
    // Check to see if the file exists AND can be written to
    char szBuffer[512];
    strcpy(szBuffer, file.fullName().asChar());

    // Check for stripping off .nif.nif
    if(strlen(szBuffer) > strlen(".nif.nif"))
    {
        char* pTemp = szBuffer + strlen(szBuffer) - strlen(".nif.nif");

        // Check for and remove extra .nif
        if(stricmp(pTemp, ".nif.nif") == 0)
        {
            pTemp += strlen(".nif");
            *pTemp = '\0';
        }
    }


    // Try Opening for Reading to see if the file exists
    FILE* pCanOpen = fopen(szBuffer, "r");

    // Check if the file doesn't exists
    if(pCanOpen == NULL)
        return false;

    fclose(pCanOpen);

    // Since the file exists try opening it for writing
    pCanOpen = fopen(szBuffer, "w");

    // Can't Open must be read only
    if(pCanOpen == NULL)
        return true;

    fclose(pCanOpen);
    return false;
}
//---------------------------------------------------------------------------
void NifExportPlugin::LoadPixelShaderData()
{
    NiShaderToolkit* pkToolkit = NiShaderToolkit::GetToolkit();

    char* pcShaderSep = ";";
    char* pcImpSep = "|";
    char* pcAttrSep = "#";
    char* pcShaderString = NULL;
    char* pcTemp = NULL;

    // Clear the Options Var;
    MStatus kStatus = MGlobal::executeCommand(MString("optionVar -rm MyImmersePixelShaderData"),true,true);
    assert(kStatus == MS::kSuccess);
 

    // Loop through all of the libraries
    for(unsigned int uiLLoop = 0; uiLLoop < pkToolkit->GetLibraryDescCount(); uiLLoop++)

    {
        NiShaderLibraryDesc* pkLibraryDesc = pkToolkit->GetLibraryDescAt(uiLLoop);

        // Loop through all shaders in a library
        for(unsigned int uiSLoop = 0; uiSLoop < pkLibraryDesc->GetShaderCount(); uiSLoop++)
        {
            NiShaderDesc* pkDesc = pkLibraryDesc->GetShaderDesc(uiSLoop);

            const char* pcShaderName = pkDesc->GetName();
            const char* pcShaderDesc = pkDesc->GetDescription();

            // Handle NULL Name
            if(pcShaderName == NULL)
                pcShaderName = "No Name";

            // Handle Null Description
            if(pcShaderDesc == NULL)
                pcShaderDesc = " ";

            unsigned int uiNumImplementations = pkDesc->GetNumberOfImplementations();

            // Create the start of the shader entry NAME;Description:Num Implementations

            pcShaderString = new char[strlen(pcShaderName) + strlen(pcShaderSep) + 
                strlen(pcShaderDesc) + strlen(pcShaderSep) + 2 + 1];

            sprintf(pcShaderString, "%s%s%s%s%d", pcShaderName, pcShaderSep, 
                pcShaderDesc, pcShaderSep, uiNumImplementations);


            // Loop through all Implementations
            for(unsigned int uiILoop = 0; uiILoop < uiNumImplementations; uiILoop++)
            {
                const NiShaderRequirementDesc* pkImpDesc = pkDesc->GetImplementationDescription(uiILoop);

                const char* pcNameText = pkImpDesc->GetName();
                const char* pcDescText = pkImpDesc->GetDescription();

                // Handle a blank Name
                if(pcNameText == NULL)
                    pcNameText = "No Name";

                // Handle a blank description
                if(pcDescText == NULL)
                    pcDescText = " ";

                // Determine the length
                pcTemp = new char[ strlen(pcShaderString) + strlen(pcImpSep) + 
                    strlen(pcNameText) + strlen(pcImpSep) + strlen(pcDescText) + 1];

                // Create the String
                sprintf(pcTemp, "%s%s%s%s%s", pcShaderString, pcImpSep, pcNameText, 
                    pcImpSep, pcDescText);

                // Delete the old and Save the new implementation
                delete[] pcShaderString;
                pcShaderString = pcTemp;
            }


            int iNumUnHiddenAttributes = 0;

            // Loop trough all of the Attributes Finding the number of Unhidden ones
            unsigned int uiALoop = 0;
            for(; uiALoop < pkDesc->GetNumberOfAttributes(); uiALoop++)
            {
                const NiShaderAttributeDesc* pkAttrDesc = NULL;
                if(uiALoop == 0)
                    pkAttrDesc = pkDesc->GetFirstAttribute();
                else
                    pkAttrDesc = pkDesc->GetNextAttribute();

                // Only show attributes which that arn't hidden
                if (!pkAttrDesc->IsHidden())
                {
                    iNumUnHiddenAttributes++;
                }
            }

            // Append on the number of Attributes
            pcTemp = new char[ strlen(pcShaderString) + strlen(pcShaderSep) + 4 + 1];
            sprintf(pcTemp, "%s%s%d", pcShaderString, pcShaderSep, iNumUnHiddenAttributes);

            delete[] pcShaderString;
            pcShaderString = pcTemp;

            // Loop trough all of the Attributes
            for(uiALoop = 0; uiALoop < pkDesc->GetNumberOfAttributes(); uiALoop++)
            {
                const NiShaderAttributeDesc* pkAttrDesc = NULL;
                if(uiALoop == 0)
                    pkAttrDesc = pkDesc->GetFirstAttribute();
                else
                    pkAttrDesc = pkDesc->GetNextAttribute();

                // Only show attributes which that arn't hidden
                if (!pkAttrDesc->IsHidden())
                {
                    // Create the Attribute String
                    char* pcAString = CreateAttributeString(pkAttrDesc);
                    
                    pcTemp = new char[ strlen(pcShaderString) + strlen(pcAttrSep) + strlen(pcAString) + 1];
                    sprintf(pcTemp, "%s%s%s", pcShaderString, pcAttrSep, pcAString);
                    
                    delete[] pcShaderString;
                    pcShaderString = pcTemp;
                }
            }


            // Remove all New Lines from the descriptions and replace with "\n"
            char* pcTemp = pcShaderString;
            while( *pcTemp != '\0')
            {
                if(((*pcTemp == 10) || (*pcTemp == 13)) &&
                   ((*(pcTemp+1) == 10) || (*(pcTemp+1) == 13)))
                {
                    *pcTemp++ = '\\';
                    *pcTemp = 'n';
                }

                pcTemp++;
            }


            // Add the string to the OptionsVar
            MString MSString(pcShaderString);
            MStatus kStatus = MGlobal::executeCommand(
                (MString("optionVar -sva MyImmersePixelShaderData \"") + 
                MSString + MString("\"")),true,true);

            assert(kStatus == MS::kSuccess);
        }
    }
}
//---------------------------------------------------------------------------
char* NifExportPlugin::CreateAttributeString(const NiShaderAttributeDesc* pkDesc)
{
    if(pkDesc->IsHidden())
        return "";
    const char* pcName = pkDesc->GetName();
    const char* pcDescription = pkDesc->GetDescription();
    char szBuffer[512] = "";
    char* pcSep = "|";

    // Check for Errors
    if(pcName == NULL)
        return " ";

    if( pcDescription == NULL)
        pcDescription = " ";

    switch(pkDesc->GetType())
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
        {
            bool bVal = false;
            pkDesc->GetValue_Bool(bVal);
            sprintf(szBuffer, "%sBoolean%s%d", pcSep, pcSep, bVal);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
        {
            const char* pcString;
            pkDesc->GetValue_String(pcString);
            sprintf(szBuffer, "%sString%s%s", pcSep, pcSep, pcString);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            unsigned int uiVal = 0;
            unsigned int uiMin = 0;
            unsigned int uiMax = 0;
            pkDesc->GetValue_UnsignedInt(uiVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_UnsignedInt(uiMin, uiMax);
            }

            sprintf(szBuffer, "%sUnsignedInt%s%d%s%d%s%d%s%d", pcSep, pcSep,
                uiVal, pcSep, pkDesc->IsRanged(), pcSep, uiMin, pcSep, uiMax);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            float fVal = 0.0f;
            float fMin = 0.0f;
            float fMax = 0.0f;

            pkDesc->GetValue_Float(fVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_Float(fMin, fMax);
            }
            sprintf(szBuffer, "%sFloat%s%f%s%d%s%f%s%f", pcSep, pcSep,
                fVal, pcSep, pkDesc->IsRanged(), pcSep, fMin, pcSep, fMax);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            NiPoint2 kVal = NiPoint2::ZERO;
            NiPoint2 kMin = NiPoint2::ZERO;
            NiPoint2 kMax = NiPoint2::ZERO;

            pkDesc->GetValue_Point2(kVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_Point2(kMin, kMax);
            }

            sprintf(szBuffer, "%sPoint2%s%f%s%f%s%d%s%f%s%f%s%f%s%f", pcSep, pcSep, 
                kVal.x, pcSep, kVal.y, pcSep, 
                pkDesc->IsRanged(), pcSep, 
                kMin.x, pcSep, kMin.y, pcSep, 
                kMax.x, pcSep, kMax.y);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            NiPoint3 kVal = NiPoint3::ZERO;
            NiPoint3 kMin = NiPoint3::ZERO;
            NiPoint3 kMax = NiPoint3::ZERO;

            pkDesc->GetValue_Point3(kVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_Point3(kMin, kMax);
            }

            sprintf(szBuffer, "%sPoint3%s%f%s%f%s%f%s%d%s%f%s%f%s%f%s%f%s%f%s%f", pcSep, pcSep, 
                kVal.x, pcSep, kVal.y, pcSep, kVal.z, pcSep, 
                pkDesc->IsRanged(), pcSep, 
                kMin.x, pcSep, kMin.y, pcSep, kMin.z, pcSep, 
                kMax.x, pcSep, kMax.y, pcSep, kMax.z);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            float* pfVal = new float[4];
            float* pfMin = new float[4];
            float* pfMax = new float[4];

            for( int iLoop = 0; iLoop < 4; iLoop++)
            {
                pfVal[iLoop] = 0.0f;
                pfMin[iLoop] = 0.0f;
                pfMax[iLoop] = 0.0f;
            }


            pkDesc->GetValue_Point4(pfVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_Floats(4, (float *)pfMin, (float *)pfMax);
            }

            sprintf(szBuffer, "%sPoint4%s%f%s%f%s%f%s%f%s%d%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f", pcSep, pcSep, 
                pfVal[0], pcSep, pfVal[1], pcSep, pfVal[2], pcSep, pfVal[3], pcSep,
                pkDesc->IsRanged(), pcSep, 
                pfMin[0], pcSep, pfMin[1], pcSep, pfMin[2], pcSep, pfMin[3], pcSep,
                pfMax[0], pcSep, pfMax[1], pcSep, pfMax[2], pcSep, pfMax[3]);

            delete[] pfVal;
            delete[] pfMin;
            delete[] pfMax;

        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            NiMatrix3 kVal = NiMatrix3::IDENTITY;

            pkDesc->GetValue_Matrix3(kVal);
            sprintf(szBuffer, "%sMatrix%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f", pcSep, pcSep,
                kVal.GetEntry(0, 0), pcSep, kVal.GetEntry(0, 1), pcSep, kVal.GetEntry(0, 2), pcSep, 
                kVal.GetEntry(1, 0), pcSep, kVal.GetEntry(1, 1), pcSep, kVal.GetEntry(1, 2), pcSep, 
                kVal.GetEntry(2, 0), pcSep, kVal.GetEntry(2, 1), pcSep, kVal.GetEntry(2, 2));
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            float afVal[16];
            float* pfVal = &afVal[0];

            pkDesc->GetValue_Matrix4(pfVal);
            sprintf(szBuffer, "%sTransform%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f", pcSep, pcSep,
                pfVal[0], pcSep, pfVal[1], pcSep, pfVal[2], pcSep, pfVal[3], pcSep,
                pfVal[4], pcSep, pfVal[5], pcSep, pfVal[6], pcSep, pfVal[7], pcSep,
                pfVal[8], pcSep, pfVal[9], pcSep, pfVal[10], pcSep, pfVal[11], pcSep,
                pfVal[12], pcSep, pfVal[13], pcSep, pfVal[14], pcSep, pfVal[15]);
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            NiColorA kVal = NiColorA::WHITE;
            NiColorA kMin = NiColorA::WHITE;
            NiColorA kMax = NiColorA::WHITE;

            pkDesc->GetValue_ColorA(kVal);

            if(pkDesc->IsRanged())
            {
                pkDesc->GetRange_ColorA(kMin, kMax);
            }
            sprintf(szBuffer, "%sColorA%s%f%s%f%s%f%s%f%s%d%s%f%s%f%s%f%s%f%s%f%s%f%s%f%s%f", pcSep, pcSep, 
                kVal.r, pcSep, kVal.g, pcSep, kVal.b, pcSep, kVal.a, pcSep,
                pkDesc->IsRanged(), pcSep,
                kMin.r, pcSep, kMin.g, pcSep, kMin.b, pcSep, kMin.a, pcSep,
                kMax.r, pcSep, kMax.g, pcSep, kMax.b, pcSep, kMax.a, pcSep);

        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        {
            unsigned int uiMap;
            const char* pcFileName;

            pkDesc->GetValue_Texture(uiMap, pcFileName);

            if(pcFileName == NULL)
                pcFileName = " ";

            sprintf(szBuffer, "%sTexture%s%d%s%s", pcSep, pcSep,
                uiMap, pcSep, pcFileName);
        }
        break;
    default:
        assert(0);
    }

    char* pcAttrString = new char[strlen(pcName) + strlen(pcSep) + strlen(pcDescription) + 
        strlen(pcSep) + strlen(szBuffer) + 1];

    sprintf(pcAttrString, "%s%s%s%s", pcName, pcSep, pcDescription, szBuffer);

    return pcAttrString;
}
//---------------------------------------------------------------------------
void NifExportPlugin::SetAvaiableViewers()
{
        // Clear The Run Silently flag just in case
    MGlobal::executeCommand("optionVar -rm GamebryoAvailableViewers");

    NiScriptTemplateManager* pkManager = NiScriptTemplateManager::GetInstance();

    if (NiPluginManager::GetInstance()->GetPluginByClass("NiSceneViewerDX8Plugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NiSceneViewerDX8Plugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("NiSceneViewerDX9Plugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NiSceneViewerDX9Plugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("KFMViewerPlugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers KFMViewerPlugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("NIFViewerPlugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NIFViewerPlugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("NiPS2ViewerPlugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NiPS2ViewerPlugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("NiNGCViewerPlugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NiNGCViewerPlugin");
    }

    if (NiPluginManager::GetInstance()->GetPluginByClass("NiXBoxViewerPlugin"))
    {
        MGlobal::executeCommand("optionVar -sva GamebryoAvailableViewers NiXBoxViewerPlugin");
    }
}
