# Microsoft Developer Studio Project File - Name="SceneViewer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=SceneViewer - Win32 Release DX8
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "SceneViewer.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "SceneViewer.mak" CFG="SceneViewer - Win32 Release DX8"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "SceneViewer - Win32 Release DX8" (based on "Win32 (x86) Application")
!MESSAGE "SceneViewer - Win32 Debug DX8" (based on "Win32 (x86) Application")
!MESSAGE "SceneViewer - Win32 Release DX9" (based on "Win32 (x86) Application")
!MESSAGE "SceneViewer - Win32 Debug DX9" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SceneViewer - Win32 Release DX8"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDX8"
# PROP BASE Intermediate_Dir "ReleaseDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDX8"
# PROP Intermediate_Dir "ReleaseDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_DX8" /D "NIOLDPARTICLE_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiShaderToolkit12VC60.lib NiOldParticle12VC60.lib NiParticle12VC60.lib NiDX8Renderer12VC60.lib NiCollision12VC60.lib NiPortal12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiOptimization12VC60.lib /nologo /subsystem:windows /machine:I386 /out:"..\..\Application\VC6\SceneViewer_DX8.exe" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"

!ELSEIF  "$(CFG)" == "SceneViewer - Win32 Debug DX8"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDX8"
# PROP BASE Intermediate_Dir "DebugDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDX8"
# PROP Intermediate_Dir "DebugDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_DX8" /D "NIOLDPARTICLE_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiShaderToolkit12VC60D.lib NiOldParticle12VC60D.lib NiParticle12VC60D.lib NiDX8Renderer12VC60D.lib NiCollision12VC60D.lib NiPortal12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiOptimization12VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /out:"..\..\Application\VC6\SceneViewerD_DX8.exe" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ELSEIF  "$(CFG)" == "SceneViewer - Win32 Release DX9"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDX9"
# PROP BASE Intermediate_Dir "ReleaseDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDX9"
# PROP Intermediate_Dir "ReleaseDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I "..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_DX9" /D "NIOLDPARTICLE_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiDX8Renderer.lib NiHavok.lib NiCollision.lib NiPortal.lib NiMain.lib NiAnimation.lib NiSystem.lib NiOptimization.lib /nologo /subsystem:windows /machine:I386 /out:"Application/SceneViewer.exe" /libpath:"..\..\sdk\Win32\ReleaseLib"
# ADD LINK32 NiShaderToolkit12VC60.lib NiOldParticle12VC60.lib NiParticle12VC60.lib NiDX9Renderer12VC60.lib NiCollision12VC60.lib NiPortal12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiOptimization12VC60.lib /nologo /subsystem:windows /machine:I386 /out:"..\..\Application\VC6\SceneViewer_DX9.exe" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"

!ELSEIF  "$(CFG)" == "SceneViewer - Win32 Debug DX9"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDX9"
# PROP BASE Intermediate_Dir "DebugDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDX9"
# PROP Intermediate_Dir "DebugDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I "..\..\sdk\Win32" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NIOLDPARTICLE_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIPORTAL_IMPORT" /D "NICOLLISION_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiDX8Renderer.lib NiHavok.lib NiCollision.lib NiPortal.lib NiMain.lib NiAnimation.lib NiSystem.lib NiOptimization.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Application/SceneViewer_Debug.exe" /pdbtype:sept /libpath:"..\..\sdk\Win32\DebugLib"
# ADD LINK32 NiShaderToolkit12VC60D.lib NiOldParticle12VC60D.lib NiParticle12VC60D.lib NiDX9Renderer12VC60D.lib NiCollision12VC60D.lib NiPortal12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiOptimization12VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /out:"..\..\Application\VC6\SceneViewerD_DX9.exe" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ENDIF 

# Begin Target

# Name "SceneViewer - Win32 Release DX8"
# Name "SceneViewer - Win32 Debug DX8"
# Name "SceneViewer - Win32 Release DX9"
# Name "SceneViewer - Win32 Debug DX9"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "Commands - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifRenderViewCameraNextCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraPreviousCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraResetCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewLODAdjustCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewOverdrawIndicatorCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewResetFrustumCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewWireframeCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewZoomExtentsCommand.cpp
# End Source File
# End Group
# Begin Group "io - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiDevice.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifKeyboardShortcuts.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboard.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouse.cpp
# End Source File
# End Group
# Begin Group "Dialogs - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\CameraInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ChildrenDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ChooseKFMDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\CollisionDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ColorStatic.cpp
# End Source File
# Begin Source File

SOURCE=..\..\DiscardOpenFilesDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\DynamicEffectDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ExtraDataDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\KeystrokeBindingsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ListOptionsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\LocalTransformsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObjectPropertiesDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoundDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationOptionsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionOptionsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDataAttributesInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolatorKeysDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLightDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialPropertyDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiNodeEffectsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectBasicInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNETTimeControllersDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlesDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingPropertyDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerInterpolatorDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorPropertyDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\PreferencesDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ProgressBarDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\RemoveFileDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ScreenPolysDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ScreenTextureDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SelectiveUpdateDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ViewerStringsDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\WorldTransformsDlg.cpp
# End Source File
# End Group
# Begin Group "Views - Source"

# PROP Default_Filter ""
# Begin Group "RenderView - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifRenderView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewBufferedUIState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraRotateState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraTranslationState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraTumbleState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraZoomState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCollisionLabTranslationState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewKFMState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewSelectionState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewUIManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NifAnimationControls.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationControlView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionControls.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionControlView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifListView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifStatisticsView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifTreeView.cpp
# End Source File
# End Group
# Begin Group "Property Windows - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAVObjectPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffectPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindow.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindowFactory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindowManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDataPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpControllerPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolatorPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLightPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialPropertyPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiNodePropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNETPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystemPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingPropertyPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerPropertyWindowCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorPropPropertyWindowCreator.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionLabInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifCameraList.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifDoc.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifGlobals.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifStatisticsManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifTimeManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NifUserPreferences.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Group "Commands - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifRenderViewCameraNextCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraPreviousCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraResetCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewLODAdjustCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewOverdrawIndicatorCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewResetFrustumCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewWireframeCommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewZoomExtentsCommand.h
# End Source File
# End Group
# Begin Group "io - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiDevice.h
# End Source File
# Begin Source File

SOURCE=..\..\NifKeyboardShortcuts.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneKeyboard.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneMouse.h
# End Source File
# End Group
# Begin Group "Dialogs - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\CameraInfoDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ChildrenDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ChooseKFMDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\CollisionDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ColorStatic.h
# End Source File
# Begin Source File

SOURCE=..\..\DiscardOpenFilesDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\DynamicEffectDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ExtraDataDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\KeystrokeBindingsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ListOptionsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\LocalTransformsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObjectPropertiesDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoundDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationOptionsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionOptionsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDataAttributesInfoDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolatorKeysDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLightDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialPropertyDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNodeEffectsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectBasicInfoDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNETTimeControllersDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlesDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingPropertyDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerInterpolatorDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorPropertyDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\PreferencesDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ProgressBarDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\RemoveFileDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ScreenPolysDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ScreenTextureDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\SelectiveUpdateDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\ViewerStringsDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\WorldTransformsDlg.h
# End Source File
# End Group
# Begin Group "Views - Headers"

# PROP Default_Filter ""
# Begin Group "RenderView - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NifRenderView.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewBufferedUIState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraRotateState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraTranslationState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraTumbleState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCameraZoomState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCollisionLabTranslationState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewCommands.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewKFMState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewSelectionState.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewUICommand.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewUIManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NifRenderViewUIState.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NifAnimationControls.h
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationControlView.h
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionControls.h
# End Source File
# Begin Source File

SOURCE=..\..\NifCollisionControlView.h
# End Source File
# Begin Source File

SOURCE=..\..\NifListView.h
# End Source File
# Begin Source File

SOURCE=..\..\NifStatisticsView.h
# End Source File
# Begin Source File

SOURCE=..\..\NifTreeView.h
# End Source File
# End Group
# Begin Group "Property Windows - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAVObjectPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCameraPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffectPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindow.h
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindowFactory.h
# End Source File
# Begin Source File

SOURCE=..\..\NifPropertyWindowManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryDataPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpControllerPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolatorPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLightPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialPropertyPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNodePropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNETPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystemPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingPropertyPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeControllerPropertyWindowCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorPropPropertyWindowCreator.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MainFrm.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionLabInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NifAnimationInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NifCameraList.h
# End Source File
# Begin Source File

SOURCE=..\..\NifDoc.h
# End Source File
# Begin Source File

SOURCE=..\..\NifGlobals.h
# End Source File
# Begin Source File

SOURCE=..\..\NifStatisticsManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NifTimeManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NifUserPreferences.h
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewer.h
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\res\anim_loopd.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\anim_loopu.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\anim_options.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\animbar.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\camera_n.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\first_fr.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\KFMBar.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\lastframe.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\nextframe.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\NifDoc.ico
# End Source File
# Begin Source File

SOURCE=..\..\res\pause.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\play.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\prevframe.bmp
# End Source File
# Begin Source File

SOURCE=..\..\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\res\SceneViewer.ico
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewer.rc
# End Source File
# Begin Source File

SOURCE=..\..\res\SceneViewer.rc2
# End Source File
# Begin Source File

SOURCE=..\..\res\stop.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\Toolbar.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\toolbar1.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\treeimag.bmp
# End Source File
# Begin Source File

SOURCE=..\..\res\ViewsBar.bmp
# End Source File
# End Group
# Begin Group "Utility Classes"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\EventMap.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\..\EventMap.h
# End Source File
# Begin Source File

SOURCE=..\..\EventMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\FileDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\FileDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\RollupCtrl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\RollupCtrl.h
# End Source File
# Begin Source File

SOURCE=..\..\scbarcf.cpp
# End Source File
# Begin Source File

SOURCE=..\..\scbarcf.h
# End Source File
# Begin Source File

SOURCE=..\..\scbarg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\scbarg.h
# End Source File
# Begin Source File

SOURCE=..\..\sizecbar.cpp
# End Source File
# Begin Source File

SOURCE=..\..\sizecbar.h
# End Source File
# Begin Source File

SOURCE=..\..\ViewBar.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ViewBar.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiCollisionLabInfo.inl
# End Source File
# Begin Source File

SOURCE=..\..\NifTimeManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NifUserPreferences.inl
# End Source File
# Begin Source File

SOURCE=..\..\SceneViewer.inl
# End Source File
# End Group
# End Target
# End Project
