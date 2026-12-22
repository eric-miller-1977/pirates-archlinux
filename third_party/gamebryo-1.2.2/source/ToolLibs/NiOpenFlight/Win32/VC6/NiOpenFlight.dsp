# Microsoft Developer Studio Project File - Name="NiOpenFlight" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiOpenFlight - Win32 Debug DLL
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiOpenFlight.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiOpenFlight.mak" CFG="NiOpenFlight - Win32 Debug DLL"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiOpenFlight - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOpenFlight - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOpenFlight - Win32 Debug DLL" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOpenFlight - Win32 Release DLL" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiOpenFlight - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLib"
# PROP BASE Intermediate_Dir "ReleaseLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLib"
# PROP Intermediate_Dir "ReleaseLib"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "..\..\..\..\sdk\win32\Include" /I "..\..\..\NiOptimization" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV3" /D "STRICT" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiOpenFlight.lib"
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Cmds=copy "$(ProjDir)\..\..\NiOpenFlight.h" ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOpenFlight - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLib"
# PROP BASE Intermediate_Dir "DebugLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLib"
# PROP Intermediate_Dir "DebugLib"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\win32\Include" /I "..\..\..\NiOptimization" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV3" /D "STRICT" /YX /FD /GZ /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiOpenFlight.lib"
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Desc=Copy Headers
PostBuild_Cmds=copy "$(ProjDir)\..\..\NiOpenFlight.h" ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOpenFlight - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I "..\..\sdk\win32" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV1" /D "STRICT" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\win32\Include" /I "..\..\..\NiOptimization" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV3" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\sdk\Win32\DebugLib\NiOpenFlight.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiOpenFlight12VC60D.lib"
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Desc=Copy Headers
PostBuild_Cmds=copy "$(ProjDir)\..\..\NiOpenFlight.h" ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOpenFlight - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /I "..\..\sdk\win32" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV1" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "..\..\..\..\sdk\win32\Include" /I "..\..\..\NiOptimization" /I "$(MPI_LOCATE_OPENFLIGHT_API)\include\openflightapi" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "API_LEV3" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\sdk\Win32\ReleaseLib\NiOpenFlight.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiOpenFlight12VC60.lib"
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Cmds=copy "$(ProjDir)\..\..\NiOpenFlight.h" ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiOpenFlight - Win32 Release"
# Name "NiOpenFlight - Win32 Debug"
# Name "NiOpenFlight - Win32 Debug DLL"
# Name "NiOpenFlight - Win32 Release DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NiOFEyepoint.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOFLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOFPolygon.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOFTransform.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOpenFlight.cpp
# End Source File
# End Group
# Begin Group "Include Files"

# PROP Default_Filter ".h"
# Begin Source File

SOURCE=..\..\NiOFConst.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOFEyepoint.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOFLight.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOFPolygon.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOFTransform.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOpenFlight.h
# End Source File
# End Group
# End Target
# End Project
