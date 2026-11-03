# Couche plateforme (étape 5 du plan) : bibliothèque ft_platform, interfaces ft_window, ft_input,
# ft_audio, ft_music, ft_time, ft_fs et ft_net, sur SDL3.
#
# SDL3 est récupéré à une version figée et compilé en bibliothèque statique, avec la même CRT que le
# jeu importé (statique, /MT) : un seul exécutable, sans DLL à fournir.

include(FetchContent)

set(FT_SDL3_TAG "release-3.4.8" CACHE STRING "Version de SDL3 compilée avec le jeu")

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
# Sous-systèmes inutiles au jeu : moins de code compilé et lié. SDL_RENDER reste : ft_render
# présente l'image du jeu par une texture.
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)
set(SDL_RENDER ON CACHE BOOL "" FORCE)

# CRT statique pour SDL, comme pour le jeu (game/game.cmake).
set(FT_SAVED_MSVC_RUNTIME "${CMAKE_MSVC_RUNTIME_LIBRARY}")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG ${FT_SDL3_TAG}
    GIT_SHALLOW TRUE
    SYSTEM)
FetchContent_MakeAvailable(SDL3)
set(CMAKE_MSVC_RUNTIME_LIBRARY "${FT_SAVED_MSVC_RUNTIME}")

# stb_vorbis (domaine public), décodeur des musiques Music/trackNN.ogg (ft_music) : le seul fichier
# stb_vorbis.c, figé à un commit de github.com/nothings/stb et vérifié par son empreinte.
set(FT_STB_VORBIS_COMMIT "003501f6d7a8668ce8b6d875e34dd97ad0d5d5b5" CACHE STRING
    "Commit de github.com/nothings/stb dont stb_vorbis.c (v1.22) est compilé avec le jeu")
FetchContent_Declare(stb_vorbis
    URL https://raw.githubusercontent.com/nothings/stb/${FT_STB_VORBIS_COMMIT}/stb_vorbis.c
    URL_HASH SHA256=4c7cb2ff1f7011e9d67950446b7eb9ca044f2e464d76bfbb0b84dd2e23e65636
    DOWNLOAD_NO_EXTRACT TRUE)
FetchContent_MakeAvailable(stb_vorbis)
# Code tiers : compilé tel quel, sans les avertissements du code nouveau.
add_library(ft_stb_vorbis STATIC ${stb_vorbis_SOURCE_DIR}/stb_vorbis.c)
target_compile_definitions(ft_stb_vorbis PRIVATE STB_VORBIS_NO_PUSHDATA_API _CRT_SECURE_NO_WARNINGS)
target_include_directories(ft_stb_vorbis SYSTEM INTERFACE ${stb_vorbis_SOURCE_DIR})
set_property(TARGET ft_stb_vorbis PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
if(MSVC)
    target_compile_options(ft_stb_vorbis PRIVATE /W0)
else()
    target_compile_options(ft_stb_vorbis PRIVATE -w)
endif()

# ENet (licence MIT), transport du jeu en réseau (ft_net, docs/NETWORK_PLAN.md) : UDP avec messages
# fiables ou non, connexions et délais ; version figée, compilée par son propre CMake.
set(FT_ENET_TAG "v1.3.18" CACHE STRING "Version d'ENet compilée avec le jeu")
set(FT_SAVED_MSVC_RUNTIME "${CMAKE_MSVC_RUNTIME_LIBRARY}")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
FetchContent_Declare(enet
    GIT_REPOSITORY https://github.com/lsalzman/enet.git
    GIT_TAG ${FT_ENET_TAG}
    GIT_SHALLOW TRUE
    SYSTEM)
FetchContent_MakeAvailable(enet)
set(CMAKE_MSVC_RUNTIME_LIBRARY "${FT_SAVED_MSVC_RUNTIME}")
target_include_directories(enet SYSTEM INTERFACE ${enet_SOURCE_DIR}/include)
if(WIN32)
    target_link_libraries(enet INTERFACE ws2_32 winmm)
endif()
if(MSVC)
    target_compile_options(enet PRIVATE /W0)
else()
    target_compile_options(enet PRIVATE -w)
endif()
# ENet sous Unix appelle getaddrinfo et ses voisins (POSIX), que la glibc cache en C11 strict :
# C11 avec les extensions (gnu11), pour ENet seulement.
set_property(TARGET enet PROPERTY C_EXTENSIONS ON)

add_library(ft_platform STATIC
    ${CMAKE_CURRENT_LIST_DIR}/ft_audio.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_fs.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_cd_image.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_input.c
    ${CMAKE_CURRENT_LIST_DIR}/input/ft_input_devices.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_music.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_net.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_settings.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_locale.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_math.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_time.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_update.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_window.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_window_icon.c)
target_include_directories(ft_platform PUBLIC ${PROJECT_SOURCE_DIR})
# Version de la recomp, comparée au bonjour d'un invité (ft_net.c).
target_compile_definitions(ft_platform PRIVATE FT_VERSION_STRING="${PROJECT_VERSION}")
target_link_libraries(ft_platform PUBLIC SDL3::SDL3-static PRIVATE ft_stb_vorbis enet)
# Mise à jour du jeu (ft_update.c) : HTTPS par WinHTTP, fourni avec Windows.
if(WIN32)
    target_link_libraries(ft_platform PRIVATE winhttp)
endif()

# stb_image (domaine public), lecture des images PNG et BMP des packs de textures
# (render/ft_render_texture_pack, docs/TEXTURE_PACKS_PLAN.md) : stb_image.h v2.30 du même commit de stb,
# vérifié par son empreinte ; son implémentation est compilée dans un fichier généré.
FetchContent_Declare(stb_image
    URL https://raw.githubusercontent.com/nothings/stb/${FT_STB_VORBIS_COMMIT}/stb_image.h
    URL_HASH SHA256=594c2fe35d49488b4382dbfaec8f98366defca819d916ac95becf3e75f4200b3
    DOWNLOAD_NO_EXTRACT TRUE)
FetchContent_MakeAvailable(stb_image)
file(WRITE ${CMAKE_BINARY_DIR}/ft_stb_image.c
    "#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_BMP
#include <stb_image.h>
")
add_library(ft_stb_image STATIC ${CMAKE_BINARY_DIR}/ft_stb_image.c)
target_include_directories(ft_stb_image SYSTEM PUBLIC ${stb_image_SOURCE_DIR})
target_compile_definitions(ft_stb_image PRIVATE _CRT_SECURE_NO_WARNINGS)
set_property(TARGET ft_stb_image PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
if(MSVC)
    target_compile_options(ft_stb_image PRIVATE /W0)
else()
    target_compile_options(ft_stb_image PRIVATE -w)
endif()
set_property(TARGET ft_platform PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_platform)

# Icône de la fenêtre (étape 10) : l'icône du jeu d'origine (.ico, extraite par la décompilation),
# chemin propre au poste (local/settings.cmake), intégrée au programme sous forme de tableau d'octets.
set(FT_ICON_FILE "" CACHE FILEPATH "Icône du jeu d'origine (.ico), facultative")
if(FT_ICON_FILE AND EXISTS "${FT_ICON_FILE}")
    file(READ "${FT_ICON_FILE}" ft_icon_hex HEX)
    string(LENGTH "${ft_icon_hex}" ft_icon_hex_length)
    math(EXPR ft_icon_size "${ft_icon_hex_length} / 2")
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," ft_icon_bytes "${ft_icon_hex}")
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/ft_icon_data.c
        "/* Produit par platform/platform.cmake depuis FT_ICON_FILE. */\n"
        "const unsigned char g_ft_icon_data[] = {${ft_icon_bytes}};\n"
        "const unsigned int g_ft_icon_size = ${ft_icon_size};\n")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FT_ICON_FILE}")
    target_sources(ft_platform PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/ft_icon_data.c)
    target_compile_definitions(ft_platform PRIVATE FT_HAS_ICON)
endif()
