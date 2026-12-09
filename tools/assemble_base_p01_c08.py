"""Pack the generated grass/soil material into its exact original 12-pixel UV band."""
import json
import shutil
from pathlib import Path
from PIL import Image
from assemble_track_01_units import ROOT, digest


def main():
    root = ROOT.resolve()
    asset = 'base_p01_c08'
    material = root / 'raw' / (asset + '-material-v2.png')
    candidate_meta = root / 'prompts' / (asset + '-material-v2.json')
    raw = root / 'raw' / (asset + '.png')
    target = root / 'png' / (asset + '.png')
    provenance = root / 'prompts' / (asset + '.json')
    source = Image.open(root / 'references/units' / (asset + '.png')).convert('RGB')
    assert source.size == (64, 64)
    assert all(max(source.getpixel((x, y))) > 8 for y in range(64) for x in range(12))
    assert source.crop((12, 0, 64, 64)).getbbox() is None

    # Preserve the previous selected files, once, before replacing them.
    history = root / 'history' / (asset + '_before_' + digest(raw)[:12])
    if not history.exists():
        history.mkdir(parents=True)
        for path in (raw, target, provenance):
            shutil.copy2(path, history / (path.parent.name + '_' + path.name))

    generated = Image.open(material).convert('RGB')
    assert generated.width * 3 == generated.height, generated.size
    # Uniform scale of the padded 24x72 canvas, then crop the original 12x64 band.
    padded = generated.resize((384, 1152), Image.Resampling.LANCZOS)
    band = padded.crop((96, 64, 288, 1088))
    assert all(max(p) > 8 for p in band.get_flattened_data())
    tile = Image.new('RGB', (1024, 1024), (0, 0, 0))
    tile.paste(band, (0, 0))
    tile.save(raw)
    meta = json.loads(candidate_meta.read_text(encoding='utf-8'))
    meta.update(raw='raw/' + raw.name, status='selected_exact_uv_band',
                generated_material_sha256=digest(material),
                assembly={'uniform_canvas_size': [384, 1152],
                          'material_crop': [96, 64, 288, 1088],
                          'destination_rect': [0, 0, 192, 1024],
                          'canvas_size': [1024, 1024],
                          'background_rgb': [0, 0, 0],
                          'note': 'Canonical raw is the packed tile; raw_material retains the untouched ImageGen output.'})
    provenance.write_text(json.dumps(meta, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({'asset': asset, 'material_size': generated.size,
                      'band_size': band.size, 'packed_size': tile.size}))


if __name__ == '__main__':
    main()
