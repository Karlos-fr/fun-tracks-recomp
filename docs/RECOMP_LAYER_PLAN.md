# Plan : refonte de la couche recomp

Suite de [RECOMP_LAYER_AUDIT.md](RECOMP_LAYER_AUDIT.md) (2026-10-28). But : une couche recomp propre,
où le rendu **sait** ce qu'il dessine au lieu de le deviner, sans usine à gaz et sans toucher au
comportement du jeu.

## Règles

- Le jeu décompilé ne change pas de comportement : `tools/check.ps1` (traces en 32 et 64 bits) passe à
  chaque étape. Ses fichiers ne reçoivent que des appels courts, marqués « Recomp », là où il charge,
  libère ou dessine.
- Le moteur logiciel reste celui de 1997.
- Chaque étape se termine par un commit, avec le banc d'essai 3D de l'étape 0 et une ligne
  « Réalisation » ici.
- Pas de nouvelle abstraction sans un usage dans l'étape même. Du C, dans le style du projet.

## Architecture cible

Principe : **le jeu déclare, le rendu exécute.** Le rendu ne lit plus la mémoire du jeu au hasard et ne
déduit plus rien de l'image ; il reçoit, à chaque image, une description complète de ce qu'il doit
dessiner, faite de ressources qu'on lui a déclarées.

```mermaid
flowchart LR
    subgraph Jeu["Jeu décompilé (comportement de 1997)"]
        CH[Chargeurs<br/>course, menus, démo]
        DES[Dessin logiciel<br/>image 8 bits, HUD, menus, effets]
        SC[Scène<br/>caméra, objets visibles]
    end
    subgraph Recomp["Couche recomp"]
        RES[Ressources<br/>ft_render_resources]
        IMG[Image et couverture<br/>ft_render]
        LIST[Description de l'image<br/>ft_render_scene : vues, sprites, effets]
        SRV[Services<br/>temps, entrées, son]
    end
    subgraph Moteurs
        SW[Moteur SDL<br/>image seule]
        GPU[Moteur WebGPU<br/>scène 3D, calque, sprites, effets]
    end
    H[Harnais] -. installe .-> SRV
    CH -- déclare / libère --> RES
    SC -- vues et objets --> LIST
    DES -- pixels + couverture + accroche --> IMG
    DES -- effets --> LIST
    IMG --> SW
    IMG --> GPU
    LIST --> GPU
    RES --> GPU
    SRV --> Jeu
```

| Module | Possède | Sait | Ne fait plus |
|---|---|---|---|
| Jeu décompilé | sa mémoire (arènes, menus, registre d'images) | quand il charge et libère, ce qu'il dessine | — (il dessine comme en 1997) |
| `ft_render_resources` | la liste des zones déclarées (sorte, base, taille, propriétaire, dynamique) | quelles adresses sont vivantes | — (nouveau) |
| `ft_render` | l'image 8 bits, la palette, le masque de couverture | quels pixels sont de l'interface et à quel bord ils s'accrochent | comparer les pixels au fond, deviner le noir, suivre des périodes |
| `ft_render_scene` | la description de l'image : vues, objets (numéros de ressources), sprites, effets | tout ce que l'image contient | porter des pointeurs bruts |
| Moteur WebGPU | ses copies sur la carte graphique, rangées par numéro de ressource | quand une ressource naît, change ou meurt | lire une adresse non déclarée, calculer des empreintes, arrondir à 64 Ko, garder des listes sans fin |
| Moteur SDL | rien de plus qu'aujourd'hui | l'image | — |
| Services de la plateforme | temps, entrées, sortie son | rien du harnais | tester s'il tourne sous le harnais |

Fin de vie des données :

| Propriétaire | Naît | Meurt | Ce que le rendu oublie alors |
|---|---|---|---|
| Course (arène) | chargement de la course | `ft_app_reload_session_resources` | maillages, textures, tables, voitures |
| Course de démo | `ft_menu_demo_start` | `ft_menu_demo_stop` | idem pour la démo |
| Menus | entrée dans les menus | fermeture des menus | voiture de l'aperçu, table des menus |
| Registre d'images | page créée (0x00461660) | page vide (0x004619E0) | la page d'images |

## Étape 0 — Banc d'essai du rendu 3D

Avant de toucher au rendu, pouvoir dire « rien n'a changé » ou « seul ce bug a changé ».

- Scénarios 3D dans `tests/render/` (format du harnais, captures WebGPU) : menus sur la démo, choix de la
  voiture, ouverture en cercle, course en écran large, menu pause sur Snake Island, Tokyo Bullet
  (commande `unlock`), enchaînement Yodel Peaks → Lost Ruins par QUIT.
- `tools/render_check.ps1` : rejoue ces scénarios, compare les captures à des références (écart par
  pixel, image des différences), et lance l'enchaînement « course, QUIT, autre course » N fois avec le
  journal de plantage.
- Références prises avec le code actuel. Un écart voulu est accepté explicitement (nouvelle référence,
  dit dans le commit).

Fini quand : le banc passe deux fois de suite sur le code actuel ; il retrouve le plantage connu en
moins de 30 enchaînements, ou on note sa fréquence.

Réalisation (2026-10-28) : `tests/render/` (Snake Island en écran large avec pause, Tokyo Bullet,
enchaînement de circuits par QUIT ; menus, démo et choix de la voiture traversés en chemin) et
`tools/render_check.ps1` (`-Update`, `-Only`, `-Stress N`). Sous le harnais, le moteur WebGPU ne capture
que les images demandées par le scénario. Deux passes identiques sur le code d'avant. Le plantage connu
n'est pas ressorti en 30 enchaînements : sa cause (tables lues par des pointeurs restés sur la course
libérée) a été trouvée en lisant le code, et l'étape 1 la supprime.

## Étape 1 — Ressources déclarées

Le rendu ne lit plus que des zones de mémoire déclarées, et les oublie quand le jeu les libère.

- Nouveau module `render/ft_render_resources.c/.h`, petit :
  - `ft_render_resource_declare(kind, base, size, owner, is_dynamic)` → numéro ;
  - `ft_render_resource_release_owner(owner)` ;
  - `ft_render_resource_find(address, size)` → numéro et décalage, ou rien si l'adresse n'est dans
    aucune zone déclarée vivante.

  Sortes : maillages, pages de texture, table de couleurs, palette, page d'images. Propriétaires : course
  (arène), démo, menus, registre d'images.
- Déclarations aux chargements existants : blocs de maillages et de textures de la course
  (`session_asset_loading.c`), tables (`race_world_initialization.c`), voitures (`race_cars_and_wheels.c`),
  roues et ombres (dynamiques), voiture et table des menus, pages du registre d'images (0x00461660).
- Libération : à côté des vraies libérations (`ft_app_reload_session_resources` avant l'arène,
  `ft_menu_demo_stop`, fermeture des menus, page vide du registre 0x004619E0). `ft_render_forget_world`
  (accroché à 0x00446D60) disparaît.
- Le moteur WebGPU résout chaque pointeur reçu par `ft_render_resource_find` : ses caches sont rangés par
  numéro de ressource, vidés avec elle ; il lit la taille déclarée, plus 64 Ko supposés ; une donnée non
  déclarée n'est pas lue (et compte dans le journal). Les données dynamiques sont relues à chaque image,
  les autres une fois : les empreintes par image disparaissent.

Fini quand : le banc passe sans écart ; 100 enchaînements sans plantage ; les listes « 64 pages / 8 tables »
et les arrondis à 64 Ko ont disparu du moteur.

Réalisation (2026-10-28) : module `render/ft_render_resources.c/.h` ; déclarations aux chargements et
libérations par propriétaire (course ou démo, menus, registre d'images) ; `ft_render_forget_world`
supprimé. Le moteur WebGPU résout chaque maillage, jeu de pages, table et page d'images, borne ses
lectures à la zone déclarée et reprend les places des zones libérées (plus de liste circulaire ni
d'arrondi à 64 Ko). Les blocs de maillages du circuit et des voitures sont déclarés dynamiques, car le
jeu les réécrit (eau animée, états des voitures) : seuls ces maillages et les tables dynamiques gardent
une empreinte par image. Le contrôle `FT_RENDER_RESOURCE_CHECK=fichier` a révélé que le descripteur de
l'éclat de lentille fait 14 mots, et non 12 (sa taille, 0x00498458, était prise pour une donnée jamais
lue) : les halos des lampadaires de Tokyo s'affichent désormais en 3D comme en logiciel, et la
référence de Tokyo a été reprise pour cela. Après une course, le monde des menus pointe encore sur les
tables libérées : elles sont refusées au lieu d'être lues, et l'étape 4 effacera ces pointeurs.

## Étape 2 — Calque d'interface par couverture

L'interface n'est plus déduite des pixels égaux au fond.

- Les primitives de dessin logiciel qui écrivent dans l'image après le décor (copie de sprite, texte LFT,
  composition par table, remplissages, effets de `race_presentation.c`) marquent dans un masque de
  couverture chaque pixel écrit, **avec l'accroche courante** (gauche, centre, droite, aucune).
- Le calque = les pixels couverts. Disparaissent : la comparaison au fond gardé, la règle du noir
  transparent et ses exceptions (menus sur la démo, masque des compositions), le suivi par périodes de
  pixels changés.
- Les sprites translucides restent tracés par le GPU (ils mélangent avec la scène), avec leurs ressources
  de l'étape 1.

Fini quand : le banc passe, avec pour seuls écarts acceptés ceux qui corrigent un défaut connu ; le code de
`build_overlay` / `close_anchor_period` est remplacé, pas complété.

Réalisation (2026-10-28) : masque de couverture dans `ft_render.c` (un octet par pixel : couvert et son
accroche), rempli par `ft_render_mark_interface_pixels` / `_rect` et par le distributeur des commandes du
rastériseur, qui retrace dans le masque, avec la même routine et la même découpe, les aplats de
l'interface (jauge de turbo, aiguille). Le texte et les sprites de l'interface allaient déjà au GPU. Dans
une image de course, seul ce qui est couvert est opaque. Supprimés : la copie du décor et sa comparaison,
la règle du noir transparent et le drapeau « image de menu », le suivi des accroches par périodes. En
avance sur l'étape 3, le cercle d'ouverture devient l'effet `ft_render_effect_shade_row` : la ligne de la
table du jeu est ajustée en noir translucide posé sur la scène, côtés élargis compris. Son bord, avant
dur, est désormais dégradé comme en logiciel ; seul écart du banc (références de Snake Island reprises).

## Étape 3 — Côtés de l'écran large en un seul endroit

- Une seule règle pour ce qui dépasse de l'image 4:3 : fond de la vue prolongé, interface accrochée (étape
  2), effets plein écran. Le cercle d'ouverture, l'ondulation des menus et les fondus deviennent des
  commandes d'effet (`ft_render_effect_*`) que le rendu applique à toute la largeur, au lieu des règles
  posées une à une (bande par ligne, ondulation sur noir, coins).
- Les menus réduits (`ft_render_set_image_scale`) restent tels quels.

Fini quand : le banc passe ; plus de cas particulier d'écran large dans `update_and_render_main_menu.c`.

Réalisation (2026-10-28) : le cercle d'ouverture et de fermeture de la course et l'ondulation des menus
(fondus d'entrée, de sortie et de départ) sont un seul effet : `ft_render_effect_shade_row` (une bande et
une table de couleurs par ligne). En 3D, le rendu l'applique en dernier, sur toute l'image (scène,
interface, sprites, côtés élargis, et tout l'écran autour des menus réduits) avec un calque d'effet
ajusté sur la table du jeu ; le jeu ne mélange alors plus la ligne lui-même. Supprimés : la bande par
ligne prolongée à la main sur les côtés, l'ondulation « sur du noir » qui coupait la course de démo. Le
HUD est assombri hors du cercle, comme en 1997. Les coins arrondis absents sur la démo restent : c'est un
choix de la démo, pas de l'écran large. Références du banc reprises : cercle, et course de démo qui
continue pendant le fondu (la vague de l'eau et la démo sont décalées d'autant, voir l'étape 4).

## Étape 4 — Course de démo : un profil de chargement et un monde complet

- Les dix conditions `g_race_is_demo` de `race_loading.c` lisent un profil de chargement donné par
  l'appelant (écran de chargement, son, HUD, CD, fantôme) au lieu d'une globale testée partout.
- `world_context` range et remet **toutes** les globales d'un monde, liste vérifiée par un test unitaire ;
  un monde libéré remet à zéro ses pointeurs (plus de tables d'une course morte vues par les menus).

Fini quand : le banc passe ; plus aucune lecture de `g_race_is_demo` hors du profil.

Réalisation (2026-10-28) : `game/application/race_load_profile.c/.h` : un profil (écran de chargement,
son, HUD, fantôme, CD, affichage de la course, réglages, propriétaire des ressources) choisi par
l'appelant ; la démo pose le sien en entrant dans son monde. `g_race_is_demo` et
`ft_menu_demo_race_owner` ont disparu. `ft_world_context_clear` remet le monde à son état du lancement
quand la course est libérée (`ft_app_reload_session_resources`) : le contrôle des ressources ne voit plus
aucune table d'une course morte. Écart : pas de test unitaire de la liste, le contexte dépendant de
globales de l'exécutable du jeu que le banc unitaire ne peut lier ; la liste reste écrite à un seul
endroit (`FtWorldContext`), rangement et vidage passant tous deux par `ft_world_context_restore`.

## Étape 5 — Harnais branché à un seul endroit

- Les modules de la plateforme et du rendu ne testent plus `ft_harness_is_active()` : le harnais installe
  au démarrage ses sources de temps, d'entrées et de sortie son, et ses réglages de rendu (moteur imposé,
  synchronisation, captures).

Fini quand : `check.ps1` et le banc passent ; `ft_harness_is_active` n'apparaît plus que dans
`tests/harness/` et au point d'installation.

Réalisation (2026-10-28) : `tests/harness/harness_install.c` (`ft_harness_install`, appelé au début de
`main`) branche le harnais : `ft_time_set_clock`, `ft_input_set_key_source`,
`ft_audio_set_virtual_output`, `ft_music_set_drive_empty`, `ft_platform_set_frame_observers`,
`ft_settings_detach` (fichier de réglages ni lu ni écrit : moteur logiciel par défaut, plus de « hors
harnais » dans le rendu et la démo), `ft_render_set_waits_for_vblank` et
`ft_render_webgpu_set_capture_source`. La plateforme et le rendu n'incluent plus le harnais. Le jeu
garde ses commandes de scénario (`autopilot`, `unlock`, `language`), qui sont des données du scénario.

## Étape 6 — Finitions

- Mesure du coût par image avant/après (temps du rendu sur une course).
- Mise à jour de `RECOMP_LAYER_AUDIT.md` (état final), des README et des notes.
- Essai sur la console Android.

Réalisation (2026-10-28) : mesure avant/après sur deux scénarios 3D complets, trois essais chacun
(ancien jeu : d342c26) : Tokyo 15,4 s → 12,1 s, Snake Island 11,9 s → 9,6 s (environ 20 % de moins).
`RECOMP_LAYER_AUDIT.md` § 7 (état final), README (banc d'essai, lien vers ce plan), notes de
`MENU_DEMO_PLAN.md`. APK construit ; l'essai sur la console reste à faire par le joueur (console non
branchée à la fin du plan).

## Ordre et durée estimée

| Étape | Dépend de | Estimation |
|---|---|---|
| 0 Banc d'essai | — | ½ jour |
| 1 Ressources | 0 | 2 à 3 jours |
| 2 Couverture | 0 | 2 à 3 jours |
| 3 Écran large | 2 | 1 jour |
| 4 Démo | 1 | 1 à 2 jours |
| 5 Harnais | 0 | 1 jour |
| 6 Finitions | toutes | ½ jour |

L'étape 1 règle les bugs de mémoire et le plantage ; on peut s'arrêter après elle si le reste attend.
