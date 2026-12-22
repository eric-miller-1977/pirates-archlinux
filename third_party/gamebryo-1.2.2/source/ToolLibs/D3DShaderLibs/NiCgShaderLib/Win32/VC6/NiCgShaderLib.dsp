# Microsoft Developer Studio Project File - Name="NiCgShaderLib" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiCgShaderLib - Win32 DX8 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiCgShaderLib.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiCgShaderLib.mak" CFG="NiCgShaderLib - Win32 DX8 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiCgShaderLib - Win32 DX8 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX8 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCgShaderLib - Win32 DX9 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Release"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/ReleaseLib/NiCgShaderLib.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Debug"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /ZI /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/DebugLib/NiCgShaderLib.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Release DLL"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiCgShaderLib_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NICGSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"../../../sdk/Win32/ReleaseDLL/NiCgShaderLib12VC60.dll" /libpath:"..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib NiDX8Renderer12VC60.lib cg.lib cgD3D8.lib advapi32.lib gdi32.lib user32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiCgShaderLibDX812VC60.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiCgShaderLibDX812VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(CG_LIB_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Debug DLL"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiCgShaderLib_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NICGSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"../../../sdk/Win32/DebugDLL/NiCgShaderLib12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib NiDX8Renderer12VC60D.lib cg.lib cgD3D8.lib advapi32.lib gdi32.lib user32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiCgShaderLibDX812VC60D.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiCgShaderLibDX812VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(CG_LIB_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Release"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Debug"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Release DLL"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiCgShaderLib_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NICGSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib /nologo /dll /machine:I386 /out:"..\..\..\sdk\Win32\ReleaseDLL\NiCgShaderLibDX912VC60.lib" /libpath:"..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib NiDX9Renderer12VC60.lib cg.lib cgD3D9.lib advapi32.lib gdi32.lib user32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiCgShaderLibDX912VC60.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiCgShaderLibDX912VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(CG_LIB_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Debug DLL"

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
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiCgShaderLib_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NICGSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\sdk\Win32\DebugDLL\NiCgShaderLibDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib NiDX9Renderer12VC60D.lib cg.lib cgD3D9.lib advapi32.lib gdi32.lib user32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiCgShaderLibDX912VC60D.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiCgShaderLibDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(CG_LIB_PATH)"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX9_VTune"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX9_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX9"
# PROP Intermediate_Dir "VTuneLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /Zi /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX8_Debug_NiMemory"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX8_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX8"
# PROP Intermediate_Dir "DebugMemoryLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiCgShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX9_Debug_NiMemory"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX9_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX9"
# PROP Intermediate_Dir "DebugMemoryLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NiCgShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX8_VTune"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX8_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX8"
# PROP Intermediate_Dir "VTuneLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /Zi /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX8_Release_NiMemory"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX8_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX8"
# PROP Intermediate_Dir "ReleaseMemoryLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX9_Release_NiMemory"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX9_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX9"
# PROP Intermediate_Dir "ReleaseMemoryLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX8 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX8_Release_NiProfile"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX8_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX8"
# PROP Intermediate_Dir "ReleaseProfileLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NIPROFILE" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiCgShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCgShaderLib - Win32 DX9 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiCgShaderLib___Win32_DX9_Release_NiProfile"
# PROP BASE Intermediate_Dir "NiCgShaderLib___Win32_DX9_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX9"
# PROP Intermediate_Dir "ReleaseProfileLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NiCgShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "$(CG_INC_PATH)" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NIPROFILE" /Yu"NiCgShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCgShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiCgShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCgShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NiCgShaderLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiCgShaderLib - Win32 DX8 Debug"
# Name "NiCgShaderLib - Win32 DX8 Debug DLL"
# Name "NiCgShaderLib - Win32 DX8 Debug NiMemory"
# Name "NiCgShaderLib - Win32 DX8 Release"
# Name "NiCgShaderLib - Win32 DX8 Release DLL"
# Name "NiCgShaderLib - Win32 DX8 Release NiMemory"
# Name "NiCgShaderLib - Win32 DX8 Release NiProfile"
# Name "NiCgShaderLib - Win32 DX8 VTune"
# Name "NiCgShaderLib - Win32 DX9 Debug"
# Name "NiCgShaderLib - Win32 DX9 Debug DLL"
# Name "NiCgShaderLib - Win32 DX9 Release"
# Name "NiCgShaderLib - Win32 DX9 Release DLL"
# Name "NiCgShaderLib - Win32 DX9 Debug NiMemory"
# Name "NiCgShaderLib - Win32 DX9 Release NiMemory"
# Name "NiCgShaderLib - Win32 DX9 Release NiProfile"
# Name "NiCgShaderLib - Win32 DX9 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NiCgShaderContext.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLib.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLibPCH.cpp
# ADD CPP /Yc"NiCgShaderLibPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLibSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DCgPixelShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DCgVertexShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCgObj.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\NiCgHeaders.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderContext.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLib.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLibPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLibSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCgShaderLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DCgPixelShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DCgVertexShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCg.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCgObj.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiD3DCgPixelShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DCgVertexShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCg.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorCgObj.inl
# End Source File
# End Group
# End Target
# End Project
