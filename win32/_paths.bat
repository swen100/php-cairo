@echo off
rem ---------------------------------------------------------------
rem  Shared path defaults for the Windows build scripts in this folder.
rem  Every value can be overridden by setting the variable before you
rem  call one of the scripts, e.g.
rem      set PHP_DIR=C:\php
rem      win32\install_cairo.bat
rem  Called with "call", so it runs inside the caller's setlocal.
rem ---------------------------------------------------------------

rem Running a .bat by its bare name fails when this is set.
set "NoDefaultCurrentDirectoryInExePath="

rem CAIRO_EXT - this repository (the folder holding config.w32)
for %%I in ("%~dp0..") do set "CAIRO_EXT=%%~fI"

rem CAIRO_BUILD_ROOT - workspace holding php-sdk\, php-dev\ and the cairo sources.
rem Defaults to the folder this repository was cloned into.
if not defined CAIRO_BUILD_ROOT for %%I in ("%CAIRO_EXT%\..") do set "CAIRO_BUILD_ROOT=%%~fI"

rem CAIRO_SRC - upstream cairo sources to build (only for build_cairo_lib.bat)
if not defined CAIRO_VERSION set "CAIRO_VERSION=1.18.6"
if not defined CAIRO_SRC set "CAIRO_SRC=%CAIRO_BUILD_ROOT%\cairo-%CAIRO_VERSION%"

rem CAIRO_DEPS - the include\ + lib\ layout that config.w32 expects,
rem produced by build_cairo_lib.bat
if not defined CAIRO_DEPS set "CAIRO_DEPS=%CAIRO_BUILD_ROOT%\cairo"

rem PHP_SDK - https://github.com/php/php-sdk-binary-tools
if not defined PHP_SDK set "PHP_SDK=%CAIRO_BUILD_ROOT%\php-sdk\php-sdk-binary-tools-master"

rem PHP_DEVEL - development pack matching the target PHP (headers + php8.lib).
rem Picks the last php-*-devel-vs*-x64 folder under php-dev\.
if not defined PHP_DEVEL for /d %%D in ("%CAIRO_BUILD_ROOT%\php-dev\php-*-devel-vs*-x64") do set "PHP_DEVEL=%%~fD"

rem PHP_DIR - the PHP installation install_cairo.bat writes to
if not defined PHP_DIR set "PHP_DIR=C:\xampp\php"

rem PYTHON - needs meson and ninja:  python -m pip install meson ninja
if not defined PYTHON set "PYTHON=python"

rem VCVARS - Visual Studio 2022 x64 environment
if not defined VCVARS set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not defined VCVARS if exist "%VSWHERE%" for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -property installationPath`) do set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCVARS set "VCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

exit /b 0
