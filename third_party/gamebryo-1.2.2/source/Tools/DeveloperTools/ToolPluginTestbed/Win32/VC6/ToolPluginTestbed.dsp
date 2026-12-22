# Microsoft Developer Studio Project File - Name="ToolPluginTestbed" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=ToolPluginTestbed - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ToolPluginTestbed.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ToolPluginTestbed.mak" CFG="ToolPluginTestbed - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ToolPluginTestbed - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "ToolPluginTestbed - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "ToolPluginTestbed - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiParticle12VC60D.lib NiOldParticle12VC60D.lib NiAnimation12VC60D.lib NiCollision12VC60D.lib NiMain12VC60D.lib NiPortal12VC60D.lib NiSystem12VC60D.lib dxguid.lib ddraw.lib opengl32.lib glu32.lib NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /out:"..\..\Application\VC6\ToolPluginTestbedD.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# ADD LINK32 NiParticle12VC60D.lib NiOldParticle12VC60D.lib NiAnimation12VC60D.lib NiCollision12VC60D.lib NiMain12VC60D.lib NiPortal12VC60D.lib NiSystem12VC60D.lib dxguid.lib ddraw.lib opengl32.lib glu32.lib NiPluginToolkit12VC60D.lib NiStandardSharedData12VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /out:"..\..\Application\VC6\ToolPluginTestbedD.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ELSEIF  "$(CFG)" == "ToolPluginTestbed - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NIPARTICLE_IMPORT" /D "NIOLDPARTICLE_IMPORT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiParticle12VC60.lib NiOldParticle12VC60.lib NiAnimation12VC60.lib NiCollision12VC60.lib NiMain12VC60.lib NiPortal12VC60.lib NiSystem12VC60.lib dxguid.lib ddraw.lib opengl32.lib glu32.lib NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib /nologo /subsystem:windows /machine:I386 /out:"..\..\Application\VC6\ToolPluginTestbed.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# ADD LINK32 NiParticle12VC60.lib NiOldParticle12VC60.lib NiAnimation12VC60.lib NiCollision12VC60.lib NiMain12VC60.lib NiPortal12VC60.lib NiSystem12VC60.lib dxguid.lib ddraw.lib opengl32.lib glu32.lib NiPluginToolkit12VC60.lib NiStandardSharedData12VC60.lib /nologo /subsystem:windows /machine:I386 /out:"..\..\Application\VC6\ToolPluginTestbed.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"

!ENDIF 

# Begin Target

# Name "ToolPluginTestbed - Win32 Debug"
# Name "ToolPluginTestbed - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\stdafx.cpp
# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbed.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbedDlg.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\stdafx.h
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbed.h
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbedDlg.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\Resource.h
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbed.ico
# End Source File
# Begin Source File

SOURCE=..\..\ToolPluginTestbed.rc
# End Source File
# End Group
# End Target
# End Project
