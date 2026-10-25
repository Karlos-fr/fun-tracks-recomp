# Harnais de comparaison

Joue une partie scriptée, toujours identique, et en relève une trace image par image : somme de contrôle de l'image affichée, palette, temps de course et position des voitures. Deux traces se comparent ligne à ligne.

## Principe

Quatre crochets rendent le jeu déterministe et l'observent :

| Crochet | Routine d'origine | Effet |
|---|---|---|
| horloge | `ReadApplicationClockMilliseconds` (0x004123A0) | remplacée : chaque appel avance d'un tick de 28 ms (1,008 unité d'horloge du jeu, une avance de simulation par image) |
| clavier | `IDirectInputDevice::GetDeviceData` (appelée par `PollDirectInputEvents`, 0x00456020) | remplacée : livre les touches du scénario ; le vrai clavier est ignoré |
| palette | `UploadRgbPaletteToDirectDraw` (0x0045C800) | observée : palette courante |
| image | `CopyDirectDrawSurfacePixels` (0x0045C300) | observée : chaque copie de l'image vers l'écran donne une ligne de trace |

Ailleurs, le jeu est déjà déterministe : son hasard (`rand`) est semé à partir des données du circuit.

Deux façons de poser ces crochets, pour une même trace :
- **recomp** : harnais intégré (`ft_harness.c`), appelé depuis le code importé, actif quand la variable `FT_HARNESS_SCRIPT` donne un scénario (sortie dans `FT_HARNESS_OUTPUT`) ;
- **oracle** (original ou EXE du decomp, compilés en 1997 ou avec MSVC 4.2) : `oracle_driver.py` lance l'exécutable sous un petit débogueur, sans le modifier. Adresses de l'original par défaut, ou celles d'un fichier `.map` (EXE du decomp).

## Scénario

Une commande par ligne, repérée par son tick (`scenarios/single_race.txt`) :

```
# commentaire
250 press RETURN      touche enfoncée (codes DirectInput, table dans harness_script.py)
254 release RETURN    touche relâchée
600 image             enregistrer en BMP l'image affichée au premier tick >= 600
1600 end              arrêter le jeu à ce tick
```

## Trace

Une ligne par image copiée vers l'écran :

```
frame 912 tick 892 image 1c2f... palette 6e77... size 640x480 race <double> cars 6 <x y z> ...
```

`image` est le CRC-32 de l'image **visible** (indices passés par la palette ; plan rouge, puis vert, puis bleu) : une image que la palette rend invisible (fondu uniforme) ne compte pas comme différente. Les doubles sont écrits en hexadécimal, pour une comparaison exacte.

## Utilisation

```
python tests/harness/run_scenario.py tests/harness/scenarios/single_race.txt --game <dossier du jeu> --output <dossier>
    [--baseline tests/harness/baselines/single_race.txt]
    [--oracle <decomp>/reconstruction/build/from-scratch/FUN_WIN.exe --oracle-map <decomp>/.../FUN_WIN.map]
python tests/harness/compare_traces.py <trace_a> <trace_b>
```

`tools/check.ps1 -GameDir <dossier du jeu>` (ou la variable `FT_GAME_DIR`) rejoue `single_race` et la compare à sa référence.

## État mesuré (2026-10-25)

- Original contre lui-même, recomp contre elle-même : traces identiques d'une exécution à l'autre (1 620 images sur 1 620).
- Recomp contre l'EXE du decomp : les 686 premières images (introduction, menus, choix de la voiture et du circuit, chargement) sont identiques au pixel près. En course, deux écarts flottants connus :
  - bord du cercle d'ouverture (`ApplyFramebufferWarpBlend`, `cos(asin(x))` avec x tout près de -1) ;
  - positions des voitures, à partir de l'image 877 : écart au dernier bit d'un double, qui grandit ensuite (trajectoires chaotiques).
- EXE du decomp contre l'original : même famille d'écart flottant (image 906). Connu, il n'est pas à corriger.

Le critère des étapes suivantes est donc la **référence de la recomp** (`baselines/single_race.txt`) : une étape qui ne veut pas changer le comportement doit la reproduire exactement. La comparaison à l'oracle reste une mesure : toute différence dans les menus est une régression ; en course, seuls les écarts flottants ci-dessus sont attendus.

Une référence est propre à une installation du jeu (version des données) : après un changement voulu de comportement, la régénérer avec `run_scenario.py` et le dire dans le commit.
