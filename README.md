Cairo for PHP 8
=============

Cairo is a 2D graphics library with support for multiple output devices. Output
targets include the X Window System (via both Xlib and XCB), Quartz, Win32,
image buffers, PostScript, PDF, and SVG files.

This extension provides access to Cairo functionality in PHP8 in the Cairo namespace.

[![Scrutinizer Code Quality](https://scrutinizer-ci.com/g/swen100/cairo/badges/quality-score.png?b=php8)](https://scrutinizer-ci.com/g/swen100/cairo/?branch=php8)

Requirements
=============
 * PHP 8.0.0+
 * Cairo 1.8.0+
 * [Eos\DataStructures](http://github.com/swen100/structures) 1.0.1

Features are enabled at compile time based on the cairo version they are compiled
against, the newest of them at cairo 1.17.0. Built and tested against cairo 1.18.6.

Documentation and information about the underlying library can be found at [cairographics.org](http://cairographics.org/manual/)

Installation
=============

There is no pecl release, so both extensions have to be built from source: first
[Eos\DataStructures](http://github.com/swen100/structures), then this one. See
Compile below.

Then enable them in your php.ini. **The order matters**: this extension declares
`eos_datastructures` as a required module and will not load before it.

```
extension=eos_datastructures.so
extension=cairo.so
```

On Windows the files are named differently, and there the order counts twice over,
because `php_cairo.dll` is also linked against the other DLL:

```
extension=php_eos_datastructures.dll
extension=php_cairo.dll
```

`php --ri cairo` then prints the cairo version and the backends that were built in.

Compile
=============

This extension can be compiled and tested using phpize.

First you need to make and install the Eos\DataStructures extension, which provides Enum support.

The cairo extension also requires cairo development files.  You can build the package
manually or use your system's package manager.  For example on ubuntu use

```
apt-get install libcairo2-dev libfreetype6-dev fontconfig libjpeg-dev
```

Then you can use phpize to install the extension against your current PHP install:

```
phpize
./configure
make && make test && make install
```

If you want to use a non-standard location for your PHP use:

```
/path/to/phpize
./configure --with-php-config=/path/to/php-config
make && make test && make install
```

`make install` copies `cairo.so` to the right location, but you still need to enable the module
in your php.ini file.

Compile on Windows
=============

There are no prebuilt cairo libraries for MSVC, so cairo and all of its dependencies
have to be built from source, statically. The scripts in [win32/](win32/) do that and
then build the extension against them. The resulting `php_cairo.dll` needs no further
DLLs next to it.

Tested with PHP 8.4 NTS x64, Visual Studio 2022 (VC++ 17) and cairo 1.18.6.

What you need
-------------

* **Visual Studio 2022 Build Tools**, workload "Desktop development with C++"
  (MSVC v143 x64 + Windows SDK). Found automatically through `vswhere`.
* **Python 3** with meson and ninja: `python -m pip install meson ninja`
* **PHP SDK**: <https://github.com/php/php-sdk-binary-tools>
* **PHP development pack** matching your PHP exactly - same version, NTS/TS, Visual
  Studio version and architecture. That is `php-x.y.z-devel-vs17-x64.zip` from
  <https://windows.php.net/download/>
* **cairo sources**, `cairo-1.18.6.tar.xz` from <https://cairographics.org/>
* The **Eos\DataStructures** extension already installed in your PHP.

The scripts expect all of that next to the clone. That folder is called the workspace
below:

```
<workspace>\
  php-cairo\                              <- this repository
  php-sdk\php-sdk-binary-tools-master\
  php-dev\php-8.4.28-devel-vs17-x64\
  cairo-1.18.6\                           <- unpacked cairo sources
  cairo\                                  <- created by build_cairo_lib.bat
```

Anything can live elsewhere, see the variables further down.

Build
-----

Call these with their full path. Do not `cd` into `win32` and run them by their bare
name: `NoDefaultCurrentDirectoryInExePath` is set on many systems and Windows will
then not find them.

```
<repo>\win32\mk_eos_implib.bat      once - import lib for Eos\DataStructures
<repo>\win32\build_cairo_lib.bat    once - cairo + dependencies, about 20 minutes
<repo>\win32\build_cairo.bat        the extension itself, about 2 minutes
<repo>\win32\install_cairo.bat      copy the DLL, enable it in php.ini
```

Only `build_cairo.bat` has to be repeated after a change to the extension. Stop any
running web server before installing, it keeps the DLL open.

Then run the test suite:

```
cd <repo>
<php>\php.exe run-tests.php -q tests
```

`run-tests.php` is not part of this repository or of a PHP binary download; copy it
from the PHP source tarball of the same version (it sits in the top folder).

Do not add `-d extension=...` there. The tests load what they need through
`--EXTENSIONS--`, and loading it twice makes every test fail on the warning.

Variables
---------

Set any of these before calling a script to move things around:

| Variable | Default |
|---|---|
| `CAIRO_BUILD_ROOT` | the folder holding this repository |
| `CAIRO_VERSION` | `1.18.6` |
| `CAIRO_SRC` | `<workspace>\cairo-<CAIRO_VERSION>` |
| `CAIRO_DEPS` | `<workspace>\cairo` - the built `include\` and `lib\` |
| `PHP_SDK` | `<workspace>\php-sdk\php-sdk-binary-tools-master` |
| `PHP_DEVEL` | last `php-*-devel-vs*-x64` under `<workspace>\php-dev` |
| `PHP_DIR` | `C:\xampp\php` - the PHP to install into |
| `PYTHON` | `python` |
| `VCVARS` | found through `vswhere`, else the VS 2022 Build Tools default |

The scripts
-----------

| File | What it does |
|---|---|
| `_paths.bat` | the defaults above; every other script calls it first |
| `mk_eos_implib.bat` | builds an import lib from the installed `php_eos_datastructures.dll`, because the development pack ships none |
| `build_cairo_lib.bat` | patches, builds and installs cairo + dependencies |
| `cairo_patch.py` | two patches to the **cairo** sources, see below |
| `cairo_deps_layout.py` | merges meson's many static libraries into the four `.lib` files `config.w32` looks for, and copies the dependency headers |
| `build_cairo.bat` | opens the PHP SDK shell and runs `build-task_cairo.bat` |
| `build-task_cairo.bat` | phpize, configure, nmake |
| `install_cairo.bat` | copies the DLL and adds the line to php.ini, both with a backup |

Why cairo has to be patched
---------------------------

`cairo_patch.py` changes two places in the **cairo sources**, nothing in this
extension. Both only matter when the DWrite backend is off, which it is here because
it is C++ and would drag the C++ runtime into the extension:

* `meson.build` sets `_WIN32_WINNT` to Vista without DWrite, and
  `CO_MTA_USAGE_COOKIE` does not exist that far back.
* `cairo-win32-system.c` calls `cairo_win32_dwrite_finalize()` even when the DWrite
  backend was not built.

The script is idempotent and stops with an error if cairo moved the lines it expects,
so a new cairo version says so instead of silently doing nothing.

Known limits
------------

JPEG is off in these builds: the development pack ships no `jpeglib.h`. `config.w32`
detects that and defines `PHP_CAIRO_NO_JPEG`, because PHP's own `config.w32.h` defines
`HAVE_LIBJPEG` for gd whether libjpeg is there or not. Put `jpeglib.h` and
`libjpeg_a.lib` into `<CAIRO_DEPS>\include` and `<CAIRO_DEPS>\lib` to switch it on.

Because of that, a green Windows build does not prove the Linux build works -
everything behind `CAIRO_HAS_JPEG_FUNCTIONS` is skipped here.

Examples
====
The examples directory holds samples of all currently working utilities for the extension.

Community
=====
You can find us on [freenode](http://freenode.org) on #gtkforphp

The main website is [Gtk For PHP](http://gtkforphp.net)

You can view commits and released on [twitter](http://twitter.com/gtkforphp)

You can send comments, patches, questions [here on github](https://github.com/gtkforphp/cairo/issues)


Authors
====
Elizabeth M Smith | Swen Zanon | Bernhard R. Fischer (JPEG-integration)

License
=====
PHP extension binding code released under the [MIT license](http://opensource.org/licenses/MIT)
See [LICENSE](LICENSE)

The Cairo Graphics library is is released under the [LGPL](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.en.html)

Documentation
=====
What little documentation we currently have is in code comments and the docs directory.

We'd like to use some kind of markdown or rst format for docs, a decision isn't final yet.
