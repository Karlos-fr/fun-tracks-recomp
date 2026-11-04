# Texture packs

`fun-tracks-hd` is the HD texture pack of the recomp, made from the images generated with Codex
(cars, car cards and selection controls, race HUD and its fonts, signs and start lights, menu logo,
capsules and font, loading screens, textures of Moosejaw Falls).
The images are stored with Git LFS (`git lfs install`, then clone or `git lfs pull`).

To use it, copy the `fun-tracks-hd` folder into the `packs` folder of the game files and choose it in
the graphics options (TEXTURES line, 3D renderer). The game keeps the compressed pages it builds in
`fun-tracks-hd/.cache` (not versioned; it can be deleted at any time).

A pack follows the paths of the game files, one image per image it replaces, at any size that keeps the
proportions of the original; whatever it lacks stays original. The layout and the tools that build it
(`tools/make_pack.py`, `tools/dump_textures.py`, `tools/dump_interface.py`) are described in
`docs/TEXTURE_PACKS_PLAN.md`.
