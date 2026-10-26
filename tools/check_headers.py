"""Contrôle que chaque en-tête de legacy/ se compile seul (inclus en premier dans un fichier vide).

Avec --fix, un type inconnu est cherché dans les en-têtes de legacy/ (typedef ou struct qui le
définit) et l'inclusion de cet en-tête est ajoutée à l'en-tête fautif ; l'opération est répétée
jusqu'à ce que plus rien ne change.

Usage : python tools/check_headers.py [--fix] [en-tête...]
Il faut clang-cl dans le PATH (lancer par tools/run_in_vcvars32.ps1, ou LLVM installé).
"""
import argparse
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = ROOT / "legacy"
PROJECTS = ("common", "game", "world", "raster", "engine")
INCLUDES = [ROOT, LEGACY] + [LEGACY / p for p in PROJECTS]
CLANG = shutil.which("clang-cl") or r"C:\Program Files\LLVM\bin\clang-cl.exe"


def include_name(header):
    parts = header.relative_to(LEGACY).parts
    return "/".join(parts[1:]) if parts[0] in PROJECTS else "/".join(parts)


def compile_header(header, work):
    source = work / ("probe.cpp" if header.name.endswith("_cpp.h") else "probe.c")
    source.write_text(f'#include "{include_name(header)}"\n', encoding="utf-8")
    command = [CLANG, "--target=i686-pc-windows-msvc", "-fsyntax-only", "/DWIN32", "/D_WINDOWS",
               "/D_CRT_SECURE_NO_WARNINGS", "-Wno-everything", "-ferror-limit=0"]
    command += [f"/I{d}" for d in INCLUDES] + [str(source)]
    result = subprocess.run(command, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return [line for line in (result.stdout + result.stderr).splitlines() if ": error:" in line]


def definitions():
    found = {}
    pattern = re.compile(r"^\s*(?:typedef\s+(?:struct|union|enum)\s+\w*\s*\{|typedef\s+[^;{]+?\b(\w+)\s*;|"
                         r"\}\s*(\w+)\s*;)", re.MULTILINE)
    for header in sorted(LEGACY.rglob("*.h")):
        text = header.read_text(encoding="utf-8", errors="replace")
        for m in pattern.finditer(text):
            name = m.group(1) or m.group(2)
            if name:
                found.setdefault(name, header)
    return found


def add_include(header, include):
    raw = header.read_bytes().decode("utf-8")
    crlf = "\r\n" in raw
    text = raw.replace("\r\n", "\n")
    line = f'#include "{include}"\n'
    if line in text:
        return False
    guard = re.search(r"^#define [A-Za-z0-9_]+\n", text, re.MULTILINE)
    position = guard.end() if guard else 0
    text = text[:position] + line + text[position:]
    header.write_bytes((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--fix", action="store_true")
    parser.add_argument("headers", nargs="*", type=pathlib.Path)
    args = parser.parse_args()
    headers = [h.resolve() for h in args.headers] or sorted(LEGACY.rglob("*.h"))
    types = definitions() if args.fix else {}
    failing = 0
    with tempfile.TemporaryDirectory() as directory:
        work = pathlib.Path(directory)
        for header in headers:
            for _ in range(10):
                errors = compile_header(header, work)
                if not errors or not args.fix:
                    break
                changed = False
                for line in errors:
                    m = re.search(r"unknown type name '(\w+)'|use of undeclared identifier '(\w+)'|"
                                  r"variable has incomplete type '(?:struct )?(\w+)'", line)
                    if not m:
                        continue
                    name = next(n for n in m.groups() if n)
                    # L'inclusion manque dans le fichier où l'erreur est signalée.
                    where = pathlib.Path(line.split("(")[0]).resolve()
                    if not where.is_relative_to(LEGACY) or where.suffix != ".h":
                        where = header
                    if name in ("int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t",
                                "uint64_t", "intptr_t", "uintptr_t", "size_t", "FtAddress32", "FtCodePtr32"):
                        changed |= add_include(where, "base_types.h")
                        continue
                    owner = types.get(name)
                    if owner is not None and owner != where:
                        changed |= add_include(where, include_name(owner))
                if not changed:
                    break
            if errors:
                failing += 1
                print(f"{header.relative_to(ROOT)} : {len(errors)} erreur(s)")
                for line in errors[:3]:
                    print("    " + line.split(": error: ", 1)[1][:160])
    print(f"{failing} en-tête(s) qui ne se compilent pas seuls sur {len(headers)}")
    return 1 if failing else 0


if __name__ == "__main__":
    sys.exit(main())
