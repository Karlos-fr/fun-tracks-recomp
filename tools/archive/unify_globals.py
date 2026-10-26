"""Une seule déclaration de type par variable globale (étape 8.3).

Le code importé déclare souvent une même variable avec des types différents selon les fichiers
(signé ou non, autre taille d'élément) : chaque routine reconstruite emploie la vue qui reproduit
son code d'origine. L'outil donne à toutes les déclarations le type de la définition et, dans
chaque fichier C qui voyait un autre type entier, garde sa vue par une conversion explicite aux
endroits où la variable est lue (pas là où elle est écrite).

La vue de chaque fichier est relevée dans une révision de référence (--reference, par défaut
main) : déclarations du fichier lui-même et des en-têtes qu'il inclut, de proche en proche.

Usage : python tools/unify_globals.py [--reference REV] [--list] [NOM...]
"""
import argparse
import collections
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = "legacy"
PROJECTS = ("common", "game", "world", "raster", "engine")
INTEGER_TYPES = {
    "int": "int32_t", "int32_t": "int32_t", "long": "int32_t", "signed long": "int32_t",
    "unsigned int": "uint32_t", "uint32_t": "uint32_t", "unsigned long": "uint32_t", "unsigned": "uint32_t",
    "short": "int16_t", "int16_t": "int16_t", "signed short": "int16_t",
    "unsigned short": "uint16_t", "uint16_t": "uint16_t",
    "char": "char", "signed char": "int8_t", "int8_t": "int8_t",
    "unsigned char": "uint8_t", "uint8_t": "uint8_t",
}
DECLARATION = re.compile(r"^[ \t]*(extern[ \t]+)?((?:const[ \t]+|volatile[ \t]+)*(?:unsigned[ \t]+|signed[ \t]+)?"
                         r"[A-Za-z_]\w*)[ \t]+(g_\w+)[ \t]*(\[[^\]\n]*\])?[ \t]*(=[^;]*)?;", re.MULTILINE)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.MULTILINE)


def git_files(revision):
    out = subprocess.run(["git", "ls-tree", "-r", "--name-only", revision, LEGACY], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout
    return [p for p in out.splitlines() if p.endswith((".c", ".cpp", ".h"))]


def git_text(revision, path):
    out = subprocess.run(["git", "show", f"{revision}:{path}"], cwd=ROOT, capture_output=True, check=True).stdout
    return out.decode("utf-8", errors="replace")


def normalize(type_text):
    t = re.sub(r"\b(const|volatile)\b", "", type_text)
    t = re.sub(r"\s+", " ", t).strip()
    return INTEGER_TYPES.get(t, t)


def resolve(include, including, files):
    candidates = [str(pathlib.PurePosixPath(including).parent / include)]
    candidates += [f"{LEGACY}/{include}"] + [f"{LEGACY}/{p}/{include}" for p in PROJECTS]
    for c in candidates:
        c = str(pathlib.PurePosixPath(c))
        if c in files:
            return c
    return None


def reference_views(revision):
    """Pour chaque fichier C de la révision : nom -> ensemble des types normalisés visibles."""
    files = set(git_files(revision))
    texts = {f: git_text(revision, f) for f in files}
    local = {f: collections.defaultdict(set) for f in files}
    includes = {}
    for f, text in texts.items():
        for m in DECLARATION.finditer(text):
            element = normalize(m.group(2))
            local[f][m.group(3)].add(element + ("[]" if m.group(4) else ""))
        includes[f] = [r for r in (resolve(i, f, files) for i in INCLUDE.findall(text)) if r]
    views = {}
    for f in files:
        if f.endswith(".h"):
            continue
        seen, stack = set(), [f]
        merged = collections.defaultdict(set)
        while stack:
            current = stack.pop()
            if current in seen:
                continue
            seen.add(current)
            for name, types in local[current].items():
                merged[name] |= types
            stack.extend(includes.get(current, []))
        views[f] = merged
    return views


def current_declarations():
    found = collections.defaultdict(list)
    for path in sorted(ROOT.joinpath(LEGACY).rglob("*")):
        if path.suffix not in (".c", ".cpp", ".h"):
            continue
        text = path.read_bytes().decode("utf-8")
        for m in DECLARATION.finditer(text):
            found[m.group(3)].append((path, m))
    return found


READ = r"(?<![\w&.>])(?<!->)(?<!\+\+)(?<!--)\b{name}\b(?!\s*(?:[-+*/%&|^]?=(?!=)|<<=|>>=|\+\+|--))"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--reference", default="main")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("names", nargs="*")
    args = parser.parse_args()
    declarations = current_declarations()
    conflicts = {}
    for name, items in declarations.items():
        kinds = {normalize(m.group(2)) + ("[]" if m.group(4) else "") for _, m in items}
        if len(kinds) > 1:
            conflicts[name] = items
    if args.list or not args.names:
        for name in sorted(conflicts):
            kinds = collections.Counter(normalize(m.group(2)) + ("[]" if m.group(4) else "") for _, m in conflicts[name])
            print(f"{name}: " + ", ".join(f"{k} x{v}" for k, v in kinds.items()))
        print(f"{len(conflicts)} variable(s)")
        return 0
    views = reference_views(args.reference)
    for name in args.names:
        items = declarations.get(name, [])
        definitions = [(p, m) for p, m in items if not m.group(1) and p.suffix != ".h"]
        if len(definitions) != 1:
            print(f"{name} : {len(definitions)} définition(s) ; ignoré")
            continue
        def_path, def_match = definitions[0]
        def_type = def_match.group(2)
        def_norm = normalize(def_type)
        # 1. Déclarations au type de la définition (dimensions des tableaux gardées).
        for path in {p for p, _ in items}:
            raw = path.read_bytes().decode("utf-8")
            def fix(m):
                if m.group(3) != name or not m.group(1):
                    return m.group(0)
                return m.group(0).replace(m.group(2), def_type, 1) if normalize(m.group(2)) != def_norm else m.group(0)
            new = DECLARATION.sub(fix, raw)
            if new != raw:
                path.write_bytes(new.encode("utf-8"))
        # 2. Vue gardée dans les fichiers C qui lisaient un autre type entier.
        if def_norm not in INTEGER_TYPES.values():
            print(f"{name} : déclarations alignées sur {def_type} (pas un entier : vues non traitées)")
            continue
        changed = []
        for rel, merged in views.items():
            types = {t for t in merged.get(name, set())}
            scalar = {t for t in types if not t.endswith("[]")}
            arrays = {t[:-2] for t in types if t.endswith("[]")}
            if len(scalar | arrays) != 1:
                continue
            view = next(iter(scalar | arrays))
            if view == def_norm or view not in INTEGER_TYPES.values():
                continue
            path = ROOT / rel
            if not path.exists():
                continue
            raw = path.read_bytes().decode("utf-8")
            lines = raw.split("\n")
            pattern = re.compile(READ.format(name=re.escape(name)))
            for i, line in enumerate(lines):
                stripped = line.lstrip()
                if DECLARATION.match(line) or stripped.startswith(("#", "//", "/*", "*")):
                    continue
                if arrays:
                    lines[i] = re.sub(r"(?<![\w&.>])\b" + re.escape(name) + r"\[", f"(({view} *){name})[", line)
                else:
                    lines[i] = pattern.sub(f"(({view}){name})", line)
            new = "\n".join(lines)
            if new != raw:
                path.write_bytes(new.encode("utf-8"))
                changed.append(f"{rel} ({view})")
        print(f"{name} : type {def_type} ; vues gardées dans {len(changed)} fichier(s) {changed}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
