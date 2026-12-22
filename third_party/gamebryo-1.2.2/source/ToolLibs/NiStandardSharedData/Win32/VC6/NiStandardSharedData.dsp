# Microsoft Developer Studio Project File - Name="NiStandardSharedData" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=NiStandardSharedData - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiStandardSharedData.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiStandardSharedData.mak" CFG="NiStandardSharedData - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiStandardSharedData - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiStandardSharedData - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiStandardSharedData - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiStandardSharedData - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\NiExportPlatformGeometry" /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiControllerExtractor12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\ReleaseDLL\NiStandardSharedData12VC60.dll" /libpath:"..\..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiPluginToolkit12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiControllerExtractor12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"ReleaseLib/NiStandardSharedData12VC60.dll"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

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
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\Win32" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiExportPlatformGeometry" /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiControllerExtractor12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DebugDLL\NiStandardSharedData12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiPluginToolkit12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiControllerExtractor12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"DebugLib/NiStandardSharedData12VC60D.dll" /pdbtype:sept
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\NiExportPlatformGeometry" /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiControllerExtractor12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\ReleaseDLL\NiStandardSharedData12VC60.dll" /libpath:"..\..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiPluginToolkit12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiSystem12VC60.lib NiControllerExtractor12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiStandardSharedData12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiStandardSharedData12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiStandardSharedData headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\..\..\..\sdk\Win32" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiExportPlatformGeometry" /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "STRICT" /D "NISTANDARDSHAREDDATA_EXPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiPluginToolkit12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiControllerExtractor12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DebugDLL\NiStandardSharedData12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiPluginToolkit12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiSystem12VC60D.lib NiControllerExtractor12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiStandardSharedData12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiStandardSharedData12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiStandardSharedData headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiStandardSharedData - Win32 Release"
# Name "NiStandardSharedData - Win32 Debug"
# Name "NiStandardSharedData - Win32 Release DLL"
# Name "NiStandardSharedData - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Group "Shared Data - Source"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\..\NiControllerExtractorSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExporterOptionsSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ReadbackSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiRendererSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGraphSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiTimerSharedData.cpp

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Group "Shared Data - Headers"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\..\NiControllerExtractorSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiExporterOptionsSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPS2ReadbackSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2CBData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiPSX2CBData.inl

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiRendererSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiSceneGraphSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiTimerSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiStandardSharedData.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\NiStandardSharedDataLibType.h

!IF  "$(CFG)" == "NiStandardSharedData - Win32 Release"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Release DLL"

!ELSEIF  "$(CFG)" == "NiStandardSharedData - Win32 Debug DLL"

!ENDIF 

# End Source File
# End Group
# End Target
# End Project
