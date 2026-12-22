# Microsoft Developer Studio Project File - Name="NiPS2Renderer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiPS2Renderer - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiPS2Renderer.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiPS2Renderer.mak" CFG="NiPS2Renderer - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiPS2Renderer - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPS2Renderer - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPS2Renderer - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPS2Renderer - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiPS2Renderer - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiPS2Renderer - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiPS2Renderer___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiPS2Renderer___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPS2Renderer headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir         "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\   	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPS2Renderer - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiPS2Renderer___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiPS2Renderer___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPS2Renderer headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir         "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\   	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPS2Renderer - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiPS2Renderer___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiPS2Renderer___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\Src\NiSystem" /I "..\..\Src\NiSystem\PS2" /I "..\..\Src\NiMain" /I "..\..\Src\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPS2Renderer headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir         "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\   	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPS2Renderer - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiPS2Renderer___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiPS2Renderer___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\Src\NiSystem" /I "..\..\Src\NiSystem\PS2" /I "..\..\Src\NiMain" /I "..\..\Src\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPS2Renderer headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir         "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\   	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiPS2Renderer - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiPS2Renderer___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiPS2Renderer___Win32_PS2_EE_DebugMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I "..\..\Src\NiSystem" /I "..\..\Src\NiSystem\PS2" /I "..\..\Src\NiMain" /I "..\..\Src\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NI_USE_MEMORY_MANAGEMENT" /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiPS2Renderer.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiPS2Renderer headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir         "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\   	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiPS2Renderer - Win32 PS2 EE Debug"
# Name "NiPS2Renderer - Win32 PS2 EE Release"
# Name "NiPS2Renderer - Win32 PS2 EE NiProfile"
# Name "NiPS2Renderer - Win32 PS2 EE SnProfile"
# Name "NiPS2Renderer - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiPS2BltSourceData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2Blur.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2CodeStitch.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2Control.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2Dma.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2DmaPacket.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2FreePriQueue.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2GeometryStreamer.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2GifDma.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackedVertexParams.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackStrips.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData4Bit.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData8Bit.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedBuffers.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedPass.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderedTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2Renderer.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2RendererSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2ScreenPoly.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2ScreenShot.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2SourceTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2TextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2ThreePassTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2UsedVramMap.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VertexFormat.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VifDma.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramBltTxfr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramSrcTxfr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramTxfr.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiPS2ADRegister.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2BltSourceData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2CodeStitch.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Control.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Dma.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2DmaPacket.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2DmaTag.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Dvpasm.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2FreePriQueue.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2GeometryStreamer.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2GifDma.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2GifTag.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Global.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Macros.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackedVertexParams.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackStrips.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData4Bit.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData8Bit.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedBuffers.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedPass.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderedTextureData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2Renderer.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2RendererSDM.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2SourceTextureData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2SourceVertexParams.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2TextureData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2ThreePassTextureData.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2TransferArgs.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2UsedVramMap.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VertexFormat.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VifCode.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VifDma.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramBltTxfr.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramManager.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramSrcTxfr.h
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramTxfr.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "VU Assembly Files"

# PROP Default_Filter "dsm"
# Begin Source File

SOURCE=..\NiClip.dsm
# End Source File
# Begin Source File

SOURCE=..\NiFog.dsm
# End Source File
# Begin Source File

SOURCE=..\NiLights.dsm
# End Source File
# Begin Source File

SOURCE=..\NiLines.dsm
# End Source File
# Begin Source File

SOURCE=..\NiParticle.dsm
# End Source File
# Begin Source File

SOURCE=..\NiPreamble.dsm
# End Source File
# Begin Source File

SOURCE=..\NiProject.dsm
# End Source File
# Begin Source File

SOURCE=..\NiSkin.dsm
# End Source File
# Begin Source File

SOURCE=..\NiSphereMap.dsm
# End Source File
# Begin Source File

SOURCE=..\NiSwap.dsm
# End Source File
# Begin Source File

SOURCE=..\NiTexTrans.dsm
# End Source File
# Begin Source File

SOURCE=..\NiUncompress.dsm
# End Source File
# Begin Source File

SOURCE=..\NiVifInit.dsm
# End Source File
# End Group
# Begin Group "EE Assembly Files"

# PROP Default_Filter "s"
# Begin Source File

SOURCE=..\NiPackStrips.s
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiPS2ADRegister.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2BltSourceData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2CodeStitch.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2Control.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2Dma.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2DmaPacket.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2DmaTag.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2FreePriQueue.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2GifDma.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2GifTag.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackedVertexParams.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2PackStrips.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2PaletteData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedBuffers.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2PrePackedPass.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2RenderedTextureData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2Renderer.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2SourceTextureData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2TextureData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2ThreePassTextureData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2UsedVramMap.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VertexFormat.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VifCode.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VifDma.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramBltTxfr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramManager.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramSrcTxfr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPS2VramTxfr.inl
# End Source File
# End Group
# End Target
# End Project
