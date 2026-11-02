#!/bin/sh
# Compile le jeu sous Linux (docs/LINUX_HANDHELD_PLAN.md) : PC 64 bits et ARM 64 bits, dans un
# Ubuntu 22.04 préparé par tools/linux/setup_ubuntu.sh. Les dossiers de build restent dans le WSL
# (build plus rapide qu'à travers /mnt) ; les exécutables sont copiés dans build/linux-release.
# Usage : sh tools/linux/build_release.sh [linux-x64] [linux-arm64]   (les deux par défaut)
set -eu

source_dir=$(cd "$(dirname "$0")/../.." && pwd)
work_dir=${FT_LINUX_BUILD_DIR:-$HOME/fun-tracks-build}
output_dir="$source_dir/build/linux-release"
presets=${*:-linux-x64 linux-arm64}

mkdir -p "$work_dir" "$output_dir"
for preset in $presets; do
    case $preset in
    linux-x64) arch=x86_64; toolchain="-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++" ;;
    linux-arm64) arch=aarch64; toolchain="-DCMAKE_TOOLCHAIN_FILE=$source_dir/tools/linux/aarch64-linux-gnu.cmake" ;;
    *) echo "Preset inconnu : $preset" >&2; exit 1 ;;
    esac
    # Même réglage que le preset, dossier de build dans le WSL.
    # shellcheck disable=SC2086
    cmake -S "$source_dir" -B "$work_dir/$preset" -G Ninja -DCMAKE_BUILD_TYPE=Release $toolchain
    cmake --build "$work_dir/$preset" --target fun_tracks_recomp
    cp "$work_dir/$preset/fun_tracks_recomp" "$output_dir/funtracks.$arch"

    # Contrôle : bibliothèques demandées et plus haute version de glibc exigée.
    echo "== $preset : $(file -b "$output_dir/funtracks.$arch" | cut -d, -f1-2)"
    if [ "$arch" = aarch64 ]; then
        readelf=aarch64-linux-gnu-readelf
    else
        readelf=readelf
    fi
    $readelf -d "$output_dir/funtracks.$arch" | grep NEEDED
    $readelf -V "$output_dir/funtracks.$arch" | grep -o 'GLIBC_[0-9.]*' | sort -u -V | tail -1
done
