@echo off
rem ---------------------------------------------------------------
rem  Creates an import library for an already installed
rem  php_eos_datastructures.dll, so the phpize build can link against it.
rem  The development pack does not ship one, because that extension is
rem  not part of PHP itself.
rem
rem      <repo>\win32\mk_eos_implib.bat
rem
rem  Writes <PHP_DEVEL>\lib\php_eos_datastructures.lib.
rem ---------------------------------------------------------------
setlocal
call "%~dp0_paths.bat" || exit /b 1

set "EOS_DLL=%PHP_DIR%\ext\php_eos_datastructures.dll"

if not exist "%EOS_DLL%" (
  echo FEHLER: "%EOS_DLL%" nicht gefunden.
  echo Bitte die Eos\DataStructures-Extension installieren oder PHP_DIR setzen.
  exit /b 1
)
if not exist "%PHP_DEVEL%\lib" (
  echo FEHLER: PHP-Development-Pack nicht gefunden: "%PHP_DEVEL%"
  exit /b 1
)
if not exist "%VCVARS%" (
  echo FEHLER: vcvars64.bat nicht gefunden: "%VCVARS%"
  exit /b 1
)

call "%VCVARS%" >nul || exit /b 1

set "DEF=%TEMP%\php_eos_datastructures.def"
echo EXPORTS> "%DEF%"
for /f "usebackq tokens=4" %%A in (`dumpbin /nologo /exports "%EOS_DLL%" ^| findstr /r /c:"^ *[0-9][0-9]*  *[0-9A-F][0-9A-F]*  *[0-9A-F][0-9A-F]*  *[A-Za-z_]"`) do echo %%A>> "%DEF%"
lib /nologo /def:"%DEF%" /machine:x64 /out:"%PHP_DEVEL%\lib\php_eos_datastructures.lib" || exit /b 1

echo Fertig: %PHP_DEVEL%\lib\php_eos_datastructures.lib
exit /b 0
