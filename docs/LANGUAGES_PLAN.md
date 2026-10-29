# Plan : gestion des langues

Objectif : rendre les six langues du jeu utilisables, choisir la langue du système au premier
lancement (anglais par défaut), permettre de la changer dans les options, et ranger les
traductions dans un seul tableau lisible. **Les traductions restent compilées dans l'exe.**

## État actuel (analyse du 2026-10-26)

### Langues présentes

L'exe contient six langues complètes (menus, messages de course, résultats, championnat,
difficultés, CD, réseau) :

| N° | Langue | Touche « oui » |
|---|---|---|
| 0 | anglais | Y |
| 1 | allemand | J |
| 2 | italien | S |
| 3 | espagnol | S |
| 4 | suédois | J |
| 5 | français | O |

### Pourquoi seul le français s'affiche

C'est la version française : la langue 5 est imposée à deux endroits.

- `game/application/process_main_menu_input_and_state.cpp` : en quittant la page « langue »
  (page d'ouverture du menu, `FT_MENU_PAGE_LANGUAGE`), `g_settings_menu.language = 5` et copie
  des pages françaises (`g_menu_language_pages[5]`).
- `game/application/race_loading.c` : `g_settings_race.language = 5` au chargement d'une course.
- `render_main_menu_screen.c` remet aussi la langue à 5 lors de la réinitialisation des réglages.

### Où sont les textes

- **Menus** (`process_main_menu_input_and_state.cpp`, ~9 500 lignes) : chaque page est recopiée
  six fois (`g_menu_en_*`, `g_menu_de_*`, `g_menu_it_*`, `g_menu_es_*`, `g_menu_sv_*`,
  `g_menu_fr_*`, ~670 symboles par langue) ; `g_menu_screens_by_language[6]` et
  `g_menu_language_pages[6][...]` choisissent le jeu de pages.
- **Messages de course** (`game_lifecycle_graphics.c`, `menu_text_tables.c`) : blocs de longueur
  fixe (`langue × 30`, `× 50`, `× 100`…), lus par des macros (`FT_RESULTS_LOCALIZED30`…) dans
  `race_presentation.c`, `race_loading.c`, etc.
- **Textes écrits dans le code** : `if (language == 0) sprintf(...)` (« attente des autres
  joueurs », `game_lifecycle_graphics.c`).
- **Touche « oui »** selon la langue : `process_race_frame_input_and_state.c` (`yes_keys[6]`,
  manette).
- **Accents** : codés pour les polices LFT du jeu (« VÄNTAR PÅ » s'écrit `VbNTAR Pa`, « ¡ »
  s'écrit `i`). Le français d'origine est sans accents.
- **Textes en image** : « TOTAL TIME / LAP TIME » du HUD, entre autres ; anglais quelle que soit
  la langue (hors de ce plan, sauf nouveaux graphismes).
- **Bizarreries d'origine** à garder ou corriger en connaissance de cause : le format « %d PTS »
  n'emploie que la ligne anglaise ; « attente de l'hôte » dit « ECHEC DE CONNEXION » en français.

### Déjà disponible

- La langue est enregistrée dans `fun_win.btz` (`FtSettings.language`, +0x593).
- Le changement de toutes les pages du menu d'un coup existe (copie de
  `g_menu_language_pages[langue]`).
- SDL3 donne la langue du système sur Windows, Linux, macOS et Android :
  `SDL_GetPreferredLocales`.

## Contraintes

- Même code sur toutes les plates-formes.
- Pas de bidouille : chaque étape remplace proprement la forme de 1997.
- Les références du harnais (menus pixel pour pixel) sont en français : **le harnais part du
  français**, et chaque étape doit reproduire les références exactement (32 et 64 bits,
  `tools/check.ps1`).
- Toute nouvelle fonction est commentée (contrôle de la documentation de `check.ps1`) ;
  `docs/ORIGIN_MAP.csv` régénérée si des routines d'origine changent de nom ou de place.

## Étape 1 : détection automatique, anglais par défaut (faite)

- [x] `platform/ft_locale` lit `SDL_GetPreferredLocales` ; `game/text/ft_language` rend la première
      langue reconnue (`en`, `de`, `it`, `es`, `sv`, `fr`), sinon l'anglais.
- [x] Réglage `language = auto|en|de|it|es|sv|fr` dans `fun_tracks_recomp.ini`, `auto` par défaut ;
      `ft_settings_set` réécrit la seule ligne du réglage (banc d'essai `recomp_settings_test`).
- [x] Ordre de choix : langue choisie par le joueur, sinon langue du système, sinon anglais.
- [x] Les trois « langue = 5 » imposés sont retirés (menus, course, réglages remis à zéro) ;
      l'écran « insérez le CD » aussi suit la langue.
- [x] La langue est recopiée dans `fun_win.btz` (champ d'origine, valeurs 0 à 5).
- [x] Harnais : commande `language` du scénario, « fr » par défaut ; références inchangées. Une
      partie du harnais n'écrit pas le réglage du joueur.
- [x] Vérifié à l'œil dans les six langues (menus et course).
- [x] Touche « oui » des questions en course : suit la langue (code d'origine, et manette).

## Étape 2 : ligne LANGUE dans les options (faite)

- [x] Ligne ajoutée à la page **OPTIONS DE JEU** (4ᵉ ligne, sous OBSTACLES) et non à la page
      OPTIONS : celle-ci est pleine sous le logo du jeu, une 8ᵉ ligne aurait obligé à retirer le
      logo. Réglée par gauche/droite comme les autres valeurs (clavier et manette).
- [x] Valeurs : AUTO, ENGLISH, DEUTSCH, ITALIANO, ESPAÑOL (le Ñ existe dans les polices),
      SVENSKA, FRANCAIS (pas de Ç dans les polices).
- [x] Libellé dans les six langues : LANGUAGE, SPRACHE, LINGUA, IDIOMA, SPRÅK, LANGUE.
- [x] Changement immédiat : la page courante et les suivantes passent dans la nouvelle langue.
- [x] Enregistrement dans `fun_tracks_recomp.ini` et `fun_win.btz`.
- [x] Mise en page : la ligne suit les trois autres (positions relatives au centre de la vue,
      comme toutes les pages, dans les trois modes d'affichage).
- [x] Nouveau scénario `menus_language` (français, auto, anglais, allemand, pages suivantes, départ
      d'une course) ; les références existantes ne passent pas par cette page et sont inchangées.

## Étape 3 : messages de course dans un tableau unique (faite)

- [x] `game/text/ft_text.h` : énumération `FtTextId` et `ft_text(id, langue)`.
- [x] `ft_text.c` : un tableau `[texte][langue]`, traductions écrites en clair (UTF-8, vrais
      accents), compilé dans l'exe.
- [x] Une seule fonction de conversion UTF-8 → codage des polices (Ä → b, Å → a, Ö → c, Ü → h,
      Ó → e, Ñ → f, ¿ → i, ¡ → j ; autres lettres Latin-1 telles quelles).
- [x] Les 22 tables de longueur fixe, les macros `FT_RESULTS_LOCALIZED*` et les
      `if (language == …) sprintf` sont remplacés ; les 50 textes des menus aussi.
- [x] Bizarreries : « %d PTS » gardé en anglais pour toutes les langues (place à l'écran, comme
      l'original) ; « ECHEC DE CONNEXION » corrigé en « ATTENTE DE L'HOTE ». Défaut de la recomp
      corrigé : la question « rejouer ? » des résultats était lue avec un pas de 50 octets au lieu
      de 45 (mauvais texte hors de l'anglais).
- [x] Références du harnais inchangées.

## Étape 4 : menus dans une seule arborescence (faite)

- [x] Une seule copie de chaque page, entrée et champ de valeur ;
      `game/application/menu_captions.c` donne pour chacun des 342 libellés son texte (`FtTextId`)
      et ses abscisses par langue (seules à changer), plus l'abscisse par langue des 18 champs de
      valeur ; `ft_menu_apply_language` les remplit.
- [x] Supprimés : les cinq copies `g_menu_de/it/es/sv/fr_*`, `g_menu_screens_by_language`,
      `g_menu_language_pages`, et les 2 700 lignes qui écrivaient au démarrage les libellés des
      circuits de chaque langue ; `g_menu_en_*` devient `g_menu_*`. La page langue d'origine garde
      son rôle de page d'ouverture.
- [x] Vérifié : références du harnais inchangées, et traces de `menus_tour` et `menus_input`
      identiques avant et après dans les cinq autres langues.
- [x] `docs/ORIGIN_MAP.csv` régénérée.

## Plus tard (hors plan)

- Traduire les textes en image (HUD) : nouveaux graphismes par langue.
- Ajouter une langue : une colonne dans le tableau de l'étape 3 et des glyphes si la police n'a
  pas ses caractères.
- Mentionner la langue dans le README et le CHANGELOG de la release.
