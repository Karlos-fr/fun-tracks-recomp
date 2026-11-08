# Publier une version alpha

Procédure suivie pour 0.1.0 à 0.4.0. Les versions se publient dans le dépôt
[fun-tracks-recomp-releases](https://github.com/Karlos-fr/fun-tracks-recomp-releases) (dossier voisin
`fun-tracks-recomp-releases`) : CHANGELOG, README en six langues, et les fichiers à télécharger. Aucun
fichier du jeu d'origine n'y entre.

Dans la suite, `X.Y.Z` est la nouvelle version et `N` le numéro de version Android précédent plus un.

## 1. Code de la recomp

1. `tools\check.ps1` passe (avec `FT_GAME_DIR` = dossier du jeu).
2. Numéro de version, puis commit `Version X.Y.Z (… alpha)` :
   - `CMakeLists.txt` : `project(FunTracks VERSION X.Y.Z LANGUAGES C)` ;
   - `android/app/build.gradle` : `versionCode = N`, `versionName = 'X.Y.Z'`.
3. Pousser `menu-demo`, puis avancer et pousser `main` depuis le dossier `ftr-main` :
   `git merge --ff-only menu-demo` puis `git push origin main`.

## 2. Fichiers à télécharger

Les trois compilations peuvent tourner en même temps :

```
cmake --preset windows-x64
cmake --build --preset windows-x64
```

```
cd android
set JAVA_HOME=C:\Program Files\Android\Android Studio\jbr
gradlew assembleRelease
```

Linux PC (x86_64) et ARM64, dans l'Ubuntu 22.04 du WSL préparé par `tools/linux/setup_ubuntu.sh`
(docs/LINUX_HANDHELD_PLAN.md) ; les exécutables arrivent dans `build/linux-release/funtracks.x86_64`
et `funtracks.aarch64` :

```
wsl -d Ubuntu-22.04 -- sh -c "cd /mnt/d/VibeCoding/fun-tracks-recomp && sh tools/linux/build_release.sh linux-x64 linux-arm64"
```

Contrôle du PC sous WSL (données du jeu dans `/root/ftdata`) : le harnais rejoue la course simple
(1 618 images identiques sur 1 620 le 2 novembre 2026, docs/LINUX_HANDHELD_PLAN.md).

```
wsl -d Ubuntu-22.04 -- sh -c "cd /mnt/d/VibeCoding/fun-tracks-recomp && python3 tests/harness/run_scenario.py tests/harness/scenarios/single_race.txt --game /root/ftdata --output /root/pc_single --recomp build/linux-release/funtracks.x86_64 --baseline tests/harness/baselines/single_race.txt"
```

Contrôle sous émulation ARM (qemu, `/root/arm_run.sh`, données du jeu dans `/root/ftdata`) : le
harnais rejoue une référence au bit près.

```
wsl -d Ubuntu-22.04 -- sh -c "cd /mnt/d/VibeCoding/fun-tracks-recomp && python3 tests/harness/run_scenario.py tests/harness/scenarios/single_race.txt --game /root/ftdata --output /root/arm_single --recomp /root/arm_run.sh --baseline tests/harness/baselines/single_race.txt"
```

Puis, dans un dossier de travail :

- `FunTracks-X.Y.Z-alpha-windows-x64.zip` : `build/windows-x64/Release/fun_tracks_recomp.exe`
  renommé `FunTracks.exe`, et un `fun_tracks_recomp.ini` minimal au format anglais (le jeu complète
  les clés absentes avec leurs valeurs par défaut) :

  ```
  # Fun Tracks recomp settings. All keys and values: docs/SETTINGS.md in the source repository.
  # Missing keys keep their default; remove this file to start again from the defaults.
  # engine: software (original 2D renderer) or 3d (DirectX 12 on Windows, Vulkan on Android); F11 switches in game.
  engine=3d
  ```

  Avec eux, `dxcompiler.dll` et `dxil.dll` (DirectXShaderCompiler de Microsoft, x64, redistribuables :
  SDK Windows `bin\<version>\x64`, ou les versions publiées du projet) : Direct3D 12 compile alors ses
  shaders avec DXC (lancement d'environ 4 s au lieu de 11 s avec FXC).
  Zip : `Compress-Archive -Path FunTracks.exe,fun_tracks_recomp.ini,dxcompiler.dll,dxil.dll -DestinationPath FunTracks-X.Y.Z-alpha-windows-x64.zip`.
  La mise à jour du jeu (`platform/ft_update.c`) cherche ce zip dans la dernière version publiée,
  le télécharge, le décompresse et installe ses fichiers (sauf le `.ini`) : garder son nom, et
  `FunTracks.exe` à sa racine.
- `FunTracks-X.Y.Z-alpha-android-arm64.apk` : copie de
  `android/app/build/outputs/apk/release/app-release.apk`.
- `FunTracks-X.Y.Z-alpha-linux-x64.tar.gz` : la version Linux pour PC, faite par
  `python tools/linux/package_pc.py` (copie de `build/linux-release/FunTracks-X.Y.Z-alpha-linux-x64.tar.gz`) :
  `FunTracks.x86_64`, le lanceur `FunTracks.sh` (le jeu lit ses fichiers dans le dossier courant : le
  lanceur s'y place) et le `.ini` de départ (moteur 3D, Vulkan ; sans pilote Vulkan, le jeu se replie
  sur le moteur logiciel). Il demande la glibc 2.35 ou plus récente ; pas de mise à jour par le jeu.
- `FunTracks-X.Y.Z-alpha-linux-arm64-portmaster.zip` : le paquet PortMaster, fait par
  `python tools/linux/package_portmaster.py <capture d'une course>` (une image de course du harnais,
  mise en 640 × 480) : copie de `build/portmaster/funtracks.zip`. (Le dossier `testing` du dépôt des
  versions a été supprimé à la 0.9.0 : les versions d'essai sont jointes aux versions publiées.)
- `FunTracks-hd-pack-A.B.C-alpha-part1.zip` et `-part2.zip` : le pack de textures HD, fait par
  `python tools/package_hd_pack.py` (dossier `packs/fun-tracks-hd/` du dépôt, sans `.cache`, à
  décompresser dans le dossier du jeu). GitHub refuse un fichier joint de plus de 2 Gio : depuis la
  0.2.0 du pack (2,8 Go), l'outil le coupe en parties sans séparer un circuit. Le pack a sa propre version alpha (0.1.0-alpha à la 0.9.0 du
  jeu), écrite dans `packs/fun-tracks-hd/README.md` : l'avancer quand le pack change, sinon joindre
  le même zip ; mettre aussi à jour `docs/TEXTURE_PACK_COVERAGE.md`
  (`python tools/pack_coverage.py --game <dossier du jeu>`).

## 3. Dépôt des versions

1. `CHANGELOG.md` : la section `## [Unreleased] — next alpha` devient
   `## [X.Y.Z-alpha] — AAAA-MM-JJ`, suivie d'une phrase de résumé ; ajouter une section
   `### Known limitations` (avant `### Fixed`) et le lien en bas du fichier :
   `[X.Y.Z-alpha]: https://github.com/Karlos-fr/fun-tracks-recomp-releases/releases/tag/vX.Y.Z-alpha`.
   Les nouveautés s'ajoutent à `Unreleased` au fil des commits poussés : à la publication, il n'y a
   qu'à relire et renommer.
2. README : `README.md` et ses traductions `doc/README.{fr,de,es,it,sv}.md`. Ils décrivent la
   dernière version publiée : ne les changer qu'à la publication (section des ajouts majeurs,
   manette, limites connues, installation sous Linux PC : décompresser l'archive dans le dossier des
   fichiers du jeu et lancer `FunTracks.sh`), les six de la même façon.
3. Commit `X.Y.Z-alpha: changelog section and READMEs (…)`, puis push.

## 4. Publication

Notes de version dans `notes.md` (modèle : la version précédente,
`gh release view vX.Y.Z-alpha -R Karlos-fr/fun-tracks-recomp-releases`) : une phrase d'introduction,
le rappel qu'aucun fichier du jeu n'est fourni, « What's new », le lien du CHANGELOG, les
téléchargements, les limites connues. Puis :

```
gh release create vX.Y.Z-alpha -R Karlos-fr/fun-tracks-recomp-releases --target main --prerelease \
  --title "Fun Tracks recomp X.Y.Z-alpha (Windows 64-bit, Android, Linux x86_64 and ARM64)" --notes-file notes.md \
  FunTracks-X.Y.Z-alpha-windows-x64.zip FunTracks-X.Y.Z-alpha-android-arm64.apk \
  FunTracks-X.Y.Z-alpha-linux-x64.tar.gz FunTracks-X.Y.Z-alpha-linux-arm64-portmaster.zip \
  FunTracks-hd-pack-A.B.C-alpha-part1.zip FunTracks-hd-pack-A.B.C-alpha-part2.zip
```

Vérifier la page de la version (six fichiers joints, pré-version). Dans les notes, la version Linux
ARM reste marquée « test build » tant qu'elle n'a pas été essayée sur de vraies consoles (issue 9) ;
la version Linux PC n'a été essayée que sous WSL : la marquer aussi « test build » jusqu'aux premiers
retours. Les notes (`notes.md`) sont aussi
celles que le jeu montre en proposant la mise à jour : titres, puces, gras et liens y sont ramenés
au texte, en majuscules.
