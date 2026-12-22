# Microsoft Developer Studio Project File - Name="NiApplication" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiApplication - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiApplication.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiApplication.mak" CFG="NiApplication - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiApplication - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Release DLL" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Debug DLL" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiApplication - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiApplication - Win32 Release"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Debug"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /GZ /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Release DLL"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\sdk\Win32" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIDX7_IMPORT" /D "NIDX8_IMPORT" /D "NIHAVOK_IMPORT" /D "NIMAIN_IMPORT" /D "NIOPENGL_IMPORT" /D "NIPORTAL_IMPORT" /D "NISOUND_IMPORT" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NIINPUT_IMPORT" /D "NIAUDIO_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "NIHAVOK_IMPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NISYSTEM_IMPORT" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseDLL\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Debug DLL"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /ZI /Od /I ".\\" /I "..\\" /I "..\..\..\sdk\WIN32" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIDX7_IMPORT" /D "NIDX8_IMPORT" /D "NIHAVOK_IMPORT" /D "NIMAIN_IMPORT" /D "NIOPENGL_IMPORT" /D "NIPORTAL_IMPORT" /D "NISOUND_IMPORT" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NIINPUT_IMPORT" /D "NIAUDIO_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "NIHAVOK_IMPORT" /D "NIMAIN_IMPORT" /D "NIPORTAL_IMPORT" /D "NISYSTEM_IMPORT" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /GZ /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugDLL\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Release NiMemory"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NI_RELEASE_MODE_LOGGING" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Debug NiMemory"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\sdk\WIN32" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /GZ /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 Release NiProfile"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiApplication - Win32 VTune"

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
LINK32=link.exe
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\sdk\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /Yu"NiApplicationPCH.h" /FD /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiApplication.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiApplication.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiApplication headers to SDK
PostBuild_Cmds=copy ..\..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\*.inl ..\..\..\..\sdk\Win32\Include	copy ..\*.h ..\..\..\..\sdk\Win32\Include	copy ..\*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiApplication - Win32 Release"
# Name "NiApplication - Win32 Debug"
# Name "NiApplication - Win32 Release DLL"
# Name "NiApplication - Win32 Debug DLL"
# Name "NiApplication - Win32 Release NiMemory"
# Name "NiApplication - Win32 Debug NiMemory"
# Name "NiApplication - Win32 Release NiProfile"
# Name "NiApplication - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\NiApplication.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiApplicationPCH.cpp
# ADD CPP /Yc"NiApplicationPCH.h"
# End Source File
# Begin Source File

SOURCE=..\NiAppMain.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAppWindow.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCommand.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\NiDX8Select.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDX9Select.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFrameRate.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTurret.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\NiApplication.h
# End Source File
# Begin Source File

SOURCE=..\..\NiApplicationPCH.h
# End Source File
# Begin Source File

SOURCE=..\NiAppWindow.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCommand.h
# End Source File
# Begin Source File

SOURCE=..\NiDX8Select.h
# End Source File
# Begin Source File

SOURCE=..\NiDX9Select.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFrameRate.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTurret.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# Begin Source File

SOURCE=..\..\NiApplication.inl
# End Source File
# Begin Source File

SOURCE=..\NiAppWindow.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFrameRate.inl
# End Source File
# End Group
# End Target
# End Project
