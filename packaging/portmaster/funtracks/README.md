## Notes

Fun Tracks recomp: the 1997 PC racing game Fun Tracks, rebuilt from its original Windows program
([fun-tracks-recomp-releases](https://github.com/Karlos-fr/fun-tracks-recomp-releases)).

**No file from the original game is included.** You need your own copy of the original PC game:
copy the content of its install folder (the folder with `FUN_WIN.EXE`, `LEVELS`, `CARS`...) into
`ports/funtracks/gamedata/`. Optional CD music: `Music/track02.ogg`, `Music/track03.ogg`... in the
same folder.

Renderer: the original 2D renderer by default, which runs on every device. The 3D renderer (Vulkan)
can be chosen in OPTIONS → DISPLAY OPTIONS → ENGINE; it needs a system with Vulkan and Wayland (for
example ROCKNIX on Panfrost) and falls back to the 2D renderer otherwise. Settings are kept in
`gamedata/fun_tracks_recomp.ini`.

Thanks to the original developers of Fun Tracks. Port and packaging by Karlos-fr.

## Controls

| Button | Action |
|--|--|
| D-pad / left stick | Steer, move in menus |
| A | Accelerate, confirm |
| B | Brake, back |
| X | Turbo |
| Y | Rear view |
| L1 / R1 | Gears |
| D-pad up | Headlights |
| Start | Pause |
| Select + Start | Quit |

Buttons can be changed in the game's key settings page.

## Compile

```
sh tools/linux/setup_ubuntu.sh        # once, as root, in Ubuntu 22.04
sh tools/linux/build_release.sh linux-arm64
```

Source: the fun-tracks-recomp repository; `build/linux-release/funtracks.aarch64`.
