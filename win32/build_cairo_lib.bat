@echo off
rem ---------------------------------------------------------------
rem  Builds cairo and its dependencies (pixman, zlib, libpng, freetype,
rem  fontconfig, expat, libxml2) statically with MSVC + meson, and lays
rem  them out the way config.w32 expects:
rem      <CAIRO_DEPS>\include\...
rem      <CAIRO_DEPS>\lib\cairo_a.lib, libpng_a.lib, freetype_a.lib,
rem                       fontconfig.lib
rem
rem      <repo>\win32\build_cairo_lib.bat
rem
rem  Needs the cairo sources (CAIRO_SRC, default <workspace>\cairo-1.18.6)
rem  and python with meson + ninja. Takes about 20 minutes.
rem  Only needed once, or when the cairo version changes - not for
rem  changes to the extension itself.
rem ---------------------------------------------------------------
setlocal
call "%~dp0_paths.bat" || exit /b 1

set "BLD=%CAIRO_SRC%\_build"

if not exist "%CAIRO_SRC%\meson.build" (
  echo FEHLER: Cairo-Quellen nicht gefunden: "%CAIRO_SRC%"
  echo Lade cairo-%CAIRO_VERSION% von cairographics.org und entpacke es dorthin,
  echo oder setze CAIRO_SRC.
  exit /b 1
)
if not exist "%VCVARS%" (
  echo FEHLER: vcvars64.bat nicht gefunden: "%VCVARS%"
  exit /b 1
)

call "%VCVARS%" || exit /b 1

rem make pip-installed tools (ninja) reachable even when only python itself is on PATH
for /f "usebackq delims=" %%S in (`"%PYTHON%" -c "import sysconfig;print(sysconfig.get_path('scripts'))"`) do set "PATH=%%S;%PATH%"

echo.
echo === 0/4 Quellen patchen ===
"%PYTHON%" "%~dp0cairo_patch.py" "%CAIRO_SRC%" || exit /b 1

echo.
echo === 1/4 meson setup ===
if exist "%BLD%" rd /s /q "%BLD%"
if exist "%CAIRO_DEPS%" rd /s /q "%CAIRO_DEPS%"
"%PYTHON%" -m mesonbuild.mesonmain setup "%BLD%" "%CAIRO_SRC%" ^
  --prefix="%CAIRO_DEPS%" ^
  --buildtype=release ^
  --default-library=static ^
  -Dfreetype=enabled -Dfontconfig=enabled -Dpng=enabled -Dzlib=enabled ^
  -Ddwrite=disabled -Dquartz=disabled -Dxcb=disabled -Dxlib=disabled ^
  -Dtee=disabled -Dglib=disabled -Dspectre=disabled -Dlzo=disabled ^
  -Dsymbol-lookup=disabled -Dgtk2-utils=disabled -Dtests=disabled || exit /b 1

echo.
echo === 2/4 ninja ===
"%PYTHON%" -m mesonbuild.mesonmain compile -C "%BLD%" || exit /b 1

echo.
echo === 3/4 meson install ===
"%PYTHON%" -m mesonbuild.mesonmain install -C "%BLD%" || exit /b 1

echo.
echo === 4/4 deps-Layout erzeugen ===
"%PYTHON%" "%~dp0cairo_deps_layout.py" "%BLD%" "%CAIRO_DEPS%" || exit /b 1

echo.
echo Fertig: %CAIRO_DEPS%
dir /b "%CAIRO_DEPS%\lib"
exit /b 0
