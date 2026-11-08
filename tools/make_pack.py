"""Fabrique un pack de textures à partir d'images de pages ou d'éléments de l'interface
(docs/TEXTURE_PACKS_PLAN.md).

Pages de textures :

    python tools/make_pack.py <correspondances.json> <dossier du pack>

Les correspondances sont une liste JSON, une entrée par page remplacée :

    [{"source": "CARS/Cars.tex", "page": 0, "png": "png/textures/main/page_00.png",
      "aliases": ["Baltazar/data/Menucar.tex"]}, ...]

- source : chemin du fichier du jeu, page : rang de la page dans ce fichier ;
- png : image qui la remplace, chemin relatif au fichier des correspondances ;
- aliases : autres fichiers du jeu au même contenu (facultatif), qui prennent la même image.

Chaque image est copiée sous <dossier du pack>/<fichier du jeu>/<rang de la page sur deux chiffres>.png ;
elle doit être carrée, comme la page de 256 × 256 qu'elle remplace.

Éléments de l'interface :

    python tools/make_pack.py --interface <manifeste.json> <dossier du pack>

Le manifeste a une liste « resources » ; chaque élément donne « png » (sa version HD, chemin relatif au
manifeste), « source » (fichier du jeu d'où il vient) et, pour un bloc d'une planche .pic, « source_rect »
(x, y, largeur, hauteur dans la planche) ou, pour une lettre d'une police .LFT, « code » (code du
caractère) et « native_size ». Un bloc est copié sous <planche>/<x>_<y>_<largeur>_<hauteur>.png, une
lettre sous <police>/<code en 4 chiffres hexadécimaux>.png. Une version HD qui n'a pas les proportions de
son original est refusée.

Capsules des menus (solution 2 : une capsule complète par couleur, que le jeu découpe et étire) :

    python tools/make_pack.py --capsules <manifeste.json> <dossier du pack> [--scale 8]

Le manifeste donne les capsules complètes rouge et bleue (« red_capsule », « blue_capsule ») avec leur
calage sur l'original (« native_to_png ») ; chacune est remise aux proportions de la capsule d'origine de
160 × 38, --scale fois plus grande, sous MenuBkg.dat/capsule.png et MenuBkg.dat/capsule_bleu.png.

Écran du choix de voiture : fiches (planche baltazar/data/bilar.pic, une fiche de 186 × 61 sous l'autre)
et commandes (planche Car_sel.pic entière) :

    python tools/make_pack.py --cards <manifeste.json> --game <dossier du jeu> <dossier du pack>

Chaque élément du groupe « cards » donne sa planche (« source ») et la place de sa fiche dans le fichier
(« source_offset ») ; il est copié sous <planche>/0_<y>_186_61.png, le bloc que le jeu en découpe. Un
élément du groupe « controls » est une planche entière, copiée sous <planche>.png.

Police des menus (lettres rendues d'une police Windows, avec les proportions de cette police) :

    python tools/make_pack.py --menu-font <dossier de la police> <dossier du pack> [--scale 16]

Le dossier a un metrics.json (taille de la lettre d'origine, image de chaque couleur, ligne de base) et
les images des couleurs bright, dark et grey, qui vont aux polices des menus *_lite, *_dark et *_grey
(rouges et bleues : les lettres sont transparentes autour). Une lettre garde sa hauteur : elle est posée
dans une image aux proportions de sa case d'origine, sur la ligne de base de l'original ; une lettre plus
large que sa case y est resserrée en largeur.

Textures d'un circuit, une image par texture (cases de 64 × 64 de ses pages) :

    python tools/make_pack.py --track <manifeste.json> --game <dossier du jeu> <dossier du pack>

Le manifeste donne le fichier de textures (« source », LEVELS/Canada/CANADA.TEX) et, pour chaque texture
(« resources »), sa page (« page »), son rectangle dans la page (« native_rect ») et son image (« png ») ;
l'image est copiée telle quelle sous <fichier>/<page sur deux chiffres>/<x>_<y>_<largeur>_<hauteur>.png.
Une variante du décor 3dfx (« variant » : « 3dfx ») est une case que le jeu recopie du fichier .TFX du
circuit (cases de 64 × 64, quatre par ligne de 256 pixels) : elle va sous le nom de sa place dans ce
fichier, <fichier .TFX>/<page>/<x>_<y>_64_64.png, retrouvée en comparant l'original de la case
(« reference ») aux cases du .TFX passées par la palette du circuit (.COL).

Polices du HUD (lettres rendues de polices TrueType, une famille pour les trois tailles S, normale et H) :

    python tools/make_pack.py --hud-font <dossier des polices> --game <dossier du jeu> <dossier du pack> [--scale 12]

Le dossier a un metrics.json (familles et image de chaque lettre) et un native_variants.json (fichier .LFT
de chaque taille et sa famille). Chaque lettre est posée dans une image aux proportions de sa case dans le
.LFT, --scale fois plus grande : réduite ou agrandie d'un bloc à la hauteur de l'encre de la lettre
d'origine, posée sur sa ligne du bas et centrée sur elle (plus étroite si elle déborde de la case), sous
<police>/<code en 4 chiffres hexadécimaux>.png.

Le dossier du pack va dans packs/ des données du jeu ; son nom est celui que montre le menu (ligne
TEXTURES des options graphiques). Toute image peut avoir la taille voulue, aux proportions de l'original.
"""
import argparse
import json
import pathlib
import shutil
import sys

from PIL import Image

# Écart des proportions toléré entre une version HD et son original (arrondis du générateur d'images).
RATIO_TOLERANCE = 0.02


def is_to_scale(width: int, height: int, original_width: int, original_height: int) -> bool:
    """Dit si une image a les proportions de l'original."""
    ratio_x = width / original_width
    ratio_y = height / original_height
    return abs(ratio_x - ratio_y) <= RATIO_TOLERANCE * max(ratio_x, ratio_y)


def copy_pages(mapping: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie des images de pages sous le nom de leur fichier ; rend le nombre de refus."""
    errors = 0
    copied = 0
    for entry in json.loads(mapping.read_text(encoding="utf-8")):
        source = mapping.parent / entry["png"]
        with Image.open(source) as image:
            size = image.size
            image_format = image.format
        if size[0] != size[1] or image_format not in ("PNG", "BMP"):
            print(f"{source} : {size[0]} × {size[1]} {image_format}, une page est une image PNG ou BMP carrée")
            errors += 1
            continue
        files = [entry["source"]] + [alias for alias in entry.get("aliases", []) if alias != entry["source"]]
        for game_file in files:
            target = pack / game_file / f"{int(entry['page']):02d}.{image_format.lower()}"
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, target)
            copied += 1
    print(f"{pack} : {copied} images copiées, {errors} refusées")
    return errors


def build_interface(manifest_path: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie les éléments de l'interface sous les noms de leurs blocs ; rend le nombre de refus."""
    errors = 0
    written = 0
    for element in json.loads(manifest_path.read_text(encoding="utf-8"))["resources"]:
        hd_path = manifest_path.parent / element["png"]
        with Image.open(hd_path) as hd:
            hd_size = hd.size
        if "code" in element:
            width, height = element["native_size"]
            target = pack / element["source"] / f"{int(element['code']):04x}.png"
        else:
            x, y, width, height = element["source_rect"]
            target = pack / element["source"] / f"{x}_{y}_{width}_{height}.png"
        if not is_to_scale(hd_size[0], hd_size[1], width, height):
            print(f"{element['png']} : {hd_size[0]} × {hd_size[1]} pour {width} × {height}, pas à l'échelle")
            errors += 1
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(hd_path, target)
        written += 1
    print(f"{pack} : {written} images copiées, {errors} éléments refusés")
    return errors


def build_capsules(manifest_path: pathlib.Path, scale: int, pack: pathlib.Path) -> int:
    """Remet aux proportions d'une capsule de 160 × 38 les capsules complètes du manifeste (rouge et
    bleue), d'après leur calage sur l'original (« native_to_png » : échelle et décalage), et les écrit
    sous MenuBkg.dat/capsule.png et MenuBkg.dat/capsule_bleu.png ; rend le nombre de refus."""
    names = {"red_capsule": "capsule.png", "blue_capsule": "capsule_bleu.png"}
    written = 0
    for element in json.loads(manifest_path.read_text(encoding="utf-8"))["resources"]:
        if element["id"] not in names:
            continue
        width, height = element["native_size"]
        (scale_x, scale_y) = element["native_to_png"]["scale"]
        (offset_x, offset_y) = element["native_to_png"]["translation"]
        hd = Image.open(manifest_path.parent / element["png"]).convert("RGBA")
        box = (round(offset_x), round(offset_y), round(offset_x + width * scale_x), round(offset_y + height * scale_y))
        target = pack / "MenuBkg.dat" / names[element["id"]]
        target.parent.mkdir(parents=True, exist_ok=True)
        hd.crop(box).resize((width * scale, height * scale), Image.LANCZOS).save(target)
        written += 1
    print(f"{pack} : {written} capsules écrites")
    return 0 if written == len(names) else 1


def find_game_file(game: pathlib.Path, name: str) -> pathlib.Path | None:
    """Fichier du jeu d'un nom, cherché dans tous ses dossiers (majuscules indifférentes)."""
    for path in game.rglob("*"):
        if path.name.lower() == name.lower() and path.is_file() and path.relative_to(game).parts[0].lower() != "packs":
            return path
    return None


def build_cards(manifest_path: pathlib.Path, game: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie les fiches des voitures sous les noms de leurs blocs et les planches entières des commandes ;
    rend le nombre de refus."""
    errors = 0
    written = 0
    for element in json.loads(manifest_path.read_text(encoding="utf-8"))["resources"]:
        if element.get("group") not in ("cards", "controls"):
            continue
        sheet = find_game_file(game, element["source"])
        width, height = element["native_size"]
        hd_path = manifest_path.parent / element["png"]
        with Image.open(hd_path) as hd:
            hd_size = hd.size
        if sheet is None or not is_to_scale(hd_size[0], hd_size[1], width, height):
            print(f"{element['png']} : planche absente ou {hd_size[0]} × {hd_size[1]} pas à l'échelle de {width} × {height}")
            errors += 1
            continue
        if element["group"] == "controls":
            target = pack / sheet.relative_to(game).with_name(sheet.name + ".png")
        else:
            sheet_width = int.from_bytes(sheet.read_bytes()[6:8], "little")
            offset = element["source_offset"] - 846
            target = pack / sheet.relative_to(game) / f"{offset % sheet_width}_{offset // sheet_width}_{width}_{height}.png"
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(hd_path, target)
        written += 1
    print(f"{pack} : {written} images copiées, {errors} refusées")
    return errors


def tfx_cells(game: pathlib.Path, source: str) -> tuple[pathlib.Path, list[Image.Image]]:
    """Fichier .TFX d'un fichier de textures de circuit et ses cases de 64 × 64 en couleurs (palette .COL du
    dossier du circuit, 768 octets après un en-tête de 8)."""
    texture = find_game_file(game, pathlib.PurePath(source).name)
    tfx = texture.with_suffix(".TFX")
    palette = next(texture.parent.glob("*.COL")).read_bytes()[8:8 + 768]
    data = tfx.read_bytes()
    cells = []
    for cell in range(len(data) // (64 * 256) * 4):
        rows = b"".join(data[(cell // 4 * 64 + row) * 256 + cell % 4 * 64:][:64] for row in range(64))
        image = Image.frombytes("P", (64, 64), rows)
        image.putpalette(palette)
        cells.append(image.convert("RGB"))
    return tfx, cells


def build_track(manifest_path: pathlib.Path, game: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie les textures d'un circuit sous les noms de leurs rectangles ; rend le nombre de refus."""
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    errors = 0
    written = 0
    tfx = None
    for element in manifest["resources"]:
        x, y, width, height = element["native_rect"]
        if element.get("variant", "base") != "base":
            if tfx is None:
                tfx, cells = tfx_cells(game, manifest["source"])
            reference = Image.open(manifest_path.parent / element["reference"]).convert("RGB")
            distances = [sum(abs(a - b) for a, b in zip(reference.tobytes(), cell.tobytes())) for cell in cells]
            cell = distances.index(min(distances))
            offset = cell // 4 * 64 * 256 + cell % 4 * 64
            target = (pack / tfx.relative_to(game) / f"{offset // 65536:02d}" /
                      f"{offset % 256}_{offset % 65536 // 256}_{width}_{height}.png")
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(manifest_path.parent / element["png"], target)
            written += 1
            continue
        hd_path = manifest_path.parent / element["png"]
        with Image.open(hd_path) as hd:
            hd_size = hd.size
        if not is_to_scale(hd_size[0], hd_size[1], width, height):
            print(f"{element['png']} : {hd_size[0]} × {hd_size[1]} pour {width} × {height}, pas à l'échelle")
            errors += 1
            continue
        target = pack / manifest["source"] / f"{int(element['page']):02d}" / f"{x}_{y}_{width}_{height}.png"
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(hd_path, target)
        written += 1
    # Une case qui recopie une texture déjà rencontrée n'est pas dans « resources » : les « placements »
    # du manifeste (s'il en a) donnent chaque case de chaque page et la texture qu'elle montre.
    # Les pages font 256 × 256 octets ; une case au-delà de la fin du fichier (page incomplète) n'existe pas.
    images = {element["id"]: element["png"] for element in manifest["resources"] if "id" in element}
    texture_size = find_game_file(game, pathlib.PurePath(manifest["source"]).name).stat().st_size
    copies = 0
    for placement in manifest.get("placements", []):
        if placement.get("variant", "base") != "base" or placement.get("asset") not in images:
            continue
        x, y, width, height = placement["native_rect"]
        if int(placement["page"]) * 65536 + (y + height - 1) * 256 + x + width > texture_size:
            continue
        target = pack / manifest["source"] / f"{int(placement['page']):02d}" / f"{x}_{y}_{width}_{height}.png"
        if not target.exists():
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(manifest_path.parent / images[placement["asset"]], target)
            copies += 1
    print(f"{pack} : {written} textures copiées, {copies} cases en double, {errors} refusées")
    return errors


def lft_glyphs(path: pathlib.Path) -> dict[int, tuple[int, int, bytes]]:
    """Lettres d'une police .LFT : code -> (largeur, hauteur, pixels) (format de tools/dump_interface.py)."""
    data = path.read_bytes()
    height = int.from_bytes(data[10:12], "little")
    glyphs = {}
    for glyph in range(224):
        offset = int.from_bytes(data[0x0C + 4 * glyph:0x10 + 4 * glyph], "little", signed=True)
        width = int.from_bytes(data[0x68C + 2 * glyph:0x68E + 2 * glyph], "little", signed=True)
        if offset >= 0 and width > 0 and height > 0:
            glyphs[0x20 + glyph] = (width, height, data[0x84C + offset:0x84C + offset + width * height])
    return glyphs


def build_hud_font(font_directory: pathlib.Path, game: pathlib.Path, output_scale: int, pack: pathlib.Path) -> int:
    """Pose les lettres des polices du HUD dans des images aux proportions de leurs cases d'origine ; rend
    le nombre de refus."""
    metrics = json.loads((font_directory / "metrics.json").read_text(encoding="utf-8"))
    bindings = json.loads((font_directory / "native_variants.json").read_text(encoding="utf-8"))["bindings"]
    families = {family["family"]: {glyph["native_code"]: glyph for glyph in family["glyphs"]}
                for family in metrics["families"]}
    errors = 0
    written = 0
    for binding in bindings:
        lft = find_game_file(game, pathlib.PurePath(binding["source"]).name)
        if lft is None:
            print(f"{binding['source']} absent du jeu")
            errors += 1
            continue
        native = lft_glyphs(lft)
        for code, glyph in families[binding["family"]].items():
            if code not in native:
                continue
            width, height, pixels = native[code]
            ink = Image.frombytes("L", (width, height), bytes(255 if value else 0 for value in pixels)).getbbox()
            image = Image.open(font_directory.parent / glyph["png"]).convert("RGBA")
            image = image.crop(image.getchannel("A").getbbox())
            if ink is None:
                continue
            canvas_size = (width * output_scale, height * output_scale)
            ink_width = (ink[2] - ink[0]) * output_scale
            ink_height = (ink[3] - ink[1]) * output_scale
            factor = ink_height / image.height
            size = (max(1, round(image.width * factor)), ink_height)
            if size[0] > canvas_size[0]:
                # Plus large que la case : resserrée en largeur seulement, comme la police des menus.
                size = (canvas_size[0], ink_height)
            image = image.resize(size, Image.LANCZOS)
            left = round(ink[0] * output_scale + (ink_width - size[0]) / 2)
            left = min(max(left, 0), canvas_size[0] - size[0])
            canvas = Image.new("RGBA", canvas_size, (0, 0, 0, 0))
            canvas.alpha_composite(image, (left, ink[1] * output_scale))
            target = pack / lft.relative_to(game) / f"{code:04x}.png"
            target.parent.mkdir(parents=True, exist_ok=True)
            canvas.save(target)
            written += 1
    print(f"{pack} : {written} lettres écrites, {errors} polices absentes")
    return errors


def build_menu_font(font_directory: pathlib.Path, output_scale: int, pack: pathlib.Path) -> int:
    """Pose les lettres d'une police de remplacement dans des images aux proportions des cases d'origine,
    pour les six polices des menus ; rend le nombre de refus.

    Les lettres sont rendues avec un contour (« outline_px ») de la largeur d'un pixel d'origine, ce qui
    donne l'échelle : une case de l × 15 devient une image de l × 15 fois ce contour. La ligne de base de
    l'original est sous la 13e rangée (contour en dessous, ombre sur la 15e) ; chaque lettre y est posée
    par sa propre ligne de base, son contour gauche sur le bord gauche de la case comme dans l'original,
    et resserrée en largeur si elle dépasse la case. L'image est enfin ramenée à --scale fois la case
    d'origine (16 par défaut, ce que le jeu en garde : plus que l'écran 4K n'agrandit l'interface), pour ne
    pas décoder à chaque lancement des lettres de plus de mille pixels de haut."""
    fonts = {"bright": ("red_lite", "bluelite"), "dark": ("red_dark", "bluedark"), "grey": ("red_grey", "bluegrey")}
    native_baseline = 13
    metrics = json.loads((font_directory / "metrics.json").read_text(encoding="utf-8"))
    scale = metrics["outline_px"]
    # Les lettres de l'original touchent le haut de leur case (son contour), et donc le haut des capsules :
    # toutes descendent d'autant que le permet la plus basse des lettres sans jambage (les rondes, C, O, S,
    # passent un peu sous la ligne de base).
    def ink_rows(path: pathlib.Path) -> tuple[int, int]:
        """Première et dernière rangées (+ 1) où la lettre a de l'encre."""
        rows = Image.open(path).getchannel("A").point(lambda value: 255 if value > 16 else 0).getbbox()
        return (rows[1], rows[3]) if rows else (0, 0)

    descent = scale * 2
    lowering = min(glyph["native_source_size"][1] * scale - native_baseline * scale - (bottom - glyph["baseline_from_top_px"])
                   for glyph in metrics["glyphs"] if "bright" in glyph["png"]
                   for _, bottom in [ink_rows(font_directory / glyph["png"]["bright"])]
                   if bottom - glyph["baseline_from_top_px"] < descent)
    line = native_baseline * scale + lowering
    written = 0
    for glyph in metrics["glyphs"]:
        native_width, native_height = glyph["native_source_size"]
        canvas_size = (native_width * scale, native_height * scale)
        for color, font_names in fonts.items():
            if color not in glyph["png"]:
                continue
            image = Image.open(font_directory / glyph["png"][color]).convert("RGBA")
            baseline = glyph["baseline_from_top_px"]
            if image.width > canvas_size[0]:
                # Plus large que la case (H, M, N… : au plus un cinquième) : resserrée en largeur seulement,
                # pour garder la hauteur de toutes les lettres d'un mot.
                image = image.resize((canvas_size[0], image.height), Image.LANCZOS)
            # Ce qui dépasse la case au-dessus de la ligne de base (accent d'une majuscule) ou en dessous
            # (queue du Q, virgule, parenthèse) est tassé en hauteur, chaque partie à part : la lettre garde sa
            # ligne de base et son corps, au lieu d'être déplacée ou coupée.
            ink_top, ink_bottom = ink_rows(font_directory / glyph["png"][color])
            parts = []
            for start, end, room in ((ink_top, baseline, line), (baseline, ink_bottom, canvas_size[1] - line)):
                part = image.crop((0, start, image.width, end)) if end > start else None
                if part is not None and part.height > room:
                    part = part.resize((part.width, room), Image.LANCZOS)
                parts.append(part)
            canvas = Image.new("RGBA", canvas_size, (0, 0, 0, 0))
            if parts[0] is not None:
                canvas.alpha_composite(parts[0], (0, line - parts[0].height))
            if parts[1] is not None:
                canvas.alpha_composite(parts[1], (0, line))
            canvas = canvas.resize((native_width * output_scale, native_height * output_scale), Image.LANCZOS)
            for font_name in font_names:
                target = pack / "Baltazar" / "data" / f"{font_name}.lft" / f"{glyph['id']}.png"
                target.parent.mkdir(parents=True, exist_ok=True)
                canvas.save(target)
                written += 1
    print(f"{pack} : {written} lettres écrites")
    return 0 if written else 1


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=pathlib.Path,
                        help="correspondances des pages, manifeste (--interface, --capsules, --cards, --track) ou dossier de police (--menu-font, --hud-font)")
    parser.add_argument("pack", type=pathlib.Path)
    parser.add_argument("--interface", action="store_true")
    parser.add_argument("--capsules", action="store_true")
    parser.add_argument("--cards", action="store_true")
    parser.add_argument("--track", action="store_true")
    parser.add_argument("--menu-font", action="store_true")
    parser.add_argument("--hud-font", action="store_true")
    parser.add_argument("--game", type=pathlib.Path, help="dossier du jeu (avec --cards, --track et --hud-font)")
    parser.add_argument("--scale", type=int, help="agrandissement : 8 pour les capsules, 16 pour la police")
    options = parser.parse_args()
    if options.hud_font:
        errors = build_hud_font(options.source, options.game, options.scale or 12, options.pack)
    elif options.track:
        errors = build_track(options.source, options.game, options.pack)
    elif options.menu_font:
        errors = build_menu_font(options.source, options.scale or 16, options.pack)
    elif options.cards:
        errors = build_cards(options.source, options.game, options.pack)
    elif options.capsules:
        errors = build_capsules(options.source, options.scale or 8, options.pack)
    elif options.interface:
        errors = build_interface(options.source, options.pack)
    else:
        errors = copy_pages(options.source, options.pack)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
