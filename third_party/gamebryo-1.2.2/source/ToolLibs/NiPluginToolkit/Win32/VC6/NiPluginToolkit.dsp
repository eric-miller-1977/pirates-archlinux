# Microsoft Developer Studio Project File - Name="NiPluginToolkit" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=NiPluginToolkit - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiPluginToolkit.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiPluginToolkit.mak" CFG="NiPluginToolkit - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiPluginToolkit - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiPluginToolkit - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiPluginToolkit - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiPluginToolkit - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLib"
# PROP BASE Intermediate_Dir "ReleaseLib"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLib"
# PROP Intermediate_Dir "ReleaseLib"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"ReleaseLib/NiPluginToolkit12VC60.dll" /libpath:"..\..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"ReleaseLib/NiPluginToolkit12VC60.dll"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLib"
# PROP BASE Intermediate_Dir "DebugLib"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLib"
# PROP Intermediate_Dir "DebugLib"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\Win32" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"DebugLib/NiPluginToolkit12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"DebugLib/NiPluginToolkit12VC60D.dll" /pdbtype:sept
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\ReleaseDLL\NiPluginToolkit12VC60.dll" /libpath:"..\..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiPluginToolkit12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiPluginToolkit12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPluginToolkit headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\Win32" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NIPLUGINTOOLKIT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DebugDLL\NiPluginToolkit12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiPluginToolkit12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiPluginToolkit12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPluginToolkit headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiPluginToolkit - Win32 Release"
# Name "NiPluginToolkit - Win32 Debug"
# Name "NiPluginToolkit - Win32 Release DLL"
# Name "NiPluginToolkit - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Group "Shared Data - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiSharedData.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiSharedDataList.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Plugins - Source"

# PROP Default_Filter ""
# Begin Group "Results - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBatchExecutionResult.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExecutionResult.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Dialogs - Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiScriptManagementDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptNameChangeDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptNewFromTemplateDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptSelectionDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiDefaultScriptReader.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiDefaultScriptWriter.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExportPlugin.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExportPluginInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiImportPlugin.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiImportPluginInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiParameterInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPlugin.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginHelpers.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginManager.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfoDialogs.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfoSet.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptTemplateManager.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiViewerPlugin.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiViewerPluginInfo.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiFileFinder.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiFramework.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiInfoDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginToolkitSDM.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiProgressDialog.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiRegistry.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiString.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiStringTokenizer.cpp

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Group "Shared Data - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiSharedData.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiSharedDataList.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Plugins - Headers"

# PROP Default_Filter ""
# Begin Group "Results - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBatchExecutionResult.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExecutionResult.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Dialogs - Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiScriptManagementDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptNameChangeDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptNewFromTemplateDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptSelectionDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiDefaultScriptReader.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiDefaultScriptWriter.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExportPlugin.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExportPluginInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiImportPlugin.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiImportPluginInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiParameterInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPlugin.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginDLLInterface.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginHelpers.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginManager.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfoDialogs.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptInfoSet.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptReader.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptTemplateManager.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiScriptWriter.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiViewerPlugin.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiViewerPluginInfo.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiFileFinder.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiFramework.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiInfoDialog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPluginToolkit.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginToolkitDefinitions.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginToolkitLibType.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPluginToolkitSDM.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiProgressDialog.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiRegistry.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiString.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiStringTokenizer.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiTPtrSet.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\NiPluginToolkit.rc

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\resource.h

!IF  "$(CFG)" == "NiPluginToolkit - Win32 Release"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiPluginToolkit - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# End Target
# End Project
