"""Extract Lost Ruins originals, UV bounds and 3dfx replacement cells."""
import json
from prepare_track_02_units import REPO, prepare

OUT = REPO / 'assets/tracks_png/04_lost_ruins_units'
TFX_CELLS = [166, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98,
             99, 100, 101, 102, 103, 155, 156]

if __name__ == '__main__':
    if (OUT / 'manifest.json').exists():
        raise SystemExit('Lost Ruins is already prepared. Resume from generation_tasks.json.')
    prepare(OUT, 'BRAZIL', 'Lost Ruins', 3, TFX_CELLS, [
        OUT.parent / '01_moosejaw_falls_units',
        OUT.parent / '02_gold_rush_units',
        OUT.parent / '03_snake_island_units',
    ], transparent_index_zero=True)
    (OUT / 'joint_groups.json').write_text(json.dumps([]) + '\n', encoding='utf-8')
