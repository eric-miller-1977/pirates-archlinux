# Microsoft Developer Studio Project File - Name="PortalConverterDLL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=PortalConverterDLL - Win32 Release DLL
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "PortalConverterDLL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "PortalConverterDLL.mak" CFG="PortalConverterDLL - Win32 Release DLL"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "PortalConverterDLL - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "PortalConverterDLL - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=xicl6.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "PortalConverterDLL - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "PORTALCONVERTERDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink6.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiPortal12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\PortalConverter.dll" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "PortalConverterDLL - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "PORTALCONVERTERDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink6.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiPortal12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\PortalConverter.dld" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none

!ENDIF 

# Begin Target

# Name "PortalConverterDLL - Win32 Release DLL"
# Name "PortalConverterDLL - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\EdgeKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\HullManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiConvexHull2.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiConvexHull3.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiHullEdge2.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiHullTriangle3.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPortalConverterPlugin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\PortalConverter.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\..\PortalConverterDLL.cpp
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\EdgeKey.h
# End Source File
# Begin Source File

SOURCE=..\..\EdgeMap.h
# End Source File
# Begin Source File

SOURCE=..\..\HullManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiConvexHull2.h
# End Source File
# Begin Source File

SOURCE=..\..\NiConvexHull3.h
# End Source File
# Begin Source File

SOURCE=..\..\NiHullEdge2.h
# End Source File
# Begin Source File

SOURCE=..\..\NiHullTriangle3.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPortalConverterPlugin.h
# End Source File
# Begin Source File

SOURCE=..\..\PortalConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.h
# End Source File
# Begin Source File

SOURCE=..\..\TerminatorData.h
# End Source File
# Begin Source File

SOURCE=..\..\TerminatorDataMap.h
# End Source File
# End Group
# End Target
# End Project
