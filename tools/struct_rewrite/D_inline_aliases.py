"""Agent D : remplace les macros d'alias nommées d'après une adresse par leur définition.

usage : python tools/struct_rewrite/D_inline_aliases.py <fichier.c|.cpp> [...] [--dry-run]

Une macro sans paramètre définie dans le fichier (« #define FT_RACE_VALUE_00563BD0 \\ » suivi de
« FT_DWORD_IN(g_FtObservedAbsoluteData_00563BD0, 0) ») dont le nom contient une adresse ou
« Observed » est supprimée ; chacun de ses emplois dans le fichier reçoit sa définition, entre
parenthèses si besoin. Les « #undef » de ces macros disparaissent. Les accès par décalage ainsi
mis au jour sont ensuite réécrits par les scripts de structure (D_layout.py). Un en-tête n'est
pas traité (ses macros servent ailleurs) : ses alias se renomment par table.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
BAD = re.compile(r"(?:ObservedAbsoluteData|OpaqueZeroFillRegion|ObservedDataBlock|ObservedInitializedBlock"
                 r"|ObservedDouble|ObservedGlobal|ObservedPointer)|(?:_|By|Offset)(?:0x)?[0-9A-Fa-f]{6,8}(?:\b|_)")
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?![\w(])[ \t]*((?:[^\n]*\\\n)*[^\n]*)\n", re.M)


def wrap(body: str) -> str:
    body = " ".join(body.replace("\\\n", " ").split())
    if re.fullmatch(r"[\w.]+(?:\[[^\[\]]*\])*", body):
        return body
    if body.startswith("(") and body.endswith(")"):
        depth = 0
        for i, c in enumerate(body):
            depth += c == "("
            depth -= c == ")"
            if depth == 0 and i < len(body) - 1:
                break
        else:
            return body
    return f"({body})"


def process(path: pathlib.Path, dry_run: bool) -> int:
    raw = path.read_bytes()
    has_bom = raw.startswith(b"\xef\xbb\xbf")
    text = raw.decode("utf-8-sig")
    newline = "\r\n" if "\r\n" in text else "\n"
    text = text.replace("\r\n", "\n")
    count = 0
    while True:
        target = None
        for m in DEFINE.finditer(text):
            name = m.group(1)
            if BAD.search(name) and m.group(2).strip():
                target = m
                break
        if target is None:
            break
        name, body = target.group(1), wrap(target.group(2))
        if re.search(r"\b" + re.escape(name) + r"\b", body):
            print(f"{path}: {name} récursive, ignorée")
            break
        before, after = text[:target.start()], text[target.end():]
        # Emplois jusqu'à une éventuelle redéfinition ou #undef.
        stop = re.search(r"^[ \t]*#[ \t]*(?:define|undef)[ \t]+" + re.escape(name) + r"\b[^\n]*\n", after, re.M)
        head, tail = (after[:stop.start()], after[stop.start():]) if stop else (after, "")
        head = re.sub(r"\b" + re.escape(name) + r"\b", lambda _m: body, head)
        if stop and re.match(r"[ \t]*#[ \t]*undef", tail):
            tail = tail[stop.end() - stop.start():]
        if re.search(r"\b" + re.escape(name) + r"\b", before):
            print(f"{path}: {name} employée avant sa définition")
        text = before + head + tail
        count += 1
    if count and not dry_run:
        path.write_bytes((b"\xef\xbb\xbf" if has_bom else b"") + text.replace("\n", newline).encode("utf-8"))
    print(f"{path.relative_to(ROOT).as_posix()}: {count} alias remplacé(s)")
    return count


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    for argument in sys.argv[1:]:
        if argument.startswith("--"):
            continue
        process(pathlib.Path(argument).resolve(), dry_run)
    return 0


if __name__ == "__main__":
    sys.exit(main())
