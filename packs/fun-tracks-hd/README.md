# Fun Tracks HD texture pack

Version **0.2.0-alpha**, for the Fun Tracks recomp 0.10.0-alpha or later. It covers every image the
game cuts from its files (2,696 of 2,708), except the drifting clouds of Yodel Peaks, which stay
original on purpose.

## Install

1. Unzip both archives (`…-part1.zip` and `…-part2.zip`) into the folder of the game files (where
   `FunTracks.exe`, `FunTracks.sh` or the Android data are): you get `packs/fun-tracks-hd/`. Part 1
   holds the interface, the cars and the first four tracks, part 2 the last three tracks.
2. Start the game, choose the 3D renderer (F11), then GRAPHICS OPTIONS → TEXTURES → FUN-TRACKS-HD.

The first launch with the pack builds compressed pages in `packs/fun-tracks-hd/.cache` (a few seconds,
a few hundred MB); later launches read them back. This folder can be deleted at any time.

## Contents

- Race HUD, in every size (full screen and split screen): rev counter, speedometer, turbo tube and
  ball with see-through glass, gear lever, TOTAL TIME, LAP TIME, POS, the signs, start lights,
  pursuit gauge, participant markers and driver faces.
- HUD fonts: position, times, speed, small texts.
- Menus: FUN TRACKS logo, red and blue capsules, menu font (six colours), car cards and car selection
  controls, track thumbnails, championship cups, car medallions, GAME OVER, finish places.
- The 7 track loading screens.
- Car textures (race and menus).
- The 7 tracks: Moosejaw Falls, Gold Rush, Snake Island, Lost Ruins, Yodel Peaks, Cape Thor and
  Tokyo Bullet, with their 3dfx scenery cells.
- Race effects: sparks, police lights, dust, smoke and explosions.

Changes since 0.1.0-alpha: the six other tracks, the split-screen HUD, the race effects, cups,
medallions and track thumbnails; speedometers registered on the original dials.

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
