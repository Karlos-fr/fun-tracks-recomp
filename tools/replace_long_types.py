"""Remplace long par int32_t et unsigned long par uint32_t dans le code de legacy/ (étape 8.3).

En 1997 (Windows 32 bits), long faisait 32 bits ; sous Linux et macOS 64 bits il en fait 64, ce
qui changerait la disposition des structures et le rebouclage des calculs. Les commentaires, les
chaînes et les types long long / long double ne sont pas touchés.

Usage : python tools/replace_long_types.py [fichiers...]   (par défaut tout legacy/)
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
TOKEN = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|"
                   r"\b(?:(?:unsigned|signed)\s+)?long(?:\s+long|\s+double|\s+int)?\b", re.DOTALL)


def replace(match):
    text = match.group(0)
    if text.startswith(("//", "/*", '"', "'")):
        return text
    words = text.split()
    if "double" in words or words.count("long") == 2:
        return text
    return "uint32_t" if words[0] == "unsigned" else "int32_t"


def main():
    paths = [pathlib.Path(p) for p in sys.argv[1:]] or [
        p for p in ROOT.joinpath("legacy").rglob("*") if p.suffix in (".c", ".cpp", ".h")]
    changed = 0
    for path in paths:
        raw = path.read_bytes().decode("utf-8")
        new = TOKEN.sub(replace, raw)
        if new != raw:
            path.write_bytes(new.encode("utf-8"))
            changed += 1
    print(f"{changed} fichier(s) modifié(s)")


if __name__ == "__main__":
    main()
