# Microsoft Developer Studio Project File - Name="zlib" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=zlib - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "zlib.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "zlib.mak" CFG="zlib - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "zlib - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "zlib - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "zlib - Win32 Release"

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
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O1 /I "..\zlib122" /D "WIN32" /D "NDEBUG" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O1 /I "..\..\..\zlib122" /D "WIN32" /D "NDEBUG" /FD /c
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "zlib - Win32 Debug"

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
MTL=midl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I "..\zlib122" /D "WIN32" /D "_DEBUG" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I "..\..\..\zlib122" /D "WIN32" /D "_DEBUG" /FD /GZ /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ENDIF 

# Begin Target

# Name "zlib - Win32 Release"
# Name "zlib - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE="..\..\..\zlib122\adler32.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\compress.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\crc32.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\deflate.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\gzio.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\infback.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inffast.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inflate.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inftrees.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\trees.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\uncompr.c"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\zutil.c"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE="..\..\..\zlib122\crc32.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\deflate.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inffast.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inffixed.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inflate.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\inftrees.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\trees.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\zconf.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\zlib.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\zlib122\zutil.h"
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
