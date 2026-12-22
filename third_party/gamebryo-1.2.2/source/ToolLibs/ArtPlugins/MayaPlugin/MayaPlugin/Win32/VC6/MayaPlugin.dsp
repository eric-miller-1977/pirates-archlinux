# Microsoft Developer Studio Project File - Name="MayaPlugin" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=MayaPlugin - Win32 Debug50
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MayaPlugin.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MayaPlugin.mak" CFG="MayaPlugin - Win32 Debug50"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MayaPlugin - Win32 Debug50" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "MayaPlugin - Win32 Release50" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MayaPlugin - Win32 Debug50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL50"
# PROP BASE Intermediate_Dir "DebugDLL50"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL50"
# PROP Intermediate_Dir "DebugDLL50"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".\..\..\NiNBTGeneration" /I ".\..\..\NiNBTGeneration\ATI" /I "..\..\..\MDtAPI\Include" /I "..\..\..\..\..\sdk\Win32" /I "$(MAYAINSTALLPATH50)\Include" /I "..\..\..\..\Tools\NiScene" /I "..\..\..\..\Tools\SceneViewer" /I "..\..\..\..\Tools\SceneViewer\Win32" /I "..\..\..\..\Tools\SceneViewerWrapper" /D "_DEBUG" /D "MAYA50" /D "_DX8" /D "NISHADERINTERFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NICONTROLLEREXTRACTOR_IMPORT" /D "NO_TIMELOCK" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /FR /YX /FD /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".\..\..\NiNBTGeneration" /I ".\..\..\NiNBTGeneration\ATI" /I "..\..\..\MDtAPI\Include" /I "..\..\..\..\..\..\sdk\Win32\Include" /I "$(MAYAINSTALLPATH50)\Include" /D "DEBUG" /D "_DEBUG" /D "MAYA50" /D "NISHADERINTERFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NICONTROLLEREXTRACTOR_IMPORT" /D "NO_TIMELOCK" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "NIOLDPARTICLE_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /D "NIPARTICLE_IMPORT" /FR /Yu"MayaPluginPCH.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /i "..\..\..\..\Tools\SceneViewerWrapper" /i "..\..\..\..\..\sdk\Win32" /d "_DEBUG"
# ADD RSC /l 0x409 /i "..\..\..\..\Tools\SceneViewerWrapper" /i "..\..\..\..\..\sdk\Win32" /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib winmm.lib NiCollision12VC60D.lib NiPortal12VC60D.lib NiStripify12VC60D.lib NiControllerExtractor12VC60D.lib NiOptimization12VC60D.lib NiSystem12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib libMDtAPI_D45.lib Foundation.lib OpenMaya.lib OpenMayaAnim.lib Image.lib comctl32.lib /nologo /subsystem:windows /dll /profile /map /debug /machine:I386 /nodefaultlib:"LIBCMTD.lib" /out:"MyImmerse45.mll" /libpath:"..\..\..\MDtAPI\Lib\\" /libpath:"..\..\..\..\..\sdk\Win32\DebugDLL" /libpath:"..\..\..\sdk\Win32\DebugDLL" /libpath:"$(MAYAINSTALLPATH45)\Lib" /libpath:"..\..\..\..\Tools\NiScene\DebugDLL" /libpath:"..\..\..\..\Tool\DebugDLL" /libpath:"..\..\..\..\Tools\SceneViewerWrapper\DebugDLL" /libpath:"..\..\..\..\Tools\SceneViewer\Win32\DebugDLL" /export:initializePlugin /export:uninitializePlugin
# ADD LINK32 NiParticle12VC60D.lib libMDtAPI_D50.lib NiShaderToolkit12VC60D.lib NiDevImageQuantizer12VC60D.lib NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib NiCollision12VC60D.lib NiPortal12VC60D.lib NiStripify12VC60D.lib NiControllerExtractor12VC60D.lib NiOptimization12VC60D.lib NiSystem12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiOldParticle12VC60D.lib winmm.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib OpenMayaAnim.lib Image.lib comctl32.lib /nologo /subsystem:windows /dll /profile /map /debug /machine:I386 /nodefaultlib:"LIBCMTD.lib" /out:"MyImmerse50.mll" /libpath:"..\..\..\MDtAPI\Lib\\" /libpath:"..\..\..\..\..\..\sdk\Win32\lib\VC6\DebugDLL" /libpath:"$(MAYAINSTALLPATH50)\Lib" /export:initializePlugin /export:uninitializePlugin
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Cmds=copy                $(ProjDir)\..\..\MEL\*.mel                "$(MAYAINSTALLPATH50)\scripts\others"	copy                $(ProjDir)\..\..\Icons\*.bmp                "$(MAYAINSTALLPATH50)\Icons"	copy                $(ProjDir)\..\..\Icons\*.xpm                "$(MAYAINSTALLPATH50)\Icons"	copy                $(ProjDir)\MyImmerse50.mll                "$(MAYAINSTALLPATH50)\bin\plug-ins\"	if NOT EXIST "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts" mkdir "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts"	copy "$(ProjDir)\..\..\..\GamebryoScripts\*.*" "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "MayaPlugin - Win32 Release50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ReleaseDLL50"
# PROP BASE Intermediate_Dir "ReleaseDLL50"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseDLL50"
# PROP Intermediate_Dir "ReleaseDLL50"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".\..\..\NiNBTGeneration" /I ".\..\..\NiNBTGeneration\ATI" /I "..\..\..\MDtAPI\Include" /I "..\..\..\..\..\sdk\Win32" /I "$(MAYAINSTALLPATH45)\Include" /I "..\..\..\..\Tools\NiScene" /I "..\..\..\..\Tools\SceneViewer" /I "..\..\..\..\Tools\SceneViewer\Win32" /I "..\..\..\..\Tools\SceneViewerWrapper" /D "MAYA45" /D "_DX8" /D "NISHADERINTERFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NICONTROLLEREXTRACTOR_IMPORT" /D "NO_TIMELOCK" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /FR /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".\..\..\NiNBTGeneration" /I ".\..\..\NiNBTGeneration\ATI" /I "..\..\..\MDtAPI\Include" /I "..\..\..\..\..\..\sdk\Win32\Include" /I "$(MAYAINSTALLPATH50)\Include" /D "MAYA50" /D "NISHADERINTERFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NICONTROLLEREXTRACTOR_IMPORT" /D "NO_TIMELOCK" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "NIOLDPARTICLE_IMPORT" /D "NISHADERTOOLKIT_IMPORT" /D "NIPARTICLE_IMPORT" /FR /Yu"MayaPluginPCH.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /i "..\..\..\..\Tools\SceneViewerWrapper" /i "..\..\..\..\..\sdk\Win32" /d "_DEBUG"
# ADD RSC /l 0x409 /i "..\..\..\..\Tools\SceneViewerWrapper" /i "..\..\..\..\..\sdk\Win32" /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib winmm.lib NiCollision12VC60.lib NiPortal12VC60.lib NiStripify12VC60.lib NiDX8Renderer12VC60.lib NiControllerExtractor12VC60.lib NiOptimization12VC60.lib NiSystem12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib libMDtAPI_R50.lib Foundation.lib OpenMaya.lib OpenMayaAnim.lib Image.lib comctl32.lib /nologo /subsystem:windows /dll /machine:I386 /nodefaultlib:"LIBCMTD.lib" /out:"MyImmerse50.mll" /pdbtype:sept /libpath:"..\..\..\MDtAPI\Lib\\" /libpath:"..\..\..\..\..\sdk\Win32\NoTimelockDLL" /libpath:"..\..\..\..\..\sdk\Win32\ReleaseDLL" /libpath:"$(MAYAINSTALLPATH50)\Lib" /libpath:"..\..\..\..\Tools\NiScene\ReleaseDLL" /libpath:"..\..\..\..\Tool\ReleaseDLL" /libpath:"..\..\..\..\Tools\SceneViewerWrapper\ReleaseDLL" /libpath:"..\..\..\..\Tools\SceneViewer\Win32\ReleaseDLL" /export:initializePlugin /export:uninitializePlugin
# SUBTRACT BASE LINK32 /pdb:none /debug
# ADD LINK32 NiParticle12VC60.lib libMDtAPI_R50.lib NiShaderToolkit12VC60.lib NiDevImageQuantizer12VC60.lib NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib NiCollision12VC60.lib NiPortal12VC60.lib NiStripify12VC60.lib NiControllerExtractor12VC60.lib NiOptimization12VC60.lib NiSystem12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiOldParticle12VC60.lib winmm.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib OpenMayaAnim.lib Image.lib comctl32.lib /nologo /subsystem:windows /dll /machine:I386 /nodefaultlib:"LIBCMTD.lib" /out:"MyImmerse50.mll" /pdbtype:sept /libpath:"..\..\..\MDtAPI\Lib\\" /libpath:"..\..\..\..\..\..\sdk\Win32\lib\VC6\ReleaseDLL" /libpath:"$(MAYAINSTALLPATH50)\Lib" /export:initializePlugin /export:uninitializePlugin
# SUBTRACT LINK32 /pdb:none /debug
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Cmds=copy                $(ProjDir)\..\..\MEL\*.mel                "$(MAYAINSTALLPATH50)\scripts\others"	copy                $(ProjDir)\..\..\Icons\*.bmp                "$(MAYAINSTALLPATH50)\Icons"	copy                $(ProjDir)\..\..\Icons\*.xpm                "$(MAYAINSTALLPATH50)\Icons"	copy                $(ProjDir)\MyImmerse50.mll                "$(MAYAINSTALLPATH50)\bin\plug-ins\"	if NOT EXIST "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts" mkdir "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts"	copy "$(ProjDir)\..\..\..\GamebryoScripts\*.*" "$(MAYAINSTALLPATH50)\bin\plug-ins\Gamebryo Scripts"
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "MayaPlugin - Win32 Debug50"
# Name "MayaPlugin - Win32 Release50"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\Src\MayaPluginPCH.cpp
# ADD CPP /Yc"MayaPluginPCH.h"
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiCamera.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiDtExt.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiFloatData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiInitPlugin.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiLight.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiMaterial.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiMaterialManager.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyImmerse.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MyiOldParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiPlugin.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiPosData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiRotData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiScaleData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiSkinVertexData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTexture.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTextureEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTextureManager.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTriShape.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiUserData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiVisibleData.cpp
# End Source File
# Begin Source File

SOURCE=.\..\..\NiNBTGeneration\NiNBTCalculation.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\..\..\NiNBTGeneration\ATI\NmFileIO.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\Src\Maya_Plugin.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MayaNifStrings.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MayaPluginPCH.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiCamera.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiExport.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiFloatData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiLight.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiMaterial.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiMaterialManager.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyImmerse.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiNode.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiObject.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MyiOldParticleSystem.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiParticleSystem.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiPlugin.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiPosData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiRotData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiScaleData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiSkinVertexData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTexture.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTextureEffect.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTextureManager.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiTriShape.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiUserData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\src\MyiVisibleData.h
# End Source File
# Begin Source File

SOURCE=.\..\..\NiNBTGeneration\NiNBTCalculation.h
# End Source File
# Begin Source File

SOURCE=.\..\..\NiNBTGeneration\ATI\NmFileIO.h
# End Source File
# End Group
# Begin Group "MEL Scripts"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\MEL\MyImmerseAddABVAttributes.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseAddColorFilterToMayaMaterials.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseAddMilesAudioSourceAttributes.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseAddOptimizeKeepNodeAttribute.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseBoneLODDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCenterLODGroups.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCopyJointOrientToRotate.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateABVAxisAlignedBoundingBox.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateAnimationLoopingControls.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateAxisAlignedPortal.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateAxisAlignedPortalWalls.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateBillboardNode.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateCenteredLODGroup.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateCharacterAnimationCompressionDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateCubeMapTextures.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateDoubleSidedNode.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateDynamicTextureMap.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateEmitterWithAttributes.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateExportOptionsLocator.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateFltAnimationNode.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateGeometryAttributesDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateGeometryStabilityAttribute.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateLightWithAttributes.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateMorphTag.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateMorphTagDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateNiLightAttenuationDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateNoStripifyAttribute.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreatePlanarCollider.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreatePlatformTexturePropertiesDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreatePortalSystemRoom.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreatePortalSystemRoomGroup.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateProxySphericalCollider.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateScreenSpaceCamera.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateSequenceDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateSphericalCollider.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateSwitchNode.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateTextKeyDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseCreateZBufferProperty.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseEndString.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseEndsWith.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseExportSelected.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseGetNiMultiShaderPluginName.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseGetPluginName.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseGUI.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseIsValidString.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmersePortalSetWallAndPortalVisibility.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseQuickView.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseRecursiveExport.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseRecursiveView.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseRemoveFrozenTransforms.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseShelf.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseSkinLODDialog.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseTriangulateScene.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseUpgradeABVAttributes.mel
# End Source File
# Begin Source File

SOURCE=..\..\MEL\MyImmerseWindowExists.mel
# End Source File
# End Group
# Begin Group "Icons"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Icons\MyImmerseABVIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseAnimationLoopingIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseBillboardIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseBoneLODDialogIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseClearBaseMapOnlyIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreateABVBoundingBoxIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreateCenteredLODGroupIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreateCubeMapIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreatePlanarColliderIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreatePlatformTexturePropertiesIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseCreateSphericalColliderIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseDirectionalLightIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseDoubleSidedNodeIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseDynamicTextureIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseExportSelectedIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseFltAnimationNodeIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseGeometryStabilityAttributeIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseIcon1.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseLightAttenuationIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseMayaTextureFilterIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseMorphTagIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseMultiNifExportIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseNoStripifyIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseOptimizeKeepNodeIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseParticleSystemIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmersePointLightIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmersePortalHideWallsAndPortalsIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmersePortalShowWallsAndPortalsIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseRecursiveExportIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseResetBaseMapOnlyIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseSequenceIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseSetBaseMapOnlyIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseSkinLODDialogIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseSpotLightIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseSwitchNodeIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseTextKeyIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseViewSelectedIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\MyImmerseZBufferIcon.bmp
# End Source File
# Begin Source File

SOURCE=..\..\Icons\render_NiMultiShader.xpm
# End Source File
# End Group
# End Target
# End Project
