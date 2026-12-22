# Microsoft Developer Studio Project File - Name="MadLab" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=MadLab - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MadLab.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MadLab.mak" CFG="MadLab - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MadLab - Win32 PS2 EE Debug" (based on "Win32 (x86) Console Application")
!MESSAGE "MadLab - Win32 PS2 EE Release" (based on "Win32 (x86) Console Application")
!MESSAGE "MadLab - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Console Application")
!MESSAGE "MadLab - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MadLab - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MadLab___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "MadLab___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "../../../../sdk/PS2/Include" /I ".\..\Animation" /I "..\Rooms" /I "..\NiCameraController" /I "..\Menus" /I "..\Utilities" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiCameraController.lib NiParticle.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugGNU\MadLab.elf" /libpath:"../../../../sdk/PS2/Lib/DebugGNU" /libpath:"..\NiCameraController\PS2\DebugGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "MadLab - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MadLab___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "MadLab___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "../../../../sdk/PS2/Include" /I ".\..\Animation" /I "..\Rooms" /I "..\NiCameraController" /I "..\Menus" /I "..\Utilities" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiCameraController.lib NiParticle.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\MadLab.elf" /libpath:"../../../../sdk/PS2/Lib/ReleaseGNU" /libpath:"..\NiCameraController\PS2\ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ELSEIF  "$(CFG)" == "MadLab - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MadLab___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "MadLab___Win32_PS2_EE_SnProfile"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I "../../../sdk/PS2" /I ".\..\Animation" /I ".." /I "..\Rooms" /I "..\NiCameraController" /I "..\Levels" /I "..\NiMenu" /I "..\Menus" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "../../../../sdk/PS2/Include" /I ".\..\Animation" /I "..\Rooms" /I "..\NiCameraController" /I "..\Menus" /I "..\Utilities" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiCameraController.lib NiMenu.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\MadLab.elf" /libpath:"../../../sdk/PS2/ReleaseGNU" /libpath:"..\NiCameraController\PS2\ReleaseGNU" /libpath:"..\NiMenu\PS2\ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused
# ADD LINK32 NiCameraController.lib NiParticle.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /debug /machine:IX86 /out:"SnProfileGNU\MadLab.elf" /libpath:"../../../../sdk/PS2/Lib/SnProfileGNU" /libpath:"..\NiCameraController\PS2\SnProfileGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "MadLab - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MadLab___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "MadLab___Win32_PS2_EE_NiProfile"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "../../../sdk/PS2" /I ".\..\Animation" /I "..\Rooms" /I "..\NiCameraController" /I "..\Menus" /I "..\Utilities" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "../../../../sdk/PS2/Include" /I ".\..\Animation" /I "..\Rooms" /I "..\NiCameraController" /I "..\Menus" /I "..\Utilities" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiCameraController.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\MadLab.elf" /libpath:"../../../sdk/PS2/ReleaseGNU" /libpath:"..\NiCameraController\PS2\ReleaseGNU" /libpath:"..\NiMenu\PS2\ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused
# ADD LINK32 NiCameraController.lib NiParticle.lib NiCollision.lib NiAnimation.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"NiProfileGNU\MadLab.elf" /libpath:"../../../../sdk/PS2/Lib/NiProfileGNU" /libpath:"..\NiCameraController\PS2\NiProfileGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ENDIF 

# Begin Target

# Name "MadLab - Win32 PS2 EE Debug"
# Name "MadLab - Win32 PS2 EE Release"
# Name "MadLab - Win32 PS2 EE SnProfile"
# Name "MadLab - Win32 PS2 EE NiProfile"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\MadLab.cpp
# End Source File
# Begin Source File

SOURCE=..\MadLab_StateMachine.cpp
# End Source File
# Begin Source File

SOURCE=..\MadLabUtils.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\MadLab.h
# End Source File
# Begin Source File

SOURCE=..\MadLab_StateMachine.h
# End Source File
# Begin Source File

SOURCE=..\MadLab_StateMachine.inl
# End Source File
# Begin Source File

SOURCE=..\MadLabUtils.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Rooms"

# PROP Default_Filter ""
# Begin Group "Rooms-Hub"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Hub\Room_Hub.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Hub\Room_Hub.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Hub\Room_Hub.inl
# End Source File
# End Group
# Begin Group "Rooms-Clone"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Clone\Room_Clone.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Clone\Room_Clone.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Clone\Room_Clone.inl
# End Source File
# End Group
# Begin Group "Rooms-Particles"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Particles\Room_Particles.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Particles\Room_Particles.h
# End Source File
# End Group
# Begin Group "Rooms-MaxPoly"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\DemoModel.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\DemoModel.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\DemoModel.inl
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\PerformanceOptimizing.inl
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\Room_MaxPoly.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_MaxPoly\Room_MaxPoly.h
# End Source File
# End Group
# Begin Group "Rooms-Balcony"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Balcony\Room_Balcony.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Balcony\Room_Balcony.h
# End Source File
# End Group
# Begin Group "Rooms-Sound"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Sound\Room_Sound.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Sound\Room_Sound.h
# End Source File
# End Group
# Begin Group "Rooms-Cemetery"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Cemetery\Room_Cemetery.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Cemetery\Room_Cemetery.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Cemetery\ShadowObject.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Cemetery\ShadowObject.h
# End Source File
# End Group
# Begin Group "Rooms-Mirror"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_Mirror\MirrorTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Mirror\MirrorTexture.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Mirror\Room_Mirror.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_Mirror\Room_Mirror.h
# End Source File
# End Group
# Begin Group "Rooms-FireAndIce"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\Flocking.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\Flocking.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiConnectivityTraversal.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiConnectivityTraversal.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiSkinParticleLinkup.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiSkinParticleLinkup.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiTriBasedGeomColorizer.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiTriBasedGeomColorizer.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiTriBasedGeomConnectivity.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\NiTriBasedGeomConnectivity.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\Room_FireAndIce.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Rooms_FireAndIce\Room_FireAndIce.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\Rooms\Room.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Room.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Room.inl
# End Source File
# Begin Source File

SOURCE=..\Rooms\Room_SingleDoor.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\Room_SingleDoor.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\Room_SingleDoor.inl
# End Source File
# Begin Source File

SOURCE=..\Rooms\RoomHeaders.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\RoomManager.cpp
# End Source File
# Begin Source File

SOURCE=..\Rooms\RoomManager.h
# End Source File
# Begin Source File

SOURCE=..\Rooms\RoomManager.inl
# End Source File
# End Group
# Begin Group "Animation"

# PROP Default_Filter ""
# Begin Group "Anim_Room_Main"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Animation\Anim_Room_Main\AnimMngr_RoomMain.cpp
# End Source File
# Begin Source File

SOURCE=..\Animation\Anim_Room_Main\AnimMngr_RoomMain.h
# End Source File
# End Group
# Begin Group "Anim_Sheep"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Animation\Anim_Sheep\AnimMngr_Sheep.cpp
# End Source File
# Begin Source File

SOURCE=..\Animation\Anim_Sheep\AnimMngr_Sheep.h
# End Source File
# Begin Source File

SOURCE=..\Animation\Anim_Sheep\AnimMngr_Sheep.inl
# End Source File
# End Group
# Begin Group "Anim_Room_Clone"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Animation\Anim_Room_Clone\AnimMngr_RoomClone.cpp
# End Source File
# Begin Source File

SOURCE=..\Animation\Anim_Room_Clone\AnimMngr_RoomClone.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\Animation\AnimationManager.cpp
# End Source File
# Begin Source File

SOURCE=..\Animation\AnimationManager.h
# End Source File
# Begin Source File

SOURCE=..\Animation\AnimationManager.inl
# End Source File
# End Group
# Begin Group "Menus"

# PROP Default_Filter ""
# Begin Group "Menus-System"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Menus\Menus_System\Menu_System.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\Menus_System\Menu_System.h
# End Source File
# Begin Source File

SOURCE=..\Menus\Menus_System\Menu_System.inl
# End Source File
# End Group
# Begin Group "Menus-RoomSelect"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Menus\Menus_RoomSelect\Menu_RoomSelect.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\Menus_RoomSelect\Menu_RoomSelect.h
# End Source File
# Begin Source File

SOURCE=..\Menus\Menus_RoomSelect\Menu_RoomSelect.inl
# End Source File
# End Group
# Begin Source File

SOURCE=..\Menus\NiMenu.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenu.h
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuDefs.h
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItem.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItem.h
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemBooleanData.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemBooleanData.h
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemFloatData.h
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemIntData.cpp
# End Source File
# Begin Source File

SOURCE=..\Menus\NiMenuItemIntData.h
# End Source File
# End Group
# Begin Group "Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Utilities\LogoSplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\LogoSplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\LogoSplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\Utilities\NiScreenConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\NiScreenConsole.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\NiScreenText.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\NiScreenText.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\RoomSplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\RoomSplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\RoomSplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\Utilities\SplashScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\SplashScreen.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\SplashScreen.inl
# End Source File
# Begin Source File

SOURCE=..\Utilities\Trigger.cpp
# End Source File
# Begin Source File

SOURCE=..\Utilities\Trigger.h
# End Source File
# Begin Source File

SOURCE=..\Utilities\Trigger.inl
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\..\..\sdk\PS2\app.cmd
# End Source File
# Begin Source File

SOURCE=..\..\..\..\sdk\PS2\crt0.s
# End Source File
# Begin Source File

SOURCE=.\ps2.lk
# End Source File
# End Target
# End Project
