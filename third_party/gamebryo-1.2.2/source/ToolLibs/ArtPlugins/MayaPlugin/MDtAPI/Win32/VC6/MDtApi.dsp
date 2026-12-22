# Microsoft Developer Studio Project File - Name="MDtAPI" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=MDtAPI - Win32 Debug50
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MDtApi.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MDtApi.mak" CFG="MDtAPI - Win32 Debug50"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MDtAPI - Win32 Debug50" (based on "Win32 (x86) Static Library")
!MESSAGE "MDtAPI - Win32 Release50" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MDtAPI - Win32 Debug50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MDtAPI___Win32_Debug50"
# PROP BASE Intermediate_Dir "MDtAPI___Win32_Debug50"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "MDtAPI___Win32_Debug50"
# PROP Intermediate_Dir "MDtAPI___Win32_Debug50"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I ".\..\..\Src" /I ".\..\..\Include" /I ".\..\..\..\..\..\sdk\Win32\\" /I ".\..\..\..\..\sdk\Win32\\" /I "$(MAYAINSTALLPATH45)\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "MAYA45" /D "NIMAIN_IMPORT" /D "NIHAVOK_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIKEYFRAMEEXTRACTOR_IMPORT" /YX /FD /c
# SUBTRACT BASE CPP /Fr
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /I ".\..\..\Src" /I ".\..\..\Include" /I ".\..\..\..\..\..\..\sdk\Win32\Include" /I "$(MAYAINSTALLPATH50)\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "MAYA50" /D "NIMAIN_IMPORT" /D "NIHAVOK_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIKEYFRAMEEXTRACTOR_IMPORT" /Yu"MDtAPIPCH.h" /FD /c
# SUBTRACT CPP /Fr
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:".\..\..\Lib\libMDtAPI_D45.lib"
# ADD LIB32 /nologo /out:".\..\..\Lib\libMDtAPI_D50.lib"

!ELSEIF  "$(CFG)" == "MDtAPI - Win32 Release50"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "MDtAPI___Win32_Release50"
# PROP BASE Intermediate_Dir "MDtAPI___Win32_Release50"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "MDtAPI___Win32_Release50"
# PROP Intermediate_Dir "MDtAPI___Win32_Release50"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".\..\..\Src" /I ".\..\..\Include" /I ".\..\..\..\..\..\sdk\Win32" /I "$(MAYAINSTALLPATH45)\Include" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "MAYA45" /D "NIMAIN_IMPORT" /D "NIHAVOK_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIKEYFRAMEEXTRACTOR_IMPORT" /YX /FD /c
# SUBTRACT BASE CPP /Fr
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".\..\..\Src" /I ".\..\..\Include" /I ".\..\..\..\..\..\..\sdk\Win32\Include" /I "$(MAYAINSTALLPATH50)\Include" /D "WIN32" /D "_WINDOWS" /D "NT_ENV" /D "NT_PLUGIN" /D "MAYA50" /D "NIMAIN_IMPORT" /D "NIHAVOK_IMPORT" /D "NIANIMATION_IMPORT" /D "NICOLLISION_IMPORT" /D "NIPORTAL_IMPORT" /D "NISTRIPIFY_IMPORT" /D "NIOPTIMIZATION_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIKEYFRAMEEXTRACTOR_IMPORT" /Yu"MDtAPIPCH.h" /FD /c
# SUBTRACT CPP /Fr
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:".\..\..\Lib\libMDtAPI_R50.lib"
# ADD LIB32 /nologo /out:".\..\..\Lib\libMDtAPI_R50.lib"

!ENDIF 

# Begin Target

# Name "MDtAPI - Win32 Debug50"
# Name "MDtAPI - Win32 Release50"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cc;cxx;c++"
# Begin Source File

SOURCE=..\..\Src\iffreader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\iffwriter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtAnim.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtAPIPCH.cpp
# ADD CPP /Yc"MDtAPIPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtBezier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtCamera.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtCnetwork.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtField.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtJoint.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtLayer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtLevelOfDetail.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtMaterial.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtMultParents.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtShape.cpp
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtSkinBoneIK.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\..\Include\iffreader.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\iffwriter.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\kMDtObject.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\kTDynArray.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDt.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtAnim.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtAPI.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtAPIPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtCamera.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtExt.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtField.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtJoint.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtLevelOfDetail.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtLight.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtMultParents.h
# End Source File
# Begin Source File

SOURCE=..\..\Include\MDtParticleSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\Src\MDtSkinBoneIK.h
# End Source File
# End Group
# End Target
# End Project
