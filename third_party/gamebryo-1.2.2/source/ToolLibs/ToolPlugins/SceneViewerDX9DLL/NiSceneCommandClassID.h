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

#ifndef NISCENECOMMANDCLASSID_J
#define NISCENECOMMANDCLASSID_H

#include <NiTArray.h>

class NiSceneCommand;
class NiSceneCommandInfo;

typedef unsigned int NiCommandID;
typedef NiSceneCommand *(CommandCreationFunction) (NiSceneCommandInfo*); 

class NiSceneCommandRegistry
{ 
public:
    enum NiSceneCommandApplyType
    {
        APPLY_ANY,
        APPLY_ORBIT_CAM,
        APPLY_ROTATE_CAM,
        APPLY_TYPE_COUNT
    };

    /*enum ClassID 
    {
        NO_COMMAND,             //0
        CAMERA_TRANSLATE,       //1
        CAMERA_ROTATE,          //2  
        CAMERA_SWITCH,          //3
        CAMERA_RESET,           //4
        CAMERA_TUMBLE,          //5
        WIREFRAME_TOGGLE,       //6
        ANIMATION_FREEZE_TOGGLE,//7
        SCALE_TIME,             //8
        SCALE_DELTA_FACTOR,     //9
        FRAME_RATE_TOGGLE,      //10
        TEXTURE_STATS_TOGGLE,   //11
        GEOMETRY_STATS_TOGGLE,  //12
        ALL_STATS_TOGGLE,       //13
        SCREEN_CONSOLE_TOGGLE,  //14
        OVERDRAW_TOGGLE,        //15
        CAMERA_ADJUST_FRUSTUM,  //16
        NUM_CLASS_IDS           
    };*/

    static NiCommandID RegisterCommand(char* pcCommandName, 
        CommandCreationFunction pfnFunc);

    static NiSceneCommand* CreateCommand(NiCommandID kId);
    static char* GetCommandName(NiCommandID kId);
    static NiCommandID GetCommandID(char* pcName);

protected:
    static NiTArray<char*> ms_acCommandIDStrings;
    static NiTArray<CommandCreationFunction> ms_afnCreateFunctions;

/*    {
        "NONE",
        "CAMERA_TRANSLATE",
        "CAMERA_ROTATE",
        "CAMERA_SWITCH",
        "CAMERA_RESET",
        "CAMERA_TUMBLE",
        "WIREFRAME",
        "ANIMATION_FREEZE",
        "SCALE_TIME",
        "SCALE_DELTA_FACTOR",
        "FRAMERATE", 
        "TEXTURE_STATS", 
        "GEOMETRY_STATS",
        "ALL_STATS",     
        "SCREEN_CONSOLE",
        "OVERDRAW",
        "ADJUST_FRUSTUM"
    };*/
}
#endif