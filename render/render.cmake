# Rendu (étape 6 du plan) : bibliothèque ft_render, interface de rendu et moteur logiciel.
#
# Le rastériseur d'origine reste dans legacy/ (assembleur gardé, Windows 32 bits) : il trace
# l'image 8 bits du jeu ; ft_render la présente dans la fenêtre par une texture de SDL3.
add_library(ft_render STATIC ${CMAKE_CURRENT_LIST_DIR}/ft_render.c)
target_include_directories(ft_render PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(ft_render PUBLIC ft_platform PRIVATE ft_harness)
set_property(TARGET ft_render PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_render)
ft_legacy_sanitize(ft_render)
