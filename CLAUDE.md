# php-cairo

A PHP 8 extension written in C that wraps the cairo 2D graphics library. One file
per class group in `src/`, about 14.000 lines; the matching `.phpt` tests sit in
`tests/` under the class path.

Build and install instructions are in [README.md](README.md) - Linux through
phpize, Windows through the scripts in `win32/`. This file is only what is easy
to get wrong.

## Tests

```
php run-tests.php -q tests
```

* **Do not add `-d extension=...`.** The tests load what they need through
  `--EXTENSIONS--`; loading it a second time produces a "Module already loaded"
  warning that makes *every* test fail.
* Current state: **312/320 PASS, 2 FAIL, 6 SKIP**. The 2 failures were written on
  Linux (`classlist.phpt`, `CairoWin32FontFace/__construct.phpt`); do not chase
  them. Expectations follow cairo 1.18 (`LAST_STATUS` 45, PDF 1.4-1.7, SVG default
  unit `USER`). The only regression measure is whether the number grows.
* A new test needs the `--EXTENSIONS--` block with `eos_datastructures` and
  `include __DIR__ . '/../skipif.inc';` in `--SKIPIF--`, with as many `../` as the
  folder depth needs.

## Traps in this codebase

Each of these has cost real debugging time here.

* **Never write into a passed array.** `convert_to_double()` and friends change the
  caller's array in place, and literal arrays live in read-only OPcache shared
  memory, so this is an access violation once `opcache.protect_memory=1` is set -
  which `run-tests.php` does. Read with `zval_get_double()` instead.
* **`getThis()` is a slot in the VM stack**, not the object. Anything that has to
  outlive the method must be held with `ZVAL_COPY(&target, ZEND_THIS)`, as
  `Surface::createForRectangle()` does with `parent_zval`.
* **`fclose()` closes the stream even while the resource is still referenced.**
  Never keep a `php_stream *` across calls. Arguments that are "a filename or a
  stream resource" go through `php_cairo_stream_closure()` in `src/surface.c`, and
  the stream is resolved per access with `php_cairo_closure_stream()`.
  `Cairo\FontFace\Ft` needs the bytes for the whole life of the face and therefore
  reads the font once into memory.
* **Never hand a filename to a cairo C function** such as
  `cairo_image_surface_create_from_png(name)`. That opens the file with plain C
  calls and sidesteps `open_basedir` and the stream wrappers. Always go through the
  PHP stream layer.
* **Free cairo first, the buffer second.** `cairo_surface_finish()` can still touch
  an image surface's pixel buffer, so the free handler finishes and destroys the
  surface before `efree()`ing `intern->buffer`. It finishes only when the object
  owns a buffer or a stream: wrappers (`getGroupSurface()`, the target
  `RasterSource::acquire()` receives) just hold a reference, and finishing would
  break the surface for cairo mid-draw.
* **`Pattern::getMatrix()` asks cairo every time.** It used to cache the caller's
  own Matrix object, which went stale as soon as the caller changed it and leaked
  on top. Do not reintroduce a cache; `getMatrix() === $yourMatrix` is false by
  design.
* **`eos_datastructures` must be loaded first.** `src/cairo.c` declares it with
  `ZEND_MOD_REQUIRED`, and on Windows `php_cairo.dll` is linked against it too.

## Compiling for a cairo version

Features are gated with `#if CAIRO_VERSION >= CAIRO_VERSION_ENCODE(major, minor, 0)`.
Add new API behind such a gate rather than raising the minimum version.

## The Windows build does not cover everything

JPEG is off in the Windows builds, because the PHP development pack ships no
`jpeglib.h` and PHP's own `config.w32.h` defines `HAVE_LIBJPEG` for gd regardless -
`config.w32` probes for itself and sets `PHP_CAIRO_NO_JPEG`. Everything behind
`CAIRO_HAS_JPEG_FUNCTIONS` is therefore never compiled there, and so is
`src/quartz_font.c` (macOS only).

**A green Windows build is no proof that the Linux build works.** A commit has
already broken Linux that way. Those paths can still be checked: put an empty
`jpeglib.h` into a stub folder and run the compiler over `src/image_surface.c`,
`src/surface.c` and `src/cairo.c` with `/Zs` (syntax only) and `/D HAVE_LIBJPEG`,
using the same `/I` paths as the build.

## Windows build scripts

`win32/` holds them; `win32/_paths.bat` has every path in one place and each value
can be overridden by an environment variable (`CAIRO_BUILD_ROOT`, `PHP_DEVEL`,
`PHP_DIR`, ...). `.gitattributes` keeps `*.bat` as CRLF. `win32/cairo_patch.py`
patches the **cairo** sources, never this repository, and stops with an error when
cairo moves the lines it expects.
