"""Agent D, lot 8 : contacts entre voitures et avec le bord de piste (0x0040EB60-0x0040F8A0).

usage : python tools/struct_rewrite/D_08_car_contact.py [--dry-run]

Les quatre routines du decomp nommées « script player » travaillent sur l'enregistrement de
mouvement d'une voiture (464 octets, g_car_motion_base). Les accès FT_DOUBLE_AT(record, n)
deviennent les champs de FtCarContactBody (application/script_player_transform_record.h) ; les
points des contours deviennent des FtPlanarPoint (simulation/car_planar_geometry.h) et les
segments de bord de piste des FtCarBarrierSegment. Rejouable : ne touche que les formes anciennes.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy" / "game" / "application"
FILES = ["apply_script_player_transform_blend.c", "apply_script_player_transform_delta.c",
         "update_script_player_object_transforms.c", "update_script_player_animation.c",
         "apply_script_player_transform_blend.h", "apply_script_player_transform_delta.h",
         "update_script_player_object_transforms.h", "update_script_player_animation.h",
         "update_race_cars.c"]
FIELDS = {0: "mass", 8: "inertia", 16: "elasticity", 48: "angular_velocity", 104: "position_x",
          112: "position_z", 120: "velocity_x", 128: "velocity_z", 304: "contact_radius",
          440: "contact_impulse", 448: "contact_x", 456: "contact_z"}
RECORDS = r"(record|first_record|second_record)"


def rewrite(text: str) -> str:
    # Mise à zéro des doubles mot par mot : une écriture de double par champ.
    text = re.sub(r"FT_DWORD_AT\(" + RECORDS + r", (440|448|456)\) = 0;",
                  lambda m: f"{m.group(1)}->{FIELDS[int(m.group(2))]} = 0.0;", text)
    text = re.sub(r"[ \t]*FT_DWORD_AT\(" + RECORDS + r", (444|452|460)\) = 0;\n", "", text)
    text = re.sub(r"FT_DOUBLE_AT\(" + RECORDS + r", (\d+)\)",
                  lambda m: f"{m.group(1)}->{FIELDS[int(m.group(2))]}", text)
    # Points des contours.
    text = re.sub(r"FT_DOUBLE_AT\((\w+_points), ([\w\[\]]+) \* 16 \+ 8\)", r"\1[\2].y", text)
    text = re.sub(r"FT_DOUBLE_AT\((\w+_points), ([\w\[\]]+) \* 16\)", r"\1[\2].x", text)
    text = re.sub(r"FT_DOUBLE_AT\((\w+_points), 16 \* ([\w\[\]]+)\)", r"\1[\2].x", text)
    text = text.replace("first_points = first_record + 312;", "first_points = first_record->world_outline;")
    text = text.replace("second_points = second_record + 312;", "second_points = second_record->world_outline;")
    text = text.replace("record_points = record + 376;", "record_points = record->scaled_outline;")
    text = re.sub(r"unsigned char \*(first_points|second_points|record_points);", r"const FtPlanarPoint *\1;", text)
    # Segments du bord de piste.
    for offset, name in ((0, "start_x"), (8, "start_z"), (16, "end_x"), (24, "end_z")):
        text = text.replace(f"FT_DOUBLE_AT(frame_source, {offset})", f"frame_source->{name}")
    text = text.replace("unsigned char *frame_source;", "const FtCarBarrierSegment *frame_source;")
    text = text.replace("frame_source += 32;", "++frame_source;")
    text = text.replace("unsigned char *frame_points", "const FtCarBarrierSegment *frame_points")
    # Signatures.
    text = re.sub(r"unsigned char \*(record|first_record|second_record)\b", r"FtCarContactBody *\1", text)
    text = re.sub(r"ft_sim_transform_car_planar_points\((record|first_record|second_record), ",
                  r"ft_sim_transform_car_planar_points((FtCarPlanarTransformPartial *)\1, ", text)
    # Appels de update_race_cars.c.
    text = re.sub(r"(ft_app_update_script_player_object_transforms|ft_app_resolve_car_to_car_contact)\(FT_BODY_BASE \+ body_offset,\s*FT_BODY_BASE \+ other_body_offset\)",
                  r"\1((FtCarContactBody *)(FT_BODY_BASE + body_offset),\n"
                  r"                                              (FtCarContactBody *)(FT_BODY_BASE + other_body_offset))", text)
    text = re.sub(r"(ft_app_update_script_player_animation|ft_app_resolve_car_barrier_contact)\(FT_BODY_BASE \+ body_offset, car \+ 0x9b0,",
                  r"\1((FtCarContactBody *)(FT_BODY_BASE + body_offset),\n"
                  r"                                 (const FtCarBarrierSegment *)(car + 0x9b0),", text)
    return text


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    for name in FILES:
        path = ROOT / name
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        newline = "\r\n" if "\r\n" in text else "\n"
        new = rewrite(text.replace("\r\n", "\n"))
        left = re.findall(r"FT_(?:DOUBLE|DWORD)_AT\([^)]*\)", new)
        if left:
            print(f"{name}: reste {left}")
        if new != text.replace("\r\n", "\n"):
            print(f"{name}: réécrit")
            if not dry_run:
                path.write_bytes(new.replace("\n", newline).encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
