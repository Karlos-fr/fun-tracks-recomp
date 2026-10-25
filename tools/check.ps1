# Vérification locale complète (Windows) : à lancer avant chaque commit.
#
#   windows-x86  build complet 32 bits (cible prioritaire)
#   windows-x64  build complet 64 bits
#   core-check   cœur du jeu seul, en-têtes Windows et DirectX interdits
#   noms         tools/check_names.ps1
# Le build Linux du cœur tourne sur GitHub Actions (.github/workflows/linux-core.yml).
# Code de sortie : 0 si tout passe, 1 sinon.
$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root
$failed = @()

foreach ($preset in 'windows-x86', 'windows-x64', 'core-check') {
    Write-Output "== $preset"
    cmake --preset $preset | Out-Null
    if ($LASTEXITCODE -ne 0) { $failed += "$preset (configuration)"; continue }
    $log = cmake --build --preset $preset 2>&1
    if ($LASTEXITCODE -ne 0) {
        $log | Select-String -Pattern 'error|erreur' | Select-Object -First 10 | ForEach-Object { "  $_" }
        $failed += "$preset (compilation)"
        continue
    }
    Write-Output "  ok"
}

$exe = Join-Path $root 'build/windows-x86/Release/fun_tracks.exe'
if (Test-Path $exe) {
    Write-Output "== lancement : $(& $exe)"
}

Write-Output '== noms'
& (Join-Path $PSScriptRoot 'check_names.ps1') -Root $root
if ($LASTEXITCODE -ne 0) { $failed += 'noms' }

if ($failed) {
    Write-Output "ÉCHEC : $($failed -join ', ')"
    exit 1
}
Write-Output 'Tout passe.'
exit 0
