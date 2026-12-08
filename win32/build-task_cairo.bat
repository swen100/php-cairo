@echo off
rem ---------------------------------------------------------------
rem  Runs INSIDE the PHP SDK shell; started by build_cairo.bat.
rem  Not meant to be called directly.
rem ---------------------------------------------------------------
setlocal
call "%~dp0_paths.bat" || exit /b 1

if not exist "%PHP_DEVEL%\phpize.bat" (
  echo FEHLER: PHP-Development-Pack nicht gefunden: "%PHP_DEVEL%"
  echo Erwartet wird php-^<version^>-devel-vs17-x64 unter "%CAIRO_BUILD_ROOT%\php-dev".
  exit /b 1
)
if not exist "%CAIRO_DEPS%\lib\cairo_a.lib" (
  echo FEHLER: Cairo-Bibliotheken nicht gefunden: "%CAIRO_DEPS%\lib"
  echo Bitte zuerst win32\build_cairo_lib.bat ausfuehren.
  exit /b 1
)
if not exist "%PHP_DEVEL%\lib\php_eos_datastructures.lib" (
  echo FEHLER: php_eos_datastructures.lib fehlt in "%PHP_DEVEL%\lib".
  echo Bitte zuerst win32\mk_eos_implib.bat ausfuehren.
  exit /b 1
)

echo.
echo === 1/3 phpize ===
cd /d "%CAIRO_EXT%" || exit /b 1
if exist Makefile nmake clean 1>nul 2>nul
call "%PHP_DEVEL%\phpize.bat" || exit /b 1

echo.
echo === 2/3 configure ===
call "%CAIRO_EXT%\configure.bat" --with-cairo=%CAIRO_DEPS% --with-php-build=%PHP_DEVEL% || exit /b 1

echo.
echo === 3/3 nmake ===
nmake || exit /b 1

echo.
echo Fertig. Ergebnis:
dir /b "%CAIRO_EXT%\x64\Release\php_cairo.dll"
exit /b 0
