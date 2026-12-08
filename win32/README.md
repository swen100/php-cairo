Building php_cairo.dll on Windows
=================================

There are no prebuilt cairo libraries for MSVC, so these scripts build cairo and
all of its dependencies from source, statically, and then build the extension
against them. The resulting `php_cairo.dll` needs no further DLLs.

Tested with PHP 8.4 NTS x64, Visual Studio 2022 (VC++ 17) and cairo 1.18.6.

What you need
-------------

* **Visual Studio 2022 Build Tools**, workload "Desktop development with C++"
  (MSVC v143 x64 + Windows SDK). Found automatically via `vswhere`.
* **Python 3** with meson and ninja: `python -m pip install meson ninja`
* **PHP SDK**: <https://github.com/php/php-sdk-binary-tools>
* **PHP development pack** matching your PHP exactly (version, NTS/TS, VS
  version, architecture) - the `php-x.y.z-devel-vs17-x64.zip` from
  <https://windows.php.net/download/>
* **cairo sources**: `cairo-1.18.6.tar.xz` from <https://cairographics.org/>
* The **Eos\DataStructures extension** already installed in your PHP.

The scripts expect this next to the clone, and that folder is called the
workspace below:

    <workspace>\
      php-cairo\                              <- this repository
      php-sdk\php-sdk-binary-tools-master\
      php-dev\php-8.4.28-devel-vs17-x64\
      cairo-1.18.6\                           <- unpacked cairo sources
      cairo\                                  <- created by build_cairo_lib.bat

Everything can be moved elsewhere by setting the variables listed below.

Build
-----

Run these from anywhere, with full paths. Do not `cd` into `win32` and call them
by their bare name: `NoDefaultCurrentDirectoryInExePath` is set on many systems
and then Windows will not find them.

    <repo>\win32\mk_eos_implib.bat      once - import lib for Eos\DataStructures
    <repo>\win32\build_cairo_lib.bat    once - cairo + dependencies (~20 min)
    <repo>\win32\build_cairo.bat        the extension itself (~2 min)
    <repo>\win32\install_cairo.bat      copy the DLL, enable it in php.ini

Only `build_cairo.bat` has to be repeated after a change to the extension.
Stop any running web server before installing, it keeps the DLL open.

Then run the test suite:

    cd <repo>
    <php>\php.exe run-tests.php -q tests

Variables
---------

Set any of these before calling a script to move things around:

| Variable | Default |
|---|---|
| `CAIRO_BUILD_ROOT` | the folder holding this repository |
| `CAIRO_VERSION` | `1.18.6` |
| `CAIRO_SRC` | `<workspace>\cairo-<CAIRO_VERSION>` |
| `CAIRO_DEPS` | `<workspace>\cairo` - built include\ and lib\ |
| `PHP_SDK` | `<workspace>\php-sdk\php-sdk-binary-tools-master` |
| `PHP_DEVEL` | last `php-*-devel-vs*-x64` under `<workspace>\php-dev` |
| `PHP_DIR` | `C:\xampp\php` - the PHP to install into |
| `PYTHON` | `python` |
| `VCVARS` | found with `vswhere`, else the VS 2022 Build Tools default |

The files
---------

| File | What it does |
|---|---|
| `_paths.bat` | the defaults above; every other script calls it first |
| `mk_eos_implib.bat` | builds an import lib from the installed `php_eos_datastructures.dll`, because the development pack ships none |
| `build_cairo_lib.bat` | patches, builds and installs cairo + dependencies |
| `cairo_patch.py` | two patches to the **cairo** sources, see below |
| `cairo_deps_layout.py` | merges meson's many static libs into the four `.lib` files `config.w32` looks for, and copies the dependency headers |
| `build_cairo.bat` | opens the PHP SDK shell and runs `build-task_cairo.bat` |
| `build-task_cairo.bat` | phpize, configure, nmake |
| `install_cairo.bat` | copies the DLL and adds the line to php.ini, both with a backup |

Why cairo has to be patched
---------------------------

`cairo_patch.py` changes two places in the **cairo sources**, not in this
extension. Both only matter when the DWrite backend is off, which it is here
because it is C++ and would drag the C++ runtime into the extension:

* `meson.build` sets `_WIN32_WINNT` to Vista without DWrite, and
  `CO_MTA_USAGE_COOKIE` does not exist that far back.
* `cairo-win32-system.c` calls `cairo_win32_dwrite_finalize()` even when the
  DWrite backend was not built.

The script is idempotent and refuses to run if cairo changed the lines it
expects, so a new cairo version will say so instead of silently doing nothing.

Known limits
------------

JPEG is off in these builds: the development pack ships no `jpeglib.h`.
`config.w32` detects that and defines `PHP_CAIRO_NO_JPEG`, because PHP's own
`config.w32.h` defines `HAVE_LIBJPEG` for gd regardless. Put `jpeglib.h` and
`libjpeg_a.lib` into `<CAIRO_DEPS>\include` and `\lib` to switch it on.

A green Windows build does not prove the Linux build works: everything behind
`CAIRO_HAS_JPEG_FUNCTIONS` is skipped here.
