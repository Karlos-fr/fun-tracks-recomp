#!/bin/sh
# Prépare un Ubuntu 22.04 x86_64 (WSL) pour compiler le jeu sous Linux (docs/LINUX_HANDHELD_PLAN.md) :
# PC 64 bits et, par compilation croisée, ARM 64 bits pour les consoles portables (PortMaster
# compile ses ports sous Ubuntu 22.04). À lancer en root : wsl -d Ubuntu-22.04 -u root sh setup_ubuntu.sh
set -eu

. /etc/os-release
if [ "$VERSION_CODENAME" != "jammy" ]; then
    echo "Ubuntu 22.04 (jammy) attendu, trouvé : $PRETTY_NAME" >&2
    exit 1
fi

# Multiarch arm64 : paquets amd64 depuis l'archive habituelle, arm64 depuis ports.ubuntu.com.
dpkg --add-architecture arm64
sed -i -E 's/^deb (http|https):/deb [arch=amd64] \1:/' /etc/apt/sources.list
cat > /etc/apt/sources.list.d/arm64-ports.list <<EOF
deb [arch=arm64] http://ports.ubuntu.com/ubuntu-ports jammy main universe
deb [arch=arm64] http://ports.ubuntu.com/ubuntu-ports jammy-updates main universe
deb [arch=arm64] http://ports.ubuntu.com/ubuntu-ports jammy-security main universe
EOF
apt-get update

# Outils : CMake 3.28 ou plus (celui de jammy est trop ancien) par pip, Ninja, git, compilateurs.
# clang, comme pour Android : il accepte les conventions d'appel du code de 1997 (__cdecl), que gcc
# refuse ; les paquets aarch64-linux-gnu donnent la bibliothèque C et les en-têtes de la cible.
apt-get install -y build-essential git ninja-build pkg-config python3-pip file unzip clang lld \
    gcc-aarch64-linux-gnu g++-aarch64-linux-gnu wayland-protocols libwayland-bin
pip3 install --upgrade "cmake>=3.28"

# En-têtes dont SDL3 a besoin pour ses pilotes (chargés à l'exécution) : X11, Wayland, KMSDRM, son,
# manettes. Pour le PC (amd64) et pour les consoles (arm64).
packages="libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxfixes-dev libxss-dev
    libxtst-dev libxkbcommon-dev libwayland-dev libdecor-0-dev libdrm-dev libgbm-dev libegl-dev libgles-dev
    libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev libdbus-1-dev"
amd64=""
arm64=""
for package in $packages; do
    amd64="$amd64 $package:amd64"
    arm64="$arm64 $package:arm64"
done
# shellcheck disable=SC2086
apt-get install -y $amd64 $arm64

echo "Prêt : cmake --preset linux-x64 / linux-arm64 (voir tools/linux/build_release.sh)."
