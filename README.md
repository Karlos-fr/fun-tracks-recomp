# fun-tracks-recomp

Recompilation moderne et multiplateforme de Fun Tracks (Ignition Entertainment, 1997), à partir du C reconstruit par [fun-tracks-decomp](https://github.com/Karlos-fr/fun-tracks-decomp).

Cibles : Windows, Linux, macOS, Android, Web. Rendus : logiciel d'origine, Direct3D (Windows), Vulkan, OpenGL ES / WebGL.

Les données du jeu ne sont pas fournies : il faut une installation de Fun Tracks.

Feuille de route : [PLAN.md](PLAN.md).

## Compiler

Prérequis (Windows) : Visual Studio 2022 (outils C/C++ et MASM), CMake 3.28 ou plus.

```
git clone --recurse-submodules https://github.com/Karlos-fr/fun-tracks-recomp.git
cmake --preset windows-x86
cmake --build --preset windows-x86
```

Vérification complète avant un commit : `powershell -File tools\check.ps1`.
Conventions de code : [CONVENTIONS.md](CONVENTIONS.md).
