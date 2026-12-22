# Microsoft Developer Studio Project File - Name="NiMultiShader" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=NiMultiShader - Win32 Debug50
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiMultiShader.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiMultiShader.mak" CFG="NiMultiShader - Win32 Debug50"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiMultiShader - Win32 Debug50" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiMultiShader - Win32 Release50" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiMultiShader - Win32 Debug50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiMultiShader___Win32_Debug50"
# PROP BASE Intermediate_Dir "NiMultiShader___Win32_Debug50"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiMultiShader___Win32_Debug50"
# PROP Intermediate_Dir "NiMultiShader___Win32_Debug50"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "$(MAYAINSTALLPATH40)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_PLUGIN" /D "MAYA40" /FR /Fo"ReleaseDebug/" /Fd"ReleaseDebug/" /FD /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "$(MAYAINSTALLPATH50)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_PLUGIN" /D "MAYA50" /FR /Fo"ReleaseDebug/" /Fd"ReleaseDebug/" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib /nologo /subsystem:windows /dll /incremental:no /pdb:"ReleaseDebug/NiMultiShader.pdb" /debug /machine:I386 /out:"NiMultiShader.mll" /implib:"ReleaseDebug/NiMultiShader.lib" /libpath:"$(MAYAINSTALLPATH40)\lib" /export:initializePlugin /export:uninitializePlugin
# SUBTRACT BASE LINK32 /pdb:none
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib /nologo /subsystem:windows /dll /incremental:no /debug /machine:I386 /out:"NiMultiShader50.mll" /implib:"ReleaseDebug/NiMultiShader.lib" /libpath:"$(MAYAINSTALLPATH50)\lib" /export:initializePlugin /export:uninitializePlugin
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Cmds=copy          $(ProjDir)\..\..\MEL\*.mel          "$(MAYAINSTALLPATH50)\scripts\others"	copy          $(ProjDir)\NiMultiShader50.mll          "$(MAYAINSTALLPATH50)\bin\plug-ins\"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMultiShader - Win32 Release50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NiMultiShader___Win32_Release50"
# PROP BASE Intermediate_Dir "NiMultiShader___Win32_Release50"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "NiMultiShader___Win32_Release50"
# PROP Intermediate_Dir "NiMultiShader___Win32_Release50"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MTd /W3 /Gm /GX /Zi /O2 /I "$(MAYAINSTALLPATH45)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_PLUGIN" /D "MAYA45" /YX /FD /c
# ADD CPP /nologo /G5 /MTd /W3 /Gm /GX /Zi /O2 /I "$(MAYAINSTALLPATH50)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_PLUGIN" /D "MAYA50" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib /nologo /subsystem:windows /dll /machine:I386 /out:"NiMultiShader45.mll" /libpath:"$(MAYAINSTALLPATH45)\lib" /release /export:initializePlugin /export:uninitializePlugin
# SUBTRACT BASE LINK32 /pdb:none
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib Foundation.lib OpenMaya.lib /nologo /subsystem:windows /dll /machine:I386 /out:"NiMultiShader50.mll" /libpath:"$(MAYAINSTALLPATH50)\lib" /release /export:initializePlugin /export:uninitializePlugin
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
ProjDir=.
SOURCE="$(InputPath)"
PostBuild_Desc=Copy Mel Scripts
PostBuild_Cmds=copy          $(ProjDir)\..\..\MEL\*.mel          "$(MAYAINSTALLPATH50)\scripts\others"	copy          $(ProjDir)\NiMultiShader50.mll          "$(MAYAINSTALLPATH50)\bin\plug-ins\"
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiMultiShader - Win32 Debug50"
# Name "NiMultiShader - Win32 Release50"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\..\..\Src\NiMultiShader.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# Begin Group "MEL Scripts"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\..\..\MEL\AENiMultiShaderTemplate.mel
# End Source File
# Begin Source File

SOURCE=.\..\..\MEL\MyImmerseResetAllNiMultiShaderBaseMapOnly.mel
# End Source File
# Begin Source File

SOURCE=.\..\..\MEL\MyImmerseResetNiMultiShaderBaseMapOnly.mel
# End Source File
# Begin Source File

SOURCE=.\..\..\MEL\MyImmerseSetAllSelectedNiMultiShaderBaseMapOnly.mel
# End Source File
# End Group
# End Target
# End Project
