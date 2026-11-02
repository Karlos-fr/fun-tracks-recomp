# Compilation croisée Linux ARM 64 bits (consoles portables, docs/LINUX_HANDHELD_PLAN.md), depuis un
# Ubuntu 22.04 x86_64 (WSL) préparé par tools/linux/setup_ubuntu.sh : clang (comme pour Android : il
# accepte les __cdecl du code de 1997) vers aarch64-linux-gnu, avec la bibliothèque C et les
# bibliothèques de développement arm64 du multiarch (/usr/lib/aarch64-linux-gnu).
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_C_COMPILER_TARGET aarch64-linux-gnu)
set(CMAKE_CXX_COMPILER_TARGET aarch64-linux-gnu)
set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")

# pkg-config cherche les .pc arm64 (en-têtes de SDL3 : Wayland, X11, KMSDRM, son).
set(ENV{PKG_CONFIG_LIBDIR} "/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig")

# Programmes de l'hôte (wayland-scanner…), bibliothèques et en-têtes de la cible seulement.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_LIBRARY_ARCHITECTURE aarch64-linux-gnu)
