"""Réécrit les déclarations et accès par décalage à g_joystick_devices (joystick_devices.h) hors du
module des manettes. Rejouable après une fusion.

usage : python tools/struct_rewrite/A_joystick.py
"""
from __future__ import annotations

import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
G = "g_joystick_devices"
INCLUDE = '#include "platform/joystick_devices.h"'
REPLACEMENTS = [
    # Déclaration en octets du bloc : remplacée par l'en-tête qui le déclare.
    (re.compile(rf"^extern (?:uint8_t|unsigned char) {G}\[264\];$", re.M), INCLUDE),
    # Déclaration fausse (void) que l'en-tête des manettes contredit désormais.
    (re.compile(r"^extern void ft_platform_poll_joystick_input_state\(void\);\n", re.M), ""),
    (re.compile(rf"FT_DWORD_IN\(\({G} \+ 64\), 8\)"), f"{G}.joysticks[1].is_enabled"),
    (re.compile(rf"FT_DWORD_IN\({G}, 4\)"), f"{G}.joysticks[0].is_enabled"),
    (re.compile(rf"\(\*\(long \*\)\(\({G} \+ 64\) \+ 8\)\)"), f"{G}.joysticks[1].is_enabled"),
    (re.compile(rf"\(\*\(long \*\)\({G} \+ 4\)\)"), f"{G}.joysticks[0].is_enabled"),
    (re.compile(rf"\(\(unsigned char \*\)\(void \*\)\({G} \+ 16\)\)"),
     f"((unsigned char *)&{G}.joysticks[0].x_axis)"),
    (re.compile(rf"\(\(short \*\)\(void \*\)\({G} \+ 16\)\)"), f"(&{G}.joysticks[0].x_axis)"),
    (re.compile(rf"\(\(signed char \*\)\(void \*\)\({G} \+ 32\)\)"),
     f"((signed char *){G}.joysticks[0].buttons)"),
]


def main() -> None:
    for path in sorted(ROOT.rglob("*")):
        if path.suffix.lower() not in (".c", ".h", ".cpp") or "engine" in path.parts and "platform" in path.parts:
            continue
        raw = path.read_bytes()
        text = raw.decode("utf-8-sig")
        crlf = "\r\n" in text
        text = text.replace("\r\n", "\n")
        new = text
        for pattern, replacement in REPLACEMENTS:
            new = pattern.sub(replacement, new)
        if new != text:
            if crlf:
                new = new.replace("\n", "\r\n")
            bom = b"\xef\xbb\xbf" if raw.startswith(b"\xef\xbb\xbf") else b""
            path.write_bytes(bom + new.encode("utf-8"))
            print(path.relative_to(ROOT.parent))
        for line_no, line in enumerate(new.split("\n"), 1):
            if re.search(rf"\b{G}\s*\+", line):
                print(f"reste : {path.relative_to(ROOT.parent)}:{line_no}: {line.strip()}")


if __name__ == "__main__":
    main()
