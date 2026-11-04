"""Tableau de ce que couvre un pack de textures : chaque image que le jeu découpe dans ses fichiers (textures
des circuits comprises), avec son image HD dans le pack, ou « manque » (docs/TEXTURE_PACKS_PLAN.md).

    python tools/pack_coverage.py --game <dossier du jeu> [--pack packs/fun-tracks-hd] [--assets assets]
                                  [--output docs/TEXTURE_PACK_COVERAGE.md]

Les découpes sont relevées dans le code (les références sont données à chaque groupe) ; les lettres des
polices et les pages des textures viennent des fichiers du jeu. La colonne « Source HD » retrouve, quand
elle existe, l'image de assets/ (non versionné) identique à celle du pack.
"""
from __future__ import annotations

import argparse
import hashlib
import pathlib

ROOT = pathlib.Path(__file__).resolve().parents[1]

# Rectangles du tableau de bord (game/application/game_lifecycle_graphics.c, g_race_panel_layout_s/_n/_h) :
# ceux que game/renderer/race_panel_sprites.c découpe (0 à 3 et 26 à 29 dans l'image du tableau, 4 à 12
# dans sa seconde image ; 34 : case de la grille 4 × 4 des panneaux).
LAYOUTS = {
    "s": [(0, 0, 55, 8), (0, 8, 42, 8), (0, 16, 23, 8), (0, 24, 41, 33), (0, 57, 13, 22), (13, 57, 13, 22),
          (26, 57, 13, 22), (39, 57, 13, 22), (52, 57, 13, 22), (65, 57, 13, 22), (78, 57, 13, 22),
          (91, 57, 13, 22), (104, 57, 13, 22)] + [None] * 13 +
         [(0, 79, 8, 8), (21, 89, 10, 29), (21, 79, 10, 10), (31, 79, 10, 10)] + [None] * 4 + [(0, 0, 14, 14)],
    "n": [(0, 0, 83, 12), (0, 12, 70, 12), (0, 24, 27, 12), (0, 36, 78, 64), (0, 100, 22, 39), (22, 100, 22, 39),
          (44, 100, 22, 39), (66, 100, 22, 39), (88, 100, 22, 39), (110, 100, 22, 39), (132, 100, 22, 39),
          (154, 100, 22, 39), (176, 100, 22, 39)] + [None] * 13 +
         [(109, 139, 14, 14), (46, 159, 21, 58), (46, 139, 21, 20), (88, 139, 21, 20)] + [None] * 4 + [(0, 0, 28, 28)],
    "h": [(0, 0, 161, 24), (0, 24, 129, 24), (0, 48, 64, 24), (0, 72, 157, 130), (0, 56, 45, 76), (45, 56, 45, 76),
          (90, 56, 45, 76), (135, 56, 45, 76), (180, 56, 45, 76), (0, 132, 45, 76), (45, 132, 45, 76),
          (90, 132, 45, 76), (135, 132, 45, 76)] + [None] * 13 +
         [(0, 202, 29, 29), (161, 88, 45, 111), (161, 0, 45, 44), (161, 44, 45, 44)] + [None] * 4 + [(0, 0, 56, 56)],
}
PANEL_NAMES = {0: "TOTAL TIME", 1: "LAP TIME", 2: "POS", 3: "compte-tours", 26: "repère rond",
               27: "tube du turbo", 28: "bille du turbo (éteinte)", 29: "bille du turbo (allumée)"}
PANEL_FILES = {"s": ("S_pangfx.pic", "S_pangfx.pic", "S_Signs.pic", "petit écran"),
               "n": ("N_pangfx.pic", "N_pangfx.pic", "N_Signs.pic", "écran normal, écran partagé"),
               "h": ("H_pan1.pic", "H_pan2.pic", "H_signs.pic", "haute résolution")}


def picture_rows() -> list[tuple[str, str, str, tuple]]:
    """(groupe, fichier, élément, rectangle) de chaque image découpée dans une planche .pic."""
    rows = []
    for size in ("h", "n", "s"):
        picture, secondary, signs, label = PANEL_FILES[size]
        group = f"Tableau de bord, {label} (race_panel_sprites.c)"
        layout = LAYOUTS[size]
        for index in (0, 1, 2, 3, 26, 27, 28, 29):
            rows.append((group, picture, PANEL_NAMES[index], layout[index]))
        for gear in range(9):
            rows.append((group, secondary, f"levier, position {gear + 1}", layout[4 + gear]))
        x, y, w, h = layout[34]
        for row in range(4):
            for column in range(4):
                rows.append((group, signs, f"panneau {row * 4 + column + 1}", (x + w * column, y + h * row, w, h)))
    group = "Course, toutes tailles (race_panel_sprites.c, car_physics_initialization.c)"
    for row in range(4):
        rows.append((group, "N_pangfx.pic", f"bande {row + 1}", (123, 139 + 33 * row, 104, 33)))
    for column in range(3):
        for row in range(4):
            rows.append((group, "N_pangfx.pic", f"pastille de participant {column * 4 + row + 1}",
                         (9 + 12 * column, 139 + 17 * row, 12, 17)))
    for row in range(2):
        for column in range(5):
            rows.append((group, "N_pangfx.pic", f"visage de pilote {row * 5 + column + 1}",
                         (83 + 24 * column, 23 * row, 24, 23)))
    rows.append((group, "N_pangfx.pic", "jauge de la poursuite", (0, 139, 7, 120)))
    rows.append((group, "H_pan2.pic", "jauge de la poursuite (haute résolution)", (225, 0, 7, 300)))
    rows.append((group, "N_pangfx.pic", "repère du meneur (poursuite)", (9, 207, 17, 12)))
    for index in range(6):
        rows.append((group, "N_sysgfx.pic", f"voyant {index + 1}", (227, 80 + 24 * index, 29, 24)))
    for row in range(3):
        for column in range(4):
            rows.append((group, "N_sysgfx.pic", f"médaillon de voiture {row * 4 + column + 1} (course et menus)",
                         (51 * column, 44 * row, 51, 44)))
    rows.append((group, "N_sysgfx.pic", "bandeau de fin de course", (0, 190, 153, 50)))
    rows.append((group, "N_sysgfx.pic", "repère de pause", (204, 0, 28, 25)))
    for index, rect in enumerate([(153, 0, 89, 84), (0, 88, 89, 84), (89, 88, 89, 84)]):
        rows.append((group, "N_sysg_2.pic", f"place {index + 1} (arrivée)", rect))
    cups = [((61, 0, 61, 103), "coupe"), ((61, 103, 61, 94), "coupe à anses"), ((69, 197, 69, 136), "grande coupe"),
            ((61, 333, 61, 93), "loupe")]
    for (step, y, w, h), name in cups:
        for index, medal in enumerate(("or", "argent", "bronze")):
            rows.append((group, "Pokal.pic", f"{name}, {medal}", (step * index, y, w, h)))
    group = "Menus (initialize_menu_resources_and_state.cpp, game_lifecycle_graphics.c)"
    rows.append((group, "N_sysgfx.pic", "titre FUN TRACKS", (0, 132, 215, 58)))
    rows.append((group, "N_sysgfx.pic", "générique, logo Virgin", (0, 248, 253, 58)))
    rows.append((group, "N_sysgfx.pic", "générique, logo UDS", (0, 306, 126, 106)))
    rows.append((group, "N_sysgfx.pic", "GAME OVER", (153, 190, 61, 58)))
    for index in range(4):
        rows.append((group, "N_sysgfx.pic", f"coin d'écran {index + 1}", (236, 20 * index, 20, 20)))
    rows.append((group, "Baltazar/data/Car_sel.pic", "commandes de la page des voitures", (0, 0, 255, 74)))
    for index in range(11):
        rows.append((group, "Baltazar/data/bilar.pic", f"fiche de voiture {index + 1}", (0, 61 * index, 186, 61)))
    for index in range(7):
        rows.append((group, "Baltazar/data/Trk_spr.pic", f"vignette de circuit {index + 1}", (0, 99 * index, 115, 99)))
    for level in ("Austria", "Brazil", "Canada", "Carib", "Iceland", "Japan", "USA"):
        rows.append(("Écrans de chargement (race_loading.c)", f"LEVELS/{level}/{level.upper()}.PIC",
                     "écran entier", None))
    return rows


def lft_codes(path: pathlib.Path) -> list[int]:
    """Codes des lettres d'une police .LFT (format de tools/make_pack.py)."""
    data = path.read_bytes()
    height = int.from_bytes(data[10:12], "little")
    codes = []
    for glyph in range(224):
        offset = int.from_bytes(data[0x0C + 4 * glyph:0x10 + 4 * glyph], "little", signed=True)
        width = int.from_bytes(data[0x68C + 2 * glyph:0x68E + 2 * glyph], "little", signed=True)
        if offset >= 0 and width > 0 and height > 0:
            codes.append(0x20 + glyph)
    return codes


FONTS = [("Polices des menus (initialize_menu_resources_and_state.cpp)", f"Baltazar/data/{name}.lft")
         for name in ("red_lite", "red_grey", "red_dark", "bluelite", "bluegrey", "bluedark")] + \
        [("Polices de la course (session_asset_loading.c)", f"fonts/{name}.LFT")
         for name in ("POS", "POS_H", "POS_S", "SPEED", "SPEED_H", "SPEED_S", "YELLOW", "YELLOW_H", "YELLOW_S")] + \
        [("Polices du système (game_lifecycle_graphics.c)", f"fonts/{name}.LFT") for name in ("mini", "small")]
TEXTURES = [("Textures des voitures (session_asset_loading.c)", "CARS/Cars.tex"),
            ("Textures des voitures des menus (initialize_menu_resources_and_state.cpp)", "Baltazar/data/Menucar.tex")] + \
           [("Effets de course (session_asset_loading.c)", f"GENERAL/{name}.TEX")
            for name in ("SMOKE", "DARKSMOK", "EXSMOKE", "BOOM", "LIGHT", "DIVSPR")] + \
           [("Effets de course, version 3dfx (tfx_atlases.c ; page non annoncée au pack, code à ajouter)",
             f"GENERAL/{name}.tfx") for name in ("Smoke", "Darksmok", "Exsmoke", "Boom", "Light", "Divspr")]
UNUSED = [
    ("Baltazar/data/*.cdp", "vidéos d'introduction (6) : images animées, qu'un pack ne remplace pas"),
    ("Jeu.ico, *.pdf", "icône de l'installation et manuel, jamais affichés par le jeu"),
    ("menubkg.dat, coins et bords", "morceaux des capsules des menus, remplacés par les capsules entières"),
    ("Baltazar/data/flaggor.pic", "chargée et annoncée au pack, jamais affichée"),
    ("Baltazar/data/Ign_logo.pic", "chargée et annoncée au pack, jamais affichée"),
    ("N_sysg_2.pic, médaillons de drapeaux (0, 0, 155, 90)", "aucune découpe dans le code"),
    ("H_pan1.pic, colonne de voitures (204, 0, 52, 206)", "aucune découpe dans le code"),
    ("Baltazar/data/Conspr.pic, Baltazar/data/MARK.PIC", "jamais chargées"),
    ("Baltazar/data/democar.pic, Baltazar/data/demotrk.pic", "version démo, jamais chargées"),
    ("fonts/RESULT.LFT", "jamais chargée"),
    ("fonts/IGNITION.FNT", "chargée (session_asset_loading.c), format .FNT non annoncé au pack"),
    ("Baltazar/data/textures/*.tex", "décor d'origine des menus ; la recomp le remplace par la course de démo"),
]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--pack", type=pathlib.Path, default=ROOT / "packs/fun-tracks-hd")
    parser.add_argument("--assets", type=pathlib.Path, default=ROOT / "assets")
    parser.add_argument("--output", type=pathlib.Path, default=ROOT / "docs/TEXTURE_PACK_COVERAGE.md")
    options = parser.parse_args()

    pack = {path.relative_to(options.pack).as_posix().lower(): path.relative_to(options.pack).as_posix()
            for path in options.pack.rglob("*.png")}
    sources: dict[str, str] = {}
    if options.assets.is_dir():
        for path in options.assets.rglob("*.png"):
            parts = path.relative_to(options.assets).parts
            if not {"raw", "history", "previews", "references"} & set(parts):
                sources.setdefault(hashlib.md5(path.read_bytes()).hexdigest(), path.relative_to(ROOT).as_posix())

    def hd_of(key: str) -> tuple[str, str]:
        found = pack.get(key.lower())
        if found is None:
            return "manque", ""
        digest = hashlib.md5((options.pack / found).read_bytes()).hexdigest()
        return f"`{found}`", f"`{sources[digest]}`" if digest in sources else ""

    rows: list[str] = []
    used: set[str] = set()
    counts = [0, 0]

    def add(group: str, source: str, element: str, piece: str, key: str, cells: int = 0) -> None:
        """Ajoute la ligne d'une découpe ; cells : cases du pack d'une page qui n'a pas d'image entière."""
        if cells > 0:
            prefix = key[:-len(".png")].lower() + "/"
            used.update(k for k in pack if k.startswith(prefix))
            hd, origin = f"{cells} cases dans `{key[:-len('.png')]}/`", ""
        else:
            hd, origin = hd_of(key)
            used.add(key.lower())
        counts[0] += 1
        counts[1] += hd != "manque"
        rows.append(f"| {group} | `{source}` | {element} | {piece} | {'**manque**' if hd == 'manque' else hd} "
                    f"| {origin} |")

    for group, source, element, rect in picture_rows():
        if rect is None:
            # Écran entier : rangé comme le bloc de toute la planche (largeur et hauteur de l'en-tête).
            header = (options.game / source).read_bytes()[:10]
            rect = (0, 0, int.from_bytes(header[6:8], "little"), int.from_bytes(header[8:10], "little"))
        x, y, w, h = rect
        key = f"{source}/{x}_{y}_{w}_{h}.png"
        if source.lower() + ".png" in pack and key.lower() not in pack:
            key = f"{source}.png"
        add(group, source, element, f"{x}, {y}, {w}, {h}", key)
    for group, source in FONTS:
        for code in lft_codes(options.game / source):
            add(group, source, f"lettre « {chr(code)} »", f"code {code:#04x}", f"{source}/{code:04x}.png")
    for group, source in TEXTURES:
        size = (options.game / source).stat().st_size
        for page in range(max(1, size // 65536)):
            key = f"{source}/{page:02d}.png"
            cells = sum(k.startswith(f"{source}/{page:02d}/".lower()) for k in pack)
            if key.lower() not in pack and cells > 0:
                add(group, source, f"page {page}", "cases de 64 × 64", key, cells)
            else:
                add(group, source, f"page {page}", "page de 256 × 256", key)
    capsules = "Capsules des menus (menu_pills.c)"
    add(capsules, "menubkg.dat", "capsule rouge", "capsule entière, étirée par le jeu", "MenuBkg.dat/capsule.png")
    add(capsules, "menubkg.dat", "capsule bleue", "capsule entière, étirée par le jeu", "MenuBkg.dat/capsule_bleu.png")
    # Textures des circuits : cases de 64 × 64 de chaque page de 256 × 256 (race_loading.c), puis cases du
    # décor 3dfx (.TFX, une ligne de quatre cases par bande de 64 lignes, recopiées par tfx_atlases.c).
    for texture in sorted(options.game.glob("LEVELS/*/*.[Tt][Ee][Xx]")):
        source = texture.relative_to(options.game).as_posix()
        size = texture.stat().st_size
        for page in range((size + 65535) // 65536):
            for cell in range(16):
                x, y = cell % 4 * 64, cell // 4 * 64
                if page * 65536 + (y + 64) * 256 <= size:
                    add(f"Textures du circuit {texture.parent.name}", source, f"page {page}, case {cell}",
                        f"{x}, {y}, 64, 64", f"{source}/{page:02d}/{x}_{y}_64_64.png")
        tfx = next(texture.parent.glob("*.[Tt][Ff][Xx]"), None)
        if tfx is not None:
            source = tfx.relative_to(options.game).as_posix()
            for cell in range(tfx.stat().st_size // (64 * 256) * 4):
                offset = cell // 4 * 64 * 256
                x, y = cell % 4 * 64, offset % 65536 // 256
                add(f"Décor 3dfx du circuit {texture.parent.name}", source, f"case {cell}", f"{x}, {y}, 64, 64",
                    f"{source}/{offset // 65536:02d}/{x}_{y}_64_64.png")
    for key in sorted(set(pack) - used):
        rows.append(f"| Images du pack hors découpes | | image sans découpe relevée dans le code | | `{pack[key]}` | |")
    for name, reason in UNUSED:
        rows.append(f"| Inutile | `{name}` | {reason} | | sans objet | |")

    header = ["# Couverture du pack fun-tracks-hd", "",
              "Généré par `tools/pack_coverage.py` (ne pas modifier à la main) : chaque image que le jeu découpe "
              "dans ses fichiers, relevée dans le code, et son image HD dans le pack. Les découpes sont x, y, "
              f"largeur, hauteur dans le fichier d'origine. {counts[1]} images HD sur {counts[0]} découpes ; "
              f"{len(pack)} images dans le pack.", "",
              "| Groupe | Fichier source | Élément | Découpe | Image HD du pack | Source HD |",
              "|---|---|---|---|---|---|"]
    options.output.write_text("\n".join(header + rows) + "\n", encoding="utf-8")
    print(f"{options.output} : {counts[0]} découpes, {counts[1]} en HD, {len(set(pack) - used)} images hors découpes")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
