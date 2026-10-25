"""Étiquettes des modules assembleur du périmètre A (legacy/engine, legacy/raster).

usage : python tools/struct_rewrite/A_asm_labels.py [--dry-run]

- retire les alias publics « _FtKernelAddress_<adresse> » qui doublent une étiquette nommée et que
  rien ne référence (ligne PUBLIC et ligne d'étiquette) ;
- renomme les étiquettes locales « L<adresse> » d'après le rôle relevé dans le code (table LOCAL).
Les étiquettes publiques référencées ailleurs se renomment par docs/renames/A_14_asm_labels.csv
(tools/rename_symbols.py). Rejouable : une étiquette déjà renommée est ignorée.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"

ALIASES = {
    "engine/audio/sound_voice_runtime.asm": ["00469018"],
    "engine/renderer/software_rasterizer_lookup_span_runtime.asm": ["0046804C", "00468072", "004680C7"],
    "engine/renderer/software_rasterizer_sample_span_runtime.asm": ["00468160", "00468180", "004681F6"],
    "engine/renderer/software_renderer_blit_runtime_asm.asm": ["00465CE5"],
    "raster/renderer/software_rasterizer_command_dispatcher_asm.asm": ["0044F1A0", "0044F219"],
}

LOCAL = {
    "engine/audio/sound_voice_runtime.asm": {
        "L0046905D": "voice_not_looping", "L00469065": "voice_frames_known",
        "L0046909A": "voice_step_fraction_only", "L004690A5": "voice_round_up",
        "L004690A6": "voice_frames_rounded", "L004690C2": "voice_mix_whole_segment",
        "L00469106": "voice_finished", "L00469129": "voice_volume_clamped",
        "L0046919F": "voice_pair_loop", "L004691E9": "voice_pair_tail",
        "L00469220": "voice_samples_done",
    },
    "engine/renderer/software_rasterizer_lookup_span_runtime.asm": {
        "L0046809F": "blended_lookup_pixel_loop", "L004680B2": "blended_lookup_edge_pixel",
        "L004680C5": "blended_lookup_done", "L004680E7": "lookup_pixel_loop",
        "L004680FA": "lookup_done",
    },
    "engine/renderer/software_rasterizer_sample_span_runtime.asm": {
        "L004681AA": "blended_sample_quad_loop", "L004681D4": "blended_sample_tail",
        "L004681D9": "blended_sample_pixel_loop", "L004681E7": "blended_sample_edge_pixel",
        "L004681F4": "blended_sample_done", "L00468213": "sample_quad_loop",
        "L0046823D": "sample_tail", "L00468242": "sample_pixel_loop", "L00468250": "sample_done",
    },
    "engine/renderer/software_renderer_blit_runtime_asm.asm": {
        "L00465D1A": "blit_untransformed", "L00465D92": "blit_clip_bottom",
        "L00465DAE": "blit_clip_left", "L00465DD6": "blit_clip_right",
        "L00465DF2": "blit_start_rows", "L00465E1D": "blit_row",
        "L00465E34": "blit_four_pixels", "L00465E66": "blit_row_tail",
        "L00465E71": "blit_tail_pixel", "L00465E80": "blit_last_pixel",
        "L00465E82": "blit_next_row", "L00465E9A": "blit_short_row",
        "L00465EB4": "blit_single_pixel",
    },
    "raster/renderer/software_rasterizer_command_dispatcher_asm.asm": {
        "L0044F1C6": "init_reciprocal_loop", "L0044F1E4": "init_callback_loop",
        "L0044F1F8": "init_scanline_offsets", "L0044F203": "init_scanline_offset_loop",
        "L0044F212": "init_size_rejected", "L0044F2C6": "dispatch_list_done",
    },
}


def main() -> None:
    dry = "--dry-run" in sys.argv
    for name in sorted(set(ALIASES) | set(LOCAL)):
        path = ROOT / name
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        crlf = "\r\n" in text
        lines = text.replace("\r\n", "\n").split("\n")
        removed = 0
        for address in ALIASES.get(name, []):
            symbol = f"_FtKernelAddress_{address}"
            uses = sum(len(re.findall(rf"\b{symbol}\b", line)) for line in lines)
            if uses != 2:
                continue
            before = len(lines)
            lines = [line for line in lines if line.strip() not in (f"PUBLIC {symbol}", f"{symbol}:")]
            removed += before - len(lines)
        new = "\n".join(lines)
        for old, label in LOCAL.get(name, {}).items():
            new = re.sub(rf"\b{old}\b", label, new)
        if crlf:
            new = new.replace("\n", "\r\n")
        if new != text:
            print(f"{name} : {removed} ligne(s) d'alias retirée(s)")
            if not dry:
                path.write_bytes(new.encode("utf-8"))


if __name__ == "__main__":
    main()
