"""Retire les inclusions ajoutées par tools/archive/dedupe_globals.py (commit 3c2a6e3) qui ne servent pas.

Ces inclusions n'apportent que des déclarations de données globales. Pour chaque fichier .c/.cpp,
le préprocesseur de MSVC (cl /E) donne le code du fichier lui-même, macros développées ; une
inclusion ajoutée est gardée seulement si l'une des globales qu'elle déclare y est employée.
À lancer dans l'environnement du compilateur (tools/run_in_vcvars32.ps1).

Usage : python tools/prune_includes.py [--dry-run]
"""
from __future__ import annotations

import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
COMMIT = "3c2a6e3"
FOLDERS = ("game", "render", "platform")
INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"[^\n]*\n', re.M)
EXTERN = re.compile(r"^[ \t]*extern[ \t]+(?!\"C\")[^;(]*?\b(g_\w+)\b", re.M)
LINE_MARK = re.compile(r'^#line \d+ "([^"]+)"', re.M)


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8").stdout


def own_code(path: pathlib.Path) -> str | None:
    """Code du fichier lui-même après le préprocesseur (sans le contenu des en-têtes)."""
    language = "/TP" if path.suffix == ".cpp" else "/TC"
    result = subprocess.run(["cl", "/nologo", "/E", language, f"/I{ROOT}", "/DWIN32", "/D_WINDOWS", "/DNDEBUG",
                             "/D_CRT_SECURE_NO_WARNINGS", str(path)], cwd=ROOT, capture_output=True)
    if result.returncode != 0:
        return None
    text = result.stdout.decode("utf-8", errors="replace")
    target = str(path).replace("/", "\\").lower()
    parts = []
    current = None
    last = 0
    for match in LINE_MARK.finditer(text):
        if current is not None and current == target:
            parts.append(text[last:match.start()])
        current = match.group(1).replace("\\\\", "\\").lower()
        last = match.end()
    if current == target:
        parts.append(text[last:])
    return "".join(parts)


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    headers = sorted(p for f in FOLDERS for p in (ROOT / f).rglob("*.h"))
    declared_by: dict[str, set[str]] = {}
    for header in headers:
        text = header.read_bytes().decode("utf-8")
        relative = header.relative_to(ROOT).as_posix()
        declared_by[relative] = set(EXTERN.findall(text))
    sources = sorted(p for f in FOLDERS for p in (ROOT / f).rglob("*") if p.suffix in (".c", ".cpp"))
    removed_total = 0
    for path in sources:
        relative = path.relative_to(ROOT).as_posix()
        before = git("show", f"{COMMIT}~1:{relative}")
        if not before:
            continue
        before_includes = set(INCLUDE_LINE.findall(before.replace("\r\n", "\n")))
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        crlf = "\r\n" in text
        text = text.replace("\r\n", "\n")
        added = [m for m in INCLUDE_LINE.finditer(text) if m.group(1) not in before_includes
                 and m.group(1) in declared_by]
        if not added:
            continue
        code = own_code(path)
        if code is None:
            print(f"{relative}: préprocesseur en échec, laissé tel quel")
            continue
        used = set(re.findall(r"\bg_\w+\b", code))
        removable = [m for m in added if not (declared_by[m.group(1)] & used)]
        if not removable:
            continue
        removed_total += len(removable)
        for match in sorted(removable, key=lambda m: m.start(), reverse=True):
            text = text[:match.start()] + text[match.end():]
        if not dry_run:
            if crlf:
                text = text.replace("\n", "\r\n")
            path.write_bytes(text.encode("utf-8"))
    print(f"{removed_total} inclusions inutiles retirées")
    return 0


if __name__ == "__main__":
    sys.exit(main())
