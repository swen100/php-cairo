"""cairo 1.18.6 laesst sich unter Windows ohne DWrite-Backend nicht uebersetzen:
meson.build setzt _WIN32_WINNT dann auf Vista (CO_MTA_USAGE_COOKIE fehlt), und
cairo-win32-system.c ruft trotzdem cairo_win32_dwrite_finalize() auf.
Idempotent, vor 'meson setup' aufrufen; build_cairo_lib.bat tut das selbst:
    python win32/cairo_patch.py <cairo-src>
Die Patches gehen an die cairo-Quellen, nicht an diese Extension."""
import io, os, sys

SRC = sys.argv[1]


def patch(relpath, old, new, label):
    p = os.path.join(SRC, relpath)
    s = io.open(p, encoding="utf-8", newline="").read()
    if old in s:
        io.open(p, "w", encoding="utf-8", newline="").write(s.replace(old, new))
        print("gepatcht:", label)
    elif new in s:
        print("bereits gepatcht:", label)
    else:
        sys.exit("FEHLER: erwartete Stelle nicht gefunden: " + label)


patch("meson.build",
      "add_project_arguments('-DWINVER=_WIN32_WINNT_VISTA', '-D_WIN32_WINNT=_WIN32_WINNT_VISTA'",
      "add_project_arguments('-DWINVER=_WIN32_WINNT_WIN10', '-D_WIN32_WINNT=_WIN32_WINNT_WIN10'",
      "meson.build: _WIN32_WINNT Vista -> Win10")

patch("src/win32/cairo-win32-system.c",
      "    cairo_win32_dwrite_finalize ();",
      "#if CAIRO_HAS_DWRITE_FONT\n    cairo_win32_dwrite_finalize ();\n#endif",
      "cairo-win32-system.c: dwrite-Aufruf nur mit DWrite-Backend")
