"""Vitres du HUD : mêmes masques que tools/apply_hud_glass.py, reflets plus francs.

python glass_strong.py <dossier de sortie> [cadran_eclairage.png]
"""
import os
import json, sys
from pathlib import Path
import numpy as np
from scipy import ndimage
from PIL import Image

RECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RECOMP / 'tools'))
import apply_hud_glass as glass  # noqa: E402

ROOT = glass.ROOT
OUT = Path(sys.argv[1])
OUT.mkdir(parents=True, exist_ok=True)
DIAL_LIGHT = Path(sys.argv[2]) if len(sys.argv) > 2 else None
prior = {r['id']: r for r in json.loads((ROOT / 'glass_translucency_report.json').read_text(encoding='utf-8'))['resources']}

for id in glass.IDS:
    before = Image.open(ROOT / prior[id]['previous_png']).convert('RGBA')
    old = np.array(before)
    mask, protect, geometry = glass.masks(before, id)
    m = np.asarray(mask).astype(float) / 255
    rgb = old[:, :, :3].astype(float)
    out = old.copy()
    lighting_id = 'turbo_indicator_a' if id == 'turbo_indicator_b' else id
    light_path = DIAL_LIGHT if (id == 'rpm_dial' and DIAL_LIGHT) else ROOT / 'raw' / (lighting_id + '-gloss-v4.png')
    lighting = np.asarray(Image.open(light_path).convert('RGB').resize(before.size, Image.Resampling.LANCZOS)).astype(float)
    luminance = lighting @ np.array([.2126, .7152, .0722])
    # Reflets : seuil plus bas, montée plus rapide.
    reflection = np.clip((luminance - 40) / 110, 0, 1) ** 0.8
    distance = ndimage.distance_transform_edt(np.asarray(mask) > 250)
    reflection *= np.clip(distance / (min(before.size) * .012), 0, 1)
    if id == 'turbo_indicator_b':
        tint = rgb * .65 + np.array([8, 5, 4])
    else:
        tint = np.stack([14 + luminance * .18, 18 + luminance * .19, 22 + luminance * .2], axis=2)
    glass_rgb = tint * (1 - reflection[:, :, None]) + np.array([255, 255, 245]) * reflection[:, :, None]
    out[:, :, :3] = np.rint(rgb * (1 - m[:, :, None]) + glass_rgb * m[:, :, None]).clip(0, 255).astype('uint8')
    y, x = np.mgrid[:before.height, :before.width]
    edge = np.zeros(m.shape)
    if id.startswith('turbo_indicator'):
        # Bille : plus opaque, bord sombre marqué.
        base = 170
        cx, cy = geometry['center']
        rho = np.clip(np.sqrt((x - cx) ** 2 + (y - cy) ** 2) / geometry['glass_radius'], 0, 1)
        edge = 80 * rho ** 2.5
    elif id == 'turbo_frame':
        base = 150
        edge = 40 * np.clip(np.abs(x / before.width - .5) / .32, 0, 1) ** 3
    else:
        base = 154
    glass_alpha = np.clip(base + edge + reflection * 120, base, 250)
    out[:, :, 3] = np.rint(old[:, :, 3] * (1 - m) + np.minimum(old[:, :, 3], glass_alpha) * m).astype('uint8')
    Image.fromarray(out).save(OUT / (id + '.png'))
    print(id, light_path.name)
