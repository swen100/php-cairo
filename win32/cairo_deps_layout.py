"""Baut aus dem meson-Buildtree das deps-Layout, das php-cairo\config.w32 erwartet.

Aufruf (build_cairo_lib.bat tut das selbst):
    python win32/cairo_deps_layout.py <mesonBuildDir> <prefix>
Erzeugt <prefix>\lib\{cairo_a,libpng_a,freetype_a}.lib + fontconfig.lib
und kopiert die Header der Subprojekte nach <prefix>\include.
"""
import os, shutil, subprocess, sys, glob

bld, prefix = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
inc, lib = os.path.join(prefix, "include"), os.path.join(prefix, "lib")
os.makedirs(inc, exist_ok=True)
os.makedirs(lib, exist_ok=True)

SKIP = {"tests", "test", "perf", "util", "boilerplate", "examples", "meson-private"}


def group_of(path):
    rel = os.path.relpath(path, bld).replace("\\", "/")
    parts = rel.split("/")
    if parts[0] != "subprojects":
        return "cairo"
    name = parts[1]
    for key in ("pixman", "zlib", "libpng", "freetype", "fontconfig", "expat"):
        if name.startswith(key):
            return "png" if key == "libpng" else key
    return name


def collect():
    groups = {}
    for root, dirs, files in os.walk(bld):
        dirs[:] = [d for d in dirs if d not in SKIP and not d.endswith(".p")]
        for f in files:
            if f.startswith("lib") and f.endswith(".a"):  # meson-Konvention fuer statische Libs
                groups.setdefault(group_of(root), []).append(os.path.join(root, f))
    return groups


g = collect()
for k in sorted(g):
    print("  %-12s %s" % (k, [os.path.basename(p) for p in g[k]]))

def merge(out, *keys):
    srcs = [p for k in keys for p in g.get(k, [])]
    if not srcs:
        sys.exit("FEHLER: keine Libs fuer %s (%s)" % (out, keys))
    dst = os.path.join(lib, out)
    subprocess.check_call(["lib.exe", "/nologo", "/OUT:" + dst] + srcs)
    print("  ->", dst)

# cairo_a.lib enthaelt cairo + alle Abhaengigkeiten, die config.w32 nicht einzeln
# kennt (pixman, zlib, expat, libxml2, ...)
merge("cairo_a.lib", *[k for k in g if k not in ("png", "freetype", "fontconfig")])
merge("libpng_a.lib", "png")
merge("freetype_a.lib", "freetype")
merge("fontconfig.lib", "fontconfig")


def sub(name):
    hits = glob.glob(os.path.join(bld, "..", "subprojects", name + "-*"))
    if not hits:
        sys.exit("FEHLER: Subprojekt %s nicht gefunden" % name)
    return hits[0]


def copy(src, dstdir):
    if not os.path.exists(src):
        return
    os.makedirs(dstdir, exist_ok=True)
    shutil.copy2(src, dstdir)


# freetype: ft2build.h + freetype/
ftinc = os.path.join(sub("freetype"), "include")
shutil.copytree(ftinc, inc, dirs_exist_ok=True)

# fontconfig: Header aus Quelle + generiertes fcstdint.h/fontconfig.h aus dem Buildtree
for h in glob.glob(os.path.join(sub("fontconfig"), "fontconfig", "*.h")):
    copy(h, os.path.join(inc, "fontconfig"))
for h in glob.glob(os.path.join(bld, "subprojects", "fontconfig-*", "fontconfig", "*.h")):
    copy(h, os.path.join(inc, "fontconfig"))

# libpng / zlib: png.h braucht zlib.h, pnglibconf.h/zconf.h werden generiert
for h in ("png.h", "pngconf.h"):
    copy(os.path.join(sub("libpng"), h), inc)
for h in glob.glob(os.path.join(bld, "subprojects", "libpng-*", "pnglibconf.h")):
    copy(h, inc)
for h in ("zlib.h", "zconf.h"):
    copy(os.path.join(sub("zlib"), h), inc)
for h in glob.glob(os.path.join(bld, "subprojects", "zlib-*", "zconf.h")):
    copy(h, inc)

print("Layout fertig in", prefix)
