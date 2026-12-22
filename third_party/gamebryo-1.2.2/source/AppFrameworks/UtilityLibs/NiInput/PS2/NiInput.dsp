# Microsoft Developer Studio Project File - Name="NiInput" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiInput - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiInput.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiInput.mak" CFG="NiInput - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiInput - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiInput - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiInput___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiInput___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "./" /I "./.." /I "../../../../sdk/PS2/Include/" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\PS2\Lib\DebugGNU\NiInput.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=attrib       /S       -R       ..\..\..\..\sdk\PS2\Include\*      	copy       ..\Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       ..\Ni*.inl       ..\..\..\..\sdk\PS2\Include\  	copy       Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       Ni*.inl       ..\..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiInput___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiInput___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "./" /I "./.." /I "../../../../sdk/PS2/Include/" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\PS2\Lib\ReleaseGNU\NiInput.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=attrib       /S       -R       ..\..\..\..\sdk\PS2\Include\*      	copy       ..\Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       ..\Ni*.inl       ..\..\..\..\sdk\PS2\Include\  	copy       Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       Ni*.inl       ..\..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiInput___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiInput___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "../../../sdk/PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "./" /I "./.." /I "../../../../sdk/PS2/Include/" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiInput.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\PS2\Lib\NiProfileGNU\NiInput.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=attrib       /S       -R       ..\..\..\..\sdk\PS2\Include\*      	copy       ..\Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       ..\Ni*.inl       ..\..\..\..\sdk\PS2\Include\  	copy       Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       Ni*.inl       ..\..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiInput___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiInput___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "../../../sdk/PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "./" /I "./.." /I "../../../../sdk/PS2/Include/" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiInput.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\PS2\Lib\SnProfileGNU\NiInput.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=attrib       /S       -R       ..\..\..\..\sdk\PS2\Include\*      	copy       ..\Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       ..\Ni*.inl       ..\..\..\..\sdk\PS2\Include\  	copy       Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       Ni*.inl       ..\..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiInput___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiInput___Win32_PS2_EE_DebugMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I ".." /I "../../../sdk/PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "./" /I "./.." /I "../../../../sdk/PS2/Include/" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /D "NI_USE_MEMORY_MANAGEMENT" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiInput.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiInput.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=attrib       /S       -R       ..\..\..\..\sdk\PS2\Include\*      	copy       ..\Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       ..\Ni*.inl       ..\..\..\..\sdk\PS2\Include\  	copy       Ni*.h       ..\..\..\..\sdk\PS2\Include\      	copy       Ni*.inl       ..\..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiInput - Win32 PS2 EE Debug"
# Name "NiInput - Win32 PS2 EE Release"
# Name "NiInput - Win32 PS2 EE NiProfile"
# Name "NiInput - Win32 PS2 EE SnProfile"
# Name "NiInput - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiAction.cpp
# End Source File
# Begin Source File

SOURCE=..\NiActionMap.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputDevice.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputGamePad.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputKeyboard.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputMouse.cpp
# End Source File
# Begin Source File

SOURCE=.\NiInputPS2GamePad.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\NiPS2InputSystem.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiAction.h
# End Source File
# Begin Source File

SOURCE=..\NiActionData.h
# End Source File
# Begin Source File

SOURCE=..\NiActionMap.h
# End Source File
# Begin Source File

SOURCE=..\NiInput.h
# End Source File
# Begin Source File

SOURCE=.\NiInput_PS2.h
# End Source File
# Begin Source File

SOURCE=..\NiInputDevice.h
# End Source File
# Begin Source File

SOURCE=..\NiInputErr.h
# End Source File
# Begin Source File

SOURCE=..\NiInputGamePad.h
# End Source File
# Begin Source File

SOURCE=..\NiInputKeyboard.h
# End Source File
# Begin Source File

SOURCE=..\NiInputLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiInputMouse.h
# End Source File
# Begin Source File

SOURCE=.\NiInputPS2GamePad.h
# End Source File
# Begin Source File

SOURCE=..\NiInputSystem.h
# End Source File
# Begin Source File

SOURCE=.\NiPS2InputSystem.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiAction.inl
# End Source File
# Begin Source File

SOURCE=..\NiActionData.inl
# End Source File
# Begin Source File

SOURCE=..\NiActionMap.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputDevice.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputGamePad.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputKeyboard.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputMouse.inl
# End Source File
# Begin Source File

SOURCE=.\NiInputPS2GamePad.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputSystem.inl
# End Source File
# Begin Source File

SOURCE=.\NiPS2InputSystem.inl
# End Source File
# End Group
# End Target
# End Project
