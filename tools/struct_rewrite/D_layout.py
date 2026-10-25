"""Bibliothèque de l'agent D : remplace un bloc d'octets du decomp par une donnée typée et nommée.

Un bloc du decomp (« uint8_t g_FtObservedAbsoluteData_00563BD0[20]; » lu par
« *(long *)(g_FtObservedAbsoluteData_00563BD0 + 0x10) ») devient une structure ou un scalaire
déclaré dans un en-tête ; chaque accès par décalage devient l'accès au champ :

    *(T *)(ANCIEN + d)        ->  NOUVEAU.champ             (même type que le champ)
                              ->  (*(T *)&NOUVEAU.champ)    (autre type : lecture identique)
    ((T *)(ANCIEN + d))[i]    ->  NOUVEAU.tableau[i]        ou ((T *)&NOUVEAU.champ)[i]
    (T *)(ANCIEN + d)         ->  (T *)&NOUVEAU.champ
    FT_LONG_AT(ANCIEN, d)...  ->  macros locales développées d'abord, puis comme ci-dessus

Les déclarations « extern » de l'ancien nom disparaissent au profit de l'en-tête du bloc, inclus
par chaque fichier qui l'emploie ; la définition devient « NouveauType NOUVEAU; » précédée de
« /* Origine : 0x… ANCIEN. */ ». Les formes non reconnues sont signalées (fichier:ligne) et se
corrigent à la main. Le script est rejouable sur un arbre fusionné : il ne traite que les anciens
noms encore présents.

Emploi : un script de lot (tools/struct_rewrite/D_<nn>_*.py) décrit ses blocs puis appelle run().
"""
from __future__ import annotations

import pathlib
import re
import sys
from dataclasses import dataclass, field as dc_field

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
NUM = r"(?:0x[0-9A-Fa-f]+|\d+)[uUlL]*"

SIZES = {
    "char": 1, "signed char": 1, "unsigned char": 1, "uint8_t": 1, "int8_t": 1, "BYTE": 1,
    "short": 2, "signed short": 2, "unsigned short": 2, "int16_t": 2, "uint16_t": 2,
    "short int": 2, "unsigned short int": 2, "WORD": 2,
    "int": 4, "signed int": 4, "unsigned int": 4, "unsigned": 4, "long": 4, "signed long": 4,
    "unsigned long": 4, "int32_t": 4, "uint32_t": 4, "FtAddress32": 4, "float": 4, "DWORD": 4,
    "LONG": 4, "long int": 4, "unsigned long int": 4,
    "double": 8, "int64_t": 8, "uint64_t": 8, "I32": 4, "U32": 4, "U8": 1,
}
# Types de même taille et de même lecture (entiers signés 32 bits sous Windows).
KINDS = {
    "int": "i4", "signed int": "i4", "long": "i4", "signed long": "i4", "int32_t": "i4",
    "LONG": "i4", "long int": "i4",
    "unsigned int": "u4", "unsigned": "u4", "unsigned long": "u4", "uint32_t": "u4",
    "FtAddress32": "u4", "DWORD": "u4", "unsigned long int": "u4",
    "short": "i2", "signed short": "i2", "int16_t": "i2", "short int": "i2",
    "unsigned short": "u2", "uint16_t": "u2", "unsigned short int": "u2", "WORD": "u2",
    "char": "i1", "signed char": "i1", "int8_t": "i1",
    "unsigned char": "u1", "uint8_t": "u1", "BYTE": "u1",
    "float": "f4", "double": "f8", "I32": "i4", "U32": "u4", "U8": "u1",
}


def norm(type_text: str) -> str:
    text = " ".join(type_text.replace("*", " * ").split())
    return text.replace("* *", "**").replace(" *", "*").replace("*", " *").strip()


def same_kind(a: str, b: str) -> bool:
    a, b = norm(a), norm(b)
    return a == b or (KINDS.get(a) is not None and KINDS.get(a) == KINDS.get(b))


def size_of(type_text: str) -> int | None:
    t = norm(type_text)
    if t.endswith("*"):
        return 4  # pointeur 32 bits de l'original
    return SIZES.get(t)


@dataclass
class Field:
    name: str
    offset: int
    ctype: str
    dims: list = dc_field(default_factory=list)

    def element_size(self) -> int:
        size = size_of(self.ctype)
        if size is None:
            raise ValueError(f"taille inconnue : {self.ctype}")
        return size

    def total_size(self) -> int:
        count = 1
        for dim in self.dims:
            count *= dim
        return self.element_size() * count


@dataclass
class Block:
    old: str
    new: str
    ctype: str                      # type de la nouvelle donnée (structure ou scalaire)
    header: str                     # en-tête qui la déclare, chemin d'inclusion
    fields: list | None = None      # None : scalaire (un seul champ au décalage 0)
    old_elem: str = "uint8_t"       # type d'élément de l'ancienne déclaration
    old_is_array: bool = True
    split: bool = False             # True : chaque champ devient une globale (son nom)
    address: int = 0                # adresse d'origine (définitions séparées)

    def all_fields(self) -> list:
        if self.fields is None:
            return [Field("", 0, self.ctype)]
        return self.fields


def locate(block: Block, offset: int):
    """(champ, chemin, reste) pour le premier élément qui contient offset, ou None."""
    for f in block.all_fields():
        if f.offset <= offset < f.offset + f.total_size():
            index, rest = divmod(offset - f.offset, f.element_size())
            path = f.name
            for position, dim in enumerate(f.dims):
                stride = 1
                for later in f.dims[position + 1:]:
                    stride *= later
                path += f"[{index // stride}]"
                index %= stride
            return f, path, rest
    return None


def base(block: Block) -> str:
    return block.fields[0].name if block.split else block.new


def member(block: Block, path: str) -> str:
    if block.split:
        return path
    if not path:
        return block.new
    return f"{block.new}.{path}" if not path.startswith("[") else f"{block.new}{path}"


class Rewriter:
    def __init__(self, blocks: list[Block]):
        self.blocks = {b.old: b for b in blocks}
        self.warnings: list[str] = []
        self.global_macros: dict | None = None

    # --- développement des macros locales d'accès par décalage -------------------------------
    MACRO_DEF = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(FT_\w+)\(([^)]*)\)[ \t]*((?:[^\n]*\\\n)*[^\n]*)$", re.M)

    def macro_definitions(self, text: str, path: pathlib.Path, cache: dict) -> dict:
        defs = {}
        includes = re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', text, re.M)
        for include in includes:
            name = include.split("/")[-1]
            for candidate in cache.get(name, []):
                for m in self.MACRO_DEF.finditer(candidate):
                    defs.setdefault(m.group(1), (m.group(2), m.group(3)))
        for m in self.MACRO_DEF.finditer(text):
            defs[m.group(1)] = (m.group(2), m.group(3))
        # Macros des en-têtes inclus indirectement : définition unique dans tout legacy/.
        if self.global_macros is None:
            found: dict = {}
            for texts in cache.values():
                for candidate in texts:
                    for m in self.MACRO_DEF.finditer(candidate):
                        found.setdefault(m.group(1), set()).add((m.group(2).replace(" ", ""), m.group(3).strip()))
            self.global_macros = {k: next(iter(v)) for k, v in found.items() if len(v) == 1}
        for name, definition in self.global_macros.items():
            defs.setdefault(name, definition)
        return defs

    @staticmethod
    def split_args(text: str, start: int):
        """Arguments d'un appel dont la parenthèse ouvrante est à start ; (args, fin)."""
        depth, args, current = 0, [], start + 1
        i = start
        while i < len(text):
            c = text[i]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    args.append(text[current:i])
                    return args, i + 1
            elif c == "," and depth == 1:
                args.append(text[current:i])
                current = i + 1
            i += 1
        return None, start

    def expand_macros(self, text: str, defs: dict, names_re: re.Pattern) -> str:
        if not defs:
            return text
        call = re.compile(r"\b(" + "|".join(map(re.escape, defs)) + r")\s*\(")
        out, pos = [], 0
        for m in call.finditer(text):
            if m.start() < pos:
                continue
            args, end = self.split_args(text, m.end() - 1)
            if args is None or not any(names_re.search(a) for a in args):
                continue
            if re.search(r"[;{]", defs[m.group(1)][1]):
                continue  # macro d'instruction : seul son argument est réécrit
            params = [p.strip() for p in defs[m.group(1)][0].split(",")]
            if len(params) != len(args):
                continue
            body = defs[m.group(1)][1].replace("\\\n", " ").strip()
            for p, a in zip(params, args):
                body = re.sub(r"\b" + re.escape(p) + r"\b", lambda _m, a=a: "(" + a.strip() + ")", body)
            out.append(text[pos:m.start()])
            out.append(body)
            pos = end
        out.append(text[pos:])
        return "".join(out)

    # --- réécriture --------------------------------------------------------------------------
    def value_expr(self, block: Block, offset: int, access: str, where: str) -> str:
        found = locate(block, offset)
        access_n = norm(access)
        if found is None:
            self.warnings.append(f"{where}: {block.old}+{offset:#x} hors des champs")
            return f"(*({access} *)((uint8_t *)&{base(block)} + {offset:#x}))"
        f, path, rest = found
        target = member(block, path)
        if rest:
            self.warnings.append(f"{where}: {block.old}+{offset:#x} au milieu de {f.name}")
            return f"(*({access} *)((uint8_t *)&{target} + {rest}))"
        field_n = norm(f.ctype)
        if access_n == field_n or (KINDS.get(access_n) and KINDS.get(access_n) == KINDS.get(field_n)):
            return target
        if size_of(access_n) != f.element_size():
            self.warnings.append(f"{where}: {block.old}+{offset:#x} lu en {access_n} dans {f.name} ({field_n})")
        return f"(*({access} *)&{target})"

    def pointer_expr(self, block: Block, offset: int, access: str, where: str) -> str:
        found = locate(block, offset)
        if found is None:
            if offset == 0:
                return f"({access} *)&{base(block)}"
            self.warnings.append(f"{where}: pointeur {block.old}+{offset:#x} hors des champs")
            return f"({access} *)((uint8_t *)&{base(block)} + {offset:#x})"
        f, path, rest = found
        if offset == 0 and access and norm(access) in ("void", "unsigned char", "uint8_t", "char") and f.total_size() < self.block_size(block):
            return f"({access} *)&{base(block)}"
        target = member(block, path)
        if rest:
            self.warnings.append(f"{where}: pointeur {block.old}+{offset:#x} au milieu de {f.name}")
            return f"({access} *)((uint8_t *)&{target} + {rest})"
        return f"({access} *)&{target}"

    @staticmethod
    def block_size(block: Block) -> int:
        return max((f.offset + f.total_size() for f in block.all_fields()), default=0)

    def rewrite_text(self, text: str, rel: str, visible: dict) -> str:
        for block in self.blocks.values():
            if not re.search(r"\b" + re.escape(block.old) + r"\b", text):
                continue
            old_elem, old_is_array = visible.get(block.old, (block.old_elem, block.old_is_array))
            text = self.rewrite_block(text, rel, block, old_elem, old_is_array)
        return text

    def rewrite_block(self, text: str, rel: str, block: Block, old_elem: str, old_is_array: bool) -> str:
        old = re.escape(block.old)
        mark = "\x01"  # adresse d'octet du bloc + décalage : \x01<décalage>\x02
        elem_size = size_of(old_elem) or 1

        def blk(offset: int) -> str:
            return f"{mark}{offset}\x02"

        protected = []

        def protect(m):
            protected.append(m.group(0))
            return f"\x03{len(protected) - 1}\x04"
        # Commentaires d'origine, déclarations extern et chaînes : jamais réécrits ici.
        text = re.sub(r"Origine : 0x[0-9A-Fa-f]{8} \w+|\"(?:[^\"\\\n]|\\.)*\"", protect, text)
        # 1. formes d'adresse de l'ancien nom
        byte_cast = r"\(\s*(?:const\s+)?(?:unsigned\s+char|uint8_t|char|signed\s+char|BYTE)\s*\*\s*\)\s*(?:\(\s*void\s*\*\s*\)\s*)?"
        text = re.sub(byte_cast + r"\(?\s*&\s*" + old + r"\b\s*\)?", lambda m: blk(0), text)
        text = re.sub(r"\(\s*uintptr_t\s*\)\s*\(?\s*&\s*" + old + r"\b\s*\)?", lambda m: f"(uintptr_t){blk(0)}", text)
        if old_is_array:
            def element(m):
                return f"(*({old_elem} *){blk(int(m.group(1).rstrip('uUlL'), 0) * elem_size)})"
            text = re.sub(r"(?<![\w.>])" + old + r"\s*\[\s*(" + NUM + r")\s*\]", element, text)
            # Index variable : ANCIEN[expr]
            out, pos = [], 0
            for m in re.finditer(r"(?<![\w.>&])" + old + r"\s*\[", text):
                if m.start() < pos:
                    continue
                depth, i = 1, m.end()
                while i < len(text) and depth:
                    depth += text[i] == "["
                    depth -= text[i] == "]"
                    i += 1
                index = text[m.end():i - 1].strip()
                first = block.all_fields()[0]
                target = member(block, first.name) if first.name else (block.new if not block.split else first.name)
                if first.offset == 0 and len(first.dims) == 1 and same_kind(first.ctype, old_elem):
                    replacement = f"{target}[{index}]"
                else:
                    replacement = f"(({old_elem} *)&{base(block)})[{index}]"
                    self.warnings.append(f"{rel}: index variable {block.old}[{index}] ({old_elem})")
                out.append(text[pos:m.start()])
                out.append(replacement)
                pos = i
            out.append(text[pos:])
            text = "".join(out)
            if elem_size == 1:
                text = re.sub(r"&\s*" + old + r"\b(?!\s*\[)", lambda m: blk(0), text)
                text = re.sub(r"(?<![\w.>])" + old + r"\b(?!\s*\[)", lambda m: blk(0), text)
            else:
                text = re.sub(r"(?<![\w.>&])" + old + r"\s*\+\s*(" + NUM + r")\b(?!\s*[\[*/])",
                              lambda m: f"({old_elem} *){blk(int(m.group(1).rstrip('uUlL'), 0) * elem_size)}", text)
                text = re.sub(r"(?<![\w.>&])" + old + r"\b(?!\s*\[)", lambda m: f"({old_elem} *){blk(0)}", text)
        else:
            text = re.sub(r"&\s*" + old + r"\b", lambda m: f"({old_elem} *){blk(0)}", text)
            text = re.sub(r"(?<![\w.>])" + old + r"\b", lambda m: f"(*({old_elem} *){blk(0)})", text)
        B = re.escape(mark) + r"(\d+)\x02"
        # 2. simplifications
        def strip_number_parens(m):
            line = re.sub(r"\(\s*\(\s*(" + NUM + r")\s*\)\s*\)", lambda n: "(" + n.group(1) + ")", m.group(0))
            return re.sub(r"(\+\s*)\(\s*(" + NUM + r")\s*\)", lambda n: n.group(1) + n.group(2), line)
        for _ in range(6):
            before = text
            text = re.sub(r"[^\n]*\x01[^\n]*", strip_number_parens, text)
            text = re.sub(r"\(\s*void\s*\*\s*\)\s*" + B, lambda m: blk(int(m.group(1))), text)
            text = re.sub(r"\(\s*" + B + r"\s*\)", lambda m: blk(int(m.group(1))), text)
            text = re.sub(byte_cast + B, lambda m: blk(int(m.group(1))), text)
            text = re.sub(byte_cast + r"\(\s*uintptr_t\s*\)\s*" + B, lambda m: blk(int(m.group(1))), text)
            text = re.sub(B + r"\s*\+\s*\(\s*(" + NUM + r")\s*\)",
                          lambda m: blk(int(m.group(1)) + int(m.group(2).rstrip("uUlL"), 0)), text)
            text = re.sub(B + r"\s*\+\s*(" + NUM + r")(?![\w.])(?!\s*[\[*/(])",
                          lambda m: blk(int(m.group(1)) + int(m.group(2).rstrip("uUlL"), 0)), text)
            text = re.sub(r"\(\s*(" + NUM + r")\s*\)\s*\+\s*" + B,
                          lambda m: blk(int(m.group(2)) + int(m.group(1).rstrip("uUlL"), 0)), text)
            if text == before:
                break
        cast = r"\(\s*((?:const\s+)?[A-Za-z_][\w \t]*?(?:\s*\*)*)\s*\*\s*\)\s*"
        lines_before = text

        def where(pos: int) -> str:
            return f"{rel}:{lines_before.count(chr(10), 0, pos) + 1}"
        # 3. lecture indexée ((T *)BLK)[i]
        indexed_re = re.compile(r"\(\s*" + cast + B + r"\s*\)\s*\[")
        out, pos = [], 0
        for m in indexed_re.finditer(text):
            if m.start() < pos:
                continue
            depth, i = 1, m.end()
            while i < len(text) and depth:
                depth += text[i] == "["
                depth -= text[i] == "]"
                i += 1
            index = text[m.end():i - 1].strip()
            access, offset = m.group(1), int(m.group(2))
            step = size_of(access) or 1
            constant = re.fullmatch(r"(" + NUM + r")", index)
            suffix = re.fullmatch(r"(.+?)\s*([+-])\s*(" + NUM + r")", index)
            variable, shift = index, 0
            if constant:
                variable, shift = "", int(constant.group(1).rstrip("uUlL"), 0)
            elif suffix and "?" not in suffix.group(1):
                variable = suffix.group(1)
                shift = int(suffix.group(3).rstrip("uUlL"), 0) * (1 if suffix.group(2) == "+" else -1)
            start = offset + shift * step
            if not variable:
                replacement = self.value_expr(block, start, access, where(m.start()))
            else:
                found = locate(block, start)
                replacement = None
                if found:
                    f, path, rest = found
                    if not rest and f.dims and same_kind(access, f.ctype) and len(f.dims) == 1:
                        first = (start - f.offset) // step
                        name = member(block, f.name)
                        replacement = f"{name}[{variable}{' + ' + str(first) if first else ''}]"
                if replacement is None:
                    replacement = f"({self.pointer_expr(block, offset, access, where(m.start()))})[{index}]"
                    self.warnings.append(f"{where(m.start())}: index variable sur {block.old}+{offset:#x} ({access})")
            out.append(text[pos:m.start()])
            out.append(replacement)
            pos = i
        out.append(text[pos:])
        text = "".join(out)
        # 4. lecture de valeur *(T *)BLK, aussi *((T *)BLK)
        text = re.sub(r"\*\s*\(\s*(" + cast + B + r")\s*\)", lambda m: "*" + m.group(1), text)
        text = re.sub(r"\*\s*" + cast + B, lambda m: self.value_expr(block, int(m.group(2)), m.group(1), where(m.start())), text)
        # 5. pointeur (T *)BLK
        text = re.sub(cast + B, lambda m: self.pointer_expr(block, int(m.group(2)), m.group(1), where(m.start())), text)
        # 6. reste : adresse d'octet brute
        def raw(m):
            offset = int(m.group(1))
            self.warnings.append(f"{where(m.start())}: adresse brute {block.old}+{offset:#x}")
            found = locate(block, offset)
            if found:
                f, path, rest = found
                target = member(block, path) if path else base(block)
                return f"((uint8_t *)&{target} + {rest})" if rest else f"((uint8_t *)&{target})"
            return f"((uint8_t *)&{base(block)} + {offset:#x})" if offset else f"((uint8_t *)&{base(block)})"
        text = re.sub(B, raw, text)
        text = re.sub(r"\x03(\d+)\x04", lambda m: protected[int(m.group(1))], text)
        return text


FORMATS = {"i1": "b", "u1": "B", "i2": "h", "u2": "H", "i4": "i", "u4": "I", "f4": "f", "f8": "d"}


def kind_of(type_text: str) -> str | None:
    t = norm(type_text)
    if t.endswith("*"):
        return "u4"
    return KINDS.get(t)


def initializer_bytes(body: str, old_type: str) -> bytes | None:
    """Octets d'un initialiseur « { 1, 0x2, -3, ... } » lu dans le type d'élément old_type."""
    import struct
    kind = kind_of(old_type)
    if kind in ("i1", "u1") and body.strip().startswith('"'):
        # Littéraux de chaîne concaténés : octets avec leurs échappements C.
        out = bytearray()
        for literal in re.findall(r'"((?:[^"\\]|\\.)*)"', body, re.S):
            i = 0
            while i < len(literal):
                c = literal[i]
                if c != "\\":
                    out += c.encode("latin-1")
                    i += 1
                    continue
                nxt = literal[i + 1]
                if nxt in "01234567":
                    m = re.match(r"[0-7]{1,3}", literal[i + 1:])
                    out.append(int(m.group(0), 8) & 0xFF)
                    i += 1 + len(m.group(0))
                elif nxt == "x":
                    m = re.match(r"[0-9A-Fa-f]+", literal[i + 2:])
                    out.append(int(m.group(0), 16) & 0xFF)
                    i += 2 + len(m.group(0))
                else:
                    out += {"n": b"\n", "t": b"\t", "r": b"\r", "\\": b"\\", '"': b'"', "'": b"'",
                            "0": b"\0", "a": b"\a", "b": b"\b", "f": b"\f", "v": b"\v", "?": b"?"}[nxt]
                    i += 2
        return bytes(out)
    if kind is None or '"' in body or "'" in body:
        return None
    inner = re.sub(r"/\*.*?\*/|//[^\n]*", "", body.strip()[1:-1], flags=re.S)
    tokens = [t.strip() for t in inner.replace("{", ",").replace("}", ",").split(",") if t.strip()]
    out = bytearray()
    for token in tokens:
        token = re.sub(r"[uUlL]+$", "", token)
        if kind.startswith("f"):
            value = float(token.rstrip("fF"))
            out += struct.pack("<" + FORMATS[kind], value)
            continue
        try:
            value = int(token, 0)
        except ValueError:
            return None
        size = int(kind[1])
        out += (value & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
    return bytes(out)


def typed_values(data: bytes, f: Field) -> str:
    """Initialiseur C du champ f lu dans data (accolades imbriquées selon ses dimensions)."""
    import struct
    kind = kind_of(f.ctype)
    size = f.element_size()
    count = 1
    for dim in f.dims:
        count *= dim
    values = []
    for i in range(count):
        start = f.offset + i * size
        chunk = data[start:start + size]
        if len(chunk) < size:
            chunk = chunk + bytes(size - len(chunk))
        value = struct.unpack("<" + FORMATS[kind], chunk)[0]
        if kind.startswith("f"):
            text = repr(value)
            values.append(text + ("f" if kind == "f4" else ""))
        else:
            values.append(str(value) + ("u" if kind == "u4" and value > 0x7FFFFFFF else ""))
    if not f.dims:
        return values[0]

    def nest(items, dims):
        if len(dims) == 1:
            if len(items) > 12:
                rows = [", ".join(items[i:i + 12]) for i in range(0, len(items), 12)]
                return "{\n        " + ",\n        ".join(rows) + "\n    }"
            return "{ " + ", ".join(items) + " }"
        step = len(items) // dims[0]
        rows = [nest(items[i * step:(i + 1) * step], dims[1:]) for i in range(dims[0])]
        return "{\n    " + ",\n    ".join(rows) + "\n}"
    return nest(values, f.dims)


def array_dims(b: Block) -> str:
    """Dimensions d'un bloc non découpé fait d'un seul champ sans nom (tableau typé)."""
    if b.fields and len(b.fields) == 1 and not b.fields[0].name:
        return "".join(f"[{d}]" for d in b.fields[0].dims)
    return ""


def new_names(blocks: list) -> list[str]:
    names = []
    for b in blocks:
        names.extend(f.name for f in b.fields) if b.split else names.append(b.new)
    return [n for n in names if n]


def tidy(text: str, names: list[str]) -> str:
    """Parenthèses superflues laissées par les macros autour des nouveaux noms."""
    if not names:
        return text
    name = r"(?:" + "|".join(map(re.escape, names)) + r")\b(?:\.\w+|\[[^\[\]\n]*\])*"
    simple = re.compile(r"(?<![\w\]\)])\(\s*(" + name + r")\s*\)")
    double = re.compile(r"(?<![\w\]\)])\(\s*(\((?:[^()\n]|\([^()\n]*\))*\))\s*\)")

    def line_fix(m):
        line = m.group(0)
        for _ in range(6):
            before = line
            line = simple.sub(lambda n: n.group(1), line)
            line = double.sub(lambda n: n.group(1), line)
            if line == before:
                break
        return line
    return re.sub(r"[^\n]*\b(?:" + "|".join(map(re.escape, names)) + r")\b[^\n]*", line_fix, text)


def read(path: pathlib.Path):
    raw = path.read_bytes()
    has_bom = raw.startswith(b"\xef\xbb\xbf")
    text = raw.decode("utf-8-sig")
    newline = "\r\n" if "\r\n" in text else "\n"
    return text.replace("\r\n", "\n"), newline, has_bom


def write(path: pathlib.Path, text: str, newline: str, has_bom: bool) -> None:
    data = text.replace("\n", newline).encode("utf-8")
    path.write_bytes((b"\xef\xbb\xbf" if has_bom else b"") + data)


def visible_declarations(text: str, by_name: dict, blocks: list) -> dict:
    """Type d'élément et forme (tableau ou non) de l'ancien nom tel que ce fichier le voit."""
    # Le fichier puis ses en-têtes, inclusions imbriquées comprises (une même unité de
    # compilation voit des déclarations compatibles : la première trouvée suffit).
    sources, queue, seen = [text], [text], set()
    for _ in range(6):
        following = []
        for source in queue:
            for include in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', source, re.M):
                name = include.split("/")[-1]
                if name in seen:
                    continue
                seen.add(name)
                following.extend(by_name.get(name, []))
        sources.extend(following)
        queue = following
    found = {}
    for b in blocks:
        pattern = re.compile(r"^[ \t]*(?:extern[ \t]+)?((?:const[ \t]+)?[A-Za-z_][\w \t]*?[ \t\*]+)" + re.escape(b.old)
                             + r"[ \t]*(\[[^\]\n]*\])?[ \t]*(?:;|=)", re.M)
        for source in sources:
            m = pattern.search(source)
            if m:
                found[b.old] = (norm(m.group(1)), bool(m.group(2)))
                break
    return found


def run(blocks: list[Block], dry_run: bool = False) -> int:
    files = [p for p in sorted(ROOT.rglob("*")) if p.suffix in (".c", ".cpp", ".h")]
    contents = {p: read(p) for p in files}
    by_name: dict[str, list[str]] = {}
    for p, (t, _, _) in contents.items():
        by_name.setdefault(p.name, []).append(t)
    present = [b for b in blocks if any(re.search(r"\b" + re.escape(b.old) + r"\b", t) for t, _, _ in contents.values())]
    if not present:
        print("rien à faire : aucun ancien nom présent")
        return 0
    rewriter = Rewriter(present)
    names_re = re.compile(r"\b(" + "|".join(re.escape(b.old) for b in present) + r")\b")
    changed = 0
    results = {}
    for path, (text, newline, has_bom) in contents.items():
        if not names_re.search(text):
            continue
        rel = path.relative_to(ROOT.parent).as_posix()
        original = text
        headers = set()
        for b in present:
            if not re.search(r"\b" + re.escape(b.old) + r"\b", text):
                continue
            headers.add(b.header)
            # Déclarations extern de l'ancien nom (une ligne).
            text = re.sub(r"^[ \t]*extern[ \t]+[^;(){}\n]*?\b" + re.escape(b.old) + r"\b[ \t]*(?:\[[^\]\n]*\])*[ \t]*;[^\n]*\n",
                          "", text, flags=re.M)
            # Définition : marqueur du decomp puis « type ANCIEN[...]; ».
            def definition(m, b=b):
                address = int(m.group(2), 16)
                indent, comments = m.group(1), m.group(3) or ""
                if not b.split:
                    return f"{indent}/* Origine : 0x{address:08X} {b.old}. */\n{comments}{b.ctype} {b.new}{array_dims(b)};\n"
                lines = []
                for f in b.fields:
                    dims = "".join(f"[{d}]" for d in f.dims)
                    lines.append(f"{indent}/* Origine : 0x{address + f.offset:08X} {b.old}. */\n{f.ctype} {f.name}{dims};\n")
                return comments + "".join(lines)
            comment_lines = r"((?:[ \t]*(?:/\*[^\n]*\*/|//[^\n]*)[ \t]*\n)*)"
            text = re.sub(r"^([ \t]*)// GLOBAL: FUNWIN (0x[0-9A-Fa-f]{8})[ \t]*\n" + comment_lines + r"[ \t]*(?!extern)[A-Za-z_][\w \t\*]*\b"
                          + re.escape(b.old) + r"[ \t]*(?:\[[^\]\n]*\])*[ \t]*;[^\n]*\n", definition, text, flags=re.M)
            # Définition initialisée : « type ANCIEN[...] = { ... }; » (octets ou mots du decomp).
            def initialized(m, b=b):
                address = int(m.group(2), 16)
                indent, comments, old_type = m.group(1), m.group(3) or "", norm(m.group(4))
                data = initializer_bytes(m.group(5), old_type)
                if data is None:
                    rewriter.warnings.append(f"{rel}: initialiseur de {b.old} non converti")
                    return m.group(0)
                if not b.split:
                    if b.fields is None or (len(b.fields) == 1 and not b.fields[0].name):
                        field = b.fields[0] if b.fields else Field("", 0, b.ctype)
                        value = typed_values(data, field)
                        return (f"{indent}/* Origine : 0x{address:08X} {b.old}. */\n{comments}"
                                f"{b.ctype} {b.new}{array_dims(b)} = {value};\n")
                    parts = [typed_values(data, f) for f in b.fields]
                    body = ",\n".join("    " + p for p in parts)
                    return f"{indent}/* Origine : 0x{address:08X} {b.old}. */\n{comments}{b.ctype} {b.new} = {{\n{body}\n}};\n"
                lines = []
                for f in b.fields:
                    dims = "".join(f"[{d}]" for d in f.dims)
                    lines.append(f"{indent}/* Origine : 0x{address + f.offset:08X} {b.old}. */\n"
                                 f"{f.ctype} {f.name}{dims} = {typed_values(data, f)};\n")
                return comments + "".join(lines)
            text = re.sub(r"^([ \t]*)// GLOBAL: FUNWIN (0x[0-9A-Fa-f]{8})[ \t]*\n" + comment_lines
                          + r"[ \t]*(?!extern)((?:const[ \t]+)?[A-Za-z_][\w \t\*]*?)[ \t\*]*\b"
                          + re.escape(b.old) + r"[ \t]*(?:\[[^\]\n]*\])*[ \t]*=[ \t]*(\{[^;]*\}|(?:\s*\"(?:[^\"\\\n]|\\.)*\")+)[ \t]*;[^\n]*\n",
                          initialized, text, flags=re.M)
        visible = visible_declarations(original, by_name, present)
        defs = rewriter.macro_definitions(text, path, by_name)
        for _ in range(4):
            expanded = rewriter.expand_macros(text, defs, names_re)
            if expanded == text:
                break
            text = expanded
        text = rewriter.rewrite_text(text, rel, visible)
        for header in sorted(headers):
            own = path.name == header.split("/")[-1]
            include = f'#include "{header}"\n'
            if own or include in text:
                continue
            first = re.search(r"^#include[^\n]*\n", text, re.M)
            if first:
                text = text[:first.end()] + include + text[first.end():]
            else:
                guard = re.search(r"^#define[ \t]+\w+_H\w*[ \t]*\n", text, re.M)
                position = guard.end() if guard else 0
                text = text[:position] + include + text[position:]
        text = tidy(text, new_names(present))
        results[path] = text
        if text != original:
            changed += 1
            if not dry_run:
                write(path, text, newline, has_bom)
    for warning in rewriter.warnings:
        print("à revoir :", warning)
    left = []
    for path in files:
        text = results.get(path, contents[path][0])
        for i, line in enumerate(text.split("\n"), 1):
            if "Origine : 0x" in line:
                continue
            for b in present:
                if re.search(r"\b" + re.escape(b.old) + r"\b", line):
                    left.append(f"{path.relative_to(ROOT.parent).as_posix()}:{i}: {line.strip()}")
    for item in left:
        print("reste :", item)
    print(f"{len(present)} bloc(s), {changed} fichier(s) modifié(s), {len(rewriter.warnings)} avertissement(s), {len(left)} reste(s)")
    return 0


def main_for(blocks: list[Block]) -> int:
    return run(blocks, dry_run="--dry-run" in sys.argv)
