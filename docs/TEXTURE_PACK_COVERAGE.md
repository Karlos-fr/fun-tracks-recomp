# Couverture du pack fun-tracks-hd

Généré par `tools/pack_coverage.py` (ne pas modifier à la main) : chaque image que le jeu découpe dans ses fichiers, hors textures des circuits, et son image HD dans le pack. Les rectangles sont x, y, largeur, hauteur dans la planche d'origine.

## Résumé

| Groupe | Images HD | Découpes | Manquent |
|---|---|---|---|
| Tableau de bord, haute résolution (race_panel_sprites.c) | 33 | 33 | 0 |
| Tableau de bord, écran normal, écran partagé (race_panel_sprites.c) | 0 | 33 | 33 |
| Tableau de bord, petit écran (race_panel_sprites.c) | 0 | 33 | 33 |
| Course, toutes tailles (race_panel_sprites.c, car_physics_initialization.c) | 34 | 64 | 30 |
| Menus (initialize_menu_resources_and_state.cpp, game_lifecycle_graphics.c) | 18 | 27 | 9 |
| Écrans de chargement (race_loading.c) | 7 | 7 | 0 |
| Polices des menus (initialize_menu_resources_and_state.cpp) | 391 | 391 | 0 |
| Polices de la course (session_asset_loading.c) | 90 | 90 | 0 |
| Polices du système (game_lifecycle_graphics.c) | 128 | 128 | 0 |
| Textures des voitures (session_asset_loading.c) | 6 | 6 | 0 |
| Textures des voitures des menus (initialize_menu_resources_and_state.cpp) | 6 | 6 | 0 |
| Effets de course (session_asset_loading.c) | 0 | 6 | 6 |
| Capsules des menus (menu_pills.c) | 2 | 2 | 0 |

## Tableau de bord, haute résolution (race_panel_sprites.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `H_pan1.pic` | TOTAL TIME | 0, 0, 161, 24 | `H_pan1.pic/0_0_161_24.png` | `assets/hud_png/png/sprites/total_time.png` |
| `H_pan1.pic` | LAP TIME | 0, 24, 129, 24 | `H_pan1.pic/0_24_129_24.png` | `assets/hud_png/png/sprites/lap_time.png` |
| `H_pan1.pic` | POS | 0, 48, 64, 24 | `H_pan1.pic/0_48_64_24.png` | `assets/hud_png/png/sprites/position_label.png` |
| `H_pan1.pic` | compte-tours | 0, 72, 157, 130 | `H_pan1.pic/0_72_157_130.png` | `assets/hud_png/png/sprites/rpm_dial.png` |
| `H_pan1.pic` | repère rond | 0, 202, 29, 29 | `H_pan1.pic/0_202_29_29.png` | `assets/hud_png/png/sprites/needle_cap.png` |
| `H_pan1.pic` | tube du turbo | 161, 88, 45, 111 | `H_pan1.pic/161_88_45_111.png` | `assets/hud_png/png/sprites/turbo_frame.png` |
| `H_pan1.pic` | bille du turbo (éteinte) | 161, 0, 45, 44 | `H_pan1.pic/161_0_45_44.png` | `assets/hud_png/png/sprites/turbo_indicator_a.png` |
| `H_pan1.pic` | bille du turbo (allumée) | 161, 44, 45, 44 | `H_pan1.pic/161_44_45_44.png` | `assets/hud_png/png/sprites/turbo_indicator_b.png` |
| `H_pan2.pic` | levier, position 1 | 0, 56, 45, 76 | `H_pan2.pic/0_56_45_76.png` | `assets/hud_png/png/sprites/gear_0.png` |
| `H_pan2.pic` | levier, position 2 | 45, 56, 45, 76 | `H_pan2.pic/45_56_45_76.png` | `assets/hud_png/png/sprites/gear_1.png` |
| `H_pan2.pic` | levier, position 3 | 90, 56, 45, 76 | `H_pan2.pic/90_56_45_76.png` | `assets/hud_png/png/sprites/gear_2.png` |
| `H_pan2.pic` | levier, position 4 | 135, 56, 45, 76 | `H_pan2.pic/135_56_45_76.png` | `assets/hud_png/png/sprites/gear_3.png` |
| `H_pan2.pic` | levier, position 5 | 180, 56, 45, 76 | `H_pan2.pic/180_56_45_76.png` | `assets/hud_png/png/sprites/gear_4.png` |
| `H_pan2.pic` | levier, position 6 | 0, 132, 45, 76 | `H_pan2.pic/0_132_45_76.png` | `assets/hud_png/png/sprites/gear_3.png` |
| `H_pan2.pic` | levier, position 7 | 45, 132, 45, 76 | `H_pan2.pic/45_132_45_76.png` | `assets/hud_png/png/sprites/gear_2.png` |
| `H_pan2.pic` | levier, position 8 | 90, 132, 45, 76 | `H_pan2.pic/90_132_45_76.png` | `assets/hud_png/png/sprites/gear_7.png` |
| `H_pan2.pic` | levier, position 9 | 135, 132, 45, 76 | `H_pan2.pic/135_132_45_76.png` | `assets/hud_png/png/sprites/gear_8.png` |
| `H_signs.pic` | panneau 1 | 0, 0, 56, 56 | `H_signs.pic/0_0_56_56.png` | `assets/hud_additions_png/png/signs/sign_00.png` |
| `H_signs.pic` | panneau 2 | 56, 0, 56, 56 | `H_signs.pic/56_0_56_56.png` | `assets/hud_additions_png/png/signs/sign_01.png` |
| `H_signs.pic` | panneau 3 | 112, 0, 56, 56 | `H_signs.pic/112_0_56_56.png` | `assets/hud_additions_png/png/signs/sign_02.png` |
| `H_signs.pic` | panneau 4 | 168, 0, 56, 56 | `H_signs.pic/168_0_56_56.png` | `assets/hud_additions_png/png/signs/sign_03.png` |
| `H_signs.pic` | panneau 5 | 0, 56, 56, 56 | `H_signs.pic/0_56_56_56.png` | `assets/hud_additions_png/png/signs/sign_04.png` |
| `H_signs.pic` | panneau 6 | 56, 56, 56, 56 | `H_signs.pic/56_56_56_56.png` | `assets/hud_additions_png/png/signs/sign_05.png` |
| `H_signs.pic` | panneau 7 | 112, 56, 56, 56 | `H_signs.pic/112_56_56_56.png` | `assets/hud_additions_png/png/signs/sign_06.png` |
| `H_signs.pic` | panneau 8 | 168, 56, 56, 56 | `H_signs.pic/168_56_56_56.png` | `assets/hud_additions_png/png/signs/sign_07.png` |
| `H_signs.pic` | panneau 9 | 0, 112, 56, 56 | `H_signs.pic/0_112_56_56.png` | `assets/hud_additions_png/png/signs/sign_08.png` |
| `H_signs.pic` | panneau 10 | 56, 112, 56, 56 | `H_signs.pic/56_112_56_56.png` | `assets/hud_additions_png/png/signs/sign_09.png` |
| `H_signs.pic` | panneau 11 | 112, 112, 56, 56 | `H_signs.pic/112_112_56_56.png` | `assets/hud_additions_png/png/signs/sign_10.png` |
| `H_signs.pic` | panneau 12 | 168, 112, 56, 56 | `H_signs.pic/168_112_56_56.png` | `assets/hud_additions_png/png/signs/sign_11.png` |
| `H_signs.pic` | panneau 13 | 0, 168, 56, 56 | `H_signs.pic/0_168_56_56.png` | `assets/hud_additions_png/png/signs/sign_12.png` |
| `H_signs.pic` | panneau 14 | 56, 168, 56, 56 | `H_signs.pic/56_168_56_56.png` | `assets/hud_additions_png/png/signs/sign_13.png` |
| `H_signs.pic` | panneau 15 | 112, 168, 56, 56 | `H_signs.pic/112_168_56_56.png` | `assets/hud_additions_png/png/signs/sign_14.png` |
| `H_signs.pic` | panneau 16 | 168, 168, 56, 56 | `H_signs.pic/168_168_56_56.png` | `assets/hud_additions_png/png/signs/sign_15.png` |

## Tableau de bord, écran normal, écran partagé (race_panel_sprites.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `N_pangfx.pic` | TOTAL TIME | 0, 0, 83, 12 | **manque** |  |
| `N_pangfx.pic` | LAP TIME | 0, 12, 70, 12 | **manque** |  |
| `N_pangfx.pic` | POS | 0, 24, 27, 12 | **manque** |  |
| `N_pangfx.pic` | compte-tours | 0, 36, 78, 64 | **manque** |  |
| `N_pangfx.pic` | repère rond | 109, 139, 14, 14 | **manque** |  |
| `N_pangfx.pic` | tube du turbo | 46, 159, 21, 58 | **manque** |  |
| `N_pangfx.pic` | bille du turbo (éteinte) | 46, 139, 21, 20 | **manque** |  |
| `N_pangfx.pic` | bille du turbo (allumée) | 88, 139, 21, 20 | **manque** |  |
| `N_pangfx.pic` | levier, position 1 | 0, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 2 | 22, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 3 | 44, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 4 | 66, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 5 | 88, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 6 | 110, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 7 | 132, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 8 | 154, 100, 22, 39 | **manque** |  |
| `N_pangfx.pic` | levier, position 9 | 176, 100, 22, 39 | **manque** |  |
| `N_Signs.pic` | panneau 1 | 0, 0, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 2 | 28, 0, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 3 | 56, 0, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 4 | 84, 0, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 5 | 0, 28, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 6 | 28, 28, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 7 | 56, 28, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 8 | 84, 28, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 9 | 0, 56, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 10 | 28, 56, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 11 | 56, 56, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 12 | 84, 56, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 13 | 0, 84, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 14 | 28, 84, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 15 | 56, 84, 28, 28 | **manque** |  |
| `N_Signs.pic` | panneau 16 | 84, 84, 28, 28 | **manque** |  |

## Tableau de bord, petit écran (race_panel_sprites.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `S_pangfx.pic` | TOTAL TIME | 0, 0, 55, 8 | **manque** |  |
| `S_pangfx.pic` | LAP TIME | 0, 8, 42, 8 | **manque** |  |
| `S_pangfx.pic` | POS | 0, 16, 23, 8 | **manque** |  |
| `S_pangfx.pic` | compte-tours | 0, 24, 41, 33 | **manque** |  |
| `S_pangfx.pic` | repère rond | 0, 79, 8, 8 | **manque** |  |
| `S_pangfx.pic` | tube du turbo | 21, 89, 10, 29 | **manque** |  |
| `S_pangfx.pic` | bille du turbo (éteinte) | 21, 79, 10, 10 | **manque** |  |
| `S_pangfx.pic` | bille du turbo (allumée) | 31, 79, 10, 10 | **manque** |  |
| `S_pangfx.pic` | levier, position 1 | 0, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 2 | 13, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 3 | 26, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 4 | 39, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 5 | 52, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 6 | 65, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 7 | 78, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 8 | 91, 57, 13, 22 | **manque** |  |
| `S_pangfx.pic` | levier, position 9 | 104, 57, 13, 22 | **manque** |  |
| `S_Signs.pic` | panneau 1 | 0, 0, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 2 | 14, 0, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 3 | 28, 0, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 4 | 42, 0, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 5 | 0, 14, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 6 | 14, 14, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 7 | 28, 14, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 8 | 42, 14, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 9 | 0, 28, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 10 | 14, 28, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 11 | 28, 28, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 12 | 42, 28, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 13 | 0, 42, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 14 | 14, 42, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 15 | 28, 42, 14, 14 | **manque** |  |
| `S_Signs.pic` | panneau 16 | 42, 42, 14, 14 | **manque** |  |

## Course, toutes tailles (race_panel_sprites.c, car_physics_initialization.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `N_pangfx.pic` | bande 1 | 123, 139, 104, 33 | `N_pangfx.pic/123_139_104_33.png` | `assets/hud_additions_png/png/start_lights/start_0.png` |
| `N_pangfx.pic` | bande 2 | 123, 172, 104, 33 | `N_pangfx.pic/123_172_104_33.png` | `assets/hud_additions_png/png/start_lights/start_1.png` |
| `N_pangfx.pic` | bande 3 | 123, 205, 104, 33 | `N_pangfx.pic/123_205_104_33.png` | `assets/hud_additions_png/png/start_lights/start_2.png` |
| `N_pangfx.pic` | bande 4 | 123, 238, 104, 33 | `N_pangfx.pic/123_238_104_33.png` | `assets/hud_additions_png/png/start_lights/start_3.png` |
| `N_pangfx.pic` | pastille de participant 1 | 9, 139, 12, 17 | `N_pangfx.pic/9_139_12_17.png` | `assets/hud_additions_png/png/participants/participant_00.png` |
| `N_pangfx.pic` | pastille de participant 2 | 9, 156, 12, 17 | `N_pangfx.pic/9_156_12_17.png` | `assets/hud_additions_png/png/participants/participant_01.png` |
| `N_pangfx.pic` | pastille de participant 3 | 9, 173, 12, 17 | `N_pangfx.pic/9_173_12_17.png` | `assets/hud_additions_png/png/participants/participant_02.png` |
| `N_pangfx.pic` | pastille de participant 4 | 9, 190, 12, 17 | `N_pangfx.pic/9_190_12_17.png` | `assets/hud_additions_png/png/participants/participant_03.png` |
| `N_pangfx.pic` | pastille de participant 5 | 21, 139, 12, 17 | `N_pangfx.pic/21_139_12_17.png` | `assets/hud_additions_png/png/participants/participant_04.png` |
| `N_pangfx.pic` | pastille de participant 6 | 21, 156, 12, 17 | `N_pangfx.pic/21_156_12_17.png` | `assets/hud_additions_png/png/participants/participant_05.png` |
| `N_pangfx.pic` | pastille de participant 7 | 21, 173, 12, 17 | `N_pangfx.pic/21_173_12_17.png` | `assets/hud_additions_png/png/participants/participant_06.png` |
| `N_pangfx.pic` | pastille de participant 8 | 21, 190, 12, 17 | `N_pangfx.pic/21_190_12_17.png` | `assets/hud_additions_png/png/participants/participant_07.png` |
| `N_pangfx.pic` | pastille de participant 9 | 33, 139, 12, 17 | `N_pangfx.pic/33_139_12_17.png` | `assets/hud_additions_png/png/participants/participant_08.png` |
| `N_pangfx.pic` | pastille de participant 10 | 33, 156, 12, 17 | `N_pangfx.pic/33_156_12_17.png` | `assets/hud_additions_png/png/participants/participant_09.png` |
| `N_pangfx.pic` | pastille de participant 11 | 33, 173, 12, 17 | `N_pangfx.pic/33_173_12_17.png` | `assets/hud_additions_png/png/participants/participant_10.png` |
| `N_pangfx.pic` | pastille de participant 12 | 33, 190, 12, 17 | `N_pangfx.pic/33_190_12_17.png` | `assets/hud_additions_png/png/participants/participant_11.png` |
| `N_pangfx.pic` | visage de pilote 1 | 83, 0, 24, 23 | `N_pangfx.pic/83_0_24_23.png` | `assets/hud_additions_png/png/elimination/frame_00.png` |
| `N_pangfx.pic` | visage de pilote 2 | 107, 0, 24, 23 | `N_pangfx.pic/107_0_24_23.png` | `assets/hud_additions_png/png/elimination/frame_01.png` |
| `N_pangfx.pic` | visage de pilote 3 | 131, 0, 24, 23 | `N_pangfx.pic/131_0_24_23.png` | `assets/hud_additions_png/png/elimination/frame_02.png` |
| `N_pangfx.pic` | visage de pilote 4 | 155, 0, 24, 23 | `N_pangfx.pic/155_0_24_23.png` | `assets/hud_additions_png/png/elimination/frame_03.png` |
| `N_pangfx.pic` | visage de pilote 5 | 179, 0, 24, 23 | `N_pangfx.pic/179_0_24_23.png` | `assets/hud_additions_png/png/elimination/frame_04.png` |
| `N_pangfx.pic` | visage de pilote 6 | 83, 23, 24, 23 | `N_pangfx.pic/83_23_24_23.png` | `assets/hud_additions_png/png/elimination/frame_05.png` |
| `N_pangfx.pic` | visage de pilote 7 | 107, 23, 24, 23 | `N_pangfx.pic/107_23_24_23.png` | `assets/hud_additions_png/png/elimination/frame_06.png` |
| `N_pangfx.pic` | visage de pilote 8 | 131, 23, 24, 23 | `N_pangfx.pic/131_23_24_23.png` | `assets/hud_additions_png/png/elimination/frame_07.png` |
| `N_pangfx.pic` | visage de pilote 9 | 155, 23, 24, 23 | `N_pangfx.pic/155_23_24_23.png` | `assets/hud_additions_png/png/elimination/frame_08.png` |
| `N_pangfx.pic` | visage de pilote 10 | 179, 23, 24, 23 | `N_pangfx.pic/179_23_24_23.png` | `assets/hud_additions_png/png/elimination/frame_09.png` |
| `N_pangfx.pic` | jauge de la poursuite | 0, 139, 7, 120 | `N_pangfx.pic/0_139_7_120.png` | `assets/hud_additions_png/png/pursuit/pursuit_scale_n.png` |
| `H_pan2.pic` | jauge de la poursuite (haute résolution) | 225, 0, 7, 300 | `H_pan2.pic/225_0_7_300.png` | `assets/hud_additions_png/png/pursuit/pursuit_scale_h.png` |
| `N_pangfx.pic` | repère du meneur (poursuite) | 9, 207, 17, 12 | `N_pangfx.pic/9_207_17_12.png` | `assets/hud_additions_png/png/pursuit/pursuit_leader.png` |
| `N_sysgfx.pic` | voyant 1 | 227, 80, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | voyant 2 | 227, 104, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | voyant 3 | 227, 128, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | voyant 4 | 227, 152, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | voyant 5 | 227, 176, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | voyant 6 | 227, 200, 29, 24 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 1 (course et menus) | 0, 0, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 2 (course et menus) | 51, 0, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 3 (course et menus) | 102, 0, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 4 (course et menus) | 153, 0, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 5 (course et menus) | 0, 44, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 6 (course et menus) | 51, 44, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 7 (course et menus) | 102, 44, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 8 (course et menus) | 153, 44, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 9 (course et menus) | 0, 88, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 10 (course et menus) | 51, 88, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 11 (course et menus) | 102, 88, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | médaillon de voiture 12 (course et menus) | 153, 88, 51, 44 | **manque** |  |
| `N_sysgfx.pic` | bandeau de fin de course | 0, 190, 153, 50 | `N_sysgfx.pic/0_190_153_50.png` | `assets/hud_additions_png/png/finish/finish_banner.png` |
| `N_sysgfx.pic` | repère de pause | 204, 0, 28, 25 | `N_sysgfx.pic/204_0_28_25.png` | `assets/hud_additions_png/png/misc/pause_icon.png` |
| `N_sysg_2.pic` | place 1 (arrivée) | 153, 0, 89, 84 | `N_sysg_2.pic/153_0_89_84.png` | `assets/hud_additions_png/png/finish/finish_1.png` |
| `N_sysg_2.pic` | place 2 (arrivée) | 0, 88, 89, 84 | `N_sysg_2.pic/0_88_89_84.png` | `assets/hud_additions_png/png/finish/finish_2.png` |
| `N_sysg_2.pic` | place 3 (arrivée) | 89, 88, 89, 84 | `N_sysg_2.pic/89_88_89_84.png` | `assets/hud_additions_png/png/finish/finish_3.png` |
| `Pokal.pic` | coupe, or | 0, 0, 61, 103 | **manque** |  |
| `Pokal.pic` | coupe, argent | 61, 0, 61, 103 | **manque** |  |
| `Pokal.pic` | coupe, bronze | 122, 0, 61, 103 | **manque** |  |
| `Pokal.pic` | coupe à anses, or | 0, 103, 61, 94 | **manque** |  |
| `Pokal.pic` | coupe à anses, argent | 61, 103, 61, 94 | **manque** |  |
| `Pokal.pic` | coupe à anses, bronze | 122, 103, 61, 94 | **manque** |  |
| `Pokal.pic` | grande coupe, or | 0, 197, 69, 136 | **manque** |  |
| `Pokal.pic` | grande coupe, argent | 69, 197, 69, 136 | **manque** |  |
| `Pokal.pic` | grande coupe, bronze | 138, 197, 69, 136 | **manque** |  |
| `Pokal.pic` | loupe, or | 0, 333, 61, 93 | **manque** |  |
| `Pokal.pic` | loupe, argent | 61, 333, 61, 93 | **manque** |  |
| `Pokal.pic` | loupe, bronze | 122, 333, 61, 93 | **manque** |  |

## Menus (initialize_menu_resources_and_state.cpp, game_lifecycle_graphics.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `N_sysgfx.pic` | titre FUN TRACKS | 0, 132, 215, 58 | `N_sysgfx.pic/0_132_215_58.png` | `assets/hud_additions_png/png/menu/fun_tracks_logo.png` |
| `N_sysgfx.pic` | générique, logo Virgin | 0, 248, 253, 58 | **manque** |  |
| `N_sysgfx.pic` | générique, logo UDS | 0, 306, 126, 106 | **manque** |  |
| `N_sysgfx.pic` | GAME OVER | 153, 190, 61, 58 | `N_sysgfx.pic/153_190_61_58.png` | `assets/loading_png/png/sprites/emblem.png` |
| `N_sysgfx.pic` | coin d'écran 1 | 236, 0, 20, 20 | `N_sysgfx.pic/236_0_20_20.png` | `assets/loading_png/png/sprites/corner_top_left.png` |
| `N_sysgfx.pic` | coin d'écran 2 | 236, 20, 20, 20 | `N_sysgfx.pic/236_20_20_20.png` | `assets/loading_png/png/sprites/corner_top_right.png` |
| `N_sysgfx.pic` | coin d'écran 3 | 236, 40, 20, 20 | `N_sysgfx.pic/236_40_20_20.png` | `assets/loading_png/png/sprites/corner_bottom_left.png` |
| `N_sysgfx.pic` | coin d'écran 4 | 236, 60, 20, 20 | `N_sysgfx.pic/236_60_20_20.png` | `assets/loading_png/png/sprites/corner_bottom_right.png` |
| `Baltazar/data/Car_sel.pic` | commandes de la page des voitures | 0, 0, 255, 74 | `Baltazar/data/Car_sel.pic.png` | `assets/cars_png/png/selection_controls.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 1 | 0, 0, 186, 61 | `Baltazar/data/bilar.pic/0_0_186_61.png` | `assets/cars_png/png/cards/coop.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 2 | 0, 61, 186, 61 | `Baltazar/data/bilar.pic/0_61_186_61.png` | `assets/cars_png/png/cards/banana.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 3 | 0, 122, 186, 61 | `Baltazar/data/bilar.pic/0_122_186_61.png` | `assets/cars_png/png/cards/evac.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 4 | 0, 183, 186, 61 | `Baltazar/data/bilar.pic/0_183_186_61.png` | `assets/cars_png/png/cards/enforcer.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 5 | 0, 244, 186, 61 | `Baltazar/data/bilar.pic/0_244_186_61.png` | `assets/cars_png/png/cards/redneck.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 6 | 0, 305, 186, 61 | `Baltazar/data/bilar.pic/0_305_186_61.png` | `assets/cars_png/png/cards/school_bus.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 7 | 0, 366, 186, 61 | `Baltazar/data/bilar.pic/0_366_186_61.png` | `assets/cars_png/png/cards/monster.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 8 | 0, 427, 186, 61 | `Baltazar/data/bilar.pic/0_427_186_61.png` | `assets/cars_png/png/cards/bug.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 9 | 0, 488, 186, 61 | `Baltazar/data/bilar.pic/0_488_186_61.png` | `assets/cars_png/png/cards/smoke.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 10 | 0, 549, 186, 61 | `Baltazar/data/bilar.pic/0_549_186_61.png` | `assets/cars_png/png/cards/vegas.png` |
| `Baltazar/data/bilar.pic` | fiche de voiture 11 | 0, 610, 186, 61 | `Baltazar/data/bilar.pic/0_610_186_61.png` | `assets/cars_png/png/cards/ignition.png` |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 1 | 0, 0, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 2 | 0, 99, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 3 | 0, 198, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 4 | 0, 297, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 5 | 0, 396, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 6 | 0, 495, 115, 99 | **manque** |  |
| `Baltazar/data/Trk_spr.pic` | vignette de circuit 7 | 0, 594, 115, 99 | **manque** |  |

## Écrans de chargement (race_loading.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `LEVELS/Austria/AUSTRIA.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Austria/AUSTRIA.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/austria.png` |
| `LEVELS/Brazil/BRAZIL.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Brazil/BRAZIL.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/brazil.png` |
| `LEVELS/Canada/CANADA.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Canada/CANADA.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/canada.png` |
| `LEVELS/Carib/CARIB.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Carib/CARIB.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/carib.png` |
| `LEVELS/Iceland/ICELAND.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Iceland/ICELAND.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/iceland.png` |
| `LEVELS/Japan/JAPAN.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/Japan/JAPAN.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/japan.png` |
| `LEVELS/USA/USA.PIC` | écran entier | 0, 0, 320, 200 | `LEVELS/USA/USA.PIC/0_0_320_200.png` | `assets/loading_png/png/backgrounds/usa.png` |

## Polices des menus (initialize_menu_resources_and_state.cpp)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `Baltazar/data/red_lite.lft` | lettre « ! » | code 0x21 | `Baltazar/data/red_lite.lft/0021.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « ' » | code 0x27 | `Baltazar/data/red_lite.lft/0027.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « * » | code 0x2a | `Baltazar/data/red_lite.lft/002a.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « + » | code 0x2b | `Baltazar/data/red_lite.lft/002b.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « , » | code 0x2c | `Baltazar/data/red_lite.lft/002c.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « - » | code 0x2d | `Baltazar/data/red_lite.lft/002d.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « . » | code 0x2e | `Baltazar/data/red_lite.lft/002e.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « / » | code 0x2f | `Baltazar/data/red_lite.lft/002f.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/red_lite.lft/0030.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/red_lite.lft/0031.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/red_lite.lft/0032.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/red_lite.lft/0033.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/red_lite.lft/0034.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/red_lite.lft/0035.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/red_lite.lft/0036.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/red_lite.lft/0037.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/red_lite.lft/0038.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/red_lite.lft/0039.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « : » | code 0x3a | `Baltazar/data/red_lite.lft/003a.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « ; » | code 0x3b | `Baltazar/data/red_lite.lft/003b.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « = » | code 0x3d | `Baltazar/data/red_lite.lft/003d.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « ? » | code 0x3f | `Baltazar/data/red_lite.lft/003f.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « @ » | code 0x40 | `Baltazar/data/red_lite.lft/0040.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « A » | code 0x41 | `Baltazar/data/red_lite.lft/0041.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « B » | code 0x42 | `Baltazar/data/red_lite.lft/0042.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « C » | code 0x43 | `Baltazar/data/red_lite.lft/0043.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « D » | code 0x44 | `Baltazar/data/red_lite.lft/0044.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « E » | code 0x45 | `Baltazar/data/red_lite.lft/0045.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « F » | code 0x46 | `Baltazar/data/red_lite.lft/0046.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « G » | code 0x47 | `Baltazar/data/red_lite.lft/0047.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « H » | code 0x48 | `Baltazar/data/red_lite.lft/0048.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « I » | code 0x49 | `Baltazar/data/red_lite.lft/0049.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « J » | code 0x4a | `Baltazar/data/red_lite.lft/004a.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « K » | code 0x4b | `Baltazar/data/red_lite.lft/004b.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « L » | code 0x4c | `Baltazar/data/red_lite.lft/004c.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « M » | code 0x4d | `Baltazar/data/red_lite.lft/004d.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « N » | code 0x4e | `Baltazar/data/red_lite.lft/004e.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « O » | code 0x4f | `Baltazar/data/red_lite.lft/004f.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « P » | code 0x50 | `Baltazar/data/red_lite.lft/0050.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « Q » | code 0x51 | `Baltazar/data/red_lite.lft/0051.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « R » | code 0x52 | `Baltazar/data/red_lite.lft/0052.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « S » | code 0x53 | `Baltazar/data/red_lite.lft/0053.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « T » | code 0x54 | `Baltazar/data/red_lite.lft/0054.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « U » | code 0x55 | `Baltazar/data/red_lite.lft/0055.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « V » | code 0x56 | `Baltazar/data/red_lite.lft/0056.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « W » | code 0x57 | `Baltazar/data/red_lite.lft/0057.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « X » | code 0x58 | `Baltazar/data/red_lite.lft/0058.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « Y » | code 0x59 | `Baltazar/data/red_lite.lft/0059.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « Z » | code 0x5a | `Baltazar/data/red_lite.lft/005a.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « \ » | code 0x5c | `Baltazar/data/red_lite.lft/005c.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/red_lite.lft/005e.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « _ » | code 0x5f | `Baltazar/data/red_lite.lft/005f.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « ` » | code 0x60 | `Baltazar/data/red_lite.lft/0060.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « a » | code 0x61 | `Baltazar/data/red_lite.lft/0061.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « b » | code 0x62 | `Baltazar/data/red_lite.lft/0062.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « c » | code 0x63 | `Baltazar/data/red_lite.lft/0063.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « d » | code 0x64 | `Baltazar/data/red_lite.lft/0064.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « e » | code 0x65 | `Baltazar/data/red_lite.lft/0065.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « f » | code 0x66 | `Baltazar/data/red_lite.lft/0066.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « g » | code 0x67 | `Baltazar/data/red_lite.lft/0067.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « h » | code 0x68 | `Baltazar/data/red_lite.lft/0068.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « i » | code 0x69 | `Baltazar/data/red_lite.lft/0069.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « j » | code 0x6a | `Baltazar/data/red_lite.lft/006a.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « { » | code 0x7b | `Baltazar/data/red_lite.lft/007b.png` |  |
| `Baltazar/data/red_lite.lft` | lettre « } » | code 0x7d | `Baltazar/data/red_lite.lft/007d.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ! » | code 0x21 | `Baltazar/data/red_grey.lft/0021.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ' » | code 0x27 | `Baltazar/data/red_grey.lft/0027.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « * » | code 0x2a | `Baltazar/data/red_grey.lft/002a.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « + » | code 0x2b | `Baltazar/data/red_grey.lft/002b.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « , » | code 0x2c | `Baltazar/data/red_grey.lft/002c.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « - » | code 0x2d | `Baltazar/data/red_grey.lft/002d.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « . » | code 0x2e | `Baltazar/data/red_grey.lft/002e.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « / » | code 0x2f | `Baltazar/data/red_grey.lft/002f.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/red_grey.lft/0030.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/red_grey.lft/0031.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/red_grey.lft/0032.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/red_grey.lft/0033.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/red_grey.lft/0034.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/red_grey.lft/0035.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/red_grey.lft/0036.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/red_grey.lft/0037.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/red_grey.lft/0038.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/red_grey.lft/0039.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « : » | code 0x3a | `Baltazar/data/red_grey.lft/003a.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ; » | code 0x3b | `Baltazar/data/red_grey.lft/003b.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « = » | code 0x3d | `Baltazar/data/red_grey.lft/003d.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ? » | code 0x3f | `Baltazar/data/red_grey.lft/003f.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « @ » | code 0x40 | `Baltazar/data/red_grey.lft/0040.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « A » | code 0x41 | `Baltazar/data/red_grey.lft/0041.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « B » | code 0x42 | `Baltazar/data/red_grey.lft/0042.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « C » | code 0x43 | `Baltazar/data/red_grey.lft/0043.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « D » | code 0x44 | `Baltazar/data/red_grey.lft/0044.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « E » | code 0x45 | `Baltazar/data/red_grey.lft/0045.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « F » | code 0x46 | `Baltazar/data/red_grey.lft/0046.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « G » | code 0x47 | `Baltazar/data/red_grey.lft/0047.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « H » | code 0x48 | `Baltazar/data/red_grey.lft/0048.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « I » | code 0x49 | `Baltazar/data/red_grey.lft/0049.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « J » | code 0x4a | `Baltazar/data/red_grey.lft/004a.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « K » | code 0x4b | `Baltazar/data/red_grey.lft/004b.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « L » | code 0x4c | `Baltazar/data/red_grey.lft/004c.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « M » | code 0x4d | `Baltazar/data/red_grey.lft/004d.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « N » | code 0x4e | `Baltazar/data/red_grey.lft/004e.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « O » | code 0x4f | `Baltazar/data/red_grey.lft/004f.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « P » | code 0x50 | `Baltazar/data/red_grey.lft/0050.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « Q » | code 0x51 | `Baltazar/data/red_grey.lft/0051.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « R » | code 0x52 | `Baltazar/data/red_grey.lft/0052.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « S » | code 0x53 | `Baltazar/data/red_grey.lft/0053.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « T » | code 0x54 | `Baltazar/data/red_grey.lft/0054.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « U » | code 0x55 | `Baltazar/data/red_grey.lft/0055.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « V » | code 0x56 | `Baltazar/data/red_grey.lft/0056.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « W » | code 0x57 | `Baltazar/data/red_grey.lft/0057.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « X » | code 0x58 | `Baltazar/data/red_grey.lft/0058.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « Y » | code 0x59 | `Baltazar/data/red_grey.lft/0059.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « Z » | code 0x5a | `Baltazar/data/red_grey.lft/005a.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « \ » | code 0x5c | `Baltazar/data/red_grey.lft/005c.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/red_grey.lft/005e.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « _ » | code 0x5f | `Baltazar/data/red_grey.lft/005f.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « ` » | code 0x60 | `Baltazar/data/red_grey.lft/0060.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « a » | code 0x61 | `Baltazar/data/red_grey.lft/0061.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « b » | code 0x62 | `Baltazar/data/red_grey.lft/0062.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « c » | code 0x63 | `Baltazar/data/red_grey.lft/0063.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « d » | code 0x64 | `Baltazar/data/red_grey.lft/0064.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « e » | code 0x65 | `Baltazar/data/red_grey.lft/0065.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « f » | code 0x66 | `Baltazar/data/red_grey.lft/0066.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « g » | code 0x67 | `Baltazar/data/red_grey.lft/0067.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « h » | code 0x68 | `Baltazar/data/red_grey.lft/0068.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « i » | code 0x69 | `Baltazar/data/red_grey.lft/0069.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « j » | code 0x6a | `Baltazar/data/red_grey.lft/006a.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « { » | code 0x7b | `Baltazar/data/red_grey.lft/007b.png` |  |
| `Baltazar/data/red_grey.lft` | lettre « } » | code 0x7d | `Baltazar/data/red_grey.lft/007d.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ! » | code 0x21 | `Baltazar/data/red_dark.lft/0021.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ' » | code 0x27 | `Baltazar/data/red_dark.lft/0027.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « * » | code 0x2a | `Baltazar/data/red_dark.lft/002a.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « + » | code 0x2b | `Baltazar/data/red_dark.lft/002b.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « , » | code 0x2c | `Baltazar/data/red_dark.lft/002c.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « - » | code 0x2d | `Baltazar/data/red_dark.lft/002d.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « . » | code 0x2e | `Baltazar/data/red_dark.lft/002e.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « / » | code 0x2f | `Baltazar/data/red_dark.lft/002f.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/red_dark.lft/0030.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/red_dark.lft/0031.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/red_dark.lft/0032.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/red_dark.lft/0033.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/red_dark.lft/0034.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/red_dark.lft/0035.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/red_dark.lft/0036.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/red_dark.lft/0037.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/red_dark.lft/0038.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/red_dark.lft/0039.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « : » | code 0x3a | `Baltazar/data/red_dark.lft/003a.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ; » | code 0x3b | `Baltazar/data/red_dark.lft/003b.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « = » | code 0x3d | `Baltazar/data/red_dark.lft/003d.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ? » | code 0x3f | `Baltazar/data/red_dark.lft/003f.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « @ » | code 0x40 | `Baltazar/data/red_dark.lft/0040.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « A » | code 0x41 | `Baltazar/data/red_dark.lft/0041.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « B » | code 0x42 | `Baltazar/data/red_dark.lft/0042.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « C » | code 0x43 | `Baltazar/data/red_dark.lft/0043.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « D » | code 0x44 | `Baltazar/data/red_dark.lft/0044.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « E » | code 0x45 | `Baltazar/data/red_dark.lft/0045.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « F » | code 0x46 | `Baltazar/data/red_dark.lft/0046.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « G » | code 0x47 | `Baltazar/data/red_dark.lft/0047.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « H » | code 0x48 | `Baltazar/data/red_dark.lft/0048.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « I » | code 0x49 | `Baltazar/data/red_dark.lft/0049.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « J » | code 0x4a | `Baltazar/data/red_dark.lft/004a.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « K » | code 0x4b | `Baltazar/data/red_dark.lft/004b.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « L » | code 0x4c | `Baltazar/data/red_dark.lft/004c.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « M » | code 0x4d | `Baltazar/data/red_dark.lft/004d.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « N » | code 0x4e | `Baltazar/data/red_dark.lft/004e.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « O » | code 0x4f | `Baltazar/data/red_dark.lft/004f.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « P » | code 0x50 | `Baltazar/data/red_dark.lft/0050.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « Q » | code 0x51 | `Baltazar/data/red_dark.lft/0051.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « R » | code 0x52 | `Baltazar/data/red_dark.lft/0052.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « S » | code 0x53 | `Baltazar/data/red_dark.lft/0053.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « T » | code 0x54 | `Baltazar/data/red_dark.lft/0054.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « U » | code 0x55 | `Baltazar/data/red_dark.lft/0055.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « V » | code 0x56 | `Baltazar/data/red_dark.lft/0056.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « W » | code 0x57 | `Baltazar/data/red_dark.lft/0057.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « X » | code 0x58 | `Baltazar/data/red_dark.lft/0058.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « Y » | code 0x59 | `Baltazar/data/red_dark.lft/0059.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « Z » | code 0x5a | `Baltazar/data/red_dark.lft/005a.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « \ » | code 0x5c | `Baltazar/data/red_dark.lft/005c.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/red_dark.lft/005e.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « _ » | code 0x5f | `Baltazar/data/red_dark.lft/005f.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « ` » | code 0x60 | `Baltazar/data/red_dark.lft/0060.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « a » | code 0x61 | `Baltazar/data/red_dark.lft/0061.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « b » | code 0x62 | `Baltazar/data/red_dark.lft/0062.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « c » | code 0x63 | `Baltazar/data/red_dark.lft/0063.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « d » | code 0x64 | `Baltazar/data/red_dark.lft/0064.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « e » | code 0x65 | `Baltazar/data/red_dark.lft/0065.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « f » | code 0x66 | `Baltazar/data/red_dark.lft/0066.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « g » | code 0x67 | `Baltazar/data/red_dark.lft/0067.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « h » | code 0x68 | `Baltazar/data/red_dark.lft/0068.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « i » | code 0x69 | `Baltazar/data/red_dark.lft/0069.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « j » | code 0x6a | `Baltazar/data/red_dark.lft/006a.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « { » | code 0x7b | `Baltazar/data/red_dark.lft/007b.png` |  |
| `Baltazar/data/red_dark.lft` | lettre « } » | code 0x7d | `Baltazar/data/red_dark.lft/007d.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ! » | code 0x21 | `Baltazar/data/bluelite.lft/0021.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ' » | code 0x27 | `Baltazar/data/bluelite.lft/0027.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « * » | code 0x2a | `Baltazar/data/bluelite.lft/002a.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « + » | code 0x2b | `Baltazar/data/bluelite.lft/002b.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « , » | code 0x2c | `Baltazar/data/bluelite.lft/002c.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « - » | code 0x2d | `Baltazar/data/bluelite.lft/002d.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « . » | code 0x2e | `Baltazar/data/bluelite.lft/002e.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « / » | code 0x2f | `Baltazar/data/bluelite.lft/002f.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/bluelite.lft/0030.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/bluelite.lft/0031.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/bluelite.lft/0032.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/bluelite.lft/0033.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/bluelite.lft/0034.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/bluelite.lft/0035.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/bluelite.lft/0036.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/bluelite.lft/0037.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/bluelite.lft/0038.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/bluelite.lft/0039.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « : » | code 0x3a | `Baltazar/data/bluelite.lft/003a.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ; » | code 0x3b | `Baltazar/data/bluelite.lft/003b.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « = » | code 0x3d | `Baltazar/data/bluelite.lft/003d.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ? » | code 0x3f | `Baltazar/data/bluelite.lft/003f.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « @ » | code 0x40 | `Baltazar/data/bluelite.lft/0040.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « A » | code 0x41 | `Baltazar/data/bluelite.lft/0041.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « B » | code 0x42 | `Baltazar/data/bluelite.lft/0042.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « C » | code 0x43 | `Baltazar/data/bluelite.lft/0043.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « D » | code 0x44 | `Baltazar/data/bluelite.lft/0044.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « E » | code 0x45 | `Baltazar/data/bluelite.lft/0045.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « F » | code 0x46 | `Baltazar/data/bluelite.lft/0046.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « G » | code 0x47 | `Baltazar/data/bluelite.lft/0047.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « H » | code 0x48 | `Baltazar/data/bluelite.lft/0048.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « I » | code 0x49 | `Baltazar/data/bluelite.lft/0049.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « J » | code 0x4a | `Baltazar/data/bluelite.lft/004a.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « K » | code 0x4b | `Baltazar/data/bluelite.lft/004b.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « L » | code 0x4c | `Baltazar/data/bluelite.lft/004c.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « M » | code 0x4d | `Baltazar/data/bluelite.lft/004d.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « N » | code 0x4e | `Baltazar/data/bluelite.lft/004e.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « O » | code 0x4f | `Baltazar/data/bluelite.lft/004f.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « P » | code 0x50 | `Baltazar/data/bluelite.lft/0050.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « Q » | code 0x51 | `Baltazar/data/bluelite.lft/0051.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « R » | code 0x52 | `Baltazar/data/bluelite.lft/0052.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « S » | code 0x53 | `Baltazar/data/bluelite.lft/0053.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « T » | code 0x54 | `Baltazar/data/bluelite.lft/0054.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « U » | code 0x55 | `Baltazar/data/bluelite.lft/0055.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « V » | code 0x56 | `Baltazar/data/bluelite.lft/0056.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « W » | code 0x57 | `Baltazar/data/bluelite.lft/0057.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « X » | code 0x58 | `Baltazar/data/bluelite.lft/0058.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « Y » | code 0x59 | `Baltazar/data/bluelite.lft/0059.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « Z » | code 0x5a | `Baltazar/data/bluelite.lft/005a.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « \ » | code 0x5c | `Baltazar/data/bluelite.lft/005c.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/bluelite.lft/005e.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « _ » | code 0x5f | `Baltazar/data/bluelite.lft/005f.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « ` » | code 0x60 | `Baltazar/data/bluelite.lft/0060.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « a » | code 0x61 | `Baltazar/data/bluelite.lft/0061.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « b » | code 0x62 | `Baltazar/data/bluelite.lft/0062.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « c » | code 0x63 | `Baltazar/data/bluelite.lft/0063.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « d » | code 0x64 | `Baltazar/data/bluelite.lft/0064.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « e » | code 0x65 | `Baltazar/data/bluelite.lft/0065.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « f » | code 0x66 | `Baltazar/data/bluelite.lft/0066.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « g » | code 0x67 | `Baltazar/data/bluelite.lft/0067.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « h » | code 0x68 | `Baltazar/data/bluelite.lft/0068.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « i » | code 0x69 | `Baltazar/data/bluelite.lft/0069.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « j » | code 0x6a | `Baltazar/data/bluelite.lft/006a.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « { » | code 0x7b | `Baltazar/data/bluelite.lft/007b.png` |  |
| `Baltazar/data/bluelite.lft` | lettre « } » | code 0x7d | `Baltazar/data/bluelite.lft/007d.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ! » | code 0x21 | `Baltazar/data/bluegrey.lft/0021.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ' » | code 0x27 | `Baltazar/data/bluegrey.lft/0027.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « * » | code 0x2a | `Baltazar/data/bluegrey.lft/002a.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « + » | code 0x2b | `Baltazar/data/bluegrey.lft/002b.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « , » | code 0x2c | `Baltazar/data/bluegrey.lft/002c.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « - » | code 0x2d | `Baltazar/data/bluegrey.lft/002d.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « . » | code 0x2e | `Baltazar/data/bluegrey.lft/002e.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « / » | code 0x2f | `Baltazar/data/bluegrey.lft/002f.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/bluegrey.lft/0030.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/bluegrey.lft/0031.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/bluegrey.lft/0032.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/bluegrey.lft/0033.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/bluegrey.lft/0034.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/bluegrey.lft/0035.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/bluegrey.lft/0036.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/bluegrey.lft/0037.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/bluegrey.lft/0038.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/bluegrey.lft/0039.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « : » | code 0x3a | `Baltazar/data/bluegrey.lft/003a.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ; » | code 0x3b | `Baltazar/data/bluegrey.lft/003b.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « = » | code 0x3d | `Baltazar/data/bluegrey.lft/003d.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ? » | code 0x3f | `Baltazar/data/bluegrey.lft/003f.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « @ » | code 0x40 | `Baltazar/data/bluegrey.lft/0040.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « A » | code 0x41 | `Baltazar/data/bluegrey.lft/0041.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « B » | code 0x42 | `Baltazar/data/bluegrey.lft/0042.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « C » | code 0x43 | `Baltazar/data/bluegrey.lft/0043.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « D » | code 0x44 | `Baltazar/data/bluegrey.lft/0044.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « E » | code 0x45 | `Baltazar/data/bluegrey.lft/0045.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « F » | code 0x46 | `Baltazar/data/bluegrey.lft/0046.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « G » | code 0x47 | `Baltazar/data/bluegrey.lft/0047.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « H » | code 0x48 | `Baltazar/data/bluegrey.lft/0048.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « I » | code 0x49 | `Baltazar/data/bluegrey.lft/0049.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « J » | code 0x4a | `Baltazar/data/bluegrey.lft/004a.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « K » | code 0x4b | `Baltazar/data/bluegrey.lft/004b.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « L » | code 0x4c | `Baltazar/data/bluegrey.lft/004c.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « M » | code 0x4d | `Baltazar/data/bluegrey.lft/004d.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « N » | code 0x4e | `Baltazar/data/bluegrey.lft/004e.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « O » | code 0x4f | `Baltazar/data/bluegrey.lft/004f.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « P » | code 0x50 | `Baltazar/data/bluegrey.lft/0050.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « Q » | code 0x51 | `Baltazar/data/bluegrey.lft/0051.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « R » | code 0x52 | `Baltazar/data/bluegrey.lft/0052.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « S » | code 0x53 | `Baltazar/data/bluegrey.lft/0053.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « T » | code 0x54 | `Baltazar/data/bluegrey.lft/0054.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « U » | code 0x55 | `Baltazar/data/bluegrey.lft/0055.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « V » | code 0x56 | `Baltazar/data/bluegrey.lft/0056.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « W » | code 0x57 | `Baltazar/data/bluegrey.lft/0057.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « X » | code 0x58 | `Baltazar/data/bluegrey.lft/0058.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « Y » | code 0x59 | `Baltazar/data/bluegrey.lft/0059.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « Z » | code 0x5a | `Baltazar/data/bluegrey.lft/005a.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « \ » | code 0x5c | `Baltazar/data/bluegrey.lft/005c.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/bluegrey.lft/005e.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « _ » | code 0x5f | `Baltazar/data/bluegrey.lft/005f.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « ` » | code 0x60 | `Baltazar/data/bluegrey.lft/0060.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « a » | code 0x61 | `Baltazar/data/bluegrey.lft/0061.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « b » | code 0x62 | `Baltazar/data/bluegrey.lft/0062.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « c » | code 0x63 | `Baltazar/data/bluegrey.lft/0063.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « d » | code 0x64 | `Baltazar/data/bluegrey.lft/0064.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « e » | code 0x65 | `Baltazar/data/bluegrey.lft/0065.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « f » | code 0x66 | `Baltazar/data/bluegrey.lft/0066.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « g » | code 0x67 | `Baltazar/data/bluegrey.lft/0067.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « h » | code 0x68 | `Baltazar/data/bluegrey.lft/0068.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « i » | code 0x69 | `Baltazar/data/bluegrey.lft/0069.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « j » | code 0x6a | `Baltazar/data/bluegrey.lft/006a.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « { » | code 0x7b | `Baltazar/data/bluegrey.lft/007b.png` |  |
| `Baltazar/data/bluegrey.lft` | lettre « } » | code 0x7d | `Baltazar/data/bluegrey.lft/007d.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ! » | code 0x21 | `Baltazar/data/bluedark.lft/0021.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ' » | code 0x27 | `Baltazar/data/bluedark.lft/0027.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « * » | code 0x2a | `Baltazar/data/bluedark.lft/002a.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « + » | code 0x2b | `Baltazar/data/bluedark.lft/002b.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « , » | code 0x2c | `Baltazar/data/bluedark.lft/002c.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « - » | code 0x2d | `Baltazar/data/bluedark.lft/002d.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « . » | code 0x2e | `Baltazar/data/bluedark.lft/002e.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « / » | code 0x2f | `Baltazar/data/bluedark.lft/002f.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 0 » | code 0x30 | `Baltazar/data/bluedark.lft/0030.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 1 » | code 0x31 | `Baltazar/data/bluedark.lft/0031.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 2 » | code 0x32 | `Baltazar/data/bluedark.lft/0032.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 3 » | code 0x33 | `Baltazar/data/bluedark.lft/0033.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 4 » | code 0x34 | `Baltazar/data/bluedark.lft/0034.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 5 » | code 0x35 | `Baltazar/data/bluedark.lft/0035.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 6 » | code 0x36 | `Baltazar/data/bluedark.lft/0036.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 7 » | code 0x37 | `Baltazar/data/bluedark.lft/0037.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 8 » | code 0x38 | `Baltazar/data/bluedark.lft/0038.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « 9 » | code 0x39 | `Baltazar/data/bluedark.lft/0039.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « : » | code 0x3a | `Baltazar/data/bluedark.lft/003a.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ; » | code 0x3b | `Baltazar/data/bluedark.lft/003b.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « = » | code 0x3d | `Baltazar/data/bluedark.lft/003d.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ? » | code 0x3f | `Baltazar/data/bluedark.lft/003f.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « @ » | code 0x40 | `Baltazar/data/bluedark.lft/0040.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « A » | code 0x41 | `Baltazar/data/bluedark.lft/0041.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « B » | code 0x42 | `Baltazar/data/bluedark.lft/0042.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « C » | code 0x43 | `Baltazar/data/bluedark.lft/0043.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « D » | code 0x44 | `Baltazar/data/bluedark.lft/0044.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « E » | code 0x45 | `Baltazar/data/bluedark.lft/0045.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « F » | code 0x46 | `Baltazar/data/bluedark.lft/0046.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « G » | code 0x47 | `Baltazar/data/bluedark.lft/0047.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « H » | code 0x48 | `Baltazar/data/bluedark.lft/0048.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « I » | code 0x49 | `Baltazar/data/bluedark.lft/0049.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « J » | code 0x4a | `Baltazar/data/bluedark.lft/004a.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « K » | code 0x4b | `Baltazar/data/bluedark.lft/004b.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « L » | code 0x4c | `Baltazar/data/bluedark.lft/004c.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « M » | code 0x4d | `Baltazar/data/bluedark.lft/004d.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « N » | code 0x4e | `Baltazar/data/bluedark.lft/004e.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « O » | code 0x4f | `Baltazar/data/bluedark.lft/004f.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « P » | code 0x50 | `Baltazar/data/bluedark.lft/0050.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « Q » | code 0x51 | `Baltazar/data/bluedark.lft/0051.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « R » | code 0x52 | `Baltazar/data/bluedark.lft/0052.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « S » | code 0x53 | `Baltazar/data/bluedark.lft/0053.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « T » | code 0x54 | `Baltazar/data/bluedark.lft/0054.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « U » | code 0x55 | `Baltazar/data/bluedark.lft/0055.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « V » | code 0x56 | `Baltazar/data/bluedark.lft/0056.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « W » | code 0x57 | `Baltazar/data/bluedark.lft/0057.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « X » | code 0x58 | `Baltazar/data/bluedark.lft/0058.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « Y » | code 0x59 | `Baltazar/data/bluedark.lft/0059.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « Z » | code 0x5a | `Baltazar/data/bluedark.lft/005a.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « \ » | code 0x5c | `Baltazar/data/bluedark.lft/005c.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ^ » | code 0x5e | `Baltazar/data/bluedark.lft/005e.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « _ » | code 0x5f | `Baltazar/data/bluedark.lft/005f.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « ` » | code 0x60 | `Baltazar/data/bluedark.lft/0060.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « a » | code 0x61 | `Baltazar/data/bluedark.lft/0061.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « b » | code 0x62 | `Baltazar/data/bluedark.lft/0062.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « c » | code 0x63 | `Baltazar/data/bluedark.lft/0063.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « d » | code 0x64 | `Baltazar/data/bluedark.lft/0064.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « e » | code 0x65 | `Baltazar/data/bluedark.lft/0065.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « f » | code 0x66 | `Baltazar/data/bluedark.lft/0066.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « g » | code 0x67 | `Baltazar/data/bluedark.lft/0067.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « h » | code 0x68 | `Baltazar/data/bluedark.lft/0068.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « i » | code 0x69 | `Baltazar/data/bluedark.lft/0069.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « j » | code 0x6a | `Baltazar/data/bluedark.lft/006a.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « { » | code 0x7b | `Baltazar/data/bluedark.lft/007b.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « | » | code 0x7c | `Baltazar/data/bluedark.lft/007c.png` |  |
| `Baltazar/data/bluedark.lft` | lettre « } » | code 0x7d | `Baltazar/data/bluedark.lft/007d.png` |  |

## Polices de la course (session_asset_loading.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `fonts/POS.LFT` | lettre « / » | code 0x2f | `fonts/POS.LFT/002f.png` |  |
| `fonts/POS.LFT` | lettre « 1 » | code 0x31 | `fonts/POS.LFT/0031.png` |  |
| `fonts/POS.LFT` | lettre « 2 » | code 0x32 | `fonts/POS.LFT/0032.png` |  |
| `fonts/POS.LFT` | lettre « 3 » | code 0x33 | `fonts/POS.LFT/0033.png` |  |
| `fonts/POS.LFT` | lettre « 4 » | code 0x34 | `fonts/POS.LFT/0034.png` |  |
| `fonts/POS.LFT` | lettre « 5 » | code 0x35 | `fonts/POS.LFT/0035.png` |  |
| `fonts/POS.LFT` | lettre « 6 » | code 0x36 | `fonts/POS.LFT/0036.png` |  |
| `fonts/POS_H.LFT` | lettre « / » | code 0x2f | `fonts/POS_H.LFT/002f.png` |  |
| `fonts/POS_H.LFT` | lettre « 1 » | code 0x31 | `fonts/POS_H.LFT/0031.png` |  |
| `fonts/POS_H.LFT` | lettre « 2 » | code 0x32 | `fonts/POS_H.LFT/0032.png` |  |
| `fonts/POS_H.LFT` | lettre « 3 » | code 0x33 | `fonts/POS_H.LFT/0033.png` |  |
| `fonts/POS_H.LFT` | lettre « 4 » | code 0x34 | `fonts/POS_H.LFT/0034.png` |  |
| `fonts/POS_H.LFT` | lettre « 5 » | code 0x35 | `fonts/POS_H.LFT/0035.png` |  |
| `fonts/POS_H.LFT` | lettre « 6 » | code 0x36 | `fonts/POS_H.LFT/0036.png` |  |
| `fonts/POS_S.LFT` | lettre « / » | code 0x2f | `fonts/POS_S.LFT/002f.png` |  |
| `fonts/POS_S.LFT` | lettre « 1 » | code 0x31 | `fonts/POS_S.LFT/0031.png` |  |
| `fonts/POS_S.LFT` | lettre « 2 » | code 0x32 | `fonts/POS_S.LFT/0032.png` |  |
| `fonts/POS_S.LFT` | lettre « 3 » | code 0x33 | `fonts/POS_S.LFT/0033.png` |  |
| `fonts/POS_S.LFT` | lettre « 4 » | code 0x34 | `fonts/POS_S.LFT/0034.png` |  |
| `fonts/POS_S.LFT` | lettre « 5 » | code 0x35 | `fonts/POS_S.LFT/0035.png` |  |
| `fonts/POS_S.LFT` | lettre « 6 » | code 0x36 | `fonts/POS_S.LFT/0036.png` |  |
| `fonts/SPEED.LFT` | lettre « 0 » | code 0x30 | `fonts/SPEED.LFT/0030.png` |  |
| `fonts/SPEED.LFT` | lettre « 1 » | code 0x31 | `fonts/SPEED.LFT/0031.png` |  |
| `fonts/SPEED.LFT` | lettre « 2 » | code 0x32 | `fonts/SPEED.LFT/0032.png` |  |
| `fonts/SPEED.LFT` | lettre « 3 » | code 0x33 | `fonts/SPEED.LFT/0033.png` |  |
| `fonts/SPEED.LFT` | lettre « 4 » | code 0x34 | `fonts/SPEED.LFT/0034.png` |  |
| `fonts/SPEED.LFT` | lettre « 5 » | code 0x35 | `fonts/SPEED.LFT/0035.png` |  |
| `fonts/SPEED.LFT` | lettre « 6 » | code 0x36 | `fonts/SPEED.LFT/0036.png` |  |
| `fonts/SPEED.LFT` | lettre « 7 » | code 0x37 | `fonts/SPEED.LFT/0037.png` |  |
| `fonts/SPEED.LFT` | lettre « 8 » | code 0x38 | `fonts/SPEED.LFT/0038.png` |  |
| `fonts/SPEED.LFT` | lettre « 9 » | code 0x39 | `fonts/SPEED.LFT/0039.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 0 » | code 0x30 | `fonts/SPEED_H.LFT/0030.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 1 » | code 0x31 | `fonts/SPEED_H.LFT/0031.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 2 » | code 0x32 | `fonts/SPEED_H.LFT/0032.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 3 » | code 0x33 | `fonts/SPEED_H.LFT/0033.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 4 » | code 0x34 | `fonts/SPEED_H.LFT/0034.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 5 » | code 0x35 | `fonts/SPEED_H.LFT/0035.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 6 » | code 0x36 | `fonts/SPEED_H.LFT/0036.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 7 » | code 0x37 | `fonts/SPEED_H.LFT/0037.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 8 » | code 0x38 | `fonts/SPEED_H.LFT/0038.png` |  |
| `fonts/SPEED_H.LFT` | lettre « 9 » | code 0x39 | `fonts/SPEED_H.LFT/0039.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 0 » | code 0x30 | `fonts/SPEED_S.LFT/0030.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 1 » | code 0x31 | `fonts/SPEED_S.LFT/0031.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 2 » | code 0x32 | `fonts/SPEED_S.LFT/0032.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 3 » | code 0x33 | `fonts/SPEED_S.LFT/0033.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 4 » | code 0x34 | `fonts/SPEED_S.LFT/0034.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 5 » | code 0x35 | `fonts/SPEED_S.LFT/0035.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 6 » | code 0x36 | `fonts/SPEED_S.LFT/0036.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 7 » | code 0x37 | `fonts/SPEED_S.LFT/0037.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 8 » | code 0x38 | `fonts/SPEED_S.LFT/0038.png` |  |
| `fonts/SPEED_S.LFT` | lettre « 9 » | code 0x39 | `fonts/SPEED_S.LFT/0039.png` |  |
| `fonts/YELLOW.LFT` | lettre « - » | code 0x2d | `fonts/YELLOW.LFT/002d.png` |  |
| `fonts/YELLOW.LFT` | lettre « . » | code 0x2e | `fonts/YELLOW.LFT/002e.png` |  |
| `fonts/YELLOW.LFT` | lettre « 0 » | code 0x30 | `fonts/YELLOW.LFT/0030.png` |  |
| `fonts/YELLOW.LFT` | lettre « 1 » | code 0x31 | `fonts/YELLOW.LFT/0031.png` |  |
| `fonts/YELLOW.LFT` | lettre « 2 » | code 0x32 | `fonts/YELLOW.LFT/0032.png` |  |
| `fonts/YELLOW.LFT` | lettre « 3 » | code 0x33 | `fonts/YELLOW.LFT/0033.png` |  |
| `fonts/YELLOW.LFT` | lettre « 4 » | code 0x34 | `fonts/YELLOW.LFT/0034.png` |  |
| `fonts/YELLOW.LFT` | lettre « 5 » | code 0x35 | `fonts/YELLOW.LFT/0035.png` |  |
| `fonts/YELLOW.LFT` | lettre « 6 » | code 0x36 | `fonts/YELLOW.LFT/0036.png` |  |
| `fonts/YELLOW.LFT` | lettre « 7 » | code 0x37 | `fonts/YELLOW.LFT/0037.png` |  |
| `fonts/YELLOW.LFT` | lettre « 8 » | code 0x38 | `fonts/YELLOW.LFT/0038.png` |  |
| `fonts/YELLOW.LFT` | lettre « 9 » | code 0x39 | `fonts/YELLOW.LFT/0039.png` |  |
| `fonts/YELLOW.LFT` | lettre « : » | code 0x3a | `fonts/YELLOW.LFT/003a.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « - » | code 0x2d | `fonts/YELLOW_H.LFT/002d.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « . » | code 0x2e | `fonts/YELLOW_H.LFT/002e.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 0 » | code 0x30 | `fonts/YELLOW_H.LFT/0030.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 1 » | code 0x31 | `fonts/YELLOW_H.LFT/0031.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 2 » | code 0x32 | `fonts/YELLOW_H.LFT/0032.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 3 » | code 0x33 | `fonts/YELLOW_H.LFT/0033.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 4 » | code 0x34 | `fonts/YELLOW_H.LFT/0034.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 5 » | code 0x35 | `fonts/YELLOW_H.LFT/0035.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 6 » | code 0x36 | `fonts/YELLOW_H.LFT/0036.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 7 » | code 0x37 | `fonts/YELLOW_H.LFT/0037.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 8 » | code 0x38 | `fonts/YELLOW_H.LFT/0038.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « 9 » | code 0x39 | `fonts/YELLOW_H.LFT/0039.png` |  |
| `fonts/YELLOW_H.LFT` | lettre « : » | code 0x3a | `fonts/YELLOW_H.LFT/003a.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « - » | code 0x2d | `fonts/YELLOW_S.LFT/002d.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « . » | code 0x2e | `fonts/YELLOW_S.LFT/002e.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 0 » | code 0x30 | `fonts/YELLOW_S.LFT/0030.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 1 » | code 0x31 | `fonts/YELLOW_S.LFT/0031.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 2 » | code 0x32 | `fonts/YELLOW_S.LFT/0032.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 3 » | code 0x33 | `fonts/YELLOW_S.LFT/0033.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 4 » | code 0x34 | `fonts/YELLOW_S.LFT/0034.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 5 » | code 0x35 | `fonts/YELLOW_S.LFT/0035.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 6 » | code 0x36 | `fonts/YELLOW_S.LFT/0036.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 7 » | code 0x37 | `fonts/YELLOW_S.LFT/0037.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 8 » | code 0x38 | `fonts/YELLOW_S.LFT/0038.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « 9 » | code 0x39 | `fonts/YELLOW_S.LFT/0039.png` |  |
| `fonts/YELLOW_S.LFT` | lettre « : » | code 0x3a | `fonts/YELLOW_S.LFT/003a.png` |  |

## Polices du système (game_lifecycle_graphics.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `fonts/mini.LFT` | lettre « ! » | code 0x21 | `fonts/mini.LFT/0021.png` |  |
| `fonts/mini.LFT` | lettre « % » | code 0x25 | `fonts/mini.LFT/0025.png` |  |
| `fonts/mini.LFT` | lettre « & » | code 0x26 | `fonts/mini.LFT/0026.png` |  |
| `fonts/mini.LFT` | lettre « ' » | code 0x27 | `fonts/mini.LFT/0027.png` |  |
| `fonts/mini.LFT` | lettre « ( » | code 0x28 | `fonts/mini.LFT/0028.png` |  |
| `fonts/mini.LFT` | lettre « ) » | code 0x29 | `fonts/mini.LFT/0029.png` |  |
| `fonts/mini.LFT` | lettre « * » | code 0x2a | `fonts/mini.LFT/002a.png` |  |
| `fonts/mini.LFT` | lettre « + » | code 0x2b | `fonts/mini.LFT/002b.png` |  |
| `fonts/mini.LFT` | lettre « , » | code 0x2c | `fonts/mini.LFT/002c.png` |  |
| `fonts/mini.LFT` | lettre « - » | code 0x2d | `fonts/mini.LFT/002d.png` |  |
| `fonts/mini.LFT` | lettre « . » | code 0x2e | `fonts/mini.LFT/002e.png` |  |
| `fonts/mini.LFT` | lettre « / » | code 0x2f | `fonts/mini.LFT/002f.png` |  |
| `fonts/mini.LFT` | lettre « 0 » | code 0x30 | `fonts/mini.LFT/0030.png` |  |
| `fonts/mini.LFT` | lettre « 1 » | code 0x31 | `fonts/mini.LFT/0031.png` |  |
| `fonts/mini.LFT` | lettre « 2 » | code 0x32 | `fonts/mini.LFT/0032.png` |  |
| `fonts/mini.LFT` | lettre « 3 » | code 0x33 | `fonts/mini.LFT/0033.png` |  |
| `fonts/mini.LFT` | lettre « 4 » | code 0x34 | `fonts/mini.LFT/0034.png` |  |
| `fonts/mini.LFT` | lettre « 5 » | code 0x35 | `fonts/mini.LFT/0035.png` |  |
| `fonts/mini.LFT` | lettre « 6 » | code 0x36 | `fonts/mini.LFT/0036.png` |  |
| `fonts/mini.LFT` | lettre « 7 » | code 0x37 | `fonts/mini.LFT/0037.png` |  |
| `fonts/mini.LFT` | lettre « 8 » | code 0x38 | `fonts/mini.LFT/0038.png` |  |
| `fonts/mini.LFT` | lettre « 9 » | code 0x39 | `fonts/mini.LFT/0039.png` |  |
| `fonts/mini.LFT` | lettre « : » | code 0x3a | `fonts/mini.LFT/003a.png` |  |
| `fonts/mini.LFT` | lettre « ; » | code 0x3b | `fonts/mini.LFT/003b.png` |  |
| `fonts/mini.LFT` | lettre « = » | code 0x3d | `fonts/mini.LFT/003d.png` |  |
| `fonts/mini.LFT` | lettre « ? » | code 0x3f | `fonts/mini.LFT/003f.png` |  |
| `fonts/mini.LFT` | lettre « @ » | code 0x40 | `fonts/mini.LFT/0040.png` |  |
| `fonts/mini.LFT` | lettre « A » | code 0x41 | `fonts/mini.LFT/0041.png` |  |
| `fonts/mini.LFT` | lettre « B » | code 0x42 | `fonts/mini.LFT/0042.png` |  |
| `fonts/mini.LFT` | lettre « C » | code 0x43 | `fonts/mini.LFT/0043.png` |  |
| `fonts/mini.LFT` | lettre « D » | code 0x44 | `fonts/mini.LFT/0044.png` |  |
| `fonts/mini.LFT` | lettre « E » | code 0x45 | `fonts/mini.LFT/0045.png` |  |
| `fonts/mini.LFT` | lettre « F » | code 0x46 | `fonts/mini.LFT/0046.png` |  |
| `fonts/mini.LFT` | lettre « G » | code 0x47 | `fonts/mini.LFT/0047.png` |  |
| `fonts/mini.LFT` | lettre « H » | code 0x48 | `fonts/mini.LFT/0048.png` |  |
| `fonts/mini.LFT` | lettre « I » | code 0x49 | `fonts/mini.LFT/0049.png` |  |
| `fonts/mini.LFT` | lettre « J » | code 0x4a | `fonts/mini.LFT/004a.png` |  |
| `fonts/mini.LFT` | lettre « K » | code 0x4b | `fonts/mini.LFT/004b.png` |  |
| `fonts/mini.LFT` | lettre « L » | code 0x4c | `fonts/mini.LFT/004c.png` |  |
| `fonts/mini.LFT` | lettre « M » | code 0x4d | `fonts/mini.LFT/004d.png` |  |
| `fonts/mini.LFT` | lettre « N » | code 0x4e | `fonts/mini.LFT/004e.png` |  |
| `fonts/mini.LFT` | lettre « O » | code 0x4f | `fonts/mini.LFT/004f.png` |  |
| `fonts/mini.LFT` | lettre « P » | code 0x50 | `fonts/mini.LFT/0050.png` |  |
| `fonts/mini.LFT` | lettre « Q » | code 0x51 | `fonts/mini.LFT/0051.png` |  |
| `fonts/mini.LFT` | lettre « R » | code 0x52 | `fonts/mini.LFT/0052.png` |  |
| `fonts/mini.LFT` | lettre « S » | code 0x53 | `fonts/mini.LFT/0053.png` |  |
| `fonts/mini.LFT` | lettre « T » | code 0x54 | `fonts/mini.LFT/0054.png` |  |
| `fonts/mini.LFT` | lettre « U » | code 0x55 | `fonts/mini.LFT/0055.png` |  |
| `fonts/mini.LFT` | lettre « V » | code 0x56 | `fonts/mini.LFT/0056.png` |  |
| `fonts/mini.LFT` | lettre « W » | code 0x57 | `fonts/mini.LFT/0057.png` |  |
| `fonts/mini.LFT` | lettre « X » | code 0x58 | `fonts/mini.LFT/0058.png` |  |
| `fonts/mini.LFT` | lettre « Y » | code 0x59 | `fonts/mini.LFT/0059.png` |  |
| `fonts/mini.LFT` | lettre « Z » | code 0x5a | `fonts/mini.LFT/005a.png` |  |
| `fonts/mini.LFT` | lettre « \ » | code 0x5c | `fonts/mini.LFT/005c.png` |  |
| `fonts/mini.LFT` | lettre « _ » | code 0x5f | `fonts/mini.LFT/005f.png` |  |
| `fonts/mini.LFT` | lettre « a » | code 0x61 | `fonts/mini.LFT/0061.png` |  |
| `fonts/mini.LFT` | lettre « b » | code 0x62 | `fonts/mini.LFT/0062.png` |  |
| `fonts/mini.LFT` | lettre « c » | code 0x63 | `fonts/mini.LFT/0063.png` |  |
| `fonts/mini.LFT` | lettre « d » | code 0x64 | `fonts/mini.LFT/0064.png` |  |
| `fonts/mini.LFT` | lettre « e » | code 0x65 | `fonts/mini.LFT/0065.png` |  |
| `fonts/mini.LFT` | lettre « f » | code 0x66 | `fonts/mini.LFT/0066.png` |  |
| `fonts/mini.LFT` | lettre « g » | code 0x67 | `fonts/mini.LFT/0067.png` |  |
| `fonts/mini.LFT` | lettre « h » | code 0x68 | `fonts/mini.LFT/0068.png` |  |
| `fonts/mini.LFT` | lettre « i » | code 0x69 | `fonts/mini.LFT/0069.png` |  |
| `fonts/small.LFT` | lettre « ! » | code 0x21 | `fonts/small.LFT/0021.png` |  |
| `fonts/small.LFT` | lettre « % » | code 0x25 | `fonts/small.LFT/0025.png` |  |
| `fonts/small.LFT` | lettre « & » | code 0x26 | `fonts/small.LFT/0026.png` |  |
| `fonts/small.LFT` | lettre « ' » | code 0x27 | `fonts/small.LFT/0027.png` |  |
| `fonts/small.LFT` | lettre « ( » | code 0x28 | `fonts/small.LFT/0028.png` |  |
| `fonts/small.LFT` | lettre « ) » | code 0x29 | `fonts/small.LFT/0029.png` |  |
| `fonts/small.LFT` | lettre « * » | code 0x2a | `fonts/small.LFT/002a.png` |  |
| `fonts/small.LFT` | lettre « + » | code 0x2b | `fonts/small.LFT/002b.png` |  |
| `fonts/small.LFT` | lettre « , » | code 0x2c | `fonts/small.LFT/002c.png` |  |
| `fonts/small.LFT` | lettre « - » | code 0x2d | `fonts/small.LFT/002d.png` |  |
| `fonts/small.LFT` | lettre « . » | code 0x2e | `fonts/small.LFT/002e.png` |  |
| `fonts/small.LFT` | lettre « / » | code 0x2f | `fonts/small.LFT/002f.png` |  |
| `fonts/small.LFT` | lettre « 0 » | code 0x30 | `fonts/small.LFT/0030.png` |  |
| `fonts/small.LFT` | lettre « 1 » | code 0x31 | `fonts/small.LFT/0031.png` |  |
| `fonts/small.LFT` | lettre « 2 » | code 0x32 | `fonts/small.LFT/0032.png` |  |
| `fonts/small.LFT` | lettre « 3 » | code 0x33 | `fonts/small.LFT/0033.png` |  |
| `fonts/small.LFT` | lettre « 4 » | code 0x34 | `fonts/small.LFT/0034.png` |  |
| `fonts/small.LFT` | lettre « 5 » | code 0x35 | `fonts/small.LFT/0035.png` |  |
| `fonts/small.LFT` | lettre « 6 » | code 0x36 | `fonts/small.LFT/0036.png` |  |
| `fonts/small.LFT` | lettre « 7 » | code 0x37 | `fonts/small.LFT/0037.png` |  |
| `fonts/small.LFT` | lettre « 8 » | code 0x38 | `fonts/small.LFT/0038.png` |  |
| `fonts/small.LFT` | lettre « 9 » | code 0x39 | `fonts/small.LFT/0039.png` |  |
| `fonts/small.LFT` | lettre « : » | code 0x3a | `fonts/small.LFT/003a.png` |  |
| `fonts/small.LFT` | lettre « ; » | code 0x3b | `fonts/small.LFT/003b.png` |  |
| `fonts/small.LFT` | lettre « = » | code 0x3d | `fonts/small.LFT/003d.png` |  |
| `fonts/small.LFT` | lettre « ? » | code 0x3f | `fonts/small.LFT/003f.png` |  |
| `fonts/small.LFT` | lettre « @ » | code 0x40 | `fonts/small.LFT/0040.png` |  |
| `fonts/small.LFT` | lettre « A » | code 0x41 | `fonts/small.LFT/0041.png` |  |
| `fonts/small.LFT` | lettre « B » | code 0x42 | `fonts/small.LFT/0042.png` |  |
| `fonts/small.LFT` | lettre « C » | code 0x43 | `fonts/small.LFT/0043.png` |  |
| `fonts/small.LFT` | lettre « D » | code 0x44 | `fonts/small.LFT/0044.png` |  |
| `fonts/small.LFT` | lettre « E » | code 0x45 | `fonts/small.LFT/0045.png` |  |
| `fonts/small.LFT` | lettre « F » | code 0x46 | `fonts/small.LFT/0046.png` |  |
| `fonts/small.LFT` | lettre « G » | code 0x47 | `fonts/small.LFT/0047.png` |  |
| `fonts/small.LFT` | lettre « H » | code 0x48 | `fonts/small.LFT/0048.png` |  |
| `fonts/small.LFT` | lettre « I » | code 0x49 | `fonts/small.LFT/0049.png` |  |
| `fonts/small.LFT` | lettre « J » | code 0x4a | `fonts/small.LFT/004a.png` |  |
| `fonts/small.LFT` | lettre « K » | code 0x4b | `fonts/small.LFT/004b.png` |  |
| `fonts/small.LFT` | lettre « L » | code 0x4c | `fonts/small.LFT/004c.png` |  |
| `fonts/small.LFT` | lettre « M » | code 0x4d | `fonts/small.LFT/004d.png` |  |
| `fonts/small.LFT` | lettre « N » | code 0x4e | `fonts/small.LFT/004e.png` |  |
| `fonts/small.LFT` | lettre « O » | code 0x4f | `fonts/small.LFT/004f.png` |  |
| `fonts/small.LFT` | lettre « P » | code 0x50 | `fonts/small.LFT/0050.png` |  |
| `fonts/small.LFT` | lettre « Q » | code 0x51 | `fonts/small.LFT/0051.png` |  |
| `fonts/small.LFT` | lettre « R » | code 0x52 | `fonts/small.LFT/0052.png` |  |
| `fonts/small.LFT` | lettre « S » | code 0x53 | `fonts/small.LFT/0053.png` |  |
| `fonts/small.LFT` | lettre « T » | code 0x54 | `fonts/small.LFT/0054.png` |  |
| `fonts/small.LFT` | lettre « U » | code 0x55 | `fonts/small.LFT/0055.png` |  |
| `fonts/small.LFT` | lettre « V » | code 0x56 | `fonts/small.LFT/0056.png` |  |
| `fonts/small.LFT` | lettre « W » | code 0x57 | `fonts/small.LFT/0057.png` |  |
| `fonts/small.LFT` | lettre « X » | code 0x58 | `fonts/small.LFT/0058.png` |  |
| `fonts/small.LFT` | lettre « Y » | code 0x59 | `fonts/small.LFT/0059.png` |  |
| `fonts/small.LFT` | lettre « Z » | code 0x5a | `fonts/small.LFT/005a.png` |  |
| `fonts/small.LFT` | lettre « \ » | code 0x5c | `fonts/small.LFT/005c.png` |  |
| `fonts/small.LFT` | lettre « _ » | code 0x5f | `fonts/small.LFT/005f.png` |  |
| `fonts/small.LFT` | lettre « a » | code 0x61 | `fonts/small.LFT/0061.png` |  |
| `fonts/small.LFT` | lettre « b » | code 0x62 | `fonts/small.LFT/0062.png` |  |
| `fonts/small.LFT` | lettre « c » | code 0x63 | `fonts/small.LFT/0063.png` |  |
| `fonts/small.LFT` | lettre « d » | code 0x64 | `fonts/small.LFT/0064.png` |  |
| `fonts/small.LFT` | lettre « e » | code 0x65 | `fonts/small.LFT/0065.png` |  |
| `fonts/small.LFT` | lettre « f » | code 0x66 | `fonts/small.LFT/0066.png` |  |
| `fonts/small.LFT` | lettre « g » | code 0x67 | `fonts/small.LFT/0067.png` |  |
| `fonts/small.LFT` | lettre « h » | code 0x68 | `fonts/small.LFT/0068.png` |  |
| `fonts/small.LFT` | lettre « i » | code 0x69 | `fonts/small.LFT/0069.png` |  |

## Textures des voitures (session_asset_loading.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `CARS/Cars.tex` | page 0 | page de 256 × 256 | `CARS/Cars.tex/00.png` | `assets/cars_png/png/textures/main/page_00.png` |
| `CARS/Cars.tex` | page 1 | page de 256 × 256 | `CARS/Cars.tex/01.png` | `assets/cars_png/png/textures/main/page_01.png` |
| `CARS/Cars.tex` | page 2 | page de 256 × 256 | `CARS/Cars.tex/02.png` | `assets/cars_png/png/textures/main/page_02.png` |
| `CARS/Cars.tex` | page 3 | page de 256 × 256 | `CARS/Cars.tex/03.png` | `assets/cars_png/png/textures/main/page_03.png` |
| `CARS/Cars.tex` | page 4 | page de 256 × 256 | `CARS/Cars.tex/04.png` | `assets/cars_png/png/textures/main/page_04.png` |
| `CARS/Cars.tex` | page 5 | page de 256 × 256 | `CARS/Cars.tex/05.png` | `assets/cars_png/png/textures/main/page_05.png` |

## Textures des voitures des menus (initialize_menu_resources_and_state.cpp)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `Baltazar/data/Menucar.tex` | page 0 | page de 256 × 256 | `Baltazar/data/Menucar.tex/00.png` | `assets/cars_png/png/textures/main/page_00.png` |
| `Baltazar/data/Menucar.tex` | page 1 | page de 256 × 256 | `Baltazar/data/Menucar.tex/01.png` | `assets/cars_png/png/textures/main/page_01.png` |
| `Baltazar/data/Menucar.tex` | page 2 | page de 256 × 256 | `Baltazar/data/Menucar.tex/02.png` | `assets/cars_png/png/textures/main/page_02.png` |
| `Baltazar/data/Menucar.tex` | page 3 | page de 256 × 256 | `Baltazar/data/Menucar.tex/03.png` | `assets/cars_png/png/textures/main/page_03.png` |
| `Baltazar/data/Menucar.tex` | page 4 | page de 256 × 256 | `Baltazar/data/Menucar.tex/04.png` | `assets/cars_png/png/textures/main/page_04.png` |
| `Baltazar/data/Menucar.tex` | page 5 | page de 256 × 256 | `Baltazar/data/Menucar.tex/05.png` | `assets/cars_png/png/textures/main/page_05.png` |

## Effets de course (session_asset_loading.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `GENERAL/SMOKE.TEX` | page 0 | page de 256 × 256 | **manque** |  |
| `GENERAL/DARKSMOK.TEX` | page 0 | page de 256 × 256 | **manque** |  |
| `GENERAL/EXSMOKE.TEX` | page 0 | page de 256 × 256 | **manque** |  |
| `GENERAL/BOOM.TEX` | page 0 | page de 256 × 256 | **manque** |  |
| `GENERAL/LIGHT.TEX` | page 0 | page de 256 × 256 | **manque** |  |
| `GENERAL/DIVSPR.TEX` | page 0 | page de 256 × 256 | **manque** |  |

## Capsules des menus (menu_pills.c)

| Fichier source | Élément | Découpe | Image HD du pack | Source HD |
|---|---|---|---|---|
| `menubkg.dat` | capsule rouge | capsule entière, étirée par le jeu | `MenuBkg.dat/capsule.png` |  |
| `menubkg.dat` | capsule bleue | capsule entière, étirée par le jeu | `MenuBkg.dat/capsule_bleu.png` |  |

## Fichiers sans image à faire

| Fichier | Raison |
|---|---|
| `Baltazar/data/flaggor.pic` | chargée et annoncée au pack, jamais affichée |
| `Baltazar/data/Ign_logo.pic` | chargée et annoncée au pack, jamais affichée |
| `N_sysg_2.pic, médaillons de drapeaux (0, 0, 155, 90)` | aucune découpe dans le code |
| `H_pan1.pic, colonne de voitures (204, 0, 52, 206)` | aucune découpe dans le code |
| `Baltazar/data/Conspr.pic, Baltazar/data/MARK.PIC` | jamais chargées |
| `Baltazar/data/democar.pic, Baltazar/data/demotrk.pic` | version démo, jamais chargées |
| `fonts/RESULT.LFT` | jamais chargée |
| `fonts/IGNITION.FNT` | chargée (session_asset_loading.c), format .FNT non annoncé au pack |
| `Baltazar/data/textures/*.tex` | décor d'origine des menus ; la recomp le remplace par la course de démo |
