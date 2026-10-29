"""Inventorie les appels Glide et les routines météo à partir de l'EXE original, sans le modifier.

Dépendances : pefile et capstone. Exemple :
python tools/analysis/analyze_3dfx_render.py --exe C:/Jeux/ABWFR/FunTracks/fun_3dfx.exe
Les appariements hérités sont des pistes, pas des preuves d'équivalence.
"""
from __future__ import annotations
import argparse
import csv
import hashlib
import json
import re
from collections import Counter
from pathlib import Path
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

ROOT = Path(__file__).resolve().parents[2]
EXPECTED_SHA256 = "dd1897c5f62c9cce90f6895b2610d37dc4bff5134f02de4cbf046e6cf3123643"


def analyze(exe: Path, reference: Path, output: Path) -> dict:
    """Relit les octets et produit les preuves des appels, avec leur contexte désassemblé."""
    raw = exe.read_bytes()
    if hashlib.sha256(raw).hexdigest() != EXPECTED_SHA256:
        raise ValueError("Version inconnue : les adresses du relevé ne correspondent pas à cet EXE.")
    pe = pefile.PE(data=raw)
    base = pe.OPTIONAL_HEADER.ImageBase
    mapped = pe.get_memory_mapped_image()
    imports = {symbol.address: symbol.name.decode('ascii')
               for dll in pe.DIRECTORY_ENTRY_IMPORT if b'glide' in dll.dll.lower()
               for symbol in dll.imports if symbol.name}
    thunks = {}
    text = next(section for section in pe.sections if section.Name.startswith(b'.text'))
    code = mapped[text.VirtualAddress:text.VirtualAddress + text.Misc_VirtualSize]
    for index in range(len(code) - 5):
        if code[index:index + 2] == b'\xff\x25':
            target = int.from_bytes(code[index + 2:index + 6], 'little')
            if target in imports:
                thunks[base + text.VirtualAddress + index] = imports[target]
    rows = list(csv.DictReader((reference / 'ROUTINES.csv').open(encoding='utf-8')))
    disassembler = Cs(CS_ARCH_X86, CS_MODE_32)
    disassembler.detail = True
    disassembler.skipdata = True
    calls = []
    weather = []
    mismatches = []
    checked_instructions = 0
    checked_bytes = 0
    for row in rows:
        address, size = int(row['id_3dfx'], 16), int(row['size'])
        instructions = list(disassembler.disasm(mapped[address-base:address-base+size], address))
        def format_instruction(instruction):
            return f'{instruction.address:08X} {instruction.mnemonic} {instruction.op_str}'
        for index, instruction in enumerate(instructions):
            if instruction.mnemonic != 'call':
                continue
            operand = instruction.operands[0]
            name = None
            if operand.type == X86_OP_IMM:
                name = thunks.get(operand.imm)
            elif operand.type == X86_OP_MEM and not operand.mem.base and not operand.mem.index:
                name = imports.get(operand.mem.disp)
            if name:
                calls.append({'routine': row['id_3dfx'], 'callsite': f'{instruction.address:08X}',
                              'api': name, 'paired_win': row['id_win'], 'paired_unit': row['c_unit'],
                              'context': [format_instruction(item) for item in instructions[max(0,index-12):index+2]]})
        if any(word in row['c_unit'] for word in ('weather', 'lightning')):
            weather.append(row)
        # Vérification de l'ancien ASM contre l'exécutable actuellement étudié.
        path = reference / 'functions' / (row['id_3dfx'] + '.asm')
        if path.exists():
            for line in path.read_text(encoding='utf-8').splitlines():
                match = re.match(r'^([0-9A-F]{8})\s+\+[0-9A-F]+\s+((?:[0-9A-F]{2} )*[0-9A-F]{2})\s{2,}', line)
                if match:
                    checked_instructions += 1
                    checked_bytes += len(bytes.fromhex(match[2]))
                    location = int(match[1], 16) - base
                    expected = bytes.fromhex(match[2])
                    if mapped[location:location+len(expected)] != expected:
                        mismatches.append(match[1])
    command_handlers = {}
    for tag in range(125):
        index = mapped[0x4513B8-base+tag]
        offset = 0x451364-base+index*4
        command_handlers[str(tag)] = f'{int.from_bytes(mapped[offset:offset+4], "little"):08X}'
    focused = {}
    for label, start, stop in [
        ('weather_build_rain_faces',0x43395B,0x433997),
        ('weather_darken_palette',0x433844,0x433859),
        ('rain_command_13',0x450E97,0x450EC7),
        ('rain_setup',0x4517FD,0x451816),
        ('rain_vertices',0x451816,0x45194C),
        ('opaque_blend',0x451540,0x45155E),
        ('alpha_blend',0x451630,0x45164E),
        ('additive_blend',0x451960,0x45197E),
        ('darkening_blend',0x451EC0,0x451EDE),
    ]:
        focused[label] = [f'{item.address:08X} {item.mnemonic} {item.op_str}'
                          for item in disassembler.disasm(mapped[start-base:stop-base],start)]
    result = {'exe': exe.name, 'sha256': hashlib.sha256(raw).hexdigest(),
              'image_base': f'{base:08X}', 'glide_imports': {f'{key:08X}':value for key,value in imports.items()},
              'glide_calls': calls, 'unique_callsite_count': len({call['callsite'] for call in calls}),
              'reference_checked_instructions': checked_instructions, 'reference_checked_bytes': checked_bytes,
              'command_handlers': command_handlers, 'focused_disassembly': focused, 'api_call_counts': dict(Counter(call['api'] for call in calls)),
              'weather_pairing_candidates': weather, 'reference_asm_mismatches': mismatches,
              'limits': ['Inventaire des routines hérité : frontières heuristiques.',
                         'Appels indirects à travers un registre non résolus.',
                         'Contexte statique : les arguments et branches demandent une lecture humaine.',
                         'Aucune exécution ni capture visuelle.']}
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    return result


def main() -> None:
    """Lit les chemins demandés et affiche un bilan compact."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--reference', type=Path, default=ROOT/'reference/decomp/fun_3dfx')
    parser.add_argument('--output', type=Path, default=ROOT/'docs/analysis/3dfx/glide_calls.json')
    args = parser.parse_args()
    result = analyze(args.exe,args.reference,args.output)
    print('SHA256:',result['sha256'])
    print('Écarts avec ASM hérité:',len(result['reference_asm_mismatches']))
    print('Instructions ASM comparées:',result['reference_checked_instructions'])
    print('Appels Glide:',len(result['glide_calls']))
    print(json.dumps(result['api_call_counts'],indent=2))
    print('Routines appelantes:',', '.join(sorted({call['routine'] for call in result['glide_calls']})))


if __name__ == '__main__':
    main()
