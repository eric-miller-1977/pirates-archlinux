# Microsoft Developer Studio Project File - Name="CharacterPerformanceDemo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=CharacterPerformanceDemo - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "CharacterPerformanceDemo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "CharacterPerformanceDemo.mak" CFG="CharacterPerformanceDemo - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "CharacterPerformanceDemo - Win32 PS2 EE Debug" (based on "Win32 (x86) Console Application")
!MESSAGE "CharacterPerformanceDemo - Win32 PS2 EE Release" (based on "Win32 (x86) Console Application")
!MESSAGE "CharacterPerformanceDemo - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "CharacterPerformanceDemo - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "CharacterPerformanceDemo___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "CharacterPerformanceDemo___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../NiMenu" /I ".." /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiApplication.lib NiInput.lib NiCollision.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugGNU\CharacterPerformanceDemo.elf" /libpath:"../../../../sdk/PS2/Lib/DebugGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "CharacterPerformanceDemo - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "CharacterPerformanceDemo___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "CharacterPerformanceDemo___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../NiMenu" /I ".." /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiApplication.lib NiInput.lib NiCollision.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\CharacterPerformanceDemo.elf" /libpath:"../../../../sdk/PS2/Lib/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ELSEIF  "$(CFG)" == "CharacterPerformanceDemo - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "CharacterPerformanceDemo___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "CharacterPerformanceDemo___Win32_PS2_EE_SnProfile"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../NiMenu" /I ".." /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../NiMenu" /I ".." /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiApplication.lib NiInput.lib NiCollision.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\CharacterPerformanceDemo.elf" /libpath:"../../../../sdk/PS2/Lib/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data
# ADD LINK32 NiApplication.lib NiInput.lib NiCollision.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /debug /machine:IX86 /out:"SnProfileGNU\CharacterPerformanceDemo.elf" /libpath:"../../../../sdk/PS2/Lib/SnProfileGNU" /D:SN_TARGET_PS2

!ENDIF 

# Begin Target

# Name "CharacterPerformanceDemo - Win32 PS2 EE Debug"
# Name "CharacterPerformanceDemo - Win32 PS2 EE Release"
# Name "CharacterPerformanceDemo - Win32 PS2 EE SnProfile"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "NiMenu Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\NiMenu\NiMenu.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItem.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemBooleanData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemIntData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemScaleData.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\CameraController.cpp
# End Source File
# Begin Source File

SOURCE=..\CharacterPerformanceDemo.cpp
# End Source File
# Begin Source File

SOURCE=..\DemoModel.cpp
# End Source File
# Begin Source File

SOURCE=..\MenuManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiScreenConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\NiScreenText.cpp
# End Source File
# Begin Source File

SOURCE=..\PerformanceOptimizing.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Group "NiMenu Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\NiMenu\NiMenu.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuDefs.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItem.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemBooleanData.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemFloatData.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemIntData.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu\NiMenuItemScaleData.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\CameraController.h
# End Source File
# Begin Source File

SOURCE=..\CharacterPerformanceDemo.h
# End Source File
# Begin Source File

SOURCE=..\DemoModel.h
# End Source File
# Begin Source File

SOURCE=..\MenuManager.h
# End Source File
# Begin Source File

SOURCE=..\NiScreenConsole.h
# End Source File
# Begin Source File

SOURCE=..\NiScreenText.h
# End Source File
# Begin Source File

SOURCE=..\PerformanceOptimizing.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\CameraController.inl
# End Source File
# Begin Source File

SOURCE=..\CharacterPerformanceDemo.inl
# End Source File
# Begin Source File

SOURCE=..\DemoModel.inl
# End Source File
# Begin Source File

SOURCE=..\MenuManager.inl
# End Source File
# Begin Source File

SOURCE=..\PerformanceOptimizing.inl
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
