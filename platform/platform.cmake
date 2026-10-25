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
# Sous-systèmes inutiles au jeu : moins de code compilé et lié.
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)

# CRT statique pour SDL, comme pour le jeu importé (legacy/legacy.cmake).
set(FT_SAVED_MSVC_RUNTIME "${CMAKE_MSVC_RUNTIME_LIBRARY}")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG ${FT_SDL3_TAG}
    GIT_SHALLOW TRUE
    SYSTEM)
FetchContent_MakeAvailable(SDL3)
set(CMAKE_MSVC_RUNTIME_LIBRARY "${FT_SAVED_MSVC_RUNTIME}")

add_library(ft_platform STATIC
    ${CMAKE_CURRENT_LIST_DIR}/ft_time.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_window.c
    ${CMAKE_CURRENT_LIST_DIR}/ft_input.c)
target_include_directories(ft_platform PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(ft_platform PUBLIC SDL3::SDL3-static)
set_property(TARGET ft_platform PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ft_set_warnings(ft_platform)
