"""Agent D, lot 10 : compteur de vitesse de l'interface (0x00440960) et ses vues nommées.

usage : python tools/struct_rewrite/D_10_speed_gauge.py [--dry-run]

Les vues « ...40960 » du decomp (race_presentation.h) sont remplacées par des types nommés et
leurs champs field_XX par leur rôle ; la vue de l'état de rendu logiciel devient
FtSoftwareRenderParameters (renderer/software_render_parameters.h).
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy" / "game" / "application"

TYPES = {
    "FtCarAuxiliaryState40960": "FtRaceCarShakeView",
    "FtRaceRenderConfiguration40960": "FtRaceSpeedGaugeLayout",
    "FtCarState40960": "FtRaceCarGaugeView",
    "FtCarMotion40960": "FtRaceCarSpeedView",
    "FtSoftwareRenderState40960": "FtSoftwareRenderParameters",
    "FtRenderCommandPayload40960": "FtRaceNeedleCommand",
}
# (préfixe d'expression, {ancien champ: nouveau})
FIELDS = [
    (r"auxiliary->", {"field_38": "shake_amount"}),
    (r"(?:view_state->|\(\*\(FtRaceSpeedGaugeLayout \* \*\)&g_race_hud_configuration\)\)?->)",
     {"field_14": "dial_x", "field_18": "dial_y", "field_1c": "cap_x", "field_20": "cap_y",
      "field_24": "needle_center_x", "field_28": "needle_center_y", "field_2c": "needle_length",
      "field_30": "needle_half_width"}),
    (r"car_state->", {"field_288": "gauge_target", "field_290": "needle_angle_deg"}),
    (r"car_motion->", {"field_098": "speed"}),
    (r"render_state->", {"field_00": "world_record_pool_base", "field_04": "workspace_a",
                         "field_08": "workspace_b", "field_0c": "level_shadow_data",
                         "field_10": "viewport_left", "field_14": "viewport_top",
                         "field_18": "viewport_right", "field_1c": "viewport_bottom"}),
    (r"FT_VIEW_RENDER_COMMAND_PAYLOAD->", {"field_00": "opcode", "field_04": "tip_x", "field_08": "tip_y",
                                           "field_0c": "tip_z", "field_10": "side_x", "field_14": "side_y",
                                           "field_18": "side_z", "field_1c": "base_x", "field_20": "base_y",
                                           "field_24": "base_z", "field_28": "colour", "field_2c": "parameter"}),
]

NEW_TYPES = """typedef struct FtRaceCarShakeView {
    uint8_t auxiliary_state_before_shake[0x38];
    double shake_amount;                  /**< Secousse de l'interface après un choc ; +0x38. */
} FtRaceCarShakeView;

/** Positions du compteur de vitesse dans g_race_hud_configuration (relatives au coin bas droit
 *  de la vue du participant). Les cinq premiers mots servent à d'autres éléments. */
typedef struct FtRaceSpeedGaugeLayout {
    int32_t positions_before_gauge[5];
    int32_t dial_x;                       /**< Fond du compteur ; +0x14. */
    int32_t dial_y;                       /**< +0x18. */
    int32_t cap_x;                        /**< Cache de l'aiguille, dessiné après elle ; +0x1C. */
    int32_t cap_y;                        /**< +0x20. */
    int32_t needle_center_x;              /**< Pivot de l'aiguille ; +0x24. */
    int32_t needle_center_y;              /**< +0x28. */
    int32_t needle_length;                /**< Longueur de l'aiguille ; +0x2C. */
    int32_t needle_half_width;            /**< Demi-largeur de la base de l'aiguille ; +0x30. */
} FtRaceSpeedGaugeLayout;

/** Position du texte de vitesse dans la configuration de rendu active (8 mots). */
typedef struct FtRaceSpeedTextLayout {
    int32_t values_before_speed_text[6];
    int32_t speed_text_x;                 /**< +0x18. */
    int32_t speed_text_y;                 /**< +0x1C. */
} FtRaceSpeedTextLayout;

typedef struct FtRaceCarGaugeView {
    uint8_t car_state_before_gauge[0x288];
    double gauge_target;                  /**< Valeur visée du compteur (× 2,7 = degrés) ; +0x288. */
    double needle_angle_deg;              /**< Angle lissé de l'aiguille, borné à 270° ; +0x290. */
} FtRaceCarGaugeView;

typedef struct FtRaceCarSpeedView {
    uint8_t motion_state_before_speed[0x98];
    double speed;                         /**< Vitesse (× 3,6 = km/h affichés) ; +0x98. */
} FtRaceCarSpeedView;

/** Commande de rendu logiciel d'un triangle plein (aiguille du compteur) : sommets en 24.8. */
typedef struct FtRaceNeedleCommand {
    int32_t opcode;                       /**< 15 : triangle plein. */
    int32_t tip_x, tip_y, tip_z;          /**< Pointe de l'aiguille. */
    int32_t side_x, side_y, side_z;       /**< Côté de la base. */
    int32_t base_x, base_y, base_z;       /**< Autre côté de la base (longueur, pas demi-largeur). */
    int32_t colour;                       /**< Indice de palette (196). */
    int32_t parameter;                    /**< 0. */
} FtRaceNeedleCommand;"""


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    header = ROOT / "race_presentation.h"
    text = header.read_bytes().decode("utf-8")
    nl = "\r\n" if "\r\n" in text else "\n"
    text = text.replace("\r\n", "\n")
    start = text.find("typedef struct FtCarAuxiliaryState40960 {")
    end = text.find("} FtRenderCommandPayload40960;")
    if start >= 0 and end > start:
        end += len("} FtRenderCommandPayload40960;")
        text = text[:start] + NEW_TYPES + text[end:]
        if '#include "renderer/software_render_parameters.h"' not in text:
            print("race_presentation.h : software_render_parameters.h à inclure")
        if not dry_run:
            header.write_bytes(text.replace("\n", nl).encode("utf-8"))
        print("race_presentation.h : types remplacés")
    source = ROOT / "format_race_time.c"
    text = source.read_bytes().decode("utf-8")
    nl = "\r\n" if "\r\n" in text else "\n"
    text = text.replace("\r\n", "\n")
    for old, new in TYPES.items():
        text = re.sub(r"\b" + old + r"\b", new, text)
    # Le texte de vitesse lit la configuration active (8 mots), pas la disposition du compteur.
    text = text.replace("FtRaceSpeedGaugeLayout *text_view_state;", "FtRaceSpeedTextLayout *text_view_state;")
    text = text.replace(
        "    view_state = (FtRaceSpeedGaugeLayout *)(void *)g_sim_active_race_render_configuration;\n"
        "    text_view_state = view_state;\n",
        "    text_view_state = (FtRaceSpeedTextLayout *)(void *)g_sim_active_race_render_configuration;\n")
    text = text.replace("text_view_state->field_18", "text_view_state->speed_text_x")
    text = text.replace("view_state->field_1c + participant_y);", "text_view_state->speed_text_y + participant_y);")
    for prefix, fields in FIELDS:
        for old, new in fields.items():
            text = re.sub("(" + prefix + ")" + old + r"\b", lambda m, new=new: m.group(1) + new, text)
    left = re.findall(r"->field_\w+", text)
    print("format_race_time.c : reste", left)
    if not dry_run:
        source.write_bytes(text.replace("\n", nl).encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
