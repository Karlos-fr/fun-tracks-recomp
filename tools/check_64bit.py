"""Vérification 64 bits de legacy/ (étape 8.3) : chaque fichier C/C++ est analysé par clang pour
Windows x64, sans être compilé ; les conversions qui perdraient une adresse sont comptées.

Signalé : pointeur converti en entier plus petit (-Wpointer-to-int-cast, -Wvoid-pointer-to-int-cast),
entier converti en pointeur (-Wint-to-pointer-cast), conversions implicites (-Wint-conversion),
pointeurs de types incompatibles, erreurs.

Usage : python tools/check_64bit.py [--list] [fichiers...]
  --list : un diagnostic par ligne (fichier(ligne,colonne): message), sinon un compte par fichier.
Il faut clang-cl (LLVM) ; aucun build n'est nécessaire.
"""
import argparse
import collections
import concurrent.futures
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = ROOT / "legacy"
PROJECTS = ("common", "game", "world", "raster", "engine")
INCLUDES = [ROOT, LEGACY] + [LEGACY / p for p in PROJECTS]
CLANG = shutil.which("clang-cl") or r"C:\Program Files\LLVM\bin\clang-cl.exe"
WARNINGS = ["-Wpointer-to-int-cast", "-Wvoid-pointer-to-int-cast", "-Wint-to-pointer-cast", "-Wint-conversion",
            "-Wincompatible-pointer-types"]
DIAGNOSTIC = re.compile(r"^(.*?)\((\d+),(\d+)\): (error|warning): (.*)$")


def analyse(source):
    command = [CLANG, "--target=x86_64-pc-windows-msvc", "-fsyntax-only", "-ferror-limit=0", "/DWIN32",
               "/D_WINDOWS", "/D_CRT_SECURE_NO_WARNINGS", "/DFT_CHECK_64BIT", "-Wno-everything"] + WARNINGS
    command += [f"/I{d}" for d in INCLUDES] + [str(source)]
    result = subprocess.run(command, capture_output=True, text=True, encoding="utf-8", errors="replace")
    found = []
    for line in (result.stdout + result.stderr).splitlines():
        m = DIAGNOSTIC.match(line)
        if m:
            path = pathlib.Path(m.group(1)).resolve()
            try:
                path = path.relative_to(ROOT)
            except ValueError:
                pass
            found.append((str(path).replace("\\", "/"), int(m.group(2)), int(m.group(3)), m.group(4), m.group(5)))
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("sources", nargs="*", type=pathlib.Path)
    args = parser.parse_args()
    sources = [s.resolve() for s in args.sources] or sorted(
        p for p in LEGACY.rglob("*") if p.suffix in (".c", ".cpp"))
    diagnostics = set()
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
        for found in pool.map(analyse, sources):
            diagnostics.update(found)
    if args.list:
        for path, line, column, kind, message in sorted(diagnostics):
            print(f"{path}({line},{column}): {kind}: {message}")
    else:
        per_file = collections.Counter(d[0] for d in diagnostics)
        for path, count in per_file.most_common():
            print(f"{count:5} {path}")
    errors = sum(1 for d in diagnostics if d[3] == "error")
    print(f"{len(diagnostics)} diagnostic(s), dont {errors} erreur(s)")
    return 1 if diagnostics else 0


if __name__ == "__main__":
    sys.exit(main())
