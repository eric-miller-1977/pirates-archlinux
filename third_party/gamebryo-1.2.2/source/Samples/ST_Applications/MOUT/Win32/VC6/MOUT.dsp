# Microsoft Developer Studio Project File - Name="MOUT" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=MOUT - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MOUT.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MOUT.mak" CFG="MOUT - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MOUT - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "MOUT - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MOUT - Win32 Release"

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
# ADD CPP /nologo /G5 /MD /W3 /GR /O2 /Ob2 /I "..\..\..\..\sdk\Win32\Include" /I ".\\" /I "..\\" /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiSystem.lib NiMain.lib NiAnimation.lib NiCollision.lib NiParticle.lib NiApplication.lib NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib /nologo /subsystem:windows /machine:I386 /out:"MOUT.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "MOUT - Win32 Debug"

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
# ADD CPP /nologo /G5 /MD /W3 /Gm /GR /Zi /Od /I ".\\" /I "..\\" /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiSystem.lib NiMain.lib NiAnimation.lib NiCollision.lib NiParticle.lib NiApplication.lib NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib"

!ENDIF 

# Begin Target

# Name "MOUT - Win32 Release"
# Name "MOUT - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\..\BipedCharacter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\CameraController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\CollisionManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\MOUT.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderHelper.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShadowGeometry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Soldier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\TerrainManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\WorldManager.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\..\BipedCharacter.h
# End Source File
# Begin Source File

SOURCE=..\..\CameraController.h
# End Source File
# Begin Source File

SOURCE=..\..\CollisionManager.h
# End Source File
# Begin Source File

SOURCE=..\..\MOUT.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFastAlphaAccumulator.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderHelper.h
# End Source File
# Begin Source File

SOURCE=..\..\ShadowGeometry.h
# End Source File
# Begin Source File

SOURCE=..\..\Soldier.h
# End Source File
# Begin Source File

SOURCE=..\..\STSOLDIER_Anim.h
# End Source File
# Begin Source File

SOURCE=..\..\TerrainManager.h
# End Source File
# Begin Source File

SOURCE=..\..\WorldManager.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\BipedCharacter.inl
# End Source File
# Begin Source File

SOURCE=..\..\CameraController.inl
# End Source File
# Begin Source File

SOURCE=..\..\CollisionManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFastAlphaAccumulator.inl
# End Source File
# Begin Source File

SOURCE=..\..\ShadowGeometry.inl
# End Source File
# Begin Source File

SOURCE=..\..\Soldier.inl
# End Source File
# Begin Source File

SOURCE=..\..\TerrainManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\WorldManager.inl
# End Source File
# End Group
# End Target
# End Project
