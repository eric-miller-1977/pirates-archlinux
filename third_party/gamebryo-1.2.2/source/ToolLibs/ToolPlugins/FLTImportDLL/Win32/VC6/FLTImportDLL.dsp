# Microsoft Developer Studio Project File - Name="FLTImportDLL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=FLTImportDLL - Win32 Debug DLL
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "FLTImportDLL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "FLTImportDLL.mak" CFG="FLTImportDLL - Win32 Debug DLL"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "FLTImportDLL - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "FLTImportDLL - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "FLTImportDLL - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release DLL"
# PROP BASE Intermediate_Dir "Release DLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I "..\..\..\..\sdk\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "FLTIMPORTDLL_EXPORTS" /D "NIPLUGINDLL_EXPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "FLTIMPORTDLL_EXPORTS" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 mgapilib.lib mgdd.lib NiOpenFlight.lib NiPluginToolkit10.lib NiStandardSharedData10.lib NiOptimization10.lib NiMain10.lib NiSystem10.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\ToolPlugins\FLTImportDLL.dll" /libpath:"..\..\..\..\sdk\Win32\ReleaseDLL" /libpath:"C:\Program Files\Multigen-Paradigm\lib"
# ADD LINK32 mgapilib.lib mgdd.lib NiOpenFlight12VC60.lib NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib NiOptimization12VC60.lib NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib user32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\SDK\Win32\ToolPlugins\Lib\VC6\FLTImport.dll" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(MPI_LOCATE_OPENFLIGHT_API)\lib"

!ELSEIF  "$(CFG)" == "FLTImportDLL - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug DLL"
# PROP BASE Intermediate_Dir "Debug DLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\sdk\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "FLTIMPORTDLL_EXPORTS" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "FLTIMPORTDLL_EXPORTS" /D "NIPLUGINDLL_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 mgapilib.lib mgdd.lib NiOpenFlight.lib NiPluginToolkit10D.lib NiStandardSharedData10D.lib NiOptimization10D.lib NiMain10D.lib NiSystem10D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\ToolPlugins\FLTImportDLL.dld" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\DebugDLL" /libpath:"C:\Program Files\Multigen-Paradigm\lib"
# ADD LINK32 mgapilib.lib mgdd.lib NiOpenFlight12VC60D.lib NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib NiOptimization12VC60D.lib NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib user32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\SDK\Win32\ToolPlugins\Lib\VC6\FLTImport.dld" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(MPI_LOCATE_OPENFLIGHT_API)\lib"

!ENDIF 

# Begin Target

# Name "FLTImportDLL - Win32 Release DLL"
# Name "FLTImportDLL - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\FLTImportDialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\FLTImportDLL.cpp
# End Source File
# Begin Source File

SOURCE=..\..\FLTImportDLL.rc
# End Source File
# Begin Source File

SOURCE=..\..\FLTImportPlugin.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\FLTImportDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\FLTImportPlugin.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\resource.h
# End Source File
# End Group
# End Target
# End Project
