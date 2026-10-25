# Code source reconstruit

`src/` contient uniquement du **code C/C++ reconstruit** à partir du comportement et du code machine de `FUN_WIN.EXE`.

Il ne faut pas confondre :

```text
decomp/decompiler/*.c   pseudo-C Ghidra, aide d'analyse uniquement
src/**                  source reconstruit du projet
```

## Organisation

Un dossier par projet de 1996, comme dans un espace de travail MSVC 4.2 :

```text
src/game/     objets de l'EXE (code du jeu, 0x00401000-0x004467FF, /O2 /G5)
src/world/    bibliothèque statique world (scène, 0x00446800-0x0044F19F, /O2 /G5)
src/raster/   bibliothèque statique raster (rastériseur, 0x0044F1A0-0x00455BDF, /O2 /G5)
src/engine/   bibliothèque statique engine (DirectX, son, ressources, 0x00455BE0-0x0046922F, /O2)
src/common/   en-têtes partagés entre projets
```

Dans chaque projet, les fichiers gardent leur sous-système (`renderer/`, `audio/`...).
L'ordre de link est `reconstruction/ORIGINAL_LINK_ORDER.txt`.

## Règles de reconstruction

1. Une fonction entre dans `src/` lorsque son comportement est suffisamment compris.
2. L'adresse originale doit être indiquée dans le commentaire de la fonction ou dans le manifest de reconstruction.
3. Les types utilisés viennent de `src/` et doivent préserver les offsets démontrés.
4. Les noms `REVIEWED` sont descriptifs ; ils ne sont pas présentés comme les noms source originaux UDS.
5. Le matching des fonctions est suivi dans le MASTER unique `decomp/MASTER_LEDGER.md` ; son équivalent machine est `decomp/MASTER_LEDGER.csv`.
6. Un résultat Clang x86/MSVC-ABI est une **sonde de codegen**, pas une validation de la toolchain historique.
7. Le statut historique ne pourra être considéré validé qu'avec une toolchain compatible avec le compilateur/linker d'origine.
8. Ne pas introduire d'assembleur inline uniquement pour transformer artificiellement un quasi-match en `MATCHED`.

## Premier lot

`src/engine/renderer/graphics_dispatch.c` contient les premières fonctions reconstruites :

```text
0x00456CF0  InitializeGraphicsBackend
0x00456D80  RestoreGraphicsSurfaces
```

Le second est suffisamment petit pour servir de premier test brut du pipeline C -> COFF x86 -> extraction de fonction -> comparaison à `FUN_WIN.EXE`.
