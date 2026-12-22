# Microsoft Developer Studio Project File - Name="FullBuild" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Generic Project" 0x010a

CFG=FullBuild - Win32 DX8 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "D3DShaderLibs.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "D3DShaderLibs.mak" CFG="FullBuild - Win32 DX8 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "FullBuild - Win32 DX8 Debug" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Debug DLL" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Debug NiMemory" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Release" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Release DLL" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Release NiMemory" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 Release NiProfile" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX8 VTune" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Debug" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Debug DLL" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Debug NiMemory" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Release" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Release DLL" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Release NiMemory" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 Release NiProfile" (based on "Win32 (x86) Generic Project")
!MESSAGE "FullBuild - Win32 DX9 VTune" (based on "Win32 (x86) Generic Project")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
MTL=midl.exe

!IF  "$(CFG)" == "FullBuild - Win32 DX8 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX8"
# PROP BASE Intermediate_Dir "DebugLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX8"
# PROP BASE Intermediate_Dir "DebugDLLDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "FullBuild___Win32_DX8_Debug_NiMemory"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX8_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX8"
# PROP Intermediate_Dir "DebugMemoryLibDX8"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX8"
# PROP BASE Intermediate_Dir "ReleaseLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX8"
# PROP BASE Intermediate_Dir "ReleaseDLLDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX8_Release_NiMemory"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX8_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX8"
# PROP Intermediate_Dir "ReleaseMemoryLibDX8"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX8_Release_NiProfile"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX8_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX8"
# PROP Intermediate_Dir "ReleaseProfileLibDX8"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX8 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX8_VTune"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX8_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX8"
# PROP Intermediate_Dir "VTuneLibDX8"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX9"
# PROP BASE Intermediate_Dir "DebugLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX9"
# PROP BASE Intermediate_Dir "DebugDLLDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "FullBuild___Win32_DX9_Debug_NiMemory"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX9_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX9"
# PROP Intermediate_Dir "DebugMemoryLibDX9"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX9"
# PROP BASE Intermediate_Dir "ReleaseLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX9"
# PROP BASE Intermediate_Dir "ReleaseDLLDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ""
# PROP Intermediate_Dir ""
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX9_Release_NiMemory"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX9_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX9"
# PROP Intermediate_Dir "ReleaseMemoryLibDX9"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX9_Release_NiProfile"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX9_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX9"
# PROP Intermediate_Dir "ReleaseProfileLibDX9"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "FullBuild - Win32 DX9 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "FullBuild___Win32_DX9_VTune"
# PROP BASE Intermediate_Dir "FullBuild___Win32_DX9_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX9"
# PROP Intermediate_Dir "VTuneLibDX9"
# PROP Target_Dir ""

!ENDIF 

# Begin Target

# Name "FullBuild - Win32 DX8 Debug"
# Name "FullBuild - Win32 DX8 Debug DLL"
# Name "FullBuild - Win32 DX8 Debug NiMemory"
# Name "FullBuild - Win32 DX8 Release"
# Name "FullBuild - Win32 DX8 Release DLL"
# Name "FullBuild - Win32 DX8 Release NiMemory"
# Name "FullBuild - Win32 DX8 Release NiProfile"
# Name "FullBuild - Win32 DX8 VTune"
# Name "FullBuild - Win32 DX9 Debug"
# Name "FullBuild - Win32 DX9 Debug DLL"
# Name "FullBuild - Win32 DX9 Debug NiMemory"
# Name "FullBuild - Win32 DX9 Release"
# Name "FullBuild - Win32 DX9 Release DLL"
# Name "FullBuild - Win32 DX9 Release NiMemory"
# Name "FullBuild - Win32 DX9 Release NiProfile"
# Name "FullBuild - Win32 DX9 VTune"
# End Target
# End Project
