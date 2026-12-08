@echo off
rem ---------------------------------------------------------------
rem  Builds php_cairo.dll for Windows (x64, VS 2022 / VC++ 17).
rem  Run build_cairo_lib.bat first, it produces the cairo libraries.
rem
rem      <repo>\win32\build_cairo.bat
rem
rem  Paths and their defaults: see _paths.bat and README.md next to it.
rem ---------------------------------------------------------------
setlocal
call "%~dp0_paths.bat" || exit /b 1

if not exist "%PHP_SDK%\phpsdk-vs17-x64.bat" (
  echo FEHLER: PHP-SDK nicht gefunden: "%PHP_SDK%"
  echo Erwartet wird phpsdk-vs17-x64.bat dort. Setze PHP_SDK, falls es woanders liegt.
  exit /b 1
)

"%PHP_SDK%\phpsdk-vs17-x64.bat" -t "%~dp0build-task_cairo.bat"
exit /b %ERRORLEVEL%
