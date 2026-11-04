# Rendu (étapes 6 et 7 du plan) : bibliothèque ft_render, image du jeu et moteurs d'affichage.
#
# Le rastériseur d'origine est dans render/software/raster/ (assembleur gardé, Windows 32 bits) : il trace
# l'image 8 bits du jeu ; ft_render la présente par un moteur : SDL_Renderer ou WebGPU.
#
# WebGPU : wgpu-native, version figée récupérée compilée (bibliothèque statique et en-têtes),
# vérifiée par son empreinte. Direct3D 12 sous Windows.
include(FetchContent)

set(FT_WGPU_NATIVE_VERSION "v29.0.1.1" CACHE STRING "Version de wgpu-native liée au jeu")
if(ANDROID)
    set(FT_WGPU_NATIVE_ARCHIVE "wgpu-android-aarch64-release.zip")
    set(FT_WGPU_NATIVE_SHA256 "721741f1b05a20c1738166bedf7a5efb2ba4b382da689526d3fc33de22bdd573")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|ARM64)$")
    # Linux ARM 64 bits : consoles portables (docs/LINUX_HANDHELD_PLAN.md).
    set(FT_WGPU_NATIVE_ARCHIVE "wgpu-linux-aarch64-release.zip")
    set(FT_WGPU_NATIVE_SHA256 "015fcdf1dbae82e614a783cc38017e5399ae0927a889fe9b69c9b664bc61b47a")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(FT_WGPU_NATIVE_ARCHIVE "wgpu-linux-x86_64-release.zip")
    set(FT_WGPU_NATIVE_SHA256 "95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(FT_WGPU_NATIVE_ARCHIVE "wgpu-windows-i686-msvc-release.zip")
    set(FT_WGPU_NATIVE_SHA256 "ad59d4eadfcfe667999a37e096cc551ecf3f56c387b5a7fd5f61baebf105f54a")
else()
    set(FT_WGPU_NATIVE_ARCHIVE "wgpu-windows-x86_64-msvc-release.zip")
    set(FT_WGPU_NATIVE_SHA256 "7e67d7445c42aeb85e30f88930fd8d7d83ee769e3390aeb1ada75ebf3cf78132")
endif()
FetchContent_Declare(wgpu_native
    URL https://github.com/gfx-rs/wgpu-native/releases/download/${FT_WGPU_NATIVE_VERSION}/${FT_WGPU_NATIVE_ARCHIVE}
    URL_HASH SHA256=${FT_WGPU_NATIVE_SHA256})
FetchContent_MakeAvailable(wgpu_native)
add_library(ft_wgpu_native STATIC IMPORTED)
if(WIN32)
    set_target_properties(ft_wgpu_native PROPERTIES
        IMPORTED_LOCATION ${wgpu_native_SOURCE_DIR}/lib/wgpu_native.lib
        INTERFACE_INCLUDE_DIRECTORIES ${wgpu_native_SOURCE_DIR}/include)
    # Bibliothèques système dont wgpu-native (Rust) a besoin sous Windows.
    set_property(TARGET ft_wgpu_native PROPERTY INTERFACE_LINK_LIBRARIES
        d3dcompiler ws2_32 userenv bcrypt ntdll opengl32 propsys runtimeobject ole32 oleaut32 advapi32 user32)
else()
    set_target_properties(ft_wgpu_native PROPERTIES
        IMPORTED_LOCATION ${wgpu_native_SOURCE_DIR}/lib/libwgpu_native.a
        INTERFACE_INCLUDE_DIRECTORIES ${wgpu_native_SOURCE_DIR}/include)
    # Vulkan est chargé à l'exécution par wgpu-native ; il lui faut dl, log et android (Android), ou
    # pthread (Linux).
    set_property(TARGET ft_wgpu_native PROPERTY INTERFACE_LINK_LIBRARIES dl m
        $<$<BOOL:${ANDROID}>:android log> $<$<NOT:$<BOOL:${ANDROID}>>:pthread>)
endif()

add_library(ft_render STATIC
    ${CMAKE_CURRENT_LIST_DIR}/ft_render.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_scene.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_resources.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_options.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_lights.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_splashes.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_suspension.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_camera_shake.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_smooth_normals.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_texture_pack.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_sprite.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_rotated_sprite.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_flat.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_textured.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_tint.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_line.c
    ${CMAKE_CURRENT_LIST_DIR}/software/ft_render_gouraud.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_sdl.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_scene.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_colors.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_compress.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_post.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_ssr.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_light.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_lens.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_particles.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_sprites.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_render_webgpu_atlas.c)
target_include_directories(ft_render PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(ft_render PUBLIC ft_platform PRIVATE ft_harness ft_wgpu_native ft_stb_image)
set_property(TARGET ft_render PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_render)
ft_sanitize(ft_render)
