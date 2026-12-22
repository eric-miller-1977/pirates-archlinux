# Microsoft Developer Studio Project File - Name="NiPSX2Viewer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=NiPSX2Viewer - Win32 Release DLL
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiPSX2Viewer.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiPSX2Viewer.mak" CFG="NiPSX2Viewer - Win32 Release DLL"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiPSX2Viewer - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiPSX2Viewer - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiPSX2Viewer - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiPSX2Viewer_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\..\..\..\..\sdk\Win32\Include" /I "$(PS2TMAPI_PATH)" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /D "NIEXPORTPLATFORMGEOMETRY_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiPortal12VC60.lib ps2tmapi.lib wsock32.lib winmm.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib wsock32.lib winmm.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\NiPSX2Viewer.dll" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(PS2TMAPI_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=if NOT EXIST ..\..\..\..\..\sdk\Win32\ToolPlugins\Data mkdir ..\..\..\..\..\sdk\Win32\ToolPlugins\Data	if NOT EXIST ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2 mkdir ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\ELF\NifViewer.elf ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\..\..\..\sdk\PS2\IOPRP*.IMG ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\..\..\..\sdk\PS2\*.irx ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\COURIER10.TGA ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\COURIER8.TGA ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPSX2Viewer - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiPSX2Viewer_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\..\sdk\Win32\Include" /I "$(PS2TMAPI_PATH)" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /D "NIEXPORTPLATFORMGEOMETRY_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiPortal12VC60D.lib ps2tmapi.lib wsock32.lib winmm.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\ToolPlugins\Lib\VC6\NiPSX2Viewer.dld" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(PS2TMAPI_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=if NOT EXIST ..\..\..\..\..\sdk\Win32\ToolPlugins\Data mkdir ..\..\..\..\..\sdk\Win32\ToolPlugins\Data	if NOT EXIST ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2 mkdir ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\ELF\NifViewer.elf ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\..\..\..\sdk\PS2\IOPRP*.IMG ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\..\..\..\sdk\PS2\*.irx ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\COURIER10.TGA ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2	copy ..\..\COURIER8.TGA ..\..\..\..\..\sdk\Win32\ToolPlugins\Data\PS2
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiPSX2Viewer - Win32 Release DLL"
# Name "NiPSX2Viewer - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "Debug Station - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiPSX2DbgSt_MCP.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2DbgSt_RFSV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2DbgStViewer.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiPS2ConfigDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ViewerPlugin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ViewerPluginDLLSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2Viewer_Interface.cpp
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Group "Debug Station - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\DCP.h
# End Source File
# Begin Source File

SOURCE=..\..\DCP_MCP.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2DbgSt_MCP.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2DbgSt_RFSV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2DbgStViewer.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiPS2ConfigDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ViewerPlugin.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ViewerPluginDLLSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2Viewer_Interface.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2ViewerLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2ViewerRes.h
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\NiPSX2Viewer.rc
# End Source File
# End Group
# End Target
# End Project
