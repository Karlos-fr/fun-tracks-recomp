"""Étape 8.5 du plan : une seule déclaration extern par donnée globale.

Le code importé redéclare ses globales dans de nombreux en-têtes (jusqu'à quatorze copies). Pour
chaque globale g_... définie en C, l'outil garde une déclaration, dans l'en-tête du fichier qui la
définit (créé s'il n'existe pas), retire les autres, et ajoute l'inclusion de cet en-tête à chaque
fichier .c/.cpp qui emploie la globale. Les en-têtes ne s'incluent pas entre eux pour cela (pas de
cycle). Une globale définie en assembleur garde la déclaration de l'en-tête qui la déclare le plus.

Usage : python tools/dedupe_globals.py [--dry-run]
"""
from __future__ import annotations

import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
FOLDERS = ("game", "render", "platform")
EXTERN = re.compile(r"^[ \t]*extern[ \t]+(?!\"C\")([^;(]*?)\b(g_\w+)[ \t]*((?:\[[^;\]]*\])*)[ \t]*;[^\n]*\n", re.M)
DEFINITION = re.compile(r"^(?!extern\b)(?:static[ \t]+)?(?:const[ \t]+)?[A-Za-z_][\w \t\*]*?\b(g_\w+)[ \t]*(?:\[[^;=\n]*\])*[ \t]*(?:=|;)", re.M)
ASM_LABEL = re.compile(r"^_?(g_\w+)\s+(?:LABEL|D[BWDQ]|PUBLIC)\b|^PUBLIC\s+_?(g_\w+)", re.M)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)
BASIC_TYPES = {"int", "char", "short", "long", "unsigned", "signed", "float", "double", "void", "const", "volatile",
               "int8_t", "int16_t", "int32_t", "int64_t", "uint8_t", "uint16_t", "uint32_t", "uint64_t", "size_t",
               "uintptr_t", "intptr_t", "struct", "union", "enum", "static"}


def read(path: pathlib.Path) -> str:
    return path.read_bytes().decode("utf-8")


def write(path: pathlib.Path, text: str, original: bytes | None = None) -> None:
    if original is not None and b"\r\n" in original:
        text = text.replace("\r\n", "\n").replace("\n", "\r\n")
    path.write_bytes(text.encode("utf-8"))


def relative(path: pathlib.Path) -> str:
    return path.relative_to(ROOT).as_posix()


def guard_endif(text: str) -> int:
    """Position du #endif qui ferme la garde d'inclusion (le premier #if du fichier), ou -1."""
    depth = 0
    for match in re.finditer(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|endif)\b", text, re.M):
        if match.group(1).startswith("if"):
            depth += 1
        else:
            depth -= 1
            if depth == 0:
                return match.start()
    return -1


def insert_after_first_includes(text: str, insert: str) -> str:
    """Insère après le premier bloc d'inclusions du fichier (pas après une inclusion tardive)."""
    match = INCLUDE.search(text)
    if match is None:
        guard = re.search(r"^#define[ \t]+\w+[ \t]*\n", text, re.M)
        position = guard.end() if guard else 0
        return text[:position] + insert + text[position:]
    end = text.find("\n", match.end()) + 1
    while True:
        following = re.match(r'[ \t]*#[ \t]*include[ \t]*["<][^\n]*\n', text[end:])
        if not following:
            break
        end += following.end()
    return text[:end] + insert + text[end:]


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    files = sorted(p for folder in FOLDERS for p in (ROOT / folder).rglob("*")
                   if p.suffix in (".c", ".cpp", ".h", ".asm"))
    texts = {p: read(p).replace("\r\n", "\n") for p in files}

    definitions: dict[str, pathlib.Path] = {}
    definition_text: dict[str, str] = {}
    asm_defined: set[str] = set()
    for path, text in texts.items():
        if path.suffix in (".c", ".cpp"):
            for match in DEFINITION.finditer(text):
                if match.start() == 0 or text[match.start() - 1] == "\n":
                    declaration = text[match.start():match.end() - 1].strip()
                    if declaration.startswith("static"):
                        continue
                    if match.group(1) not in definitions:
                        definitions[match.group(1)] = path
                        definition_text[match.group(1)] = declaration
        elif path.suffix == ".asm":
            for match in ASM_LABEL.finditer(text):
                asm_defined.add(match.group(1) or match.group(2))

    externs: dict[str, list[tuple[pathlib.Path, str, str]]] = collections.defaultdict(list)
    for path, text in texts.items():
        if path.suffix == ".asm":
            continue
        for match in EXTERN.finditer(text):
            externs[match.group(2)].append((path, match.group(0), match.group(1)))

    # Types définis par chaque en-tête (typedef ... Nom; ou struct Nom {).
    type_owner: dict[str, pathlib.Path] = {}
    for path, text in texts.items():
        if path.suffix != ".h":
            continue
        for match in re.finditer(r"\}\s*(\w+)\s*;|typedef\s+[^;{]*?\b(\w+)\s*;", text):
            type_owner.setdefault(match.group(1) or match.group(2), path)

    owner_header: dict[str, pathlib.Path] = {}
    for name, declarations in externs.items():
        if name in definitions:
            owner_header[name] = definitions[name].with_suffix(".h")
        else:
            headers = collections.Counter(p for p, _, _ in declarations if p.suffix == ".h")
            if not headers:
                continue
            owner_header[name] = min(headers, key=lambda p: (-headers[p], len(relative(p)), relative(p)))

    new_headers: dict[pathlib.Path, list[str]] = collections.defaultdict(list)
    removals: dict[pathlib.Path, list[str]] = collections.defaultdict(list)
    additions: dict[pathlib.Path, list[str]] = collections.defaultdict(list)
    type_includes: dict[pathlib.Path, set[pathlib.Path]] = collections.defaultdict(set)
    for name, declarations in sorted(externs.items()):
        header = owner_header.get(name)
        if header is None:
            continue
        kept = [d for d in declarations if d[0] == header]
        if kept:
            keep_line = kept[0][1]
        else:
            preferred = [d for d in declarations if d[0].suffix == ".h"] or declarations
            keep_line = preferred[0][1]
            type_text = preferred[0][2]
            if name in definition_text:
                # Déclaration tirée de la définition : même type. Une dimension écrite avec un nom
                # (macro locale du .c) devient [] quand c'est la seule dimension.
                declaration = definition_text[name]
                dims = re.findall(r"\[([^\]]*)\]", declaration)
                if len(dims) == 1 and re.search(r"[A-Za-z_]", dims[0]):
                    declaration = re.sub(r"\[[^\]]*\]", "[]", declaration)
                keep_line = f"extern {declaration};\n"
                type_text = declaration
            if header.exists() and header in texts:
                additions[header].append(keep_line)
            else:
                new_headers[header].append(keep_line)
            for word in re.findall(r"\b[A-Za-z_]\w*\b", type_text):
                if word not in BASIC_TYPES and word in type_owner and type_owner[word] != header:
                    type_includes[header].add(type_owner[word])
        for path, line, _ in declarations:
            if path == header and line == keep_line and line not in removals[path]:
                continue
            if path == header and line == keep_line:
                continue
            removals[path].append(line)

    # Fichiers .c/.cpp qui emploient chaque globale : inclusion directe de son en-tête.
    users: dict[pathlib.Path, set[pathlib.Path]] = collections.defaultdict(set)
    word = re.compile(r"\bg_\w+\b")
    # Noms employés par un fichier et par les en-têtes qu'il inclut (macros qui nomment des
    # globales), sans compter les déclarations extern elles-mêmes.
    mentioned: dict[pathlib.Path, set[str]] = {}
    comment = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
    for path, text in texts.items():
        mentioned[path] = set(word.findall(EXTERN.sub("", comment.sub(" ", text))))
    included: dict[pathlib.Path, list[pathlib.Path]] = {}
    for path, text in texts.items():
        included[path] = [ROOT / name for name in INCLUDE.findall(text) if (ROOT / name) in texts]

    def closure(roots: list[pathlib.Path]) -> set[pathlib.Path]:
        seen = set(roots)
        stack = list(roots)
        while stack:
            current = stack.pop()
            for child in included.get(current, []):
                if child not in seen:
                    seen.add(child)
                    stack.append(child)
        return seen

    for path, text in texts.items():
        if path.suffix not in (".c", ".cpp"):
            continue
        reachable = closure([path])
        names: set[str] = set()
        for item in reachable:
            names |= mentioned.get(item, set())
        # En-têtes déjà vus avant le code : ceux du bloc d'inclusions du haut et ce qu'ils incluent.
        top = insert_after_first_includes(text, "\0")
        top_headers = [ROOT / n for n in INCLUDE.findall(top[:top.index("\0")]) if (ROOT / n) in texts]
        available = closure(top_headers)
        for name in names:
            header = owner_header.get(name)
            if header is None:
                continue
            if header in available:
                continue
            users[path].add(header)

    print(f"{len(owner_header)} globales, {sum(len(v) for v in removals.values())} déclarations retirées, "
          f"{len(new_headers)} en-têtes créés, {sum(len(v) for v in users.values())} inclusions vérifiées")
    if dry_run:
        return 0

    for path, lines in removals.items():
        original = path.read_bytes()
        text = texts[path]
        for line in lines:
            index = text.find(line)
            if index >= 0:
                text = text[:index] + text[index + len(line):]
        texts[path] = text
        write(path, text, original)

    for header, lines in additions.items():
        original = header.read_bytes()
        text = texts[header]
        guard_end = guard_endif(text)
        block = "".join(lines)
        text = text[:guard_end] + block + "\n" + text[guard_end:] if guard_end >= 0 else text + block
        present = set(INCLUDE.findall(text))
        wanted = [relative(p) for p in sorted(type_includes[header]) if relative(p) not in present]
        if wanted:
            text = insert_after_first_includes(text, "".join(f'#include "{w}"\n' for w in wanted))
        texts[header] = text
        write(header, text, original)

    for header, lines in new_headers.items():
        guard = "FT_" + re.sub(r"\W", "_", relative(header)).upper()
        includes = ['#include "game/base_types.h"'] + sorted(f'#include "{relative(p)}"' for p in type_includes[header])
        name = header.name
        source = header.with_suffix(".c") if header.with_suffix(".c").exists() else header.with_suffix(".cpp")
        text = (f"/**\n * @file {name}\n * @brief Données globales définies par {source.name}.\n */\n"
                f"#ifndef {guard}\n#define {guard}\n\n" + "\n".join(includes) + "\n\n#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
                + "".join(lines) + "\n#ifdef __cplusplus\n}\n#endif\n\n#endif\n")
        texts[header] = text
        header.write_bytes(text.encode("utf-8"))

    for path, headers in users.items():
        original = path.read_bytes()
        text = texts[path]
        # Seules comptent les inclusions du haut du fichier : une inclusion tardive (fichiers
        # concaténés par le decomp) arrive après les premiers emplois.
        top = insert_after_first_includes(text, "\0")
        present = set(INCLUDE.findall(top[:top.index("\0")]))
        wanted = [relative(h) for h in sorted(headers) if relative(h) not in present and h.exists()]
        if not wanted:
            continue
        insert = "".join(f'#include "{w}"\n' for w in wanted)
        block = re.search(r'^extern "C" \{\n', text, re.M) if path.suffix == ".cpp" else None
        if block is not None:
            # C++ : dans le bloc extern "C", après ses inclusions (les en-têtes du jeu sont en C).
            head, tail = text[:block.end()], text[block.end():]
            text = head + insert_after_first_includes(tail, insert)
        elif path.suffix == ".cpp":
            text = insert_after_first_includes(text, 'extern "C" {\n' + insert + "}\n")
        else:
            text = insert_after_first_includes(text, insert)
        texts[path] = text
        write(path, text, original)
    return 0


if __name__ == "__main__":
    sys.exit(main())
