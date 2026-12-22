# Microsoft Developer Studio Project File - Name="Eturnum" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 60000
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=Eturnum - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Eturnum.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Eturnum.mak" CFG="Eturnum - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Eturnum - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Eturnum - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "Eturnum - Win32 Release Miles Sound" (based on "Win32 (x86) Application")
!MESSAGE "Eturnum - Win32 Debug Miles Sound" (based on "Win32 (x86) Application")
!MESSAGE "Eturnum - Win32 Release DLL" (based on "Win32 (x86) Application")
!MESSAGE "Eturnum - Win32 Debug DLL" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Eturnum - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "_LIB" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib /nologo /subsystem:windows /machine:I386 /out:"Eturnum.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib"

!ELSEIF  "$(CFG)" == "Eturnum - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "_LIB" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib"

!ELSEIF  "$(CFG)" == "Eturnum - Win32 Release Miles Sound"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseMilesSound"
# PROP BASE Intermediate_Dir "ReleaseMilesSound"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMilesSound"
# PROP Intermediate_Dir "ReleaseMilesSound"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I "." /I ".." /I "..\..\..\sdk\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "NO_SOUND" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "MILES_AUDIO_SYSTEM" /D "_LIB" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib /nologo /subsystem:windows /machine:I386 /out:"Eturnum.exe" /libpath:"." /libpath:".." /libpath:"..\..\..\sdk\Win32\ReleaseLib\\"
# ADD LINK32 NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib NiMilesAudio.lib mss32.lib /nologo /subsystem:windows /machine:I386 /out:"Eturnum_MilesSound.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"$(MILES_PATH)\lib"

!ELSEIF  "$(CFG)" == "Eturnum - Win32 Debug Miles Sound"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugMilesSound"
# PROP BASE Intermediate_Dir "DebugMilesSound"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMilesSound"
# PROP Intermediate_Dir "DebugMilesSound"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /Gm /GX /Zi /Od /I "." /I ".." /I "..\..\..\sdk\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "NO_SOUND" /YX /FD /GZ /c
# ADD CPP /nologo /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "MILES_AUDIO_SYSTEM" /D "_LIB" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib NiDX9Renderer.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Eturnum.exe" /pdbtype:sept /libpath:"." /libpath:".." /libpath:"..\..\..\sdk\Win32\DebugLib"
# ADD LINK32 NiInput.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation.lib NiMain.lib NiSystem.lib NiApplication.lib NiMilesAudio.lib mss32.lib /nologo /subsystem:windows /debug /machine:I386 /out:"DebugMilesSound/Eturnum_MilesSound.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"$(MILES_PATH)\lib"

!ELSEIF  "$(CFG)" == "Eturnum - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /I "." /I ".." /I "..\..\..\sdk\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "NIINPUT_IMPORT" /D "NISYSTEM_IMPORT" /D "NIMAIN_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation500.lib NiMain500.lib NiSystem500.lib NiApplication.lib /nologo /subsystem:windows /machine:I386 /out:"Eturnum.exe" /libpath:"." /libpath:".." /libpath:"..\..\..\sdk\Win32\ReleaseDLL\\"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation12VC60.lib NiMain12VC60.lib NiSystem12VC60.lib NiApplication.lib NiInput12VC60.lib /nologo /subsystem:windows /machine:I386 /out:"EturnumDLL.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"

!ELSEIF  "$(CFG)" == "Eturnum - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /Gm /GX /Zi /Od /I "." /I ".." /I "..\..\..\sdk\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "NO_SOUND" /D "NIINPUT_IMPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation500D.lib NiMain500D.lib NiSystem500D.lib NiApplication.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Eturnum.exe" /pdbtype:sept /libpath:"." /libpath:".." /libpath:"..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiAnimation12VC60D.lib NiMain12VC60D.lib NiSystem12VC60D.lib NiApplication.lib NiInput12VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /out:"DebugDLL/EturnumDLL.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ENDIF 

# Begin Target

# Name "Eturnum - Win32 Release"
# Name "Eturnum - Win32 Debug"
# Name "Eturnum - Win32 Release Miles Sound"
# Name "Eturnum - Win32 Debug Miles Sound"
# Name "Eturnum - Win32 Release DLL"
# Name "Eturnum - Win32 Debug DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\CameraManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Clock.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Eturnum.cpp
# End Source File
# Begin Source File

SOURCE=..\..\PerspectiveMirror.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SoundManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\SoundSystemSpecificInitialization.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Swoosh.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\CameraManager.h
# End Source File
# Begin Source File

SOURCE=..\..\Clock.h
# End Source File
# Begin Source File

SOURCE=..\..\Eturnum.h
# End Source File
# Begin Source File

SOURCE=..\..\PerspectiveMirror.h
# End Source File
# Begin Source File

SOURCE=..\..\SoundManager.h
# End Source File
# Begin Source File

SOURCE=..\..\SoundSystemSpecificInitialization.h
# End Source File
# Begin Source File

SOURCE=..\..\Swoosh.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\Eturnum.rc
# End Source File
# Begin Source File

SOURCE=..\resource.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\CameraManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\Clock.inl
# End Source File
# Begin Source File

SOURCE=..\..\Eturnum.inl
# End Source File
# End Group
# Begin Group "Controllers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Controllers\GlobalLightColorAttributeController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Controllers\GlobalLightColorAttributeController.h
# End Source File
# Begin Source File

SOURCE=..\..\Controllers\GlobalLightDirectionAttributeController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Controllers\GlobalLightDirectionAttributeController.h
# End Source File
# Begin Source File

SOURCE=..\..\Controllers\GlobalPositionAttributeController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Controllers\GlobalPositionAttributeController.h
# End Source File
# End Group
# End Target
# End Project
