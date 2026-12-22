# Microsoft Developer Studio Project File - Name="SceneViewerDX9DLL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=SceneViewerDX9DLL - Win32 Release DLL
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "SceneViewerDX9DLL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "SceneViewerDX9DLL.mak" CFG="SceneViewerDX9DLL - Win32 Release DLL"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "SceneViewerDX9DLL - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "SceneViewerDX9DLL - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SceneViewerDX9DLL - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPLUGINDLL_EXPORT" /D "NISHADERTOOLKIT_IMPORT" /D "NIMAIN_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "_DX9" /D "NIDX9RENDERER_IMPORT" /D "NISYSTEM_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /YX"StdAfx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 NiCollision12VC60.lib NiPortal12VC60.lib NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib NiShaderToolkit12VC60.lib NiAnimation12VC60.lib NiDX9Renderer12VC60.lib NiMain12VC60.lib comctl32.lib NiSystem12VC60.lib NiParticle12VC60.lib NiOldParticle12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\SceneViewerDX9.dll" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy ..\..\Data\*.* ..\..\..\..\..\sdk\Win32\ToolPlugins\Data
# End Special Build Tool

!ELSEIF  "$(CFG)" == "SceneViewerDX9DLL - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPLUGINDLL_EXPORT" /D "NISHADERTOOLKIT_IMPORT" /D "NIMAIN_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NIDX9RENDERER_IMPORT" /D "NISYSTEM_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /YX"StdAfx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiCollision12VC60D.lib NiPortal12VC60D.lib NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib NiShaderToolkit12VC60D.lib NiAnimation12VC60D.lib NiDX9Renderer12VC60D.lib NiMain12VC60D.lib comctl32.lib NiSystem12VC60D.lib NiParticle12VC60D.lib NiOldParticle12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\SceneViewerDX9.dld" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy ..\..\Data\*.* ..\..\..\..\..\sdk\Win32\ToolPlugins\Data
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "SceneViewerDX9DLL - Win32 Release DLL"
# Name "SceneViewerDX9DLL - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "Commands - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAllStatsCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationFreezeCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationLoopCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraAdjustFrustumCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraCutToCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraPointTranslate.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraResetCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraRotateCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraSwitchCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraTranslateCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraTumbleCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraZoomExtentsCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFrameRateCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryStatsCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOverdrawIndicatorCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScaleDeviceDeltaCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScaleTimeCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandFactory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandList.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandRegistry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiWireframeCommand.cpp
# End Source File
# End Group
# Begin Group "IO - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiDevice.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGamePad.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGamePadCommandInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboard.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboardCommandInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouse.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouseCommandInfo.cpp
# End Source File
# End Group
# Begin Group "Confg UI Map - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiConfigurableUIConstants.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMap.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMapLoader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMapWriter.cpp
# End Source File
# End Group
# Begin Group "Camera - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiOrbitCamera.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiViewerCamera.cpp
# End Source File
# End Group
# Begin Group "Dialogs - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifColorDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTreeCtrl.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiScene.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneEventHandler.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerConfigDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerDX9Plugin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerWindow.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsoleCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSVDX9Select.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureStatsCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiWin32SceneViewerWindow.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiWin32Viewer_Interface.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewerDll.cpp
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.cpp
# ADD CPP /Yc"StdAfx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;"
# Begin Group "Commands - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAllStatsCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationFreezeCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationLoopCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraAdjustFrustumCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraCutToCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraPointTranslate.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraResetCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraRotateCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraSwitchCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraTranslateCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraTumbleCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraZoomExtentsCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFrameRateCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryStatsCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOverdrawIndicatorCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScaleDeviceDeltaCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScaleTimeCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneChangeInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandClasses.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandClassID.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandFactory.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandList.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneCommandRegistry.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsoleCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureStatsCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NiWireframeCommand.h
# End Source File
# End Group
# Begin Group "IO - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiDevice.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGamePad.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGamePadCommandInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboard.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboardCommandInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouse.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouseCommandInfo.h
# End Source File
# End Group
# Begin Group "Config UI Map - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiConfigurableUIConstants.h
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMapLoader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiConfigurableUIMapWriter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUIMap.h
# End Source File
# End Group
# Begin Group "Camera - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiOrbitCamera.h
# End Source File
# Begin Source File

SOURCE=..\..\NiViewerCamera.h
# End Source File
# End Group
# Begin Group "Dialogs - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifColorDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTreeCtrl.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiScene.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneEventHandler.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewer.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerConfigDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerDX9Plugin.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerWindow.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSVDX9Select.h
# End Source File
# Begin Source File

SOURCE=..\..\NiWin32SceneViewerWindow.h
# End Source File
# Begin Source File

SOURCE=..\..\NiWin32Viewer_Interface.h
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewer.h
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewerDll.h
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\Data\attribute.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\attritem.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\camera.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\geometry.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\geometrydata.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\light.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Data\node.bmp
# End Source File
# Begin Source File

SOURCE=..\..\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewerWrapper.rc
# End Source File
# Begin Source File

SOURCE=..\..\Data\world.bmp
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiSceneGamePad.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneViewerWindow.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiUIMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiWin32SceneViewerWindow.inl
# End Source File
# End Group
# End Target
# End Project
