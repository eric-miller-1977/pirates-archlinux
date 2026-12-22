# Microsoft Developer Studio Project File - Name="NiCameraController" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiCameraController - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiCameraController.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiCameraController.mak" CFG="NiCameraController - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiCameraController - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCameraController - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCameraController - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCameraController - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiCameraController - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCameraController___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiCameraController___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "../../../../../sdk/PS2/Include" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NiCameraController - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCameraController___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiCameraController___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "../../../../../sdk/PS2/Include" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NiCameraController - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCameraController___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiCameraController___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "../../../../../sdk/PS2/Include" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiCameraController.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NiCameraController - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCameraController___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiCameraController___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "../../../../../sdk/PS2/Include" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiCameraController.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /D:SN_TARGET_PS2

!ENDIF 

# Begin Target

# Name "NiCameraController - Win32 PS2 EE Debug"
# Name "NiCameraController - Win32 PS2 EE Release"
# Name "NiCameraController - Win32 PS2 EE NiProfile"
# Name "NiCameraController - Win32 PS2 EE SnProfile"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiCameraCollisionManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCameraController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCameraControllerUI.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiCameraCollisionManager.h
# End Source File
# Begin Source File

SOURCE=..\NiCameraController.h
# End Source File
# Begin Source File

SOURCE=..\NiCameraControllerUI.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiCameraController.inl
# End Source File
# Begin Source File

SOURCE=..\NiCameraControllerUI.inl
# End Source File
# End Group
# End Target
# End Project
