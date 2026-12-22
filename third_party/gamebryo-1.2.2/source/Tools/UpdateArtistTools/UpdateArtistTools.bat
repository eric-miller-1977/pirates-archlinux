@REM UpdateArtistTools.bat

@SETLOCAL

@REM ------------------------------------------------------------------------
@REM 
@REM These scripts allow an artist to pull the most recent version of the
@REM Gamebryo libraries, executables, shaders, and plugins onto his
@REM machine from a built version, possibly made available on the network
@REM by a programmer who performed the build. 
@REM
@REM These scripts are intended to update an existing installation, not
@REM necessarily to perform a new installation. The environment variables
@REM and paths that the art tools require will not be set up - those will
@REM still require the original Gamebryo installer to be run. But these
@REM scripts will make it easier for artists to use the rebuilt version 
@REM of the engine after programmers make changes to the code.
@REM
@REM Before these scripts can be run, a rebuilt version of the Gamebryo tree
@REM must be visible to the artist, usually via a network share. The artist
@REM will also need to have the environment variables in the accompanying 
@REM "ArtistToolOptions.bat" script set up correctly to point to the
@REM location of the built version of Gamebryo, the local installation of
@REM Gamebryo that needs to be updated, and the location of any 3ds max or
@REM Maya installations that will need their exporters updated.
@REM
@REM Note that these scripts currently assume that VC7.1 was used to 
@REM initially install the art tool plugins, and to rebuild them. 
@REM To change the version of VC that this script will use to look for
@REM builds of the art tool plugins, change this variable accordingly:

@IF NOT DEFINED NDL_VCVERS (
@SET NDL_VCVERS=VC71
)

@REM ------------------------------------------------------------------------
@REM 
@REM Location of Gamebryo Tree
@REM 
@REM This variable describes the location of a built version of Gamebryo.
@REM It can be located locally or on a network. The scripts will update
@REM the local machine using the built libraries, executables, and shaders
@REM from this Gamebryo tree.

@IF NOT DEFINED GAMEBRYO_DEPOT (
@SET GAMEBRYO_DEPOT=\\NetworkShare\GamebryoDirectory\
)

@REM ------------------------------------------------------------------------

@IF NOT DEFINED GAMEBRYO_DEPOT (
@ECHO **Location of built Gamebryo tree not defined!
) & GOTO :DepotVarError

@IF NOT EXIST "%GAMEBRYO_DEPOT%" (
@ECHO **Cannot find location of built Gamebryo tree: "%GAMEBRYO_DEPOT%"
) & GOTO :DepotVarError
@ECHO Location of built Gamebryo tree: %GAMEBRYO_DEPOT%

@IF NOT DEFINED NDL_PATH (
@ECHO **Location of local Gamebryo installation not defined!
) & GOTO :LocalVarError

@IF NOT EXIST "%NDL_PATH%" (
@ECHO **Cannot find location of local Gamebryo installation: "%NDL_PATH%"
) & @GOTO :LocalVarError
@ECHO Location of local Gamebryo installation to be updated: %NDL_PATH%

@IF NOT DEFINED MAXINSTALLPATH51CS4 GOTO :3dsmax51CheckDone
@IF NOT EXIST "%MAXINSTALLPATH51CS4%" (
@ECHO **Cannot find location of 3ds max 5.1 installation: %MAXINSTALLPATH51CS4%
) & (
@ECHO If no 3ds max 5.1 installation exists, do not set the MAXINSTALLPATH51CS4 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of 3ds max 5.1 installation to be updated: %MAXINSTALLPATH51CS4%
)
:3dsmax51CheckDone

@IF NOT DEFINED MAXINSTALLPATH60 GOTO :3dsmax60CheckDone
@IF NOT EXIST "%MAXINSTALLPATH60%" (
@ECHO **Cannot find location of 3ds max 6 installation: %MAXINSTALLPATH60%
) & (
@ECHO If no 3ds max 6 installation exists, do not set the MAXINSTALLPATH60 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of 3ds max 6 installation to be updated: %MAXINSTALLPATH60%
)
:3dsmax60CheckDone

@IF NOT DEFINED MAXINSTALLPATH70 GOTO :3dsmax70CheckDone
@IF NOT EXIST "%MAXINSTALLPATH70%" (
@ECHO **Cannot find location of 3ds max 7 installation: %MAXINSTALLPATH70%
) & (
@ECHO If no 3ds max 7 installation exists, do not set the MAXINSTALLPATH70 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of 3ds max 7 installation to be updated: %MAXINSTALLPATH70%
)
:3dsmax70CheckDone

@IF NOT DEFINED MAXINSTALLPATH80 GOTO :3dsmax80CheckDone
@IF NOT EXIST "%MAXINSTALLPATH80%" (
@ECHO **Cannot find location of 3ds max 8 installation: %MAXINSTALLPATH80%
) & (
@ECHO If no 3ds max 8 installation exists, do not set the MAXINSTALLPATH80 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of 3ds max 8 installation to be updated: %MAXINSTALLPATH80%
)
:3dsmax80CheckDone

@IF NOT DEFINED MAYAINSTALLPATH60 GOTO :MAYA60CheckDone
@IF NOT EXIST "%MAYAINSTALLPATH60%" (
@ECHO **Cannot find location of Maya 6.0 installation: %MAYAINSTALLPATH60%
) & (
@ECHO If no Maya 6.0 installation exists, do not set the MAYAINSTALLPATH60 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of Maya 6.0 installation to be updated: %MAYAINSTALLPATH60%
)
:Maya60CheckDone

@IF NOT DEFINED MAYAINSTALLPATH65 GOTO :MAYA65CheckDone
@IF NOT EXIST "%MAYAINSTALLPATH65%" (
@ECHO **Cannot find location of Maya 6.5 installation: %MAYAINSTALLPATH65%
) & (
@ECHO If no Maya 6.5 installation exists, do not set the MAYAINSTALLPATH65 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of Maya 6.5 installation to be updated: %MAYAINSTALLPATH65%
)
:Maya65CheckDone

@IF NOT DEFINED MAYAINSTALLPATH70 GOTO :MAYA70CheckDone
@IF NOT EXIST "%MAYAINSTALLPATH70%" (
@ECHO **Cannot find location of Maya 7.0 installation: %MAYAINSTALLPATH70%
) & (
@ECHO If no Maya 7.0 installation exists, do not set the MAYAINSTALLPATH70 variable in ArtistToolOptions.bat.
) & (
@GOTO :EXIT
) ELSE (
@ECHO Location of Maya 7.0 installation to be updated: %MAYAINSTALLPATH70%
)
:Maya70CheckDone

@REM ------------------------------------------------------------------------
@REM Update the local Gamebryo SDK installation
@ECHO -----

@IF NOT EXIST "%GAMEBRYO_DEPOT%\SDK\Win32\DLL\" (
@ECHO **Location %GAMEBRYO_DEPOT%\SDK\Win32\DLL\ not found!
) & @GOTO :DLLCopyDone
@ECHO Copying DLL Directory...
@XCOPY "%GAMEBRYO_DEPOT%\SDK\Win32\DLL" "%NDL_PATH%\SDK\Win32\DLL" /c /q /d /i /s /k /y
:DLLCopyDone

@IF NOT EXIST "%GAMEBRYO_DEPOT%\SDK\Win32\ToolPlugins\" (
@ECHO **Location %GAMEBRYO_DEPOT%\SDK\Win32\ToolPlugins\ not found!
) & @GOTO :ToolPluginsCopyDone
@ECHO Copying ToolPlugins Directory...
@XCOPY "%GAMEBRYO_DEPOT%\SDK\Win32\ToolPlugins" "%NDL_PATH%\SDK\Win32\ToolPlugins" /c /q /d /i /s /k /y
:ToolPluginsCopyDone

@IF NOT EXIST "%GAMEBRYO_DEPOT%\SDK\Win32\Shaders\" (
@ECHO **Location %GAMEBRYO_DEPOT%\SDK\Win32\Shaders\ not found!
) & @GOTO :ShadersCopyDone
@ECHO Copying Shaders Directory...
@XCOPY "%GAMEBRYO_DEPOT%\SDK\Win32\Shaders" "%NDL_PATH%\SDK\Win32\Shaders" /c /q /d /i /s /k /y
:ShadersCopyDone

@IF NOT EXIST "%GAMEBRYO_DEPOT%\Tools\AnimationTool\Application\" (
@ECHO **Location %GAMEBRYO_DEPOT%\Tools\AnimationTool\Application\ not found!
) & @GOTO :AnimationToolCopyDone
@ECHO Copying AnimationTool Application Directory...
@XCOPY "%GAMEBRYO_DEPOT%\Tools\AnimationTool\Application" "%NDL_PATH%\Tools\AnimationTool\Application" /c /q /d /i /s /k /y
:AnimationToolCopyDone

@IF NOT EXIST "%GAMEBRYO_DEPOT%\Tools\SceneViewer\Application\" (
@ECHO **Location %GAMEBRYO_DEPOT%\Tools\SceneViewer\Application\ not found!
) & @GOTO :SceneViewerCopyDone
@ECHO Copying SceneViewer Application Directory...
@XCOPY "%GAMEBRYO_DEPOT%\Tools\SceneViewer\Application" "%NDL_PATH%\Tools\SceneViewer\Application" /c /q /d /i /s /k /y
:SceneViewerCopyDone

@REM ------------------------------------------------------------------------
@REM Update the local exporters
@ECHO -----

@IF NOT DEFINED MAXINSTALLPATH51CS4 GOTO :3dsmax51CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\ not found!
) & @GOTO :3dsmax51CopyDone

@ECHO Copying 3ds max 5.1 plugin...
@SET GBMAXDIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\
@XCOPY "%GBMAXDIR%\Win32\%NDL_VCVERS%\Release_Max51_CS4\GamebryoMaxPlugin.dlu" "%MAXINSTALLPATH51CS4%\plugins\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Data\*.*" "%MAXINSTALLPATH51CS4%\plugins\MaxImmerse\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Scripts\*.*" "%MAXINSTALLPATH51CS4%\plugins\MaxImmerse\Scripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Helper\*.*" "%MAXINSTALLPATH51CS4%\scripts\Gamebryo\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Startup\*.*" "%MAXINSTALLPATH51CS4%\scripts\startup\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Src\*.*" "%MAXINSTALLPATH51CS4%\ui\macroscripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Images\*.*" "%MAXINSTALLPATH51CS4%\ui\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Toolbar Definition\*.*" "%MAXINSTALLPATH51CS4%\ui\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\IRadiosityMesh\*.gup" "%MAXINSTALLPATH51CS4%\plugins\" /c /q /d /i /k /y
:3dsmax51CopyDone

@IF NOT DEFINED MAXINSTALLPATH60 GOTO :3dsmax60CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\ not found!
) & @GOTO :3dsmax60CopyDone

@ECHO Copying 3ds max 6.0 plugin...
@SET GBMAXDIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\
@XCOPY "%GBMAXDIR%\Win32\%NDL_VCVERS%\Release_Max60\GamebryoMaxPlugin.dlu" "%MAXINSTALLPATH60%\plugins\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Data\*.*" "%MAXINSTALLPATH60%\plugins\MaxImmerse\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Scripts\*.*" "%MAXINSTALLPATH60%\plugins\MaxImmerse\Scripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Helper\*.*" "%MAXINSTALLPATH60%\scripts\Gamebryo\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Startup\*.*" "%MAXINSTALLPATH60%\scripts\startup\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Src\*.*" "%MAXINSTALLPATH60%\ui\macroscripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Images\*.*" "%MAXINSTALLPATH60%\ui\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Toolbar Definition\*.*" "%MAXINSTALLPATH60%\ui\" /c /q /d /i /k /y
:3dsmax60CopyDone

@IF NOT DEFINED MAXINSTALLPATH70 GOTO :3dsmax70CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\ not found!
) & @GOTO :3dsmax70CopyDone

@ECHO Copying 3ds max 7.0 plugin...
@SET GBMAXDIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\
@XCOPY "%GBMAXDIR%\Win32\%NDL_VCVERS%\Release_Max70\GamebryoMaxPlugin.dlu" "%MAXINSTALLPATH70%\plugins\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Data\*.*" "%MAXINSTALLPATH70%\plugins\MaxImmerse\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Scripts\*.*" "%MAXINSTALLPATH70%\plugins\MaxImmerse\Scripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Helper\*.*" "%MAXINSTALLPATH70%\scripts\Gamebryo\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Startup\*.*" "%MAXINSTALLPATH70%\scripts\startup\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Src\*.*" "%MAXINSTALLPATH70%\ui\macroscripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Images\*.*" "%MAXINSTALLPATH70%\ui\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Toolbar Definition\*.*" "%MAXINSTALLPATH70%\ui\" /c /q /d /i /k /y
:3dsmax70CopyDone

@IF NOT DEFINED MAXINSTALLPATH80 GOTO :3dsmax80CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\ not found!
) & @GOTO :3dsmax80CopyDone

@ECHO Copying 3ds max 8.0 plugin...
@SET GBMAXDIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MaxPlugin\
@XCOPY "%GBMAXDIR%\Win32\%NDL_VCVERS%\Release_Max80\GamebryoMaxPlugin.dlu" "%MAXINSTALLPATH80%\plugins\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Data\*.*" "%MAXINSTALLPATH80%\plugins\MaxImmerse\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Scripts\*.*" "%MAXINSTALLPATH80%\plugins\MaxImmerse\Scripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Helper\*.*" "%MAXINSTALLPATH80%\scripts\Gamebryo\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-Startup\*.*" "%MAXINSTALLPATH80%\scripts\startup\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Src\*.*" "%MAXINSTALLPATH80%\ui\macroscripts\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\MaxScripts-MacroScript Images\*.*" "%MAXINSTALLPATH80%\ui\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAXDIR%\Toolbar Definition\*.*" "%MAXINSTALLPATH80%\ui\" /c /q /d /i /k /y
:3dsmax80CopyDone

@IF NOT DEFINED MAYAINSTALLPATH60 GOTO :MAYA60CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\ not found!
) & @GOTO :Maya60CopyDone

@ECHO Copying Maya 6.0 plugin...
@SET GBMAYADIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\
@XCOPY "%GBMAYADIR%\MayaPlugin\MEL\*.mel" "%MAYAINSTALLPATH60%\scripts\others\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.bmp" "%MAYAINSTALLPATH60%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.xpm" "%MAYAINSTALLPATH60%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Win32\%NDL_VCVERS%\MyImmerse60.mll" "%MAYAINSTALLPATH60%\bin\plug-ins\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\GamebryoScripts\*.*" "%MAYAINSTALLPATH60%\bin\plug-ins\Gamebryo Scripts\" /c /q /d /i /k /y
:Maya60CopyDone

@IF NOT DEFINED MAYAINSTALLPATH65 GOTO :MAYA65CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\ not found!
) & @GOTO :Maya65CopyDone

@ECHO Copying Maya 6.5 plugin...
@SET GBMAYADIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\
@XCOPY "%GBMAYADIR%\MayaPlugin\MEL\*.mel" "%MAYAINSTALLPATH65%\scripts\others\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.bmp" "%MAYAINSTALLPATH65%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.xpm" "%MAYAINSTALLPATH65%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Win32\%NDL_VCVERS%\MyImmerse65.mll" "%MAYAINSTALLPATH65%\bin\plug-ins\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\GamebryoScripts\*.*" "%MAYAINSTALLPATH65%\bin\plug-ins\Gamebryo Scripts\" /c /q /d /i /k /y
:Maya65CopyDone

@IF NOT DEFINED MAYAINSTALLPATH70 GOTO :MAYA70CopyDone
@IF NOT EXIST "%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\" (
@ECHO **Location %GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\ not found!
) & @GOTO :Maya70CopyDone

@ECHO Copying Maya 7.0 plugin...
@SET GBMAYADIR=%GAMEBRYO_DEPOT%\ToolLibs\ArtPlugins\MayaPlugin\
@XCOPY "%GBMAYADIR%\MayaPlugin\MEL\*.mel" "%MAYAINSTALLPATH70%\scripts\others\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.bmp" "%MAYAINSTALLPATH70%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Icons\*.xpm" "%MAYAINSTALLPATH70%\Icons\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\MayaPlugin\Win32\%NDL_VCVERS%\MyImmerse70.mll" "%MAYAINSTALLPATH70%\bin\plug-ins\" /c /q /d /i /k /y
@XCOPY "%GBMAYADIR%\GamebryoScripts\*.*" "%MAYAINSTALLPATH70%\bin\plug-ins\Gamebryo Scripts\" /c /q /d /i /k /y
:Maya70CopyDone

@REM ------------------------------------------------------------------------
@REM Done!
@ECHO Update complete.
@GOTO :Exit

@REM ------------------------------------------------------------------------

:DepotVarError
@ECHO Be sure to define GAMEBRYO_DEPOT correctly in ArtistToolOptions.bat.
@GOTO :Exit

:LocalVarError
@ECHO Be sure to define NDL_PATH correctly in ArtistToolOptions.bat.
@GOTO :Exit

:Exit
@PAUSE
@ENDLOCAL
