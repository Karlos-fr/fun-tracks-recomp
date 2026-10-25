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
    ${PROJECT_SOURCE_DIR}/legacy/engine/renderer/software_renderer_blit_runtime_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/engine/audio/sound_voice_runtime.asm
    ${PROJECT_SOURCE_DIR}/legacy/game/renderer/cdp_frame_decoder_asm.asm
    ${PROJECT_SOURCE_DIR}/legacy/game/simulation/world_spatial_non_fpo_helpers_asm.asm)
target_include_directories(ft_unit_tests PRIVATE ${PROJECT_SOURCE_DIR})
target_link_libraries(ft_unit_tests PRIVATE ft_game ft_render)
set_property(TARGET ft_unit_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
target_compile_options(ft_unit_tests PRIVATE $<$<COMPILE_LANGUAGE:C>:/W3 /utf-8>
    $<$<COMPILE_LANGUAGE:ASM_MASM>:/safeseh>)
# Pas de DEP : le noyau CDP d'origine est rangé dans une section de données (comme dans le jeu).
target_link_options(ft_unit_tests PRIVATE /SAFESEH:NO /NXCOMPAT:NO)
