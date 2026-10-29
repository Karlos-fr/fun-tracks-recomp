# Réglages de la recomp

`fun_tracks_recomp.ini` se trouve à la racine des données du jeu, y compris sous Android.
Le premier accès aux réglages le crée s'il est absent, avec les 21 options ci-dessous. Les valeurs
par défaut reproduisent les choix initiaux de la recomp : rendu logiciel, langue du système,
démonstration des menus active et améliorations graphiques désactivées.

Les clés et les valeurs sont en anglais. Leurs anciens noms français sont traduits automatiquement,
sans changer les réglages choisis, la langue du jeu ou les libellés des menus. Une ligne contient
`clé=valeur`, sans espaces autour du signe égal ; `#` commence un commentaire. La casse des noms et des valeurs est ignorée.

| Clé | Ancienne clé | Défaut | Valeurs |
|---|---|---|---|
| `engine` | `moteur` | `software` | `software`, `direct3d`, `vulkan`, `metal` ; `3d` choisit le premier moteur 3D disponible, `original` équivaut à `software` |
| `aspect_ratio` | `format` | `wide` | `wide`, `4:3` |
| `language` | `langue` | `auto` | `auto`, `en`, `de`, `it`, `es`, `sv`, `fr` |
| `menu_demo` | `demo` | `yes` | `yes`, `no` |
| `gamepad_keyboard` | `manette_clavier` | `1` | `1`, `0` |
| `filtering` | `filtrage` | `nearest` | `nearest`, `smooth` |
| `mipmaps` | identique | `no` | `no`, `yes` |
| `anisotropy` | `anisotrope` | `no` | `no`, `2`, `4`, `8`, `16` |
| `sharpness` | `nettete` | `no` | `no`, `low`, `medium` |
| `antialiasing` | `anticrenelage` | `no` | `no`, `fxaa`, `msaa4` |
| `smooth_interface` | `lissage_interface` | `no` | `no`, `yes` |
| `textures` | identique | `original` | `original`, `hd2`, `hd4` |
| `weather` | `meteo` | `original` | `original`, `rain`, `storm`, `snow` |
| `weather_camera` | `meteo_camera` | `no` | `no`, `yes` |
| `lighting` | `eclairage` | `original` | `original`, `dynamic` |
| `shadows` | `ombres` | `original` | `original`, `simple`, `detailed` |
| `reflections` | `reflets` | `no` | `no`, `yes`, `full` |
| `rain_ripples` | `impacts_pluie` | `no` | `no`, `yes` |
| `relief` | identique | `no` | `no`, `yes` |
| `time_of_day` | `moment` | `original` | `original`, `day`, `dusk`, `night` |
| `fps_counter` | `compteur_fps` | `no` | `no`, `yes` |

Les options graphiques gardent leurs dépendances (par exemple les ombres demandent l'éclairage
dynamique, les textures HD demandent un pack présent et les mipmaps).

À la lecture d'un ancien fichier, les clés et les valeurs connues sont traduites automatiquement
et les espaces autour de `=` sont supprimés. Les commentaires, les fins de ligne et le texte des
clés et valeurs inconnues sont conservés. Un fichier déjà en anglais au format `clé=valeur`
n'est pas réécrit à la lecture ; un fichier vide reste vide. Une clé manquante prend sa valeur par
défaut en mémoire, sans être ajoutée à un fichier existant. Les anciens noms restent acceptés par
les scénarios du banc de rendu.

Si le dossier ne permet pas l'écriture, le jeu continue avec les réglages lus ou les valeurs par
défaut ; une modification reste valable pour la session. Le harnais de comparaison détache les
réglages du disque : il ne crée, ne migre ni ne modifie le fichier du joueur.

Exemple : `meteo = pluie` devient `weather=rain` ; `reflections = oui` devient `reflections=yes`.
