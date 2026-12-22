# Microsoft Developer Studio Project File - Name="NiPNGReader" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiPNGReader - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiPNGReader.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiPNGReader.mak" CFG="NiPNGReader - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiPNGReader - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPNGReader - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPNGReader - Win32 Release DLL" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPNGReader - Win32 Debug DLL" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiPNGReader - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLib"
# PROP Intermediate_Dir "ReleaseLib"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "_MBCS" /D "_LIB" /D "STRICT" /D "WIN32" /D "NDEBUG" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiPNGReader.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPNGReader headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPNGReader - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLib"
# PROP Intermediate_Dir "DebugLib"
# PROP Target_Dir ""
MTL=midl.exe
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /GZ /c
# SUBTRACT CPP /u
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiPNGReader.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPNGReader headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPNGReader - Win32 Release DLL"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\sdk\WIN32" /I "..\..\..\Tools\ThirdParty\LibPNG\lpng128" /I "..\..\..\Tools\ThirdParty\ZLib\zlib122" /D "_MBCS" /D "_LIB" /D "STRICT" /D "NIMAIN_IMPORT" /D "WIN32" /D "NDEBUG" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "_MBCS" /D "_LIB" /D "STRICT" /D "NIMAIN_IMPORT" /D "WIN32" /D "NDEBUG" /D "NISYSTEM_IMPORT" /YX /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseDLL\NiPNGReader.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiPNGReader.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPNGReader headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPNGReader - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /ZI /Od /I ".\\" /I "..\\" /I "..\..\..\sdk\WIN32" /I "..\..\..\Tools\ThirdParty\LibPNG\lpng128" /I "..\..\..\Tools\ThirdParty\ZLib\zlib122" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# SUBTRACT BASE CPP /u
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\sdk\Win32\Include" /I "..\..\..\..\ThirdPartyCode\LibPNG\lpng128" /I "..\..\..\..\ThirdPartyCode\ZLib\zlib122" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /YX /FD /GZ /c
# SUBTRACT CPP /u
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugDLL\NiPNGReader.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiPNGReader.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPNGReader headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiPNGReader - Win32 Release"
# Name "NiPNGReader - Win32 Debug"
# Name "NiPNGReader - Win32 Release DLL"
# Name "NiPNGReader - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NiPNGReader.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\NiPNGReader.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# End Group
# End Target
# End Project
