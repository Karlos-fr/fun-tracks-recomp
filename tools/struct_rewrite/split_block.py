"""Remplace un bloc de données nommé par son adresse par des variables nommées (étape 4).

usage : python tools/struct_rewrite/split_block.py <description.json> [--dry-run]

Description : {"block": "g_FtObservedAbsoluteData_004BE5F4", "address": "0x004BE5F4",
  "fields": [{"offset": 0, "name": "g_menu_canada_mesh_buffer", "type": "FtAddress32",
              "count": 1, "doc": "..."}, ...], "aliases": {"g_FtAlias_..": 12}}
Le bloc d'origine est formé de variables voisines que le decomp avait regroupées : chacune devient
une globale. Accès réécrits : *(T *)(B + d), (*(T *)(void *)(B + d)), ((T *)(B + d))[i],
(T *)(B + d), FT_*_IN(B, d), FT_*_IN((B + a), b), FT_S32_AT/FT_U32_AT((unsigned long)(B + d)),
(B + a) + b, et les macros alias. La définition du bloc devient les définitions des variables, avec
leur origine ; les déclarations extern du bloc deviennent celles des variables. Ce qui reste est
signalé par le compilateur et se corrige à la main.
"""
from __future__ import annotations

import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
NUM = r"(0x[0-9A-Fa-f]+|\d+)"
TYPE = (r"(unsigned\s+long|unsigned\s+int|unsigned\s+char|unsigned\s+short|signed\s+char|long|int|"
        r"short|char|int32_t|uint32_t|int16_t|uint16_t|uint8_t|double|float|FtAddress32)")
SIZES = {"unsigned long": 4, "unsigned int": 4, "long": 4, "int": 4, "int32_t": 4, "uint32_t": 4,
         "FtAddress32": 4, "float": 4, "double": 8, "short": 2, "unsigned short": 2, "int16_t": 2,
         "uint16_t": 2, "char": 1, "unsigned char": 1, "signed char": 1, "uint8_t": 1}


def element(fields, offset):
    for field in fields:
        size = SIZES[field["type"]]
        count = field.get("count", 1)
        if field["offset"] <= offset < field["offset"] + size * count:
            index, byte = divmod(offset - field["offset"], size)
            return field, index, byte
    return None, 0, 0


def lvalue(fields, offset, access_type):
    field, index, byte = element(fields, offset)
    access_type = " ".join(access_type.split())
    if field is None:
        return None
    path = field["name"] + (f"[{index}]" if field.get("count", 1) > 1 else "")
    if byte:
        # Lecture d'une partie de l'élément (moitié d'un double...) : vue explicite.
        size = SIZES.get(access_type)
        if not size or byte % size:
            return None
        return f"(((({access_type} *)&{path}))[{byte // size}])"
    if access_type == field["type"] or (SIZES.get(access_type) == SIZES[field["type"]]
                                        and {access_type, field["type"]} <= {"long", "int", "int32_t"}):
        return path
    return f"(*({access_type} *)&{path})"


def rewrite(text, spec):
    name = re.escape(spec["block"])
    fields = spec["fields"]
    count = 0
    while True:
        text, n = re.subn(r"\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)\s*\+\s*" + NUM + r"\b",
                          lambda m: f"{spec['block']} + {int(m.group(1), 0) + int(m.group(2), 0):#x}", text)
        if not n:
            break

    def replace_value(m, access_type, offset):
        nonlocal count
        expression = lvalue(fields, offset, access_type)
        if expression is None:
            return m.group(0)
        count += 1
        return expression

    text = re.sub(r"\bFT_(LONG|DWORD|U32|S32|I|ADDRESS|DOUBLE)_IN\(\s*\(?\s*" + name + r"\s*(?:\+\s*" + NUM + r")?\s*\)?\s*,\s*" + NUM + r"\s*\)",
                  lambda m: replace_value(m, "double" if m.group(1) == "DOUBLE" else "unsigned long" if m.group(1) in ("DWORD", "U32", "ADDRESS") else "long",
                                          int(m.group(2) or "0", 0) + int(m.group(3), 0)), text)
    text = re.sub(r"\bFT_(S32|U32|S16|U16|U8|S8)_AT\(\s*\(\s*(?:unsigned long|uintptr_t)\s*\)\s*\(?\s*\(?\s*" + name + r"\s*\)?\s*(?:\+\s*" + NUM + r")?\s*\)?\s*\)",
                  lambda m: replace_value(m, {"S32": "long", "U32": "unsigned long", "S16": "short", "U16": "unsigned short",
                                              "U8": "unsigned char", "S8": "signed char"}[m.group(1)], int(m.group(2) or "0", 0)), text)

    def indexed(m):
        nonlocal count
        access_type, offset, index = " ".join(m.group(1).split()), int(m.group(2) or "0", 0), m.group(3).strip()
        field, element_index, byte = element(fields, offset)
        if field is None or byte or field.get("count", 1) == 1 or SIZES[access_type] != SIZES[field["type"]]:
            return m.group(0)
        count += 1
        return f"{field['name']}[{index}]" if element_index == 0 else f"{field['name']}[{element_index} + ({index})]"
    text = re.sub(r"\(\s*\(\s*" + TYPE + r"\s*\*\s*\)\s*\(?\s*" + name + r"\s*(?:\+\s*" + NUM + r")?\s*\)?\s*\)\s*\[([^\[\]]+)\]",
                  indexed, text)
    # Parenthèses autour du nom appariées : « *(T *)B) » ne doit pas avaler la parenthèse d'un appel.
    value = (r"\*\s*\(\s*" + TYPE + r"\s*\*\s*\)\s*(?:\(\s*void\s*\*\s*\)\s*)?"
             r"(?:\(\s*(?:\(\s*unsigned char\s*\*\s*\)\s*)?&?\s*" + name + r"\s*(?:\+\s*" + NUM + r")?\s*\)|&?\s*" + name + r"(?!\s*\+))")
    text = re.sub(r"\(\s*" + value + r"\s*\)", lambda m: replace_value(m, m.group(1), int(m.group(2) or "0", 0)), text)
    text = re.sub(value, lambda m: replace_value(m, m.group(1), int(m.group(2) or "0", 0)), text)

    def pointer(m):
        nonlocal count
        field, index, byte = element(fields, int(m.group(2) or "0", 0))
        if field is None or byte:
            return m.group(0)
        count += 1
        path = field["name"] + (f"[{index}]" if field.get("count", 1) > 1 else "")
        return f"({m.group(1)} *)&{path}"
    text = re.sub(r"\(\s*" + TYPE + r"\s*\*\s*\)\s*\(\s*" + name + r"\s*(?:\+\s*" + NUM + r")?\s*\)", pointer, text)
    return text, count


def main() -> int:
    spec = json.loads(pathlib.Path(sys.argv[1]).read_text(encoding="utf-8"))
    dry_run = "--dry-run" in sys.argv
    block = spec["block"]
    total = 0
    definitions = []
    for field in spec["fields"]:
        doc = field.get("doc", "")
        array = f"[{field['count']}]" if field.get("count", 1) > 1 else ""
        definitions.append((field, doc, array))
    for path in sorted(ROOT.rglob("*")):
        if path.suffix not in (".c", ".cpp", ".h"):
            continue
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        text = raw.replace("\r\n", "\n")
        if block not in text:
            continue
        original = text
        # Redéfinitions locales du nom du bloc (vue en octets), devenues inutiles.
        text = re.sub(r"^[ \t]*#(?:define|undef)[ \t]+" + re.escape(block) + r"\b[^\n]*\n", "", text, flags=re.M)
        # Macros alias : #define ALIAS (*(T *)(B + d)) → la variable.
        for alias, offset in spec.get("aliases", {}).items():
            continued = r"(?:[^\n\\]|\\(?!\n))*"
            text = re.sub(r"#define\s+" + re.escape(alias) + r"\b" + continued + r"(?:\\\n" + continued + r")*\n",
                          "", text)
            field, index, _ = element(spec["fields"], offset)
            target = field["name"] + (f"[{index}]" if field.get("count", 1) > 1 else "")
            text = re.sub(r"\b" + re.escape(alias) + r"\b", target, text)
        # Définition : remplacée par les variables.
        definition = re.compile(r"^(?:[ \t]*/\* Origine : [^\n]*\*/\n|[ \t]*// GLOBAL: FUNWIN [^\n]*\n)?"
                                r"[ \t]*(?!extern)[A-Za-z_][\w \t\*]*\b" + re.escape(block) + r"\s*(\[[^\]]*\])?\s*(=\s*\{[^;]*\}|=\s*[^;]+)?;[^\n]*\n", re.M)
        replacement = "".join(
            f"/** {doc} */\n" * bool(doc) + f"/* Origine : {int(spec['address'], 16) + field['offset']:#010X} {block}+{field['offset']:#x}. */\n"
            f"{field['type']} {field['name']}{array}{' = ' + field['init'] if 'init' in field else ''};\n"
            for field, doc, array in definitions).replace("0X", "0x")
        text, defined = definition.subn(replacement, text, count=1)
        # Déclarations extern du bloc.
        externs = "".join(f"extern {field['type']} {field['name']}{array};\n" for field, _, array in definitions)
        text = re.sub(r"^[ \t]*extern[^;\n]*\b" + re.escape(block) + r"\b[^;\n]*;[^\n]*\n", externs, text, flags=re.M)
        text, count = rewrite(text, spec)
        if text != original:
            total += count
            print(f"{count:4d}{' (définition)' if defined else ''}  {path.relative_to(ROOT).as_posix()}")
            if not dry_run:
                path.write_bytes(text.replace("\n", newline).encode("utf-8"))
    leftover = []
    for path in sorted(ROOT.rglob("*")):
        if path.suffix in (".c", ".cpp", ".h"):
            for number, line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                if re.search(r"\b" + re.escape(block) + r"\b", line) and "Origine" not in line:
                    leftover.append(f"{path.relative_to(ROOT).as_posix()}:{number}: {line.strip()[:120]}")
    print(f"{total} accès réécrits ; restent {len(leftover)} lignes")
    print("\n".join(leftover[:40]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
