# Socle de compilation de la recomp de Fun Tracks.
#
# Cibles :
#   ft_game    bibliothèque du cœur du jeu (game/) : aucune dépendance de plateforme ni de rendu ;
#   fun_tracks exécutable (platform/), absent quand FT_CORE_ONLY est actif.
# Les presets de CMakePresets.json fixent les combinaisons utilisées (Windows 32 et 64 bits,
# contrôle du cœur portable, cœur Linux).
cmake_minimum_required(VERSION 3.28)
project(FunTracks VERSION 0.10.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# gcc et clang (Android, Linux) : pas de multiplication-addition fusionnée, que l'ARM sait faire et
# qui arrondit autrement ; les calculs (ft_math, physique) restent les mêmes qu'en SSE2 sous Windows.
if(NOT MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:-ffp-contract=off>)
endif()

option(FT_CORE_ONLY "Ne construire que le cœur du jeu (sans plateforme ni rendu)" OFF)
option(FT_FORBID_PLATFORM_HEADERS
       "Faire échouer toute inclusion d'un en-tête Windows ou DirectX dans game/" OFF)

# Avertissements traités comme erreurs dans le code nouveau.
function(ft_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()

add_library(ft_game STATIC
    game/game_version.c
    game/audio/sound_voice_mixer.c
    game/video/cdp_frame_decoder.c
    game/simulation/spatial_bounds.c
    game/math/fixed_point.c
    game/io/le_reader.c
    game/world/srf_file.c
    game/settings/settings_file.c
    game/race/ghost_file.c
    game/world/tri_file.c
    game/ui/lft_file.c
    game/video/cdp_file.c
    game/audio/sound_file.c)
target_include_directories(ft_game PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# CRT statique, comme le jeu qui lie cette bibliothèque (game/game.cmake).
set_property(TARGET ft_game PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
target_compile_definitions(ft_game PRIVATE FT_VERSION_STRING="${PROJECT_VERSION}")
ft_set_warnings(ft_game)
if(FT_FORBID_PLATFORM_HEADERS)
    # Ces en-têtes piégés masquent ceux du système : le cœur reste portable.
    target_include_directories(ft_game BEFORE PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/forbidden_headers)
endif()

# Outil de l'étape 8.4 : empreinte de tout ce que les lecteurs de game/ lisent dans les fichiers du
# jeu ; ses sorties en 32 et en 64 bits doivent être identiques (tools/check_asset_reading.ps1).
add_executable(ft_asset_dump tests/assets/asset_dump.c)
target_link_libraries(ft_asset_dump PRIVATE ft_game)
target_compile_definitions(ft_asset_dump PRIVATE _CRT_SECURE_NO_WARNINGS)
set_property(TARGET ft_asset_dump PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_asset_dump)

if(NOT FT_CORE_ONLY)
    add_executable(fun_tracks platform/main.c)
    target_link_libraries(fun_tracks PRIVATE ft_game)
    set_property(TARGET fun_tracks PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
    ft_set_warnings(fun_tracks)
endif()

# Réglages propres au poste (chemins), non versionnés : voir local/settings.cmake.example.
include(${CMAKE_CURRENT_SOURCE_DIR}/local/settings.cmake OPTIONAL)

# Jeu complet (code reconstruit du decomp) : Windows 32 et 64 bits (étape 8.6), Android (étape 10).
option(FT_LEGACY "Construire le jeu complet (code reconstruit du decomp)" ON)
if(FT_LEGACY AND NOT FT_CORE_ONLY)
    enable_language(CXX)
    include(${CMAKE_CURRENT_SOURCE_DIR}/game/game.cmake)
endif()
