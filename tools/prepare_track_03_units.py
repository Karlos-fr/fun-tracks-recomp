"""Extract the sixteen Snake Island pages and their CARIB.TFX alternatives."""
from prepare_track_02_units import REPO, prepare
from prepare_track_02_joint_groups import prepare_groups

OUT = REPO / 'assets/tracks_png/03_snake_island_units'
TFX_CELLS = [0, 40, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 47, 37, 38, 39]

def main():
    if (OUT / 'manifest.json').exists():
        raise SystemExit('Snake Island is already prepared. Resume from generation_tasks.json.')
    prepare(OUT, 'CARIB', 'Snake Island', 2, TFX_CELLS, [
        OUT.parent / '01_moosejaw_falls_units',
        OUT.parent / '02_gold_rush_units',
    ], transparent_index_zero=True)
    prepare_groups(OUT, [
        ('split_island_sign', ['base_p03_c06', 'base_p03_c07']),
        ('welcome_banner', ['base_p04_c05', 'base_p04_c06']),
        ('long_short_way_sign', ['base_p05_c01', 'base_p05_c02']),
        ('checkered_flag', ['base_p10_c13', 'base_p10_c14']),
    ])

if __name__ == '__main__':
    main()
