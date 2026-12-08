@echo off
rem ---------------------------------------------------------------
rem  Copies the built php_cairo.dll into the PHP installation and adds
rem  extension=php_cairo.dll to php.ini (both with a backup).
rem  Cairo is linked statically, so no further DLLs are needed.
rem
rem      <repo>\win32\install_cairo.bat
rem
rem  PHP_DIR picks the PHP installation, default C:\xampp\php.
rem  Stop any running web server first, it keeps the DLL open.
rem ---------------------------------------------------------------
setlocal
call "%~dp0_paths.bat" || exit /b 1

set "DLL=%CAIRO_EXT%\x64\Release\php_cairo.dll"

if not exist "%DLL%" (
  echo FEHLER: "%DLL%" nicht gefunden - bitte zuerst win32\build_cairo.bat ausfuehren.
  exit /b 1
)
if not exist "%PHP_DIR%\php.exe" (
  echo FEHLER: PHP nicht gefunden in "%PHP_DIR%" - bitte PHP_DIR setzen.
  exit /b 1
)

echo Sichere bisherige Extension nach php_cairo.dll.bak ...
if exist "%PHP_DIR%\ext\php_cairo.dll" copy /y "%PHP_DIR%\ext\php_cairo.dll" "%PHP_DIR%\ext\php_cairo.dll.bak" >nul

echo Kopiere php_cairo.dll nach %PHP_DIR%\ext ...
copy /y "%DLL%" "%PHP_DIR%\ext\php_cairo.dll" || exit /b 1

findstr /i /c:"php_cairo" "%PHP_DIR%\php.ini" >nul
if errorlevel 1 (
  echo Sichere php.ini nach php.ini.bak-cairo ...
  copy /y "%PHP_DIR%\php.ini" "%PHP_DIR%\php.ini.bak-cairo" >nul
  echo.>>"%PHP_DIR%\php.ini"
  echo extension=php_cairo.dll>>"%PHP_DIR%\php.ini"
  echo extension=php_cairo.dll in php.ini eingetragen.
) else (
  echo php_cairo steht bereits in der php.ini.
)

echo.
echo Test:
"%PHP_DIR%\php.exe" --ri cairo 2>&1 | findstr /i "Cairo Library Version"
exit /b 0
