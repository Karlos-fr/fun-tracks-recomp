"""Extract Yodel Peaks originals, UV bounds and 3dfx replacement cells."""
import json
from prepare_track_02_units import REPO, prepare

OUT = REPO / 'assets/tracks_png/05_yodel_peaks_units'
TFX_CELLS = [29, 30, 31, 35, 32, 33, 34]

if __name__ == '__main__':
    if (OUT / 'manifest.json').exists():
        raise SystemExit('Yodel Peaks is already prepared. Resume from generation_tasks.json.')
    previous_exports = sorted(OUT.parent.glob('0[1-4]_*_units'))
    prepare(OUT, 'AUSTRIA', 'Yodel Peaks', 4, TFX_CELLS, previous_exports,
            transparent_index_zero=True)
    (OUT / 'joint_groups.json').write_text(json.dumps([]) + '\n', encoding='utf-8')
