# Outils de fabrication du pack HD

Le pack livré est dans `packs/fun-tracks-hd/` (images dans Git LFS). Les scripts ci-dessous ont
servi à le fabriquer ; ils restent pour refaire ou compléter une image. Leurs fichiers de travail
(`assets/`, `output/`) ne sont pas versionnés.

## Préparation

```powershell
python -m pip install -r tools/requirements_hd_ui.txt
$env:FT_GAME_DIR = '<dossier du jeu installé>'
```

## Chaîne de fabrication

1. **Extraire les originaux** : `tools/prepare_*.py` lit les fichiers du jeu dans `FT_GAME_DIR`
   et écrit les images de référence et leur manifeste dans `assets/<famille>/`.
2. **Redessiner** : les images HD ont été produites hors du dépôt par un générateur d'images, à
   partir de ces références.
3. **Assembler** : `tools/assemble_*.py`, `tools/export_*.py`, `tools/build_*.py` et
   `tools/render_*.py` normalisent les images redessinées et reconstruisent les atlas et polices
   sans changer les coordonnées de texture d'origine (`tools/track_uv_support.py`,
   `tools/repair_track_uv_support.py`).
4. **Installer** : `tools/apply_hud_glass.py` et `tools/install_hud_glass_revision.py` posent le
   HUD dans le pack ; `tools/make_pack.py`, `tools/pack_coverage.py` et
   `tools/package_hd_pack.py` vérifient la couverture et empaquettent le pack.

Les polices vectorielles passent par `tools/vectorize_hd_glyph.py` et
`tools/native_ui_roundtrip.py` ; leurs tests sont dans `tests/tools/`
(`python -m unittest discover -s tests/tools -p "*_test.py"`).

Plans associés : `docs/TEXTURE_PACKS_PLAN.md`, `docs/HD_UI_PLAN.md`, `docs/HD_UI_RESEARCH.md`.
