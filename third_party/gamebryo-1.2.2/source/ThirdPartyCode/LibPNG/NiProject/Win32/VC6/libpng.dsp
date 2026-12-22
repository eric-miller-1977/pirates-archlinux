# Microsoft Developer Studio Project File - Name="libpng" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=libpng - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "libpng.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "libpng.mak" CFG="libpng - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "libpng - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "libpng - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "libpng - Win32 Release"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /O1 /I "..\.." /I "..\..\..\zlib" /I "..\..\..\ZLib\zlib122" /I "..\..\lpng128" /D "WIN32" /D "NDEBUG" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /G5 /MD /W3 /O1 /I "..\..\..\..\ZLib\zlib122" /I "..\..\..\lpng128" /D "WIN32" /D "NDEBUG" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x409 /i "..\.." /d "NDEBUG"
# ADD RSC /l 0x409 /i "..\.." /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "libpng - Win32 Debug"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I "..\..\..\ZLib\zlib122" /I "..\..\lpng128" /D "DEBUG" /D "_DEBUG" /D PNG_DEBUG=1 /D "WIN32" /FD /GZ /c
# SUBTRACT BASE CPP /X /YX /Yc /Yu
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I "..\..\..\..\ZLib\zlib122" /I "..\..\..\lpng128" /D "DEBUG" /D "_DEBUG" /D PNG_DEBUG=1 /D "WIN32" /FD /GZ /c
# SUBTRACT CPP /X /YX /Yc /Yu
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

# Name "libpng - Win32 Release"
# Name "libpng - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\lpng128\png.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngerror.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngget.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngmem.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngpread.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngread.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngrio.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngrtran.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngrutil.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngset.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngtrans.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngvcrd.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngwio.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngwrite.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngwtran.c
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngwutil.c
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\lpng128\png.h
# End Source File
# Begin Source File

SOURCE=..\..\..\lpng128\pngconf.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
