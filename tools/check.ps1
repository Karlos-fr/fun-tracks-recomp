# Vérification locale complète (Windows) : à lancer avant chaque commit.
#
#   windows-x86  build complet 32 bits (cible prioritaire)
#   windows-x64  build complet 64 bits
#   core-check   cœur du jeu seul, en-têtes Windows et DirectX interdits
#   origines     docs/ORIGIN_MAP.csv à jour (tools/gen_origin_map.py)
#   noms         tools/check_names.ps1
#   documentation tools/check_docs.ps1 (game/, render/, platform/)
#   fichiers     lecture des fichiers du jeu identique en 32 et en 64 bits (check_asset_reading.ps1)
#   harnais      chaque scénario ayant une référence (tests/harness/baselines) rejoué par le jeu 32 bits
#                puis par le jeu 64 bits et comparé (les deux calculent au bit près la même chose), si
#                le dossier du jeu est donné par -GameDir ou la variable FT_GAME_DIR
# Le build Linux du cœur tourne sur GitHub Actions (.github/workflows/linux-core.yml).
# Code de sortie : 0 si tout passe, 1 sinon.
param([string]$GameDir = $env:FT_GAME_DIR)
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

Write-Output '== bancs d''essai (C face à l''assembleur d''origine)'
$units = Join-Path $root 'build/windows-x86/Release/ft_unit_tests.exe'
if (Test-Path $units) {
    & $units | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { $failed += 'bancs d''essai' }
} else {
    Write-Output '  absents (build windows-x86)'
    $failed += 'bancs d''essai'
}

Write-Output '== harnais'
if ($GameDir -and (Test-Path $GameDir) -and (Test-Path $exe)) {
    $env:PYTHONIOENCODING = 'utf-8'
    [Console]::OutputEncoding = [Text.Encoding]::UTF8
    $harness = Join-Path $root 'tests/harness'
    foreach ($build in 'windows-x86', 'windows-x64') {
        $legacy = Join-Path $root "build/$build/Release/fun_tracks_legacy.exe"
        if (-not (Test-Path $legacy)) {
            Write-Output "  $build : jeu absent"
            $failed += "harnais $build"
            continue
        }
        foreach ($baseline in Get-ChildItem (Join-Path $harness 'baselines') -Filter *.txt) {
            $name = $baseline.BaseName
            Write-Output "  $build $name"
            python (Join-Path $harness 'run_scenario.py') (Join-Path $harness "scenarios/$name.txt") `
                --game $GameDir --output (Join-Path $root "build/harness-$build/$name") `
                --recomp $legacy `
                --baseline $baseline.FullName | Select-Object -Last 1 | ForEach-Object { "    $_" }
            if ($LASTEXITCODE -ne 0) { $failed += "harnais $build $name" }
        }
    }
} else {
    Write-Output '  ignoré : dossier du jeu absent (-GameDir ou FT_GAME_DIR)'
}

Write-Output '== lecture des fichiers en 32 et en 64 bits'
if ($GameDir -and (Test-Path $GameDir)) {
    & (Join-Path $PSScriptRoot 'check_asset_reading.ps1') -GameDir $GameDir
    if ($LASTEXITCODE -ne 0) { $failed += 'lecture des fichiers' }
} else {
    Write-Output '  ignoré : dossier du jeu absent (-GameDir ou FT_GAME_DIR)'
}

Write-Output '== carte des origines'
python (Join-Path $PSScriptRoot 'gen_origin_map.py') --check
if ($LASTEXITCODE -ne 0) { $failed += 'ORIGIN_MAP' } else { Write-Output '  à jour' }

Write-Output '== noms'
& (Join-Path $PSScriptRoot 'check_names.ps1') -Root $root
if ($LASTEXITCODE -ne 0) { $failed += 'noms' }

Write-Output '== documentation'
& (Join-Path $PSScriptRoot 'check_docs.ps1') -Root $root
if ($LASTEXITCODE -ne 0) { $failed += 'documentation' }

if ($failed) {
    Write-Output "ÉCHEC : $($failed -join ', ')"
    exit 1
}
Write-Output 'Tout passe.'
exit 0
