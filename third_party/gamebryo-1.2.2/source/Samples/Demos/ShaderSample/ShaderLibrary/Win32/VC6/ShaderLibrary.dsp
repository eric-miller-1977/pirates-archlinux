# Microsoft Developer Studio Project File - Name="ShaderLibrary" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=ShaderLibrary - Win32 DX8 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ShaderLibrary.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ShaderLibrary.mak" CFG="ShaderLibrary - Win32 DX8 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ShaderLibrary - Win32 DX8 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "ShaderLibrary - Win32 DX8 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "ShaderLibrary - Win32 DX8 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "ShaderLibrary - Win32 DX8 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "ShaderLibrary - Win32 DX9 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "ShaderLibrary - Win32 DX9 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "ShaderLibrary - Win32 DX9 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "ShaderLibrary - Win32 DX9 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "ShaderLibrary - Win32 DX8 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX8"
# PROP BASE Intermediate_Dir "ReleaseLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLibDX8"
# PROP Intermediate_Dir "ReleaseLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /Yu"ShaderLibraryPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_LIB" /D "STRICT" /D "_DX8" /YX /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/ReleaseLib/ShaderLibrary.lib"
# ADD LIB32 /nologo /out:"..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\ShaderLibraryDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\sdk\Win32\Include mkdir ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLib.h ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLibType.h ..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX8 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX8"
# PROP BASE Intermediate_Dir "DebugLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLibDX8"
# PROP Intermediate_Dir "DebugLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /ZI /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /Yu"ShaderLibraryPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_LIB" /D "STRICT" /D "_DX8" /YX /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/DebugLib/ShaderLibrary.lib"
# ADD LIB32 /nologo /out:"..\..\..\sdk\Win32\Lib\VC6\DebugLib\ShaderLibraryDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\sdk\Win32\Include mkdir ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLib.h ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLibType.h ..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX8 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX8"
# PROP BASE Intermediate_Dir "ReleaseDLLDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLLDX8"
# PROP Intermediate_Dir "ReleaseDLLDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"ShaderLibraryPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /YX /FD /c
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
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"../../../sdk/Win32/ReleaseDLL/ShaderLibrary12VC60.dll" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX8Renderer12VC60.lib advapi32.lib user32.lib gdi32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\..\sdk\Win32\DLL\ShaderLibraryDX812VC60.nl8" /implib:"..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\ShaderLibraryDX812VC60.lib" /libpath:"..\..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\Gamebryo1.2\sdk\Win32\DLL
TargetName=ShaderLibraryDX812VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6 mkdir ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6	copy "$(TargetDir)\$(TargetName).nl8" ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\ShaderLibrary.nl8
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX8 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX8"
# PROP BASE Intermediate_Dir "DebugDLLDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLLDX8"
# PROP Intermediate_Dir "DebugDLLDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"ShaderLibraryPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /YX /FD /GZ /c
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
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"../../../sdk/Win32/DebugDLL/ShaderLibrary12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX8Renderer12VC60D.lib advapi32.lib user32.lib gdi32.lib /nologo /dll /incremental:no /debug /machine:I386 /out:"..\..\..\..\..\..\sdk\Win32\DLL\ShaderLibraryDX812VC60.dl8" /implib:"..\..\..\sdk\Win32\Lib\VC6\DebugDLL\ShaderLibraryDX812VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\Gamebryo1.2\sdk\Win32\DLL
TargetName=ShaderLibraryDX812VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6 mkdir ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6	copy "$(TargetDir)\$(TargetName).dl8" ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\ShaderLibrary.dl8
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX9 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX9"
# PROP BASE Intermediate_Dir "ReleaseLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLibDX9"
# PROP Intermediate_Dir "ReleaseLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /YX /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\ShaderLibraryDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\ShaderLibraryDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\sdk\Win32\Include mkdir ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLib.h ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLibType.h ..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX9 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX9"
# PROP BASE Intermediate_Dir "DebugLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLibDX9"
# PROP Intermediate_Dir "DebugLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\ShaderLibraryDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\sdk\Win32\Lib\VC6\DebugLib\ShaderLibraryDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\sdk\Win32\Include mkdir ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLib.h ..\..\..\sdk\Win32\Include	copy ..\..\ShaderLibraryLibType.h ..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX9 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX9"
# PROP BASE Intermediate_Dir "ReleaseDLLDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLLDX9"
# PROP Intermediate_Dir "ReleaseDLLDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NISHADERINTERFACE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /YX /FD /c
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
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib /nologo /dll /machine:I386 /out:"..\..\..\sdk\Win32\ReleaseDLL\ShaderLibraryDX912VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX9Renderer12VC60.lib advapi32.lib user32.lib gdi32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\..\sdk\Win32\DLL\ShaderLibraryDX912VC60.nl9" /implib:"..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\ShaderLibraryDX912VC60.lib" /libpath:"..\..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\Gamebryo1.2\sdk\Win32\DLL
TargetName=ShaderLibraryDX912VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6 mkdir ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6	copy "$(TargetDir)\$(TargetName).nl9" ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\ShaderLibrary.nl9
# End Special Build Tool

!ELSEIF  "$(CFG)" == "ShaderLibrary - Win32 DX9 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX9"
# PROP BASE Intermediate_Dir "DebugDLLDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLLDX9"
# PROP Intermediate_Dir "DebugDLLDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SHADERLIBRARYLIB_EXPORT" /D "NISHADERINTERFACE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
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
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\sdk\Win32\DebugDLL\ShaderLibraryDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX9Renderer12VC60D.lib advapi32.lib user32.lib gdi32.lib /nologo /dll /incremental:no /debug /machine:I386 /out:"..\..\..\..\..\..\sdk\Win32\DLL\ShaderLibraryDX912VC60.dl9" /implib:"..\..\..\sdk\Win32\Lib\VC6\DebugDLL\ShaderLibraryDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\Gamebryo1.2\sdk\Win32\DLL
TargetName=ShaderLibraryDX912VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying ShaderLibrary headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6 mkdir ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6	copy "$(TargetDir)\$(TargetName).dl9" ..\..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\ShaderLibrary.dl9
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "ShaderLibrary - Win32 DX8 Release"
# Name "ShaderLibrary - Win32 DX8 Debug"
# Name "ShaderLibrary - Win32 DX8 Release DLL"
# Name "ShaderLibrary - Win32 DX8 Debug DLL"
# Name "ShaderLibrary - Win32 DX9 Release"
# Name "ShaderLibrary - Win32 DX9 Debug"
# Name "ShaderLibrary - Win32 DX9 Release DLL"
# Name "ShaderLibrary - Win32 DX9 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\ShaderLibrary.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderLibraryLib.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderLibraryLibSDM.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\ShaderLibrary.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderLibraryLib.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderLibraryLibLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderLibraryLibSDM.h
# End Source File
# End Group
# Begin Group "Shader Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\AnisoShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\AnisoShader.h
# End Source File
# Begin Source File

SOURCE=..\..\HaloConstants.h
# End Source File
# Begin Source File

SOURCE=..\..\HaloShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\HaloShader.h
# End Source File
# End Group
# End Target
# End Project
