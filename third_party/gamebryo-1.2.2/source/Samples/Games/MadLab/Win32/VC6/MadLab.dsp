# Microsoft Developer Studio Project File - Name="MadLab" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=MadLab - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MadLab.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MadLab.mak" CFG="MadLab - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MadLab - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "MadLab - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "MadLab - Win32 Release Miles Sound" (based on "Win32 (x86) Application")
!MESSAGE "MadLab - Win32 Debug Miles Sound" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MadLab - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I ".\\" /I ".\.." /I "..\\" /I "..\..\..\sdk\Win32" /I "..\..\sdk\Win32" /I ".\..\Rooms" /I ".\..\Effects" /I ".\..\Levels" /I ".\..\Animation" /I ".\..\Menus" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "NO_SOUND" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /I "..\..\Rooms" /I "..\..\Effects" /I "..\..\Levels" /I "..\..\Animation" /I "..\..\Menus" /I "..\..\Utilities" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "NO_SOUND" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiSampleEffect.lib NiCameraController.lib NiMenu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"MadLab___Win32_No_Sound_Release/MadLab.exe" /libpath:"..\..\..\sdk\Win32\ReleaseLib" /libpath:"..\..\sdk\Win32\ReleaseLib"
# ADD LINK32 NiInput.lib NiParticle.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"MadLab.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"..\..\sdk\Win32\Lib\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "MadLab - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /ZI /Od /I ".\\" /I ".\.." /I "..\\" /I "..\..\..\sdk\Win32" /I "..\..\sdk\Win32" /I ".\..\Rooms" /I ".\..\Effects" /I ".\..\Levels" /I ".\..\Animation" /I ".\..\Menus" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "NO_SOUND" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /I "..\..\Rooms" /I "..\..\Effects" /I "..\..\Levels" /I "..\..\Animation" /I "..\..\Menus" /I "..\..\Utilities" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "NO_SOUND" /D "_LOG_ROOM_POSITIONS_" /D "_USE_ROOM_MANAGER_" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiSampleEffect.lib NiCameraController.lib NiMenu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /out:"MadLab___Win32_No_Sound_Debug/MadLab.exe" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugLib" /libpath:"..\..\sdk\Win32\DebugLib"
# ADD LINK32 NiInput.lib NiParticle.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"..\..\sdk\Win32\Lib\VC6\DebugLib"

!ELSEIF  "$(CFG)" == "MadLab - Win32 Release Miles Sound"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseMilesSound"
# PROP BASE Intermediate_Dir "ReleaseMilesSound"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMilesSound"
# PROP Intermediate_Dir "ReleaseMilesSound"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I ".\\" /I ".\.." /I "..\\" /I "..\..\..\sdk\Win32" /I "..\..\sdk\Win32" /I ".\..\Rooms" /I ".\..\Effects" /I ".\..\Levels" /I ".\..\Animation" /I ".\..\Menus" /I "$(SENSAURA_CODA_PATH)\Include" /I "$(SENSAURA_CODA_PATH)\Include\Win32" /I "$(SENSAURA_CODA_PATH)\toolkit\Include" /I "$(SENSAURA_CODA_PATH)\toolkit\Include\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /I "..\..\Rooms" /I "..\..\Effects" /I "..\..\Levels" /I "..\..\Animation" /I "..\..\Menus" /I "..\..\Utilities" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "MILES_AUDIO_SYSTEM" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 Toolkit.lib CODA.lib CODAMalloc.lib SAL.lib NiSoundSensaura.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib NiMenu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"Release_with_Sound/MadLab.exe" /libpath:"..\..\..\sdk\Win32\ReleaseLib" /libpath:"..\..\sdk\Win32\ReleaseLib" /libpath:"$(SENSAURA_CODA_PATH)\lib\Win32\Debug" /libpath:"$(SENSAURA_CODA_PATH)\lib\PCDS\Release"
# ADD LINK32 NiInput.lib NiParticle.lib mss32.lib NiMilesAudio.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"MadLab_MilesSound.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"$(MILES_PATH)\lib"

!ELSEIF  "$(CFG)" == "MadLab - Win32 Debug Miles Sound"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugMilesSound"
# PROP BASE Intermediate_Dir "DebugMilesSound"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMilesSound"
# PROP Intermediate_Dir "DebugMilesSound"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /ZI /Od /I ".\\" /I ".\.." /I "..\\" /I "..\..\..\sdk\Win32" /I "..\..\sdk\Win32" /I ".\..\Rooms" /I ".\..\Effects" /I ".\..\Levels" /I ".\..\Animation" /I ".\..\Menus" /I "$(SENSAURA_CODA_PATH)\Include" /I "$(SENSAURA_CODA_PATH)\Include\Win32" /I "$(SENSAURA_CODA_PATH)\toolkit\Include" /I "$(SENSAURA_CODA_PATH)\toolkit\Include\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /I "..\..\Rooms" /I "..\..\Effects" /I "..\..\Levels" /I "..\..\Animation" /I "..\..\Menus" /I "..\..\Utilities" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "MILES_AUDIO_SYSTEM" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 dxguid.lib Toolkit.lib CODA.lib CODAMalloc.lib SAL.lib NiSoundSensaura.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib NiMenu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Debug_with_Sound/MadLab.exe" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugLib" /libpath:"..\..\sdk\Win32\DebugLib" /libpath:"$(SENSAURA_CODA_PATH)\lib\Win32\Debug" /libpath:"$(SENSAURA_CODA_PATH)\lib\PCDS\Release"
# ADD LINK32 NiInput.lib NiParticle.lib dxguid.lib mss32.lib NiMilesAudio.lib NiAnimation.lib NiCollision.lib NiPortal.lib NiApplication.lib NiMain.lib NiSystem.lib NiCameraController.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /out:"DebugMilesSound/MadLab_MilesSound.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"$(MILES_PATH)\lib"

!ENDIF 

# Begin Target

# Name "MadLab - Win32 Release"
# Name "MadLab - Win32 Debug"
# Name "MadLab - Win32 Release Miles Sound"
# Name "MadLab - Win32 Debug Miles Sound"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\MadLab.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MadLab_StateMachine.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MadLabUtils.cpp
# End Source File
# Begin Source File

SOURCE=..\NiRegistry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SoundSystemSpecificInitialization.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\MadLab.h
# End Source File
# Begin Source File

SOURCE=..\..\MadLab_StateMachine.h
# End Source File
# Begin Source File

SOURCE=..\..\MadLab_StateMachine.inl
# End Source File
# Begin Source File

SOURCE=..\..\MadLabUtils.h
# End Source File
# Begin Source File

SOURCE=..\..\MadLabUtils.inl
# End Source File
# Begin Source File

SOURCE=..\NiRegistry.h
# End Source File
# Begin Source File

SOURCE=..\..\SoundSystemSpecificInitialization.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# Begin Group "Rooms"

# PROP Default_Filter ""
# Begin Group "Rooms-Hub"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Hub\Room_Hub.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Hub\Room_Hub.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Hub\Room_Hub.inl
# End Source File
# End Group
# Begin Group "Rooms-Clone"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Clone\Room_Clone.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Clone\Room_Clone.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Clone\Room_Clone.inl
# End Source File
# End Group
# Begin Group "Rooms-Particles"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Particles\Room_Particles.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Particles\Room_Particles.h
# End Source File
# End Group
# Begin Group "Rooms-MaxPoly"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\DemoModel.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\DemoModel.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\DemoModel.inl
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.inl
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\Room_MaxPoly.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_MaxPoly\Room_MaxPoly.h
# End Source File
# End Group
# Begin Group "Rooms-Balcony"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Balcony\Room_Balcony.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Balcony\Room_Balcony.h
# End Source File
# End Group
# Begin Group "Rooms-Sound"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Sound\Room_Sound.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Sound\Room_Sound.h
# End Source File
# End Group
# Begin Group "Rooms-Cemetery"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Cemetery\Room_Cemetery.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Cemetery\Room_Cemetery.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Cemetery\ShadowObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Cemetery\ShadowObject.h
# End Source File
# End Group
# Begin Group "Rooms-Mirror"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Mirror\MirrorTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Mirror\MirrorTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Mirror\Room_Mirror.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_Mirror\Room_Mirror.h
# End Source File
# End Group
# Begin Group "Rooms-FireAndIce"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\Flocking.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\Flocking.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiConnectivityTraversal.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiConnectivityTraversal.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiSkinParticleLinkup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiSkinParticleLinkup.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiTriBasedGeomColorizer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiTriBasedGeomColorizer.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiTriBasedGeomConnectivity.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\NiTriBasedGeomConnectivity.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\Room_FireAndIce.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_FireAndIce\Room_FireAndIce.h
# End Source File
# End Group
# Begin Group "Rooms-SnailCave"

# PROP Default_Filter ""
# Begin Group "Dot3 Bump Mapping"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\Dot3BumpShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\Dot3BumpShader.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiDot3RendererEffectCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiDot3RendererEffectCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiTangentSpaceExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiTangentSpaceExtraData.h
# End Source File
# End Group
# Begin Group "Texture Blend"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiTextureBlendRendererEffectCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiTextureBlendRendererEffectCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\TextureBlendShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\TextureBlendShader.h
# End Source File
# End Group
# Begin Group "Shaders"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\PPLight_DX8.Vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\PPLight_DX9.Vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\TextureBlend.psh
# End Source File
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\TextureBlend_DX8.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\TextureBlend_DX9.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\WIN32\SNAILCAVE\Shaders\TextureBlendDarkMap.psh
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\BaseShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\BaseShader.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\Debug.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiD3DRendererEffectCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiD3DRendererEffectCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiD3DRendererEffectUtil.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiD3DRendererEffectUtil.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiRendererEffectCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\NiRendererEffectCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\Room_SnailCave.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Rooms_SnailCave\Room_SnailCave.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\Rooms\Room.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Room.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Room.inl
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Room_SingleDoor.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Room_SingleDoor.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\Room_SingleDoor.inl
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\RoomHeaders.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\RoomManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\RoomManager.h
# End Source File
# Begin Source File

SOURCE=..\..\Rooms\RoomManager.inl
# End Source File
# End Group
# Begin Group "Animation"

# PROP Default_Filter ""
# Begin Group "Anim_Room_Main"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Animation\Anim_Room_Main\AnimMngr_RoomMain.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Animation\Anim_Room_Main\AnimMngr_RoomMain.h
# End Source File
# End Group
# Begin Group "Anim_Sheep"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Animation\Anim_Sheep\AnimMngr_Sheep.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Animation\Anim_Sheep\AnimMngr_Sheep.h
# End Source File
# End Group
# Begin Group "Anim_Room_Clone"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Animation\Anim_Room_Clone\AnimMngr_RoomClone.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Animation\Anim_Room_Clone\AnimMngr_RoomClone.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\Animation\AnimationManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Animation\AnimationManager.h
# End Source File
# Begin Source File

SOURCE=..\..\Animation\AnimationManager.inl
# End Source File
# End Group
# Begin Group "Menus"

# PROP Default_Filter ""
# Begin Group "Menus-System"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Menus\Menus_System\Menu_System.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\Menus_System\Menu_System.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\Menus_System\Menu_System.inl
# End Source File
# End Group
# Begin Group "Menus-RoomSelect"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Menus\Menus_RoomSelect\Menu_RoomSelect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\Menus_RoomSelect\Menu_RoomSelect.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\Menus_RoomSelect\Menu_RoomSelect.inl
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\Menus\NiMenu.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenu.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuDefs.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItem.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemBooleanData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemBooleanData.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemFloatData.h
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemIntData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Menus\NiMenuItemIntData.h
# End Source File
# End Group
# Begin Group "Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Utilities\LogoSplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\LogoSplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\LogoSplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\NiScreenConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\NiScreenConsole.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\NiScreenText.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\NiScreenText.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\RoomSplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\RoomSplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\RoomSplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\SplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\SplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\SplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\Trigger.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\Trigger.h
# End Source File
# Begin Source File

SOURCE=..\..\Utilities\Trigger.inl
# End Source File
# End Group
# End Target
# End Project
