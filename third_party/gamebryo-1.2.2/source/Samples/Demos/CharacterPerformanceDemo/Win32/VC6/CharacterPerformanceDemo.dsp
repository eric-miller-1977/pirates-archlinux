# Microsoft Developer Studio Project File - Name="CharacterPerformanceDemo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=CharacterPerformanceDemo - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "CharacterPerformanceDemo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "CharacterPerformanceDemo.mak" CFG="CharacterPerformanceDemo - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "CharacterPerformanceDemo - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "CharacterPerformanceDemo - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "CharacterPerformanceDemo - Win32 Release"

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
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I "." /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\NiMenu" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiInput.lib NiCollision.lib niapplication.lib nisystem.lib nimain.lib nianimation.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386 /out:"CharacterPerformanceDemo.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "CharacterPerformanceDemo - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I "." /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\NiMenu" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiInput.lib NiCollision.lib niapplication.lib nisystem.lib nimain.lib nianimation.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib"

!ENDIF 

# Begin Target

# Name "CharacterPerformanceDemo - Win32 Release"
# Name "CharacterPerformanceDemo - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\CameraController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\CharacterPerformanceDemo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\DemoModel.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MenuManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenText.cpp
# End Source File
# Begin Source File

SOURCE=..\..\PerformanceOptimizing.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp"
# Begin Source File

SOURCE=..\..\CameraController.h
# End Source File
# Begin Source File

SOURCE=..\..\CharacterPerformanceDemo.h
# End Source File
# Begin Source File

SOURCE=..\..\DemoModel.h
# End Source File
# Begin Source File

SOURCE=..\..\MenuManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenConsole.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenText.h
# End Source File
# Begin Source File

SOURCE=..\..\PerformanceOptimizing.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# Begin Group "NiMenu"

# PROP Default_Filter "cpp; inl; h"
# Begin Source File

SOURCE=..\..\NiMenu\NiMenu.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenu.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuDefs.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemBooleanData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemBooleanData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemFloatData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemIntData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemIntData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemScaleData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMenu\NiMenuItemScaleData.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\CameraController.inl
# End Source File
# Begin Source File

SOURCE=..\..\CharacterPerformanceDemo.inl
# End Source File
# Begin Source File

SOURCE=..\..\DemoModel.inl
# End Source File
# Begin Source File

SOURCE=..\..\MenuManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\PerformanceOptimizing.inl
# End Source File
# End Group
# End Target
# End Project
