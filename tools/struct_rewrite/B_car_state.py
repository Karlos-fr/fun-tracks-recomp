"""Structure commune de l'état d'une voiture (FtCarState, 0x484C octets) et table des vues.

usage :
    python tools/struct_rewrite/B_car_state.py header            # texte C de la structure
    python tools/struct_rewrite/B_car_state.py table <layouts>   # table JSON pour B_rewrite_fields.py
    python tools/struct_rewrite/B_car_state.py update            # récrit FtSimCar dans car.h
    python tools/struct_rewrite/B_car_state.py rename ancien=nouveau...  # renomme des champs partout
                                          (environnement vcvars32, via B_rewrite_fields.py)

<layouts> : vidage JSON des dispositions clang (-fdump-record-layouts) des vues partielles. Chaque
champ d'une vue de 0x484C octets est rapproché du champ de FtCarState au même décalage ; un champ
d'une vue qui tombe dans un tableau devient un élément indicé. Une vue dont un champ ne correspond
à aucun champ (type ou bornes différents) est signalée et doit être traitée à la main.
"""
from __future__ import annotations

import json
import re
import sys

SIZE = 0x484C

# (décalage, type C, nom, dimensions, taille d'un élément, commentaire)
FIELDS = [
    (0x000, "double", "position_x", [], 8, "Position dans le monde (unités du monde, +25600 au centre de la carte)."),
    (0x008, "double", "position_y", [], 8, "Hauteur de la caisse."),
    (0x010, "double", "position_z", [], 8, "Position dans le monde."),
    (0x018, "double", "velocity_x", [], 8, "Vitesse (unités du monde par pas)."),
    (0x020, "double", "velocity_y", [], 8, "Vitesse verticale ; un saut la rend négative (borne -10)."),
    (0x028, "double", "velocity_z", [], 8, "Vitesse."),
    (0x030, "double", "previous_velocity_x", [], 8, "Vitesse du pas précédent : la différence balance la caisse."),
    (0x038, "double", "previous_velocity_y", [], 8, "Remise à zéro au redémarrage, jamais lue."),
    (0x040, "double", "previous_velocity_z", [], 8, "Vitesse du pas précédent."),
    (0x048, "double", "rear_axle_x", [], 8, "Point de l'essieu arrière (sons, fumées, traces)."),
    (0x050, "double", "rear_axle_z", [], 8, "Point de l'essieu arrière."),
    (0x058, "double", "rear_axle_velocity_x", [], 8, "Vitesse du point arrière."),
    (0x060, "double", "rear_axle_velocity_z", [], 8, "Vitesse du point arrière."),
    (0x068, "double", "front_axle_x", [], 8, "Point de l'essieu avant."),
    (0x070, "double", "front_axle_z", [], 8, "Point de l'essieu avant."),
    (0x078, "double", "front_axle_velocity_x", [], 8, "Vitesse du point avant."),
    (0x080, "double", "front_axle_velocity_z", [], 8, "Vitesse du point avant."),
    (0x088, "double", "rear_motion_heading_rad", [], 8, "Direction de la vitesse du point arrière (atan2)."),
    (0x090, "double", "rear_slip_angle_rad", [], 8, "Écart entre la direction du point arrière et le cap, ramené dans [0, 2 pi)."),
    (0x098, "double", "front_motion_heading_rad", [], 8, "Direction de la vitesse du point avant."),
    (0x0A0, "double", "front_slip_angle_rad", [], 8, "Écart entre la direction du point avant et cap + braquage."),
    (0x0A8, "double", "steering_rate_deg", [], 8, "Pas de braquage des roues avant (10 au départ)."),
    (0x0B0, "double", "steering_angle_deg", [], 8, "Braquage des roues avant, en degrés."),
    (0x0B8, "double", "body_roll_tilt_deg", [], 8, "Inclinaison latérale de la caisse due aux accélérations latérales."),
    (0x0C0, "double", "body_pitch_tilt_deg", [], 8, "Inclinaison avant-arrière de la caisse due aux accélérations."),
    (0x0C8, "double", "body_roll_damping", [], 8, "Amortissement de l'inclinaison latérale (0,97)."),
    (0x0D0, "double", "body_pitch_damping", [], 8, "Amortissement de l'inclinaison avant-arrière (0,97)."),
    (0x0D8, "double", "body_roll_limit_deg", [], 8, "Borne de l'inclinaison latérale (35)."),
    (0x0E0, "double", "body_pitch_limit_deg", [], 8, "Borne de l'inclinaison avant-arrière (20)."),
    (0x0E8, "double", "unused_set_to_50", [], 8, "50 au départ, jamais lu par le code connu."),
    (0x0F0, "double", "unused_set_to_80", [], 8, "80 au départ, jamais lu par le code connu."),
    (0x0F8, "double", "heading_rad", [], 8, "Cap de la voiture."),
    (0x100, "double", "motion_heading_rad", [], 8, "Direction de la vitesse (atan2), 0 à l'arrêt."),
    (0x108, "double", "roll_rad", [], 8, "Roulis, déduit de la pente latérale sous les quatre coins."),
    (0x110, "double", "pitch_rad", [], 8, "Tangage, déduit de la pente avant-arrière ; tourne en continu pendant un saut périlleux."),
    (0x118, "double", "speed_kmh", [], 8, "Vitesse en km/h (valeur absolue de la vitesse du corps physique x 3,6)."),
    (0x120, "double", "ground_height", [], 8, "Hauteur du sol sous la voiture, moyenne des quatre coins, signe opposé à position_y."),
    (0x128, "double", "previous_ground_height", [], 8, "ground_height du pas précédent."),
    (0x130, "double", "airborne_pitch_rate_rad", [], 8, "En l'air, pas de tangage ajouté tant qu'il reste sous pi/4 (0,01)."),
    (0x148, "double", "grip", [], 8, "Adhérence : moyenne des poids des quatre surfaces sous les coins (0,4 au départ)."),
    (0x150, "long", "wheel_surface_codes", [4], 4, "Code de surface sous chaque coin (-1 : rien ; <30 : sol roulable)."),
    (0x160, "long", "previous_wheel_surface_codes", [4], 4, "wheel_surface_codes du pas précédent."),
    (0x170, "FtSimTrackContact", "wheel_contacts", [4], 64, "Dernier triangle de piste trouvé sous chaque coin."),
    (0x270, "long", "is_airborne", [], 4, "1 en l'air (saut, chute), 0 au sol."),
    (0x274, "long", "is_on_upper_level", [], 4, "1 sur une surface de code 10 à 19 (niveau supérieur, pont) ; élargit la recherche du sol."),
    (0x278, "long", "landing_frames", [], 4, "Pas depuis l'atterrissage (1 à 4, son au premier), 0 sinon."),
    (0x27C, "long", "gear", [], 4, "Rapport engagé : 0 marche arrière, 1 et 2 marche avant."),
    (0x280, "double", "gear_display", [], 8, "Position de l'aiguille du rapport au tableau de bord (5 x rapport - 5, lissée)."),
    (0x288, "double", "engine_rpm_percent", [], 8, "Régime moteur affiché et entendu, 0 à 100."),
    (0x290, "double", "unused_cleared_at_start_a", [], 8, "0 au départ, jamais lu par le code connu."),
    (0x298, "long", "is_rear_skidding", [], 4, "1 tant que l'arrière dérape (trace et son de dérapage)."),
    (0x29C, "long", "is_front_skidding", [], 4, "1 tant que l'avant dérape."),
    (0x2A0, "long", "rear_skid_end_x", [4], 4, "Bord de la dernière trace arrière : X des quatre coins."),
    (0x2B0, "long", "rear_skid_end_y", [], 4, "Hauteur de la dernière trace arrière."),
    (0x2B4, "long", "rear_skid_end_z", [4], 4, "Bord de la dernière trace arrière : Z des quatre coins."),
    (0x2C4, "long", "rear_skid_last_x", [], 4, "Point arrière à la dernière trace posée."),
    (0x2C8, "long", "rear_skid_last_z", [], 4, "Point arrière à la dernière trace posée."),
    (0x2CC, "long", "front_skid_end_x", [4], 4, "Bord de la dernière trace avant : X des quatre coins."),
    (0x2DC, "long", "front_skid_end_y", [], 4, "Hauteur de la dernière trace avant."),
    (0x2E0, "long", "front_skid_end_z", [4], 4, "Bord de la dernière trace avant : Z des quatre coins."),
    (0x2F0, "long", "front_skid_last_x", [], 4, "Point avant à la dernière trace posée."),
    (0x2F4, "long", "front_skid_last_z", [], 4, "Point avant à la dernière trace posée."),
    (0x2F8, "long", "forced_skid_frames", [], 4, "Pas de dérapage forcé restants (patinage, choc), décompté à chaque pas."),
    (0x2FC, "double", "body_corner_x", [4], 8, "Coins de la caisse dans le repère de la voiture (boîte du maillage x 1,1)."),
    (0x31C, "double", "body_corner_z", [4], 8, "Coins de la caisse dans le repère de la voiture."),
    (0x33C, "long", "weather_effect_frames", [], 4, "Pas restants de l'effet météo sur la voiture (6 à l'entrée)."),
    (0x340, "long", "unused_cleared_at_start_b", [], 4, "0 au départ, jamais lu par le code connu."),
    (0x344, "long", "keyboard_steering", [], 4, "Braquage demandé au clavier : -100, 0 ou 100."),
    (0x348, "long", "unused_cleared_at_restart_a", [], 4, "Remis à 0 au départ et au redémarrage, jamais lu par le code connu."),
    (0x34C, "long", "unused_cleared_at_restart_b", [], 4, "Remis à 0 au départ et au redémarrage, jamais lu par le code connu."),
    (0x350, "long", "is_just_recovered", [], 4, "1 juste après une remise en piste : le segment courant est gardé."),
    (0x354, "long", "is_recovering_fall", [], 4, "Remise en piste après une sortie (objet dynamique de type 3)."),
    (0x358, "long", "is_recovering_crash", [], 4, "Remise en piste de type 7."),
    (0x35C, "long", "is_recovering_drowned", [], 4, "Remise en piste de type 10 (surface de code 304)."),
    (0x360, "long", "is_surface_sound_playing", [], 4, "1 tant que le son de la surface (jeu d'effets 1) joue."),
    (0x364, "long", "track_segment", [], 4, "Segment de piste sous la voiture ; négatif dans l'autre sens de parcours."),
    (0x368, "long", "previous_track_segment", [], 4, "Segment avant le dernier changement."),
    (0x36C, "long", "track_segment_kind", [], 4, "Genre du segment (3 : deux directions à moyenner)."),
    (0x370, "long", "sampled_track_segment", [], 4, "Segment du dernier coin échantillonné, pour le passage de la ligne."),
    (0x374, "long", "laps_completed", [], 4, "Tours terminés."),
    (0x378, "long", "lap_quarter", [], 4, "Quart de tour atteint (0 à 3) ; 3 autorise le passage de la ligne."),
    (0x37C, "double", "recovery_start_heading_rad", [], 8, "Cap au début de la remise en piste."),
    (0x384, "double", "recovery_start_x", [], 8, "Position au début de la remise en piste."),
    (0x38C, "double", "recovery_start_y", [], 8, "Position au début de la remise en piste."),
    (0x394, "double", "recovery_start_z", [], 8, "Position au début de la remise en piste."),
    (0x39C, "long", "race_position", [], 4, "Place courante (1 en tête)."),
    (0x3A0, "long", "finish_position", [], 4, "Place à l'arrivée, 0 avant."),
    (0x3A4, "double", "race_time_s", [], 8, "Temps de course, figé à l'arrivée."),
    (0x3AC, "double", "lap_time_s", [], 8, "Temps du tour en cours."),
    (0x3B4, "double", "lap_times_s", [4], 8, "[0] dernier tour, [n] tour n (1 à 3)."),
    (0x3D4, "double", "lap_start_race_time_s", [], 8, "Temps de course au début du tour en cours."),
    (0x3DC, "FtAddress32", "probe_contact_objects", [4, 10], 4, "Par sonde : objets de piste touchés (liste terminée par 0)."),
    (0x47C, "FtAddress32", "probe_contact_faces", [4, 10], 4, "Par sonde : face touchée de chacun de ces objets."),
    (0x51C, "long", "engine_overrev_bonus", [], 4, "Bonus de couple gagné en restant en haut du régime ; divisé par deux sinon."),
    (0x520, "long", "engine_overrev_frames", [], 4, "Pas passés en haut du régime depuis le dernier bonus."),
    (0x524, "long", "engine_torque_bonus", [], 4, "Bonus de couple fixe, ajouté à la courbe."),
    (0x528, "long", "has_finished", [], 4, "1 après la ligne d'arrivée du dernier tour."),
    (0x52C, "long", "turbo_request", [], 4, "Demande de turbo : 1 bouton tenu, 2 départ du turbo."),
    (0x530, "long", "previous_turbo_request", [], 4, "turbo_request du pas précédent."),
    (0x534, "double", "turbo_charge", [], 8, "Réserve de turbo, 0 à 100."),
    (0x53C, "long", "turbo_mode", [], 4, "0 rien, 1 turbo en cours, 2 turbo forcé."),
    (0x540, "long", "hud_blink_frame", [], 4, "Compteur de clignotement d'un voyant du tableau de bord."),
    (0x544, "long", "turbo_sound_handle", [], 4, "Son du turbo."),
    (0x548, "long", "turbo_sound_delay", [], 4, "Pas avant de rejouer le son du turbo."),
    (0x54C, "long", "turbo_frames", [], 4, "Pas depuis le départ du turbo (flammes)."),
    (0x550, "long", "turbo_burst_request", [], 4, "1 : départ de turbo demandé hors commande (réseau)."),
    (0x554, "long", "flip_frames", [], 4, "Pas depuis le début d'un saut périlleux sur une surface 301 (fin à 80), 0 sinon."),
    (0x558, "long", "flattened_frames", [], 4, "Pas depuis l'écrasement (maillage aplati), 0 sinon."),
    (0x55C, "long", "is_flattened", [], 4, "1 tant que le maillage aplati est en place."),
    (0x560, "long", "is_flattening_locked", [], 4, "1 : la voiture reste aplatie tant qu'une autre est dessus."),
    (0x564, "long", "unused_cleared_at_start_c", [], 4, "0 au départ, jamais lu par le code connu."),
    (0x568, "long", "start_track_segment", [], 4, "Segment de départ (0)."),
    (0x57C, "long", "has_wall_contact", [], 4, "1 après un contact avec une surface de mur (codes 80 à 141)."),
    (0x580, "long", "wrong_way_frames", [], 4, "Compteur de marche à contresens (borne 120)."),
    (0x584, "double", "body_roll_tenth_deg", [], 8, "Roulis affiché de la caisse (roulis + inclinaison), en dixièmes de degré."),
    (0x58C, "double", "body_pitch_tenth_deg", [], 8, "Tangage affiché de la caisse (tangage + inclinaison), en dixièmes de degré."),
    (0x594, "double", "catch_up_bonus", [], 8, "Bonus de rattrapage du joueur humain : (place - 1) x 1,5."),
    (0x59C, "double", "catch_up_update_time", [], 8, "Temps du fantôme au dernier calcul du bonus de rattrapage."),
    (0x5A4, "long", "is_second_button_held", [], 4, "Second bouton d'action tenu."),
    (0x5A8, "long", "is_full_throttle", [], 4, "1 quand l'accélération dépasse 50."),
    (0x5AC, "long", "front_axle_distance", [], 4, "Distance du centre à l'essieu avant (roue 0)."),
    (0x5B0, "long", "rear_axle_distance", [], 4, "Distance du centre à l'essieu arrière (roue 2)."),
    (0x5B4, "long", "body_max_x", [], 4, "Boîte du maillage de la caisse."),
    (0x5B8, "long", "body_min_x", [], 4, "Boîte du maillage de la caisse (arrière : sortie des fumées)."),
    (0x5BC, "long", "body_max_z", [], 4, "Boîte du maillage de la caisse."),
    (0x5C0, "long", "body_min_z", [], 4, "Boîte du maillage de la caisse."),
    (0x5C4, "long", "burst_sound_handle", [], 4, "Son de la gerbe d'étincelles."),
    (0x5C8, "long", "stuck_frames", [], 4, "Pas consécutifs avec les quatre coins sur des codes > 40."),
    (0x5CC, "double", "probe_spread", [], 8, "Écartement des sondes autour de la voiture : vitesse x 0,0045 + 1."),
    (0x5D4, "long", "finish_banner_frames", [], 4, "Pas d'apparition du panneau d'arrivée (borne 25)."),
    (0x5D8, "long", "probe_surface_codes", [4], 4, "Code de surface trouvé par chaque sonde."),
    (0x5E8, "long", "weather_saved_surface_codes", [4], 4, "Codes de surface mis de côté par la météo."),
    (0x5F8, "long", "hud_flash_frames", [], 4, "Compteur de clignotement d'un message du tableau de bord."),
    (0x5FC, "long", "uses_close_probes", [], 4, "1 : les sondes ont été reprises à mi-distance."),
    (0x600, "long", "previous_uses_close_probes", [], 4, "uses_close_probes du pas précédent."),
    (0x604, "long", "is_qualified", [], 4, "1 : qualifié pour la suite du championnat, la voiture continue de rouler."),
    (0x608, "long", "frames_on_segment", [], 4, "Pas depuis le dernier changement de segment (borne 29)."),
    (0x60C, "double", "weather_values", [5], 8, "Valeurs de l'effet météo sur la voiture (0 au départ)."),
    (0x634, "float", "collision_mass", [], 4, "Masse dans les chocs avec les objets (10)."),
    (0x638, "float", "collision_inertia", [], 4, "Inertie de rotation dans les chocs (4000)."),
    (0x63C, "float", "collision_impulse", [], 4, "Troisième grandeur du calcul de choc, écrite par lui."),
    (0x640, "double", "mean_axle_velocity_x", [], 8, "Moyenne des vitesses des deux essieux."),
    (0x648, "double", "mean_axle_velocity_z", [], 8, "Moyenne des vitesses des deux essieux."),
    (0x650, "long", "engine_voice_handles", [2], 4, "Les deux sons de moteur en boucle."),
    (0x658, "signed char", "engine_pitch_table_a", [200], 1, "Hauteur du premier son de moteur par régime (x 2)."),
    (0x720, "signed char", "engine_volume_table_a", [200], 1, "Volume du premier son de moteur par régime."),
    (0x7E8, "signed char", "engine_pitch_table_b", [200], 1, "Hauteur du second son de moteur par régime."),
    (0x8B0, "signed char", "engine_volume_table_b", [200], 1, "Volume du second son de moteur par régime."),
    (0x978, "long", "response_sound_handles", [2], 4, "Sons de réponse de la voiture (voir update_active_car_sound_response.c)."),
    (0x99C, "long", "rear_skid_sound_handle", [], 4, "Son du dérapage arrière."),
    (0x9A0, "long", "front_skid_sound_handle", [], 4, "Son du dérapage avant."),
    (0x9A4, "long", "keyboard_steering_hold", [], 4, "Maintien du braquage clavier : ±50, ramené vers 0 touche relâchée."),
    (0x9A8, "double", "keyboard_steering_target_rad", [], 8, "Direction de la piste à l'appui de la touche de braquage."),
    (0x9B0, "double", "nearby_border_edges", [2000], 8, "Bords de piste proches : arêtes (x0, z0, x1, z1) non partagées par deux triangles, recueillies quand la voiture s'est éloignée de 150."),
    (0x4830, "long", "nearby_border_edge_count", [], 4, "Nombre d'arêtes dans nearby_border_edges."),
    (0x4834, "double", "nearby_border_origin_x", [], 8, "Position au dernier recueil des bords proches."),
    (0x483C, "double", "nearby_border_origin_z", [], 8, "Position au dernier recueil des bords proches."),
    (0x4844, "long", "network_event", [], 4, "Événement à transmettre aux autres joueurs (sortie, choc, surface), 0 après envoi."),
    (0x4848, "long", "is_network_driven", [], 4, "Remis à 0 à chaque pas ; non nul, la position n'est pas intégrée."),
]


def gap_name(previous: str) -> str:
    return f"unidentified_after_{previous}"


def layout():
    """Champs triés avec les trous nommés d'après le champ qui les précède."""
    items = []
    cursor = 0
    previous = "start"
    for offset, ctype, name, dims, elem, doc in FIELDS:
        if offset < cursor:
            raise SystemExit(f"chevauchement à 0x{offset:X} ({name})")
        if offset > cursor:
            items.append((cursor, "uint8_t", gap_name(previous), [offset - cursor], 1,
                          "Jamais lu ni écrit par le code connu."))
        count = 1
        for dim in dims:
            count *= dim
        items.append((offset, ctype, name, dims, elem, doc))
        cursor = offset + elem * count
        previous = name
    if cursor != SIZE:
        items.append((cursor, "uint8_t", gap_name(previous), [SIZE - cursor], 1,
                      "Jamais lu ni écrit par le code connu."))
    return items


def header() -> str:
    lines = []
    for offset, ctype, name, dims, elem, doc in layout():
        decl = f"    {ctype} {name}" + "".join(f"[{d}]" for d in dims) + ";"
        lines.append(f"{decl:<52} /**< +0x{offset:04X}, {doc} */")
    return "\n".join(lines)


def table(layouts_path: str) -> str:
    data = json.load(open(layouts_path))
    items = layout()
    views = {}
    problems = []
    for view, info in sorted(data.items()):
        if info["size"] != SIZE or view == "FtCarState":
            continue
        mapping = {}
        for off, depth, decl in info["fields"]:
            if depth != 1:
                continue
            match = re.match(r"(.*?)(\w+)((\[\d+\])*)$", decl)
            vtype, vname, vdims = match.group(1).strip(), match.group(2), match.group(3)
            # clang écrit les tableaux « long[4] nom » : les dimensions sont dans le type.
            vdims += "".join(re.findall(r"\[\d+\]", vtype))
            vcount = 1
            for d in re.findall(r"\d+", vdims):
                vcount *= int(d)
            target = None
            for offset, ctype, name, dims, elem, doc in items:
                count = 1
                for d in dims:
                    count *= d
                if offset <= off < offset + elem * count:
                    target = (offset, ctype, name, dims, elem, count)
                    break
            offset, ctype, name, dims, elem, count = target
            if name.startswith("unidentified_after_"):
                # Remplissage de la vue sur un trou : sans accès, rien à réécrire.
                mapping[vname] = name
                continue
            if off == offset and (vcount == count or (not dims and not vdims)):
                mapping[vname] = name
            elif dims and (off - offset) % elem == 0 and len(dims) == 1 and not vdims:
                mapping[vname] = f"{name}[{(off - offset) // elem}]"
            else:
                mapping[vname] = name
                problems.append(f"{view}.{vname} ({decl} à 0x{off:X}) -> {name}")
        views[view] = mapping
    if problems:
        sys.stderr.write("à traiter à la main :\n  " + "\n  ".join(problems) + "\n")
    return json.dumps({"views": views}, indent=1, ensure_ascii=False)


def update_header() -> None:
    """Remplace le corps de FtSimCar dans car.h par la disposition de FIELDS."""
    import pathlib
    path = pathlib.Path(__file__).resolve().parents[2] / "legacy/game/simulation/car.h"
    text = path.read_text(encoding="utf-8")
    opening = "typedef struct FtSimCar {\n"
    start = text.index(opening) + len(opening)
    end = text.index("\n} FtSimCar;")
    path.write_text(text[:start] + header() + text[end:], encoding="utf-8")


def rename(pairs: list[str]) -> None:
    """Renomme des champs de FtSimCar dans tout legacy/, dans FIELDS et dans car.h."""
    import pathlib
    import subprocess
    import tempfile
    renames = dict(pair.split("=", 1) for pair in pairs)
    mapping = {name: renames.get(name, name) for _, _, name, _, _, _ in FIELDS}
    mapping.update({name: name for _, _, name, _, _, _ in layout() if name not in mapping})
    table_path = pathlib.Path(tempfile.gettempdir()) / "b_car_state_rename.json"
    table_path.write_text(json.dumps({"views": {"FtSimCar": mapping}}), encoding="utf-8")
    here = pathlib.Path(__file__).resolve()
    subprocess.run([sys.executable, str(here.parent / "B_rewrite_fields.py"), str(table_path)],
                   check=True)
    source = here.read_text(encoding="utf-8")
    for old, new in renames.items():
        source = source.replace(f'"{old}"', f'"{new}"')
    here.write_text(source, encoding="utf-8")


if __name__ == "__main__":
    if sys.argv[1] == "header":
        print(header())
    elif sys.argv[1] == "update":
        update_header()
    elif sys.argv[1] == "rename":
        rename(sys.argv[2:])
        import importlib
        import B_car_state as reloaded  # noqa: E402 - FIELDS relus après la mise à jour
        importlib.reload(reloaded)
        reloaded.update_header()
    else:
        print(table(sys.argv[2]))
