# Microsoft Developer Studio Project File - Name="NifViewer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=NifViewer - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NifViewer.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NifViewer.mak" CFG="NifViewer - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NifViewer - Win32 PS2 EE Debug" (based on "Win32 (x86) Console Application")
!MESSAGE "NifViewer - Win32 PS2 EE Release" (based on "Win32 (x86) Console Application")
!MESSAGE "NifViewer - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Console Application")
!MESSAGE "NifViewer - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Console Application")
!MESSAGE "NifViewer - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NifViewer - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifViewer___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NifViewer___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include/" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiApplication.lib NiInput.lib NiParticle.lib NiOldParticle.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugGNU\NifViewer.elf" /libpath:"../../../../sdk/PS2/Lib/DebugGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NifViewer - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifViewer___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NifViewer___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include/" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 libdev.a libpkt.a libdma.a NiApplication.lib NiInput.lib NiParticle.lib NiOldParticle.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\NifViewer.elf" /libpath:"../../../../sdk/PS2/Lib/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ELSEIF  "$(CFG)" == "NifViewer - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifViewer___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NifViewer___Win32_PS2_EE_SnProfile"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I "../../../sdk/PS2" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include/" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiApplication.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libdev.a libpkt.a libgraph.a libdma.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\NifViewer.elf" /libpath:"../../../sdk/PS2/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused
# ADD LINK32 libdev.a libpkt.a libdma.a NiApplication.lib NiInput.lib NiParticle.lib NiOldParticle.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /debug /machine:IX86 /out:"SnProfileGNU\NifViewer.elf" /libpath:"../../../../sdk/PS2/Lib/SnProfileGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NifViewer - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifViewer___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NifViewer___Win32_PS2_EE_DebugMemory"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../sdk/PS2" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include/" /I ".." /D "NI_USE_MEMORY_MANAGEMENT" /D "SN_TARGET_PS2" /D "PS2" /D "_DEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiApplication.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugGNU\NifViewer.elf" /libpath:"../../../sdk/PS2/DebugGNU" /D:SN_TARGET_PS2
# ADD LINK32 NiApplication.lib NiInput.lib NiParticle.lib NiOldParticle.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /debug /machine:IX86 /out:"DebugMemoryGNU\NifViewer.elf" /libpath:"../../../../sdk/PS2/Lib/DebugMemoryGNU" /D:SN_TARGET_PS2

!ELSEIF  "$(CFG)" == "NifViewer - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NifViewer___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NifViewer___Win32_PS2_EE_NiProfile"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../sdk/PS2" /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I "../../../../sdk/PS2/Include/" /I ".." /D "SN_TARGET_PS2" /D "PS2" /D "NDEBUG" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiApplication.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libdev.a libpkt.a libgraph.a libdma.a /nologo /pdb:none /machine:IX86 /out:"ReleaseGNU\NifViewer.elf" /libpath:"../../../sdk/PS2/ReleaseGNU" /D:SN_TARGET_PS2 -s -strip-unused
# ADD LINK32 libdev.a libpkt.a libdma.a NiApplication.lib NiInput.lib NiParticle.lib NiOldParticle.lib NiCollision.lib NiPortal.lib NiAnimation.lib NiPS2Renderer.lib NiMain.lib NiSystem.lib libsn.a libcdvd.a libpad.a libgraph.a /nologo /pdb:none /machine:IX86 /out:"NiProfileGNU\NifViewer.elf" /libpath:"../../../../sdk/PS2/Lib/NiProfileGNU" /D:SN_TARGET_PS2 -s -strip-unused -Wl,-strip-unused-data

!ENDIF 

# Begin Target

# Name "NifViewer - Win32 PS2 EE Debug"
# Name "NifViewer - Win32 PS2 EE Release"
# Name "NifViewer - Win32 PS2 EE SnProfile"
# Name "NifViewer - Win32 PS2 EE DebugMemory"
# Name "NifViewer - Win32 PS2 EE NiProfile"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiConsole.cpp
# End Source File
# Begin Source File

SOURCE=..\NifViewer.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMenu.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStats.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTextureBrowser.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTGAWriter.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;inl"
# Begin Source File

SOURCE=..\NiConsole.h
# End Source File
# Begin Source File

SOURCE=..\NifViewer.h
# End Source File
# Begin Source File

SOURCE=..\NiMenu.h
# End Source File
# Begin Source File

SOURCE=..\NiStats.h
# End Source File
# Begin Source File

SOURCE=..\NiTextureBrowser.h
# End Source File
# Begin Source File

SOURCE=..\NiTGAWriter.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\..\..\sdk\PS2\app.cmd
# End Source File
# Begin Source File

SOURCE=.\cmdline.txt
# End Source File
# Begin Source File

SOURCE=.\crt0.s
# End Source File
# Begin Source File

SOURCE=.\ps2.lk
# End Source File
# End Target
# End Project
