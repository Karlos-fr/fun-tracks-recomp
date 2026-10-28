# Build du jeu (code reconstruit du decomp, rangé dans game/, render/ et platform/ à l'étape 8.5),
# Windows 32 bits, avec le compilateur moderne.
#
# La couche Windows de 1997 est remplacée : platform/ (étape 5 : fenêtre, clavier, manettes, son,
# musique, fichiers, réseau) et render/ (étape 6 : image et palette, à la place de DirectDraw).
# Les trois bibliothèques statiques de 1996 (world, raster, engine) restent des bibliothèques,
# comme dans l'original.
#
# DirectX n'est plus lié ; DirectPlay est retiré : directplay.c passe par le bouchon réseau
# platform/ft_net (aucune session).
#
# Chemin propre au poste (local/settings.cmake, non versionné) :
#   FT_RESOURCE_FILE  facultatif : ressources compilées (.res) du jeu d'origine ; sans elles, le jeu
#                     n'a pas d'icône.
include(${CMAKE_CURRENT_LIST_DIR}/sources.cmake)
include(${PROJECT_SOURCE_DIR}/platform/platform.cmake)

set(FT_RESOURCE_FILE "" CACHE FILEPATH "Ressources compilées du jeu d'origine (.res), facultatif")

# Étape 8.6 : en 64 bits, le rastériseur d'origine (assembleur x86) n'est pas construit ; le jeu
# tourne avec le moteur 3D, et le rastériseur en C trace ce qui reste en logiciel.
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(FT_GAME_64 ON)
    list(FILTER FT_LEGACY_GAME_SOURCES EXCLUDE REGEX "\\.asm$")
    set(FT_LEGACY_RASTER_SOURCES ${FT_LEGACY_RASTER_SOURCES_64})
else()
    set(FT_GAME_64 OFF)
    enable_language(ASM_MASM)
endif()

# Options communes : x87 comme en 1997 (comparaison avec l'oracle), pas d'avertissement bloquant
# dans le code importé, CRT sans avertissement de sécurité.
# Assainissement (étape 3) : FT_SANITIZER=address ajoute AddressSanitizer (MSVC) au jeu importé et
# au harnais ; undefined ajoute UndefinedBehaviorSanitizer (clang-cl), dont les défauts sont notés dans
# un fichier par tests/harness/ubsan_minimal_handlers.c.
set(FT_SANITIZER "" CACHE STRING "Détecteur d'erreurs du jeu importé : vide, address ou undefined")
function(ft_sanitize target)
    if(FT_SANITIZER STREQUAL "address")
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/fsanitize=address /Zi>)
        target_link_options(${target} PRIVATE $<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:/DEBUG /INCREMENTAL:NO>)
    elseif(FT_SANITIZER STREQUAL "undefined")
        # Runtime minimal : chaque défaut appelle un gestionnaire de tests/harness/ubsan_minimal_handlers.c,
        # qui le note et laisse continuer (pas de runtime UBSan 32 bits fourni avec clang ici).
        # Sans le contrôle d'alignement : le jeu lit ses fichiers compactés par des accès non alignés,
        # sans effet sur x86 ; ils disparaissent avec les lecteurs explicites de l'étape 8.
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:C,CXX>:-fsanitize=undefined -fno-sanitize=vptr,function,alignment
            -fsanitize-minimal-runtime -fsanitize-recover=undefined /Zi>)
        target_link_options(${target} PRIVATE $<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:/DEBUG
            /NODEFAULTLIB:clang_rt.ubsan_standalone.lib /NODEFAULTLIB:clang_rt.ubsan_standalone_cxx.lib>)
    endif()
endfunction()

function(ft_original_target target)
    # CRT statique, comme LIBC.LIB en 1997 : les déclarations du code d'origine (exit...) n'ont
    # pas l'attribut d'import de la CRT en DLL.
    set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
    target_include_directories(${target} PRIVATE
        ${PROJECT_SOURCE_DIR})
    target_compile_definitions(${target} PRIVATE NDEBUG _CRT_SECURE_NO_WARNINGS)
    if(MSVC)
        target_compile_definitions(${target} PRIVATE WIN32 _WINDOWS)
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:C,CXX>:/O2 /W3 /utf-8 /Zi>
            $<$<COMPILE_LANGUAGE:ASM_MASM>:/safeseh>)
    else()
        # gcc et clang hors Windows : pas de multiplication-addition fusionnée, pour garder le même
        # calcul au bit près qu'en SSE2 sous Windows ; les déclarations implicites restent des
        # erreurs (un pointeur rendu par une fonction non déclarée serait tronqué en 64 bits).
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:-O2 -g -fwrapv
            -ffp-contract=off -fno-strict-aliasing -Werror=implicit-function-declaration
            -Wno-format-security>)
    endif()
    # Étape 8.6 : le 32 bits calcule en SSE2 comme le 64 bits (et non plus en x87) et la
    # trigonométrie passe par platform/ft_math : les deux builds font les mêmes calculs, au bit près.
    if(NOT FT_GAME_64)
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/arch:SSE2>)
    endif()
    # clang (build UBSan) : ces écarts de types, tolérés par MSVC, restent des avertissements ; ils
    # disparaissent avec le nommage et les vraies structures de l'étape 4. -fwrapv : le code de 1997
    # compte sur le rebouclage des entiers signés (calculs en virgule fixe), comme MSVC le fait.
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang" AND MSVC)
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:-fwrapv
            -Wno-error=incompatible-pointer-types -Wno-error=incompatible-function-pointer-types
            -Wno-error=int-conversion -Wno-error=implicit-function-declaration
            -Wno-error=implicit-int -Wno-error=return-type -Wno-error=int-to-pointer-cast>)
    endif()
    ft_sanitize(${target})
endfunction()

add_library(ft_harness STATIC ${PROJECT_SOURCE_DIR}/tests/harness/ft_harness.c)
target_include_directories(ft_harness PUBLIC ${PROJECT_SOURCE_DIR})
target_compile_definitions(ft_harness PRIVATE _CRT_SECURE_NO_WARNINGS)
set_property(TARGET ft_harness PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_harness)
ft_sanitize(ft_harness)
include(${PROJECT_SOURCE_DIR}/render/render.cmake)
# Bancs d'essai : leur référence est l'assembleur x86 d'origine (32 bits seulement).
if(NOT FT_GAME_64)
    include(${PROJECT_SOURCE_DIR}/tests/units/units.cmake)
endif()

foreach(part WORLD RASTER ENGINE)
    string(TOLOWER ${part} name)
    add_library(ft_${name} STATIC ${FT_LEGACY_${part}_SOURCES})
    ft_original_target(ft_${name})
endforeach()

if(ANDROID)
    # Android : SDL charge le jeu comme bibliothèque partagée libmain.so (SDL_main).
    add_library(fun_tracks_recomp SHARED ${FT_LEGACY_GAME_SOURCES}
        ${PROJECT_SOURCE_DIR}/tests/harness/harness_probe.c
        ${PROJECT_SOURCE_DIR}/tests/harness/harness_install.c
        ${PROJECT_SOURCE_DIR}/tests/harness/crash_report.c)
    set_target_properties(fun_tracks_recomp PROPERTIES OUTPUT_NAME main)
else()
    add_executable(fun_tracks_recomp WIN32 ${FT_LEGACY_GAME_SOURCES}
        ${PROJECT_SOURCE_DIR}/tests/harness/harness_probe.c
        ${PROJECT_SOURCE_DIR}/tests/harness/harness_install.c
        ${PROJECT_SOURCE_DIR}/tests/harness/crash_report.c)
endif()
if(FT_SANITIZER STREQUAL "undefined")
    target_sources(fun_tracks_recomp PRIVATE ${PROJECT_SOURCE_DIR}/tests/harness/ubsan_minimal_handlers.c)
    set_source_files_properties(${PROJECT_SOURCE_DIR}/tests/harness/ubsan_minimal_handlers.c
        PROPERTIES COMPILE_OPTIONS "-fno-sanitize=all")
endif()
ft_original_target(fun_tracks_recomp)
if(FT_RESOURCE_FILE AND WIN32)
    # Ressources compilées (.res : icône, dialogue réseau) données telles quelles à l'éditeur de
    # liens : comme source, le générateur Visual Studio les rangeait sans les lier.
    target_link_options(fun_tracks_recomp PRIVATE "${FT_RESOURCE_FILE}")
    set_property(TARGET fun_tracks_recomp APPEND PROPERTY LINK_DEPENDS "${FT_RESOURCE_FILE}")
endif()
# Le harnais de comparaison (tests/harness) est lié au jeu ; il ne s'active qu'avec FT_HARNESS_SCRIPT.
target_link_libraries(fun_tracks_recomp PRIVATE
    ft_world ft_raster ft_engine ft_harness ft_render ft_platform ft_game)
if(WIN32)
    target_link_libraries(fun_tracks_recomp PRIVATE kernel32 user32 gdi32)
else()
    target_link_libraries(fun_tracks_recomp PRIVATE m $<$<BOOL:${ANDROID}>:android log>)
endif()
# Base fixe et pas de DEP : le code de 1997 n'a été testé qu'ainsi (à revoir à l'étape 3).
if(MSVC)
    if(NOT FT_GAME_64)
        target_link_options(fun_tracks_recomp PRIVATE /SAFESEH:NO)
    endif()
    # PDB pour les rapports de plantage (tests/harness/crash_report.c), sans changer le code produit.
    target_link_options(fun_tracks_recomp PRIVATE /DEBUG /OPT:REF /OPT:ICF)
    target_link_options(fun_tracks_recomp PRIVATE /DYNAMICBASE:NO /NXCOMPAT:NO
        /MAP:$<TARGET_FILE_DIR:fun_tracks_recomp>/fun_tracks_recomp.map)
endif()
