# Build du jeu importé du decomp (legacy/), Windows 32 bits, avec le compilateur moderne.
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

enable_language(ASM_MASM)

# Options communes : x87 comme en 1997 (comparaison avec l'oracle), pas d'avertissement bloquant
# dans le code importé, CRT sans avertissement de sécurité.
# Assainissement (étape 3) : FT_SANITIZER=address ajoute AddressSanitizer (MSVC) au jeu importé et
# au harnais ; undefined ajoute UndefinedBehaviorSanitizer (clang-cl), dont les défauts sont notés dans
# un fichier par tests/harness/ubsan_minimal_handlers.c.
set(FT_SANITIZER "" CACHE STRING "Détecteur d'erreurs du jeu importé : vide, address ou undefined")
function(ft_legacy_sanitize target)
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

function(ft_legacy_target target)
    # CRT statique, comme LIBC.LIB en 1997 : les déclarations du code d'origine (exit...) n'ont
    # pas l'attribut d'import de la CRT en DLL.
    set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
    target_include_directories(${target} PRIVATE
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/legacy
        ${PROJECT_SOURCE_DIR}/legacy/common
        ${PROJECT_SOURCE_DIR}/legacy/game
        ${PROJECT_SOURCE_DIR}/legacy/world
        ${PROJECT_SOURCE_DIR}/legacy/raster
        ${PROJECT_SOURCE_DIR}/legacy/engine)
    target_compile_definitions(${target} PRIVATE WIN32 _WINDOWS NDEBUG _CRT_SECURE_NO_WARNINGS)
    target_compile_options(${target} PRIVATE
        $<$<COMPILE_LANGUAGE:C,CXX>:/O2 /arch:IA32 /W3 /utf-8>
        $<$<COMPILE_LANGUAGE:ASM_MASM>:/safeseh>)
    # clang (build UBSan) : ces écarts de types, tolérés par MSVC, restent des avertissements ; ils
    # disparaissent avec le nommage et les vraies structures de l'étape 4. -fwrapv : le code de 1997
    # compte sur le rebouclage des entiers signés (calculs en virgule fixe), comme MSVC le fait.
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:-fwrapv
            -Wno-error=incompatible-pointer-types -Wno-error=incompatible-function-pointer-types
            -Wno-error=int-conversion -Wno-error=implicit-function-declaration
            -Wno-error=implicit-int -Wno-error=return-type -Wno-error=int-to-pointer-cast>)
    endif()
    ft_legacy_sanitize(${target})
endfunction()

add_library(ft_harness STATIC ${PROJECT_SOURCE_DIR}/tests/harness/ft_harness.c)
target_include_directories(ft_harness PUBLIC ${PROJECT_SOURCE_DIR})
target_compile_definitions(ft_harness PRIVATE _CRT_SECURE_NO_WARNINGS)
set_property(TARGET ft_harness PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_harness)
ft_legacy_sanitize(ft_harness)
include(${PROJECT_SOURCE_DIR}/render/render.cmake)
include(${PROJECT_SOURCE_DIR}/tests/units/units.cmake)

foreach(part WORLD RASTER ENGINE)
    string(TOLOWER ${part} name)
    add_library(ft_legacy_${name} STATIC ${FT_LEGACY_${part}_SOURCES})
    ft_legacy_target(ft_legacy_${name})
endforeach()

add_executable(fun_tracks_legacy WIN32 ${FT_LEGACY_GAME_SOURCES}
    ${PROJECT_SOURCE_DIR}/legacy/game/harness_probe.c)
if(FT_SANITIZER STREQUAL "undefined")
    target_sources(fun_tracks_legacy PRIVATE ${PROJECT_SOURCE_DIR}/tests/harness/ubsan_minimal_handlers.c)
    set_source_files_properties(${PROJECT_SOURCE_DIR}/tests/harness/ubsan_minimal_handlers.c
        PROPERTIES COMPILE_OPTIONS "-fno-sanitize=all")
endif()
ft_legacy_target(fun_tracks_legacy)
if(FT_RESOURCE_FILE)
    target_sources(fun_tracks_legacy PRIVATE ${FT_RESOURCE_FILE})
endif()
# Le harnais de comparaison (tests/harness) est lié au jeu ; il ne s'active qu'avec FT_HARNESS_SCRIPT.
target_link_libraries(fun_tracks_legacy PRIVATE
    ft_legacy_world ft_legacy_raster ft_legacy_engine ft_harness ft_render ft_platform ft_game
    kernel32 user32 gdi32)
# Base fixe et pas de DEP : le code de 1997 n'a été testé qu'ainsi (à revoir à l'étape 3).
target_link_options(fun_tracks_legacy PRIVATE /SAFESEH:NO /DYNAMICBASE:NO /NXCOMPAT:NO
    /MAP:$<TARGET_FILE_DIR:fun_tracks_legacy>/fun_tracks_legacy.map)
