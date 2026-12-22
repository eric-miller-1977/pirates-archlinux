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
// MyiInitPlugin.cpp
// =================
//
//      Handles the (un)initialization of the Plugin.  
//

// Precompiled Headers
#include "MayaPluginPCH.h"


//  =====================================================================
//  The following string is used to define the version number to the Maya
//  plug-ins Manager.  Change this whenever the translator is modified
char    *MyImmerseVersion = "5.1";
int     iInfinity;
int     iState;

//---------------------------------------------------------------------------
void fnCallBeforeExport( void* clientData )
{
    MString MayaScriptString;
    MCommandResult MayaCommandResult;
    MStatus MayaStatus;

    // Save user preferences
    MayaScriptString = "undoInfo -q -infinity";
    MayaStatus = MGlobal::executeCommand(MayaScriptString,MayaCommandResult,false,false);
    MayaCommandResult.getResult(iInfinity);
    
    MayaScriptString = "undoInfo -q -state";
    MayaStatus = MGlobal::executeCommand(MayaScriptString,MayaCommandResult,false,false);
    MayaCommandResult.getResult(iState);

    // Turn the undo queue ON and to INFINITE
    // For some reason - turning undo on doesn't actually work
    // even though turning infinity on does and it returns a OK message...?
    MString MayaScriptString2;
    MayaScriptString2 = "undoInfo -state 1 -infinity 1";
    MayaStatus = MGlobal::executeCommand(MayaScriptString2,false,false);

    //MayaScriptString = "undoInfo -infinity on";
    //MayaStatus = MGlobal::executeCommand(MayaScriptString,MayaCommandResult,false,false);

    if (MayaStatus == MS::kSuccess)
    {
        MStatus pstat;
        MString Mstring;

        if (MayaCommandResult.resultType(&pstat) == MCommandResult::kInt)
        {
        }
    }
}
//---------------------------------------------------------------------------
MStatus initializePlugin (MObject obj)
{
    MStatus         status;

    char szVersion[512];

    sprintf( szVersion,"Gamebryo Version:%s\n Exporter Plugin Version:%s\n", 
        GAMEBRYO_SDK_VERSION_STRING, MyImmerseVersion);


    MFnPlugin       plugin (obj, "NIF Translator for Maya", szVersion, "Any");

    //Register the translator with the system
    status = plugin.registerFileTranslator ("Nif","MyImmerseIcon1.bmp",
                            NifExportPlugin::creator,"MyImmerseGUI",
                            NULL,false /*true*/);
    if (!status)
        status.perror ("registerFileTranslator");
    else
    {
        //Let's create a Shelf Icon...
        //char szName[256];
        //MStatus MayaStatus;
        //MCommandResult MayaCommandResult;
        //MString MayaScriptString;
        //sprintf(szName,"MayaNifShelfButtons");
        //MayaScriptString = szName;
        //MayaStatus = MGlobal::executeCommand(MayaScriptString,MayaCommandResult,true,true);
    }
    
    // Just testing out callbacks....
    //    MCallbackId id = MSceneMessage::addCallback ( MSceneMessage::kBeforeExport, 
    //                                                  fnCallBeforeExport, NULL, &status );

    return status;
}
//---------------------------------------------------------------------------
MStatus uninitializePlugin (MObject obj)
{
    MStatus         status;
    MFnPlugin       plugin (obj);

    status = plugin.deregisterFileTranslator ("Nif");
    if (!status)
        status.perror ("deregisterFileTranslator");
    
    return status;
}
//---------------------------------------------------------------------------
