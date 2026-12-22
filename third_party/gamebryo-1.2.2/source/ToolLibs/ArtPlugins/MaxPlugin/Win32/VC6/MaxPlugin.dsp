# Microsoft Developer Studio Project File - Name="MaxPlugin" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=MaxPlugin - Win32 Release DLL Max51 CS4
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MaxPlugin.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MaxPlugin.mak" CFG="MaxPlugin - Win32 Release DLL Max51 CS4"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MaxPlugin - Win32 Release DLL Max51 CS4" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "MaxPlugin - Win32 Debug DLL Max51 CS4" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MaxPlugin - Win32 Release DLL Max51 CS4"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Release_Max51_CS4"
# PROP BASE Intermediate_Dir "Release_Max51_CS4"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Release_Max51_CS4"
# PROP Intermediate_Dir "Release_Max51_CS4"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /Ob2 /I "$(MAXINSTALLPATH51CS4)\maxsdk\include\MaxScrpt" /I "$(MAXINSTALLPATH51CS4)\maxsdk\include" /I "$(MAXINSTALLPATH51CS4)\cstudio\sdk" /I ".\\" /I "..\Tools\NiScene" /I "..\Tools\SceneViewer" /I "..\Tools\SceneViewer\Win32" /I "..\Tools\SceneViewerWrapper" /I "..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "QUICKSAVE" /D "MI_EXPORT" /Yu"MaxImmerse.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /Ob2 /I "$(MAXINSTALLPATH51CS4)\maxsdk\include\MaxScrpt" /I "$(MAXINSTALLPATH51CS4)\maxsdk\include" /I "$(MAXINSTALLPATH51CS4)\cstudio\sdk" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ToolPlugins\SceneViewerDLL" /D "NIKEYFRAMEEXTRACTOR_IMPORT" /D "NDEBUG" /D "NISTRIPIFY_IMPORT" /D "SCENEVIEWER_IMPORT" /D "NIDEVIMAGEQUANTIZER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "QUICKSAVE" /D "MI_EXPORT" /D "NIMAIN_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISYSTEM_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"MaxImmerse.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /i "..\Tools\SceneViewerWrapper" /i "..\..\sdk\Win32"
# ADD RSC /l 0x409 /i "..\Tools\SceneViewerWrapper" /i "..\..\sdk\Win32"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPNGReader.lib ZLib.lib LibPNG.lib NiHavok.lib NiStripify.lib maxutil.lib maxscrpt.lib gup.lib paramblk2.lib Glu32.lib OpenGL32.lib NiOglRenderer.lib NiPortal.lib NiCollision.lib NiScene.lib SceneViewer.lib SceneViewerWrapper.lib NiKeyframeExtractor.lib NiOptimization.lib NiSystem.lib NiAnimation.lib NiMain.lib winmm.lib bmm.lib core.lib geom.lib mesh.lib particle.lib util.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib /nologo /subsystem:windows /dll /incremental:no /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"LIBCD.lib" /out:"Release_Max42/GamebryoMaxPlugin.dlu" /pdbtype:sept /libpath:"..\Tools\SceneViewer\Win32\ReleaseDLL" /libpath:"$(MAXINSTALLPATH51CS4)\maxsdk\lib" /libpath:"..\Tools\SceneViewerWrapper\ReleaseDLL" /libpath:"..\Tools\NiScene\ReleaseDLL" /libpath:"..\..\sdk\Win32\ReleaseDLL" /libpath:"..\..\Tools\ThirdParty\LibPNG\NiProject\Win32\ReleaseDLL" /libpath:"..\..\Tools\ThirdParty\ZLib\NiProject\Win32\ReleaseDLL"
# SUBTRACT BASE LINK32 /pdb:none
# ADD LINK32 NiShaderToolkit12VC60.lib NiPNGReader.lib NiDevImageQuantizer12VC60.lib ZLib.lib LibPNG.lib maxscrpt.lib paramblk2.lib poly.lib MNMath.lib Glu32.lib winmm.lib particle.lib util.lib kernel32.lib winspool.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiStandardSharedData12VC60.lib NiPluginToolkit12VC60.lib NiAnimation12VC60.lib NiMain12VC60.lib NiOldParticle12VC60.lib NiParticle12VC60.lib NiSystem12VC60.lib NiCollision12VC60.lib NiPortal12VC60.lib NiOptimization12VC60.lib NiStripify12VC60.lib core.lib geom.lib maxutil.lib mesh.lib bmm.lib gup.lib user32.lib comctl32.lib gdi32.lib comdlg32.lib OpenGL32.lib /nologo /subsystem:windows /dll /incremental:no /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"LIBCD.lib" /def:"..\..\MiDll.def" /out:"Release_Max51_CS4/GamebryoMaxPlugin.dlu" /pdbtype:sept /libpath:"$(MAXINSTALLPATH51CS4)\maxsdk\lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"..\..\..\..\..\ThirdPartyCode\LibPNG\NiProject\Win32\VC6\ReleaseLib" /libpath:"..\..\..\..\..\ThirdPartyCode\ZLib\NiProject\Win32\VC6\ReleaseLib"
# SUBTRACT LINK32 /pdb:none
# Begin Custom Build
TargetPath=.\Release_Max51_CS4\GamebryoMaxPlugin.dlu
TargetName=GamebryoMaxPlugin
InputPath=.\Release_Max51_CS4\GamebryoMaxPlugin.dlu
SOURCE="$(InputPath)"

"$(MAXINSTALLPATH51CS4)\plugins\$(TargetName).dlu" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy "$(TargetPath)" "$(MAXINSTALLPATH51CS4)\plugins\$(TargetName).dlu"

# End Custom Build
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=if not exist "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse" mkdir "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse"	copy "..\..\Data\*.*" "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse"	copy "..\..\IRadiosityMesh\*.gup" "$(MAXINSTALLPATH51CS4)\plugins"	if not exist "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts" mkdir "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts"	copy "..\..\Scripts\*.*" "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts"	if not exist "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo" mkdir "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo"	copy "..\..\MaxScripts-Helper\*.*" "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo"	copy "..\..\MaxScripts-Startup\*.*" "$(MAXINSTALLPATH51CS4)\scripts\startup"	copy "..\..\MaxScripts-MacroScript Src\*.*" "$(MAXINSTALLPATH51CS4)\ui\macroscripts"	copy "..\..\MaxScripts-MacroScript Images\*.*" "$(MAXINSTALLPATH51CS4)\ui\Icons"	copy "..\..\Toolbar Definition\*.*" "$(MAXINSTALLPATH51CS4)\UI"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "MaxPlugin - Win32 Debug DLL Max51 CS4"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug_Max51_CS4"
# PROP BASE Intermediate_Dir "Debug_Max51_CS4"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug_Max51_CS4"
# PROP Intermediate_Dir "Debug_Max51_CS4"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /Zi /Od /I "$(MAXINSTALLPATH51CS4)\maxsdk\include\MaxScrpt" /I "$(MAXINSTALLPATH51CS4)\maxsdk\include" /I "$(MAXINSTALLPATH51CS4)\cstudio\sdk" /I ".\\" /I "..\Tools\NiScene" /I "..\Tools\SceneViewer\\" /I "..\Tools\SceneViewer\Win32" /I "..\Tools\SceneViewerWrapper" /I "..\..\sdk\Win32" /D "_DEBUG" /D "MI_EXPORT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "QUICKSAVE" /Yu"MaxImmerse.h" /Zl /FD /c
# ADD CPP /nologo /G5 /MDd /W3 /GX /Zi /Od /I "$(MAXINSTALLPATH51CS4)\maxsdk\include\MaxScrpt" /I "$(MAXINSTALLPATH51CS4)\maxsdk\include" /I "$(MAXINSTALLPATH51CS4)\cstudio\sdk" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ToolPlugins\SceneViewerDLL" /D "_DEBUG" /D "NIDEVIMAGEQUANTIZER_IMPORT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "QUICKSAVE" /D "MI_EXPORT" /D "NIMAIN_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISYSTEM_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /Yu"MaxImmerse.h" /Zl /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /i "..\Tools\SceneViewerWrapper" /i "..\..\sdk\Win32" /d "_DEBUG"
# ADD RSC /l 0x409 /i "..\Tools\SceneViewerWrapper" /i "..\..\sdk\Win32" /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPNGReader.lib ZLib.lib LibPNG.lib NiHavok.lib NiStripify.lib maxutil.lib maxscrpt.lib gup.lib paramblk2.lib Glu32.lib OpenGL32.lib NiOglRenderer.lib NiPortal.lib NiCollision.lib NiScene.lib SceneViewer.lib SceneViewerWrapper.lib NiKeyframeExtractor.lib NiOptimization.lib NiSystem.lib NiAnimation.lib NiMain.lib winmm.lib bmm.lib core.lib geom.lib mesh.lib particle.lib util.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib /nologo /subsystem:windows /dll /debug /machine:I386 /nodefaultlib:"LIBCD.lib" /out:"Debug_Max42/GamebryoMaxPlugin.dlu" /pdbtype:sept /libpath:"..\Tools\SceneViewer\Win32\DebugDLL" /libpath:"$(MAXINSTALLPATH51CS4)\maxsdk\lib" /libpath:"..\Tools\SceneViewerWrapper\DebugDLL" /libpath:"..\Tools\NiScene\DebugDLL" /libpath:"..\..\sdk\Win32\DebugDLL" /libpath:"..\..\Tools\ThirdParty\LibPNG\NiProject\Win32\DebugDLL" /libpath:"..\..\Tools\ThirdParty\ZLib\NiProject\Win32\DebugDLL" /libpath:""c:\program /libpath:""c:\program
# SUBTRACT BASE LINK32 /pdb:none
# ADD LINK32 NiShaderToolkit12VC60D.lib NiPNGReader.lib NiDevImageQuantizer12VC60D.lib poly.lib MNMath.lib ZLib.lib LibPNG.lib maxscrpt.lib paramblk2.lib Glu32.lib winmm.lib particle.lib util.lib kernel32.lib winspool.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiStandardSharedData12VC60D.lib NiPluginToolkit12VC60D.lib NiAnimation12VC60D.lib NiMain12VC60D.lib NiOldParticle12VC60D.lib NiParticle12VC60D.lib NiSystem12VC60D.lib NiCollision12VC60D.lib NiPortal12VC60D.lib NiOptimization12VC60D.lib NiStripify12VC60D.lib core.lib geom.lib maxutil.lib mesh.lib bmm.lib gup.lib user32.lib comctl32.lib gdi32.lib comdlg32.lib OpenGL32.lib /nologo /subsystem:windows /dll /debug /machine:I386 /nodefaultlib:"LIBCD.lib" /def:"..\..\MiDll.def" /out:"Debug_Max51_CS4/GamebryoMaxPlugin.dlu" /pdbtype:sept /libpath:"$(MAXINSTALLPATH51CS4)\maxsdk\lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"..\..\..\..\..\ThirdPartyCode\LibPNG\NiProject\Win32\VC6\DebugLib" /libpath:"..\..\..\..\..\ThirdPartyCode\ZLib\NiProject\Win32\VC6\DebugLib" /libpath:""c:\program /libpath:""c:\program
# SUBTRACT LINK32 /pdb:none
# Begin Custom Build
TargetPath=.\Debug_Max51_CS4\GamebryoMaxPlugin.dlu
TargetName=GamebryoMaxPlugin
InputPath=.\Debug_Max51_CS4\GamebryoMaxPlugin.dlu
SOURCE="$(InputPath)"

"$(MAXINSTALLPATH51CS4)\plugins\$(TargetName).dlu" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy "$(TargetPath)" "$(MAXINSTALLPATH51CS4)\plugins\$(TargetName).dlu"

# End Custom Build
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=if not exist "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse" mkdir "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse"	copy "..\..\Data\*.*" "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse"	copy "..\..\IRadiosityMesh\*.gup" "$(MAXINSTALLPATH51CS4)\plugins"	if not exist "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts" mkdir "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts"	copy "..\..\Scripts\*.*" "$(MAXINSTALLPATH51CS4)\plugins\MaxImmerse\Scripts"	if not exist "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo" mkdir "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo"	copy "..\..\MaxScripts-Helper\*.*" "$(MAXINSTALLPATH51CS4)\scripts\Gamebryo"	copy "..\..\MaxScripts-Startup\*.*" "$(MAXINSTALLPATH51CS4)\scripts\startup"	copy "..\..\MaxScripts-MacroScript Src\*.*" "$(MAXINSTALLPATH51CS4)\ui\macroscripts"	copy "..\..\MaxScripts-MacroScript Images\*.*" "$(MAXINSTALLPATH51CS4)\ui\Icons"	copy "..\..\Toolbar Definition\*.*" "$(MAXINSTALLPATH51CS4)\UI"
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "MaxPlugin - Win32 Release DLL Max51 CS4"
# Name "MaxPlugin - Win32 Debug DLL Max51 CS4"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;hpj;bat;for;f90"
# Begin Group "NiMAXShader - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiMAXShader.cpp
# ADD CPP /D "NIDEVIMAGECONVERTER_IMPORT" /D "NIPNGREADER_IMPORT"
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderCustAttrib.cpp
# ADD CPP /D "NIDEVIMAGECONVERTER_IMPORT" /D "NIPNGREADER_IMPORT"
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderDialog.cpp
# ADD CPP /D "NIDEVIMAGECONVERTER_IMPORT" /D "NIPNGREADER_IMPORT"
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderEval.cpp
# ADD CPP /D "NIDEVIMAGECONVERTER_IMPORT" /D "NIPNGREADER_IMPORT"
# End Source File
# End Group
# Begin Group "Converter - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiMAXAnimationConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXCameraConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXCustAttribConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXDynamicEffectConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXGeomConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXHierConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXLightConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXLODConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMaterialConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMeshConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMorphConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPSysConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXTextureConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXUV.cpp
# End Source File
# End Group
# Begin Group "Viewer - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiViewerPlugin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiViewerUI.cpp
# End Source File
# End Group
# Begin Group "DialogUI - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiDlgProcAbout.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcInteraction.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcRegister.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcRender.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiViewerLoaderDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiErrorPromptDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXExportSettingsDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPerTextureDialog.cpp
# End Source File
# End Group
# Begin Group "Utility - Source"

# PROP Default_Filter ""
# Begin Group "NiNBTCalculation"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiNBTGeneration\NiNBTCalculation.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\..\NiNBTGeneration\ATi\NmFileIO.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MaxImmerse422Conversion.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiUtils.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXExporter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXOptions.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXOptionsMaxScript.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXScriptUtils.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiUtils.cpp
# End Source File
# End Group
# Begin Group "Deprecated - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiViewportConfigurableUIMap.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiViewportPlugin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiViewportTimeListener.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiViewWindow.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXOldPSysConverter.cpp
# End Source File
# End Group
# Begin Group "NiMAXPlatformMaterial - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiMAXPlatformMaterial.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MaxImmerse.cpp
# ADD CPP /Yc"MaxImmerse.h"
# End Source File
# Begin Source File

SOURCE=..\..\MiDll.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MiExportPlugin.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;fi;fd"
# Begin Group "NiMAXShader - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiMAXShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderClassDesc.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderDialog.h
# End Source File
# End Group
# Begin Group "Converter - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\KTXikslaveclipobject.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAX30ExtraTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAX31ExtraTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMax40ExtraTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAX50ExtraTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAX60ExtraTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXAnimationConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXCameraConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXCustAttribConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXDynamicEffectConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXGeomConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXHierConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXLightConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXLODConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMaterialConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMeshConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMorphConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPSysConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXTextureConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXUV.h
# End Source File
# End Group
# Begin Group "Viewer - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiViewerPlugin.h
# End Source File
# End Group
# Begin Group "Dialog UI - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiDlgProcAbout.h
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcInteraction.h
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcRegister.h
# End Source File
# Begin Source File

SOURCE=..\..\MiDlgProcRender.h
# End Source File
# Begin Source File

SOURCE=..\..\MiViewerLoaderDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiErrorPromptDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXExportSettingsDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPerTextureDialog.h
# End Source File
# End Group
# Begin Group "Utility - Headers"

# PROP Default_Filter ""
# Begin Group "NiNBTCalculation - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiNBTGeneration\NiNBTCalculation.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNBTGeneration\ATi\NmFileIO.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MaxImmerse422Conversion.h
# End Source File
# Begin Source File

SOURCE=..\..\MiLibTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\MiUtils.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAX.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXExporter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXOptions.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXScriptUtils.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGraphOptimizationDefines.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStripifyDLLDefines.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTHash.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUtils.h
# End Source File
# End Group
# Begin Group "Deprecated - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MiViewportConfigurableUIMap.h
# End Source File
# Begin Source File

SOURCE=..\..\MiViewportPlugin.h
# End Source File
# Begin Source File

SOURCE=..\..\MiViewportTimeListener.h
# End Source File
# Begin Source File

SOURCE=..\..\MiViewWindow.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXOldPSysConverter.h
# End Source File
# End Group
# Begin Group "NiMAXPlatformMaterial - Header"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiMAXPlatformMaterial.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPlatformMaterialClassDesc.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\MaxImmerse.h
# End Source File
# Begin Source File

SOURCE=..\..\MiExportPlugin.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter ""
# Begin Group "User Interface Maps"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Data\InputMap.uim
# End Source File
# Begin Source File

SOURCE=..\..\Data\MAXShooter.uim
# End Source File
# End Group
# Begin Group "Art Assets"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Data\asciilarge.tga
# End Source File
# Begin Source File

SOURCE=..\..\Data\asciismall.tga
# End Source File
# Begin Source File

SOURCE=..\..\Data\asciitiny.tga
# End Source File
# Begin Source File

SOURCE=..\..\Data\ndl.tga
# End Source File
# Begin Source File

SOURCE=..\..\Data\update00.tga
# End Source File
# Begin Source File

SOURCE=..\..\Data\update01.tga
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=..\..\MiDll.def
# PROP Exclude_From_Build 1
# End Source File
# Begin Source File

SOURCE=..\..\MiResource.h
# End Source File
# Begin Source File

SOURCE=..\..\MiResource.rc
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiMAXAnimationConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXGeomConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXHierConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMaterialConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXMeshConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPlatformMaterial.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXPlatformMaterialClassDesc.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderClassDesc.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXShaderDialog.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXTextureConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMAXUV.inl
# End Source File
# End Group
# Begin Group "Plugin Scripts"

# PROP Default_Filter "script"
# Begin Source File

SOURCE="..\..\Scripts\Default DX Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default DX8 Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default DX9 Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default Export Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default KFMViewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default NGC Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default Process Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default PS2 Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default SceneImmerse Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Default Xbox Viewer Script.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Multiple KF Export with NIF.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Multiple KF Export without NIF.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Single KF Export with NIF.script"
# End Source File
# Begin Source File

SOURCE="..\..\Scripts\Single KF Export without NIF.script"
# End Source File
# End Group
# Begin Group "MAXScripts"

# PROP Default_Filter "ms"
# Begin Group "Startup"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoAnimationManager.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoBoneLODUtility.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoCollisionRename.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoLODUtility.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoParticleConversion.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoSwitchNodeUtility.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Startup\GamebryoUtilsv20.ms"
# End Source File
# End Group
# Begin Group "Helper"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\AnimationHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\BillboardHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\BoneLODHelper.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\CollisionRenaming.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\GamebryoTestingUtils.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\LODHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\MipMapCustAttribs.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\MultiNifExportCustAttribs.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\NIF Export.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\NiOptimizationHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\NiShaderHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\NiShaderPostOpenCallback.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\ParticleConversion.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\ParticleSystemCA.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\PrecacheGeometryCA.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\SwitchNodeHelpers.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\TextureExportCustAttribs.ms"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-Helper\ZBufferHelpers.ms"
# End Source File
# End Group
# Begin Group "MacroScripts"

# PROP Default_Filter ""
# Begin Group "Materials"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-GameCubeMaterials.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-PCMaterials.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-PS2Materials.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-TextureExportAdd.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-TextureExportAddAll.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-TextureExportRemoveAll.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-XBoxMaterials.mcr"
# End Source File
# End Group
# Begin Group "Viewers"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-AutoPreview.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-GameCubePreview.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-KFMPreview.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-PS2Preview.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-ScenePreview.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-XBoxPreview.mcr"
# End Source File
# End Group
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-AnimationHelpers.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-Billboard.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-BoneLOD.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-DoExportSettingsDialog.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-DoINIFileUserPropDialog.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-DoRootNodeUserPropDialog.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-Export.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-LODHelpers.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-MultiNifExportAdd.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-NiOptimization.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-PrecacheToggle.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-Quicksave.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-SwitchNodeHelpers.mcr"
# End Source File
# Begin Source File

SOURCE="..\..\MaxScripts-MacroScript Src\Gamebryo-Zbuffer.mcr"
# End Source File
# End Group
# End Group
# End Target
# End Project
