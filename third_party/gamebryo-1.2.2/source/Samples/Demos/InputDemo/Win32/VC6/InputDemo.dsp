# Microsoft Developer Studio Project File - Name="InputDemo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=InputDemo - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "InputDemo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "InputDemo.mak" CFG="InputDemo - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "InputDemo - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "InputDemo - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "InputDemo - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\Actions" /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /D "USE_D3D" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiInput.lib NiFont.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"InputDemo.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "InputDemo - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\Actions" /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /D "USE_D3D" /YX /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiInput.lib NiFont.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib"

!ENDIF 

# Begin Target

# Name "InputDemo - Win32 Release"
# Name "InputDemo - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter ".cpp"
# Begin Source File

SOURCE=..\..\ActionMapModeInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ActionMapModeInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\CallbackActionMapInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ControllerInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ExitAppInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\GamePadImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ImmediateModeInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\InfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\InputDemo.cpp
# End Source File
# Begin Source File

SOURCE=..\InputDemo_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\KeyboardImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MouseImmediateInfoSubScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoScreen.cpp
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoSubScreen.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter ".h"
# Begin Source File

SOURCE=..\..\ActionMapModeInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\ActionMapModeInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\CallbackActionMapInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\ControllerInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\ExitAppInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\GamePadImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\ImmediateModeInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\InfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\InputDemo.h
# End Source File
# Begin Source File

SOURCE=..\..\KeyboardImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\MouseImmediateInfoSubScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoScreen.h
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoSubScreen.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter ".inl"
# Begin Source File

SOURCE=..\..\ActionMapModeInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\ActionMapModeInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\CallbackActionMapInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\ControllerInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\ExitAppInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\GamePadImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\ImmediateModeInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\InfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\KeyboardImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\MouseImmediateInfoSubScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoScreen.inl
# End Source File
# Begin Source File

SOURCE=..\..\RumbleInfoSubScreen.inl
# End Source File
# End Group
# Begin Group "Action Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Actions\ActionCallbackObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Actions\ActionCallbackObject.h
# End Source File
# Begin Source File

SOURCE=..\..\Actions\ActionCallbackObject.inl
# End Source File
# Begin Source File

SOURCE=..\..\Actions\ActionEnum.h
# End Source File
# Begin Source File

SOURCE=..\..\Actions\LUPEnterRightPressCallbackObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Actions\LUPEnterRightPressCallbackObject.h
# End Source File
# Begin Source File

SOURCE=..\..\Actions\LUPEnterRightPressCallbackObject.inl
# End Source File
# Begin Source File

SOURCE=..\..\Actions\StartEscLeftPressCallbackObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Actions\StartEscLeftPressCallbackObject.h
# End Source File
# Begin Source File

SOURCE=..\..\Actions\StartEscLeftPressCallbackObject.inl
# End Source File
# End Group
# End Target
# End Project
