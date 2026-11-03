"""Contrôle des commentaires des routines ajoutées depuis une révision (CONVENTIONS.md).

Chaque routine ajoutée ou modifiée (fonctions static des .c, déclarations des .h) doit avoir un
commentaire Doxygen avec un @param par paramètre et un @return si elle rend une valeur. Une
définition publique d'un .c qui renvoie à son .h (« voir x.h ») est acceptée : la doc complète vit
dans le .h. Les pointeurs de fonction globaux et les déclarations anticipées des .c sont ignorés.

usage : python tools/check_routine_docs.py <révision>   (par exemple : main, HEAD~3)
        python tools/check_routine_docs.py --all       (tout le dépôt)
Rend 0 si tout est complet, 1 sinon.
"""
import re
import subprocess
import sys

SIGNATURE = re.compile(r"^(?:static\s+)?(?:const\s+)?[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(([^;{]*?)\)\s*(;|\{|$)", re.S)
FUNCTION_POINTER = re.compile(r"\(\s*\*\s*\w+\s*\)\s*\(")
KEYWORDS = ("if", "while", "for", "switch", "sizeof", "return")
# Révision vide de git : tout le dépôt compte comme ajouté.
EMPTY_TREE = "4b825dc642cb6eb9a060e54bf8d69288fbee4904"


def added_lines(base: str) -> dict:
    """Lignes ajoutées depuis base, par fichier (None : fichier nouveau, non suivi)."""
    diff = subprocess.run(["git", "diff", "-U0", base, "--", "*.c", "*.h", "*.cpp"], capture_output=True,
                          text=True, encoding="utf-8").stdout
    added = {}
    current = None
    for line in diff.splitlines():
        if line.startswith("+++ "):
            current = line[6:] if line.startswith("+++ b/") else None
        elif line.startswith("@@") and current:
            match = re.search(r"\+(\d+)(?:,(\d+))?", line)
            start, count = int(match.group(1)), int(match.group(2) or 1)
            added.setdefault(current, set()).update(range(start, start + count))
    untracked = subprocess.run(["git", "ls-files", "--others", "--exclude-standard"], capture_output=True,
                               text=True).stdout.split()
    for path in untracked:
        if path.endswith((".c", ".h", ".cpp")):
            added[path] = None
    return added


def preceding_comment(rows: list, index: int) -> str:
    """Commentaire en bloc qui précède la ligne index (lignes vides sautées), ou chaîne vide."""
    k = index - 1
    while k >= 0 and rows[k].strip() == "":
        k -= 1
    if k < 0 or not rows[k].strip().endswith("*/"):
        return ""
    end = k
    while k >= 0 and "/*" not in rows[k]:
        k -= 1
    return "\n".join(rows[k:end + 1])


def parameter_names(params: str) -> list:
    """Noms des paramètres d'une liste C (pointeurs de fonction compris)."""
    if params.strip() in ("", "void"):
        return []
    names = []
    for param in params.split(","):
        param = re.sub(r"\[.*?\]", "", param).strip()
        pointer = re.search(r"\(\s*\*\s*(\w+)\s*\)", param)
        word = pointer.group(1) if pointer else (re.findall(r"(\w+)\s*$", param) or [""])[0]
        if word:
            names.append(word)
    return names


def check_file(path: str, lines) -> list:
    """Routines incomplètes d'un fichier : liste de « fichier:ligne: nom: manques »."""
    try:
        rows = open(path, encoding="utf-8").read().split("\n")
    except OSError:
        return []
    problems = []
    i = 0
    while i < len(rows):
        row = rows[i]
        if not (re.match(r"^(static\s+)?[A-Za-z_]", row) and "(" in row) or row.startswith(("typedef", "#")):
            i += 1
            continue
        j = i
        chunk = row
        while ")" not in chunk and j + 1 < len(rows):
            j += 1
            chunk += " " + rows[j].strip()
        match = SIGNATURE.match(chunk)
        is_added = lines is None or any(k in lines for k in range(i + 1, j + 2))
        if (not match or not is_added or match.group(1) in KEYWORDS or FUNCTION_POINTER.search(chunk)
                or (match.group(3) == ";" and path.endswith((".c", ".cpp")))):
            i = j + 1
            continue
        name, params = match.group(1), match.group(2)
        comment = preceding_comment(rows, i)
        if "(voir " in comment and path.endswith((".c", ".cpp")) and not chunk.startswith("static"):
            i = j + 1
            continue
        missing = [n for n in parameter_names(params) if not re.search(r"@param\s+" + re.escape(n) + r"\b", comment)]
        if not re.match(r"^(static\s+|extern\s+)?(__inline\s+|inline\s+)?void\s+(?!\*)", chunk) and "@return" not in comment:
            missing.append("@return")
        if not comment:
            missing.insert(0, "aucun commentaire")
        if missing:
            problems.append(f"{path}:{i + 1}: {name}: {', '.join(missing)}")
        i = j + 1
    return problems


def main() -> int:
    """Contrôle les fichiers modifiés depuis la révision donnée ; rend 0 si tout est complet."""
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    problems = []
    base = EMPTY_TREE if sys.argv[1] == "--all" else sys.argv[1]
    for path, lines in sorted(added_lines(base).items()):
        problems.extend(check_file(path, lines))
    for problem in problems:
        print(problem)
    print(f"Commentaires des routines : {len(problems)} à compléter.")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
