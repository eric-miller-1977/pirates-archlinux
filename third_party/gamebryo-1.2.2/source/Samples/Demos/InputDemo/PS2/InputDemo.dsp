# Microsoft Developer Studio Project File - Name="InputDemo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=InputDemo - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "InputDemo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "InputDemo.mak" CFG="InputDemo - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "InputDemo - Win32 PS2 EE Debug" (based on "Win32 (x86) Console Application")
!MESSAGE "InputDemo - Win32 PS2 EE Release" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "InputDemo - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "InputDemo___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "InputDemo___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "../Actions" /I ".." /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiFont.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugGNU\InputDemo.elf" /libpath:"../../../../sdk/PS2/Lib/DebugGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "InputDemo - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "InputDemo___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "InputDemo___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "../Actions" /I ".." /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiFont.lib NiApplication.lib NiInput.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libgraph.a libpad.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\InputDemo.elf" /libpath:"../../../../sdk/PS2/Lib/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ENDIF 

# Begin Target

# Name "InputDemo - Win32 PS2 EE Debug"
# Name "InputDemo - Win32 PS2 EE Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\ActionMapModeInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\ActionMapModeInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\CallbackActionMapInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\ControllerInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\ExitAppInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\GamePadImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\ImmediateModeInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\InfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\InputDemo.cpp
# End Source File
# Begin Source File

SOURCE=.\InputDemo_PS2.cpp
# End Source File
# Begin Source File

SOURCE=..\KeyboardImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\MouseImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoSubScreen.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\ActionMapModeInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\ActionMapModeInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\CallbackActionMapInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\ControllerInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\ExitAppInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\GamePadImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\ImmediateModeInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\InfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\InputDemo.h
# End Source File
# Begin Source File

SOURCE=..\KeyboardImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\MouseImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoSubScreen.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\ActionMapModeInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\ActionMapModeInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\CallbackActionMapInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\ControllerInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\ExitAppInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\GamePadImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\ImmediateModeInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\InfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\KeyboardImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\MouseImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\RumbleInfoSubScreen.inl
# End Source File
# End Group
# Begin Group "Action Files"

# PROP Default_Filter ""
# Begin Group "Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Actions\ActionCallbackObject.cpp
# End Source File
# Begin Source File

SOURCE=..\Actions\LUPEnterRightPressCallbackObject.cpp
# End Source File
# Begin Source File

SOURCE=..\Actions\StartEscLeftPressCallbackObject.cpp
# End Source File
# End Group
# Begin Group "Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Actions\ActionCallbackObject.h
# End Source File
# Begin Source File

SOURCE=..\Actions\ActionEnum.h
# End Source File
# Begin Source File

SOURCE=..\Actions\LUPEnterRightPressCallbackObject.h
# End Source File
# Begin Source File

SOURCE=..\Actions\StartEscLeftPressCallbackObject.h
# End Source File
# End Group
# Begin Group "Inlines"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Actions\ActionCallbackObject.inl
# End Source File
# Begin Source File

SOURCE=..\Actions\LUPEnterRightPressCallbackObject.inl
# End Source File
# Begin Source File

SOURCE=..\Actions\StartEscLeftPressCallbackObject.inl
# End Source File
# End Group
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
