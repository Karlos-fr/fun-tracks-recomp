# Bancs d'essai de l'étape 8 du plan : chaque routine réécrite en C est comparée à la routine
# d'origine (assembleur gardé du decomp, octets identiques à FUN_WIN.EXE), sur des entrées tirées
# au hasard. Windows 32 bits seulement : la référence est de l'assembleur x86.
add_executable(ft_unit_tests
    ${PROJECT_SOURCE_DIR}/tests/units/unit_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/sound_voice_mixer_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/cdp_frame_decoder_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/spatial_bounds_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/fixed_point_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/sprite_blit_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/rotated_sprite_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/flat_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/settings_file_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/ghost_file_test.c
    ${PROJECT_SOURCE_DIR}/tests/units/flat_kernels_reference_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_renderer_blit_runtime_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_renderer_span_runtime.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_lookup_rasterization.c
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_rasterizer_lookup_span_runtime.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/raster_code_section_data_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/game/renderer/raster_code_section_5D7A80_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/audio/sound_voice_runtime.asm
    ${PROJECT_SOURCE_DIR}/legacy/game/renderer/cdp_frame_decoder_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/game/simulation/world_spatial_non_fpo_helpers_asm.asm)
target_include_directories(ft_unit_tests PRIVATE ${PROJECT_SOURCE_DIR})
# Le tracé des triangles d'origine (C du decomp) se compile avec les en-têtes du jeu importé.
set_source_files_properties(${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_lookup_rasterization.c
    PROPERTIES INCLUDE_DIRECTORIES "${PROJECT_SOURCE_DIR}/legacy;${PROJECT_SOURCE_DIR}/legacy/common;${PROJECT_SOURCE_DIR}/legacy/game;${PROJECT_SOURCE_DIR}/legacy/world;${PROJECT_SOURCE_DIR}/legacy/raster;${PROJECT_SOURCE_DIR}/legacy/engine"
    COMPILE_OPTIONS "/W0")
target_link_libraries(ft_unit_tests PRIVATE ft_game ft_render)
# Build UBSan : le harnais lié par ft_render est assaini ; mêmes gestionnaires minimaux que le jeu.
ft_legacy_sanitize(ft_unit_tests)
if(FT_SANITIZER STREQUAL "undefined")
    target_sources(ft_unit_tests PRIVATE ${PROJECT_SOURCE_DIR}/tests/harness/ubsan_minimal_handlers.c)
    # Le C de référence du decomp décale des nombres négatifs (pente 0x0045D8D0) : c'est l'oracle,
    # pas le code du jeu ; il n'est pas assaini.
    set_property(SOURCE ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_lookup_rasterization.c
        APPEND PROPERTY COMPILE_OPTIONS -fno-sanitize=all)
endif()
set_property(TARGET ft_unit_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
target_compile_options(ft_unit_tests PRIVATE $<$<COMPILE_LANGUAGE:C>:/W3 /utf-8>
    $<$<COMPILE_LANGUAGE:ASM_MASM>:/safeseh>)
# Pas de DEP : le noyau CDP d'origine est rangé dans une section de données (comme dans le jeu).
target_link_options(ft_unit_tests PRIVATE /SAFESEH:NO /NXCOMPAT:NO)
