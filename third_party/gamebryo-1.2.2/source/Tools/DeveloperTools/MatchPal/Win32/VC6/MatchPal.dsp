# Microsoft Developer Studio Project File - Name="MatchPal" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=MatchPal - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MatchPal.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MatchPal.mak" CFG="MatchPal - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MatchPal - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "MatchPal - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MatchPal - Win32 Release"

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
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "NDEBUG" /D "WIN32" /D "_CONSOLE" /D "_MBCS" /D "NI_USE_OPENGL" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 NiPNGReader.lib ZLib.lib LibPNG.lib NiMain.lib NiSystem.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386 /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"..\..\..\..\..\ThirdPartyCode\LibPNG\NiProject\Win32\VC6\ReleaseLib" /libpath:"..\..\..\..\..\ThirdPartyCode\ZLib\NiProject\Win32\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "MatchPal - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifConve"
# PROP BASE Intermediate_Dir "NifConve"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "_DEBUG" /D "WIN32" /D "_CONSOLE" /D "_MBCS" /D "NI_USE_OPENGL" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiPNGReader.lib ZLib.lib LibPNG.lib NiMain.lib NiSystem.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"..\..\..\..\..\ThirdPartyCode\LibPNG\NiProject\Win32\VC6\DebugLib" /libpath:"..\..\..\..\..\ThirdPartyCode\ZLib\NiProject\Win32\VC6\DebugLib"
# SUBTRACT LINK32 /nodefaultlib

!ENDIF 

# Begin Target

# Name "MatchPal - Win32 Release"
# Name "MatchPal - Win32 Debug"
# Begin Source File

SOURCE=..\..\MatchPal.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCommand.h
# End Source File
# End Target
# End Project
