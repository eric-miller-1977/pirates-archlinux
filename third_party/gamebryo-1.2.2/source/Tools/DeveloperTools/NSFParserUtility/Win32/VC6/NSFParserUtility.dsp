# Microsoft Developer Studio Project File - Name="NSFParserUtility" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=NSFParserUtility - Win32 Release DX8
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NSFParserUtility.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NSFParserUtility.mak" CFG="NSFParserUtility - Win32 Release DX8"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NSFParserUtility - Win32 Release DX8" (based on "Win32 (x86) Application")
!MESSAGE "NSFParserUtility - Win32 Debug DX8" (based on "Win32 (x86) Application")
!MESSAGE "NSFParserUtility - Win32 Release DX9" (based on "Win32 (x86) Application")
!MESSAGE "NSFParserUtility - Win32 Debug DX9" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NSFParserUtility - Win32 Release DX8"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDX8"
# PROP BASE Intermediate_Dir "ReleaseDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDX8"
# PROP Intermediate_Dir "ReleaseDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX8Renderer12VC60.lib NiBinaryShaderLibDX812VC60.lib /nologo /subsystem:windows /machine:I386 /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT BASE LINK32 /debug
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX8Renderer12VC60.lib NiBinaryShaderLibDX812VC60.lib /nologo /subsystem:windows /incremental:yes /machine:I386 /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /debug

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Debug DX8"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDX8"
# PROP BASE Intermediate_Dir "DebugDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDX8"
# PROP Intermediate_Dir "DebugDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX8Renderer12VC60D.lib NiBinaryShaderLibDX812VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX8Renderer12VC60D.lib NiBinaryShaderLibDX812VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Release DX9"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDX9"
# PROP BASE Intermediate_Dir "ReleaseDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDX9"
# PROP Intermediate_Dir "ReleaseDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX9" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX8Renderer12VC60.lib NiBinaryShaderLibDX812VC60.lib /nologo /subsystem:windows /machine:I386 /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT BASE LINK32 /debug
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiDX9Renderer12VC60.lib NiBinaryShaderLibDX912VC60.lib /nologo /subsystem:windows /incremental:yes /machine:I386 /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /debug

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Debug DX9"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDX9"
# PROP BASE Intermediate_Dir "DebugDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDX9"
# PROP Intermediate_Dir "DebugDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX8" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "_DX9" /D "D3D_DEBUG_INFO" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX8Renderer12VC60D.lib NiBinaryShaderLibDX812VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiDX9Renderer12VC60D.lib NiBinaryShaderLibDX912VC60D.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"

!ENDIF 

# Begin Target

# Name "NSFParserUtility - Win32 Release DX8"
# Name "NSFParserUtility - Win32 Debug DX8"
# Name "NSFParserUtility - Win32 Release DX9"
# Name "NSFParserUtility - Win32 Debug DX9"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NSFParserUtility.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NSFParserUtility.rc
# End Source File
# Begin Source File

SOURCE=..\..\NSFParserUtilityDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.cpp

!IF  "$(CFG)" == "NSFParserUtility - Win32 Release DX8"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Debug DX8"

# ADD BASE CPP /Yc"StdAfx.h"
# ADD CPP /Yc"StdAfx.h"

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Release DX9"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

!ELSEIF  "$(CFG)" == "NSFParserUtility - Win32 Debug DX9"

# ADD BASE CPP /Yc"StdAfx.h"
# ADD CPP /Yc"StdAfx.h"

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\NSFParserUtility.h
# End Source File
# Begin Source File

SOURCE=..\..\NSFParserUtilityDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\Resource.h
# End Source File
# Begin Source File

SOURCE=..\..\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\res\NSFParserUtility.ico
# End Source File
# End Group
# End Target
# End Project
