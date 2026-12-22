# Microsoft Developer Studio Project File - Name="ShaderSample" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=ShaderSample - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ShaderSample.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ShaderSample.mak" CFG="ShaderSample - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ShaderSample - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "ShaderSample - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "ShaderSample - Win32 Debug DLL" (based on "Win32 (x86) Application")
!MESSAGE "ShaderSample - Win32 Release DLL" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "ShaderSample - Win32 Release"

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
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /D "_LIB_BUILD" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 NiFont.lib NiInput.lib NiSystem.lib NiMain.lib NiAnimation.lib kernel32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiApplication.lib user32.lib gdi32.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libcp.lib" /out:"ShaderSample.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"..\..\sdk\Win32\Lib\VC6\ReleaseLib" /libpath:"$(CG_LIB_PATH)"

!ELSEIF  "$(CFG)" == "ShaderSample - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /D "_LIB_BUILD" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiFont.lib NiInput.lib NiSystem.lib NiMain.lib NiAnimation.lib kernel32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib NiApplication.lib user32.lib gdi32.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcpd.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"..\..\sdk\Win32\Lib\VC6\DebugLib" /libpath:"$(CG_LIB_PATH)"

!ELSEIF  "$(CFG)" == "ShaderSample - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\DebugDLL"
# PROP Intermediate_Dir ".\DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /D "_LIB_BUILD" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NIINPUT_IMPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /YX /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem.lib NiMain.lib NiAnimation.lib NiApplication.lib NiBinaryShaderLibDX8.lib NSBShaderLibDX8.lib NSFParserLibDX8.lib kernel32.lib user32.lib gdi32.lib advapi32.lib shell32.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib"
# ADD LINK32 NiFont12VC60D.lib NiInput12VC60D.lib NiSystem12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib NiApplication.lib user32.lib gdi32.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"msvcrt.lib" /out:".\DebugDLL/ShaderSampleDLL.exe" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"..\..\sdk\Win32\Lib\VC6\DebugDLL" /libpath:"$(CG_LIB_PATH)"

!ELSEIF  "$(CFG)" == "ShaderSample - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\ReleaseDLL"
# PROP Intermediate_Dir ".\ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /O2 /I ".\\" /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "STRICT" /D "_LIB_BUILD" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /I "..\..\sdk\Win32\Include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "NIDX9RENDERER_IMPORT" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 NiSystem.lib NiMain.lib NiAnimation.lib NiApplication.lib NiBinaryShaderLibDX8.lib NSBShaderLibDX8.lib NSFParserLibDX8.lib kernel32.lib user32.lib gdi32.lib advapi32.lib shell32.lib /nologo /subsystem:windows /machine:I386 /out:"ShaderSample.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib"
# ADD LINK32 NiFont12VC60.lib NiInput12VC60.lib NiSystem12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib NiApplication.lib user32.lib gdi32.lib /nologo /subsystem:windows /machine:I386 /out:"ShaderSampleDLL.exe" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"..\..\sdk\Win32\Lib\VC6\ReleaseDLL" /libpath:"$(CG_LIB_PATH)"

!ENDIF 

# Begin Target

# Name "ShaderSample - Win32 Release"
# Name "ShaderSample - Win32 Debug"
# Name "ShaderSample - Win32 Debug DLL"
# Name "ShaderSample - Win32 Release DLL"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\DolphinTweenEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\GlassEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\GlowEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\LibraryEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\PerPixelLightingEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderOverrideSorter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\ShaderSample.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\DolphinTweenEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\GlassEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\GlowEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\LibraryEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\PerPixelLightingEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderOverrideSorter.h
# End Source File
# Begin Source File

SOURCE=..\..\ShaderSample.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# End Group
# Begin Group "Shaders"

# PROP Default_Filter ""
# Begin Group "DX8"

# PROP Default_Filter ""
# End Group
# Begin Group "DX9"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\AddFourSamples.cg
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\Aniso.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\Constants.h
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\DolphinTween.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\DolphinTween2.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\Glass.hlsl
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\Halo.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\NormalTransform.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\SeaFloor.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\SeaFloor2.vsh
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\TexCoord_4_Offset.cg
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\DX9\ToonShade.vsh
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\Data\Shaders\DolphinTween.NSF
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\Glass.NSF
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\Glow.NSF
# End Source File
# Begin Source File

SOURCE=..\..\Data\Shaders\PerPixelLighting.fx
# End Source File
# End Group
# End Target
# End Project
