# Microsoft Developer Studio Project File - Name="NiMilesAudio" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiMilesAudio - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiMilesAudio.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiMilesAudio.mak" CFG="NiMilesAudio - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiMilesAudio - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMilesAudio - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMilesAudio - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiMilesAudio - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiMilesAudio - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMilesAudio - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMilesAudio - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMilesAudio - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiMilesAudio - Win32 Release"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "NDEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Debug"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "_DEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Release DLL"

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
CPP=cl.exe
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIMILESAUDIODLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIAUDIO_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 mss32.lib NiSystem12VC60.lib NiMain12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiMilesAudio12VC60.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiMilesAudio12VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(MILES_PATH)\lib"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Debug DLL"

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
CPP=cl.exe
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIMILESAUDIODLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIAUDIO_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 mss32.lib NiSystem12VC60D.lib NiMain12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiMilesAudio12VC60D.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiMilesAudio12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(MILES_PATH)\lib"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseMemoryLib"
# PROP BASE Intermediate_Dir "ReleaseMemoryLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLib"
# PROP Intermediate_Dir "ReleaseMemoryLib"
# PROP Target_Dir ""
MTL=midl.exe
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\Src\NiMain" /I "..\..\..\..\Src\NiMain\Win32" /I "..\..\..\..\Src\NiSystem" /I "..\..\..\..\Src\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "NDEBUG" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\MilesSoundSystem\NiAudio.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugMemoryLib"
# PROP BASE Intermediate_Dir "DebugMemoryLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLib"
# PROP Intermediate_Dir "DebugMemoryLib"
# PROP Target_Dir ""
MTL=midl.exe
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\Src\NiMain" /I "..\..\..\..\Src\NiMain\Win32" /I "..\..\..\..\Src\NiSystem" /I "..\..\..\..\Src\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "_DEBUG" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\DebugLib\MilesSoundSystem\NiAudio.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseProfileLib"
# PROP BASE Intermediate_Dir "ReleaseProfileLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLib"
# PROP Intermediate_Dir "ReleaseProfileLib"
# PROP Target_Dir ""
MTL=midl.exe
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\Src\NiMain" /I "..\..\..\..\Src\NiMain\Win32" /I "..\..\..\..\Src\NiSystem" /I "..\..\..\..\Src\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "NDEBUG" /D "STRICT" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\MilesSoundSystem\NiAudio.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMilesAudio - Win32 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "VTuneLib"
# PROP BASE Intermediate_Dir "VTuneLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLib"
# PROP Intermediate_Dir "VTuneLib"
# PROP Target_Dir ""
MTL=midl.exe
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\Src\NiMain" /I "..\..\..\..\Src\NiMain\Win32" /I "..\..\..\..\Src\NiSystem" /I "..\..\..\..\Src\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /I "..\.." /I "..\..\.." /I "..\..\..\..\NiMain" /I "..\..\..\..\NiMain\Win32" /I "..\..\..\..\NiSystem" /I "..\..\..\..\NiSystem\Win32" /I "$(MILES_PATH)\include" /D "NDEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiMilesAudioPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\MilesSoundSystem\NiAudio.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiMilesAudio.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAudio headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiMilesAudio - Win32 Release"
# Name "NiMilesAudio - Win32 Debug"
# Name "NiMilesAudio - Win32 Release DLL"
# Name "NiMilesAudio - Win32 Debug DLL"
# Name "NiMilesAudio - Win32 Release NiMemory"
# Name "NiMilesAudio - Win32 Debug NiMemory"
# Name "NiMilesAudio - Win32 Release NiProfile"
# Name "NiMilesAudio - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\NiAudioListener.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioSource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioPCH.cpp
# ADD CPP /Yc
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesListener.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesSource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiProviderInfo.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\NiAudio.h
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioListener.h
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioSource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\NiAudioSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudio.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesAudioSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesListener.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMilesSource.h
# End Source File
# Begin Source File

SOURCE=..\..\NiProviderInfo.h
# End Source File
# End Group
# End Target
# End Project
