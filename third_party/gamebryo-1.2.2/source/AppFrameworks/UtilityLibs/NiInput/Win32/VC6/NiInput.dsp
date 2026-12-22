# Microsoft Developer Studio Project File - Name="NiInput" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiInput - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiInput.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiInput.mak" CFG="NiInput - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiInput - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiInput - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiInput - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiInput - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiInput - Win32 Release"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MT /W3 /GR /GX /O2 /I "..\..\sdk" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Debug"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /Gm /GR /GX /Zi /Od /I "..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiInputDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIINPUT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiInput12VC60.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiInput12VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NiInputDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIINPUT_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NiInput12VC60D.dll" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiInput12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Release NiMemory"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /Fp"" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiInput.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Debug NiMemory"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /Fp"" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiInput.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 Release NiProfile"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /Fp"" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiInput.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiInput - Win32 VTune"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /Fp"" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\\" /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NI_USE_PCH" /Yu"NiInputPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiInput.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiInput.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiInput headers to SDK
PostBuild_Cmds=copy ..\..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiInput - Win32 Release"
# Name "NiInput - Win32 Debug"
# Name "NiInput - Win32 Release DLL"
# Name "NiInput - Win32 Debug DLL"
# Name "NiInput - Win32 Release NiMemory"
# Name "NiInput - Win32 Debug NiMemory"
# Name "NiInput - Win32 Release NiProfile"
# Name "NiInput - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\..\NiAction.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiActionMap.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDI8InputSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInputDevice.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8GamePad.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Keyboard.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Mouse.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInputGamePad.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInputKeyboard.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInputMouse.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInputPCH.cpp
# ADD CPP /Yc"NiInputPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiInputSystem.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\..\NiAction.h
# End Source File
# Begin Source File

SOURCE=..\..\NiActionData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiActionMap.h
# End Source File
# Begin Source File

SOURCE=..\NiDI8Headers.h
# End Source File
# Begin Source File

SOURCE=..\NiDI8InputSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInput.h
# End Source File
# Begin Source File

SOURCE=..\NiInput_D3DHeaders.h
# End Source File
# Begin Source File

SOURCE=..\NiInput_DI8.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputDevice.h
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8GamePad.h
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Keyboard.h
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Mouse.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputErr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputGamePad.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputKeyboard.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputMouse.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInputSystem.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiAction.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiActionData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiActionMap.inl
# End Source File
# Begin Source File

SOURCE=..\NiDI8InputSystem.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInputDevice.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8GamePad.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Keyboard.inl
# End Source File
# Begin Source File

SOURCE=..\NiInputDI8Mouse.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInputGamePad.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInputKeyboard.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInputMouse.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInputSystem.inl
# End Source File
# End Group
# End Target
# End Project
