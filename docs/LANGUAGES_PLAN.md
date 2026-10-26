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
- Les références du harnais (menus pixel pour pixel) sont en français : **le harnais impose le
  français**, et chaque étape doit reproduire les références exactement (32 et 64 bits,
  `tools/check.ps1`).
- Toute nouvelle fonction est commentée (contrôle de la documentation de `check.ps1`) ;
  `docs/ORIGIN_MAP.csv` régénérée si des routines d'origine changent de nom ou de place.

## Étape 1 : détection automatique, anglais par défaut

- [ ] Module `platform/ft_locale` (ou `game/settings`) : `ft_language_from_system()` lit
      `SDL_GetPreferredLocales` et rend la première langue reconnue (`en`, `de`, `it`, `es`, `sv`,
      `fr`) ; sinon anglais.
- [ ] Réglage `langue=auto|en|de|it|es|sv|fr` dans `fun_tracks_recomp.ini`, `auto` par défaut.
- [ ] Ordre de choix : langue choisie par le joueur, sinon langue du système, sinon anglais.
- [ ] Retirer les trois « langue = 5 » imposés : la langue vient de ce choix (menus et course).
- [ ] Recopier la langue dans `fun_win.btz` (champ d'origine, valeurs 0 à 5).
- [ ] Harnais : impose le français (variable ou commande de scénario), références inchangées.
- [ ] Vérifier à l'œil les six langues dans les menus et en course (captures), dont les accents
      suédois et espagnols.
- [ ] Touche « oui » des questions en course : suit la langue (déjà prévu, à vérifier).

## Étape 2 : ligne LANGUE dans les options

- [ ] 8ᵉ ligne de la page OPTIONS, réglée par gauche/droite comme les autres valeurs.
- [ ] Valeurs : AUTO, ENGLISH, DEUTSCH, ITALIANO, ESPANOL, SVENSKA, FRANCAIS (chaque langue dans
      sa langue, sans accents comme l'original).
- [ ] Libellé dans les six langues : LANGUAGE, SPRACHE, LINGUA, IDIOMA, SPRÅK (codé pour la
      police), LANGUE.
- [ ] Changement immédiat : les pages du menu passent dans la nouvelle langue sans redémarrer.
- [ ] Enregistrement dans `fun_tracks_recomp.ini` (et `fun_win.btz`).
- [ ] Vérifier la mise en page de la page OPTIONS à 8 lignes (320×200, 640×480, 800×600) et la
      navigation à la manette (Android).
- [ ] Nouvelle référence du harnais si la page OPTIONS change (scénario `menus_tour`), avec la
      raison dans le commit.

## Étape 3 : messages de course dans un tableau unique

- [ ] `game/text/ft_text.h` : une énumération des textes (`FT_TEXT_LOADING`…) et
      `const char *ft_text(FtTextId id)` pour la langue courante.
- [ ] `ft_text.c` : un tableau `[texte][langue]`, traductions écrites en clair (UTF-8, vrais
      accents), toujours compilé dans l'exe.
- [ ] Une seule fonction de conversion UTF-8 → codage des polices LFT (Ä → b, Å → a, ¡ → i…),
      table tirée des polices du jeu.
- [ ] Remplacer les blocs de longueur fixe et les macros `FT_RESULTS_LOCALIZED*`, puis les
      `if (language == …) sprintf`.
- [ ] Décider des deux bizarreries d'origine (« %d PTS », « ECHEC DE CONNEXION »).
- [ ] Références du harnais inchangées.

## Étape 4 : menus dans une seule arborescence

- [ ] Une seule copie de chaque page ; les libellés sont des identifiants de `ft_text`.
- [ ] Supprimer les six jeux `g_menu_xx_*`, `g_menu_screens_by_language`,
      `g_menu_language_pages` (la page langue d'origine garde son rôle ou disparaît).
- [ ] Travailler page par page ; références du harnais inchangées à chaque page.
- [ ] Mettre à jour `docs/ORIGIN_MAP.csv` et les exceptions de noms si besoin.

## Plus tard (hors plan)

- Traduire les textes en image (HUD) : nouveaux graphismes par langue.
- Ajouter une langue : une colonne dans le tableau de l'étape 3 et des glyphes si la police n'a
  pas ses caractères.
- Mentionner la langue dans le README et le CHANGELOG de la release.
