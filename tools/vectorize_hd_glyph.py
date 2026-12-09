"""Original LFT → champs de couverture → courbes SVG → ajustement du rendu natif.

Origine : aucune ; ajout de la recomp. Les tracés proviennent exclusivement
du bitmap de référence. Aucun gabarit de caractère ou police système n'est utilisé.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import xml.etree.ElementTree as ET

import numpy as np
from PIL import Image
from scipy import ndimage
from scipy.optimize import least_squares
import vtracer

from build_hd_ui import transform_path
from native_ui_roundtrip import load_reference, render_native_float, evaluate, save_comparison

CONTOUR_SCALE = 16
CONTOUR_BORDER = 2
CONTOUR_SMOOTHING = .35
SVG_NAMESPACE = "http://www.w3.org/2000/svg"


def source_fields(reference: Image.Image, background: Image.Image) -> dict[str, np.ndarray]:
    """Estime séparément la face jaune, l'encre noire et les reflets de l'original."""
    rgb = np.asarray(reference).astype(float)
    base = np.asarray(background).astype(float)
    red, green, blue = rgb[:, :, 0], rgb[:, :, 1], rgb[:, :, 2]
    gold = (red > 0) & (green > red * .55) & (green < red * 1.1) & (blue < np.maximum(10, red * .3))
    face = np.where(gold, np.clip(green / 209, 0, 1), 0)
    background_weight = np.clip((red - 240 * face) / np.maximum(base[:, :, 0], 1), 0, 1 - face)
    ink = np.where(face < .995, 1 - background_weight / np.maximum(1 - face, .001), 1)
    highlight = ((red >= 250) & (green >= 215) & gold).astype(float)
    return {"face": face, "ink": np.clip(ink, 0, 1), "highlight": highlight}


def trace_field(field: np.ndarray, threshold: float) -> list[dict]:
    """Extrait des isocontours après interpolation douce, plutôt que les marches des pixels."""
    padded = np.pad(field, CONTOUR_BORDER)
    enlarged = ndimage.zoom(padded, CONTOUR_SCALE, order=3, mode="grid-constant", grid_mode=True)
    enlarged = ndimage.gaussian_filter(enlarged, CONTOUR_SMOOTHING * CONTOUR_SCALE)
    binary = np.where(enlarged >= threshold, 0, 255).astype(np.uint8)
    bitmap = Image.fromarray(binary).convert("RGBA")
    svg = vtracer.convert_pixels_to_svg(list(bitmap.get_flattened_data()), bitmap.size,
        colormode="binary", mode="spline", filter_speckle=0, corner_threshold=150,
        length_threshold=8, max_iterations=15, splice_threshold=45, path_precision=4)
    paths = []
    for path in ET.fromstring(svg).findall(f"{{{SVG_NAMESPACE}}}path"):
        translation = re.findall(r"-?\d+(?:\.\d+)?", path.attrib.get("transform", "translate(0,0)"))
        tx, ty = map(float, translation[:2])
        flattened = transform_path(path.attrib["d"], 1 / CONTOUR_SCALE, 1 / CONTOUR_SCALE,
                                   tx / CONTOUR_SCALE - CONTOUR_BORDER, ty / CONTOUR_SCALE - CONTOUR_BORDER)
        for subpath in re.findall(r"M[^M]+", flattened):
            coordinates = [float(value) for value in re.findall(r"-?\d+(?:\.\d+)?", subpath)]
            xx, yy = coordinates[::2], coordinates[1::2]
            paths.append({"d": subpath, "center": [(min(xx) + max(xx)) / 2, (min(yy) + max(yy)) / 2]})
    return paths


def straight_edges(field: np.ndarray) -> list[tuple[str, float, float, float]]:
    """Repère les longues transitions nettes entre cellules pleines et vides de l'original."""
    edges = []
    for axis, values in (("x", field), ("y", field.T)):
        padded = np.pad(values, ((0, 0), (1, 1)))
        for column in range(values.shape[1] + 1):
            left, right = padded[:, column], padded[:, column + 1]
            abrupt = ((left >= .98) & (right <= .02)) | ((right >= .98) & (left <= .02))
            start = None
            for index in range(len(abrupt) + 1):
                active = index < len(abrupt) and abrupt[index]
                if active and start is None:
                    start = index
                elif not active and start is not None:
                    if index - start >= 2:
                        edges.append((axis, float(column), start + .25, index - .25))
                    start = None
    return edges


def snap_path(path: str, edges: list) -> str:
    """Verrouille les segments droits attestés, y compris après un ajustement de courbe."""
    tokens = re.findall(r"[A-Z]|-?\d+(?:\.\d+)?", path)
    indices = [index for index, token in enumerate(tokens) if not token.isalpha()]
    for first, second in zip(indices[::2], indices[1::2]):
        x, y = float(tokens[first]), float(tokens[second])
        for axis, position, start, end in edges:
            if axis == "x" and start <= y <= end and abs(x - position) < .65:
                x = position
            elif axis == "y" and start <= x <= end and abs(y - position) < .65:
                y = position
        tokens[first], tokens[second] = f"{x:.4f}", f"{y:.4f}"
    return " ".join(tokens)


def align_straight_edges(paths: list[dict], field: np.ndarray) -> list[dict]:
    """Évite de flouter un fût ou une traverse dont le bitmap prouve le bord droit."""
    for path in paths:
        path["d"] = snap_path(path["d"], straight_edges(field))
    return paths


def build_seed(fields: dict[str, np.ndarray], coverage_layers: bool = False) -> dict:
    """Conserve des calques distincts pour l'ombre, l'encre, la face et ses reflets."""
    layers = []
    ink_levels = [(.1,.15),(.3,.35),(.5,.55),(.7,.78),(.9,1)] if coverage_layers else [(.2,.4),(.7,1)]
    face_levels = [(.2,.3),(.5,.65),(.8,1)] if coverage_layers else [(.5,1)]
    for name, fill, levels in (("ink", "#000", ink_levels), ("face", "#f0d101", face_levels)):
        previous = 0
        for index, (threshold, coverage) in enumerate(levels):
            layers.append({"id": f"{name}_{index}", "fill": fill,
                           "opacity": (coverage - previous) / (1 - previous),
                           "straight_edges": straight_edges(fields[name]),
                           "paths": align_straight_edges(trace_field(fields[name], threshold), fields[name])})
            previous = coverage
    layers.append({"id": "source_highlights", "fill": "#ffe000", "opacity": 1,
                   "straight_edges": straight_edges(fields["highlight"]),
                   "paths": align_straight_edges(trace_field(fields["highlight"], .50), fields["highlight"])})
    return {"layers": layers, "contour_scale": CONTOUR_SCALE, "smoothing_native_pixels": CONTOUR_SMOOTHING}


def make_svg(seed: dict, parameters: np.ndarray, size: tuple[int, int]) -> str:
    """Émet les courbes natives avec de petits ajustements continus de leurs contours."""
    width, height = size
    layers, cursor = [], 0
    for layer_index, layer in enumerate(seed["layers"]):
        paths = []
        for path in layer["paths"]:
            dx, dy, sx, sy = parameters[cursor:cursor + 4]
            cursor += 4
            cx, cy = path["center"]
            moved = transform_path(path["d"], sx, sy, cx * (1 - sx) + dx, cy * (1 - sy) + dy)
            paths.append(snap_path(moved, layer.get("straight_edges", [])))
        opacity = layer["opacity"] * parameters[-1] if layer_index == 0 else layer["opacity"]
        layers.append(f'<path id="{layer["id"]}" d="{" ".join(paths)}" '
                      f'fill="{layer["fill"]}" fill-rule="evenodd" opacity="{opacity}"/>')
    return (f'<svg xmlns="{SVG_NAMESPACE}" width="{width * 80}" height="{height * 80}" viewBox="0 0 {width} {height}">\n'
            f'<title>Code 0x{seed.get("source_code", 66):02X} — vectorisation des contours originaux</title>\n'
            f'<desc>Isocontours extraits du bitmap LFT, après interpolation à seize fois la taille et lissage de {seed["smoothing_native_pixels"]} pixel logique. '
            'Courbes ajustables ; aucun bitmap incorporé, aucun gabarit typographique substitué.</desc>\n'
            + "\n".join(layers) + "\n</svg>\n")


def initial_parameters(seed: dict) -> np.ndarray:
    """Crée une transformation identité pour chaque contour et l'opacité de son halo."""
    count = sum(len(layer["paths"]) for layer in seed["layers"])
    return np.array([0, 0, 1, 1] * count + [1], dtype=float)


def run(game: Path, font: str, code: int, output: Path, optimize: bool, coverage_layers: bool = False) -> dict:
    """Construit une seule proposition à partir de sa référence et consigne l'aller-retour exact."""
    reference, background, palette = load_reference(game, font, code)
    if font != "red_lite":
        raise ValueError("L'estimation de couleurs est calibrée pour red_lite ; ne pas l'appliquer aux variantes sans adaptation.")
    fields = source_fields(reference, background)
    seed = build_seed(fields, coverage_layers)
    seed["font"], seed["source_code"] = font, code
    parameters = initial_parameters(seed)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.with_suffix(".seed.json").write_text(json.dumps(seed, indent=2) + "\n", encoding="utf-8")
    initial_svg = make_svg(seed, parameters, reference.size)
    initial_report, _, _, _ = evaluate(initial_svg, reference, background, palette)
    output.with_name(output.stem + "_seed.svg").write_text(initial_svg, encoding="utf-8")
    history = []
    if optimize:
        initial = parameters.copy()
        target = np.asarray(reference).astype(float)
        best_score = (initial_report["raw_rgb"]["different_pixels"], initial_report["raw_rgb"]["rgb_mse"])
        best_parameters = parameters.copy()
        def residual(values: np.ndarray) -> np.ndarray:
            """Ajuste les courbes extraites selon tous les canaux RGB de la réduction native."""
            nonlocal best_score, best_parameters
            native, _ = render_native_float(make_svg(seed, values, reference.size), background)
            loss = float(((native - target) ** 2).mean())
            rounded = np.clip(np.floor(native + .5), 0, 255).astype(np.uint8)
            count = int(np.any(rounded != np.asarray(reference), axis=2).sum())
            score = (count, loss)
            if score < best_score and loss <= initial_report["raw_rgb"]["rgb_mse"] * 1.25:
                best_score, best_parameters = score, values.copy()
                history.append({"improvement": len(history), "different_pixels": count, "float_rgb_mse": loss})
            regularization = (values - initial) * .025
            return np.concatenate(((native - target).ravel() / 255, regularization))
        lower = np.array([-.30, -.30, .88, .88] * ((len(parameters) - 1) // 4) + [.3])
        upper = np.array([.30, .30, 1.12, 1.12] * ((len(parameters) - 1) // 4) + [1.7])
        start = parameters.copy()
        start[:-1:4] = .01
        start[1:-1:4] = .01
        def jacobian(values: np.ndarray) -> np.ndarray:
            """Utilise des pas absolus subpixel, stables face à la quantification du rasteriseur."""
            absolute_steps = np.array([.02, .02, .008, .008] * ((len(parameters) - 1) // 4) + [.01])
            columns = []
            for index, step in enumerate(absolute_steps):
                before, after = values.copy(), values.copy()
                before[index] = max(lower[index], values[index] - step)
                after[index] = min(upper[index], values[index] + step)
                columns.append((residual(after) - residual(before)) / (after[index] - before[index]))
            return np.stack(columns, axis=1)
        solution = least_squares(residual, start, bounds=(lower, upper), jac=jacobian,
                                 max_nfev=30, ftol=2e-5, xtol=2e-5, gtol=2e-5)
        parameters = best_parameters
        stop_reason = str(solution.message)
    else:
        stop_reason = "Vectorisation initiale, sans ajustement"
    svg = make_svg(seed, parameters, reference.size)
    output.write_text(svg, encoding="utf-8")
    report, native, quantized, hd = evaluate(svg, reference, background, palette)
    save_comparison(output.with_suffix(""), report, reference, native, quantized, hd)
    fitting = {"source": "original LFT, sans gabarit de B", "font": font, "code": code,
               "reference_rgb_sha256": hashlib.sha256(np.asarray(reference).tobytes()).hexdigest(),
               "initial": initial_report, "final": report, "parameters": parameters.tolist(),
               "history": history, "stop_reason": stop_reason, "approval": "pending_user_validation"}
    output.with_suffix(".fit.json").write_text(json.dumps(fitting, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    return fitting


def main() -> None:
    """Expose la vectorisation unitaire et son optimisation facultative."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", type=Path, required=True)
    parser.add_argument("--font", default="red_lite")
    parser.add_argument("--code", type=lambda value: int(value, 0), default=ord("B"))
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--optimize", action="store_true")
    parser.add_argument("--coverage-layers", action="store_true", help="Diagnostic multicouche des valeurs de couverture")
    args = parser.parse_args()
    report = run(args.game_dir, args.font, args.code, args.output, args.optimize, args.coverage_layers)
    print(json.dumps({"initial": report["initial"]["raw_rgb"], "final": report["final"]["raw_rgb"],
                      "palette": report["final"]["palette_rgb"], "improvements": len(report["history"])}, indent=2))


if __name__ == "__main__":
    main()
