@echo off

rem -- Batch file for converting OpenFlight files (*.flt) to Gamebryo (Nif) --


rem -- Sanity check on command line arguments --
set fileFlt=%1
set fileNif=%2
if "%fileFlt%"=="" goto labelUsage
if "%fileNif%"=="" goto labelUsage


rem -- Set paths for needed components --
rem -- The following statement should not be needed, since user should have
rem -- already added it to the "Path" environment variable:
rem --   set PATH=%PATH%;%NDL_PATH%\Tools\DeveloperTools\FLTConvert
set OLDPATH=%PATH%
set PATH=%PATH%;%NDL_PATH%\Tools\DeveloperTools\ToolPluginBatch\Application\VC71
set SCRIPT_DIR="%NDL_PATH%\Tools\DeveloperTools\FLTConvert\Scripts"

echo.
echo ------------ start:  %TIME% ------------

rem -- Run ToolPluginBatch to convert OpenFlight files to Nif --
ToolPluginBatch -i %SCRIPT_DIR%\DefaultFLTImport.script -p %SCRIPT_DIR%\Process_SceneGraphOptimizationsOnly.script -e %SCRIPT_DIR%\DefaultExport.script %1 %2

echo ------------- end:  %TIME% -------------
echo.

set PATH=%OLDPATH%
goto labelExit


:labelUsage
echo Usage:  FLTConvert_NoStripify (OpenFlight filename).flt (Nif filename).nif


:labelExit
echo.


