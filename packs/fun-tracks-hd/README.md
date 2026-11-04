# Fun Tracks HD texture pack

Version **0.1.0-alpha** (first public version), for the Fun Tracks recomp 0.9.0-alpha or later.
**Partial pack**: whatever it does not cover stays original.

## Install

1. Unzip the archive into the folder of the game files (where `FunTracks.exe`, `FunTracks.sh` or the
   Android data are): you get `packs/fun-tracks-hd/`.
2. Start the game, choose the 3D renderer (F11), then GRAPHICS OPTIONS → TEXTURES → FUN-TRACKS-HD.

The first launch with the pack builds compressed pages in `packs/fun-tracks-hd/.cache` (a few seconds,
a few hundred MB); later launches read them back. This folder can be deleted at any time.

## Contents

- Race HUD: rev counter, turbo tube and ball with see-through glass, gear lever, TOTAL TIME, LAP TIME,
  POS, the 16 signs, start lights, pursuit gauge, participant markers and driver faces.
- HUD fonts: position, times, speed, small texts.
- Menus: FUN TRACKS logo, red and blue capsules, menu font (six colours), car cards and car selection
  controls, GAME OVER, finish places.
- The 7 track loading screens.
- Car textures (race and menus).
- Moosejaw Falls (first track): its 256 textures and its 3dfx scenery cells.

Not yet covered: the other six tracks, the smaller HUD sizes (split screen), trophies, menu track
thumbnails, car badges, credits logos and the race effects (smoke, explosions, glows).

## Fonts

The letters are images drawn from these fonts; no font file is included.

| Game font | Used for | Font |
|---|---|---|
| `Baltazar/data/*.lft` (6 colours) | menus | Leelawadee Bold (Microsoft) |
| `fonts/POS_H.LFT`, `fonts/YELLOW_H.LFT` | position, times; TOTAL TIME, LAP TIME and POS labels | Segoe UI Black (Microsoft) |
| `fonts/SPEED_H.LFT` | speed (seven segments) | DSEG7 Classic Bold (keshikan, SIL Open Font License 1.1) |
| `fonts/mini.LFT` | very small texts | Malgun Gothic Bold (Microsoft) |
| `fonts/small.LFT` | small texts | Arial Black (Monotype) |

## Credits

Images redrawn from the original 1997 textures with an image generator, then fitted to the game:
same proportions, same transparent areas, same placement. Packed for the Fun Tracks recomp.
