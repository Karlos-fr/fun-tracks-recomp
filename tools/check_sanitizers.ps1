# Contrôle des détecteurs d'erreurs (étape 3 du plan) : build AddressSanitizer (MSVC) et build
# UndefinedBehaviorSanitizer (clang-cl), chacun rejoue tous les scénarios du harnais qui ont une
# référence ; toute alerte, tout arrêt avant la fin du scénario est un échec.
#   powershell -File tools\check_sanitizers.ps1 -GameDir <dossier du jeu>   (ou FT_GAME_DIR)
# Les traces de ces builds ne sont pas comparées aux références : l'instrumentation change le calcul
# des flottants, et la course dérive.
param([string]$GameDir = $env:FT_GAME_DIR)
$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root
if (-not $GameDir -or -not (Test-Path $GameDir)) {
    Write-Output 'Dossier du jeu absent : -GameDir ou FT_GAME_DIR.'
    exit 1
}
$env:PYTHONIOENCODING = 'utf-8'
$harness = Join-Path $root 'tests/harness'
$scenarios = Get-ChildItem (Join-Path $harness 'baselines') -Filter *.txt | ForEach-Object { $_.BaseName }
$failed = @()

Write-Output '== AddressSanitizer'
cmake --preset windows-x86-asan | Out-Null
cmake --build --preset windows-x86-asan 2>&1 | Out-Null
if ($LASTEXITCODE -ne 0) { $failed += 'asan (compilation)' }
# Runtime ASan 32 bits de Visual Studio, à côté du compilateur x86.
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -property installationPath
$asanDll = Get-ChildItem (Join-Path $vs 'VC\Tools\MSVC') -Recurse -Filter 'clang_rt.asan_dynamic-i386.dll' |
    Where-Object { $_.Directory.Name -eq 'x86' -and $_.Directory.Parent.Name -eq 'Hostx64' } |
    Select-Object -First 1
if (-not $asanDll) {
    Write-Output '  runtime ASan 32 bits introuvable (clang_rt.asan_dynamic-i386.dll)'
    exit 1
}
$env:PATH = "$($asanDll.DirectoryName);$env:PATH"
foreach ($name in $scenarios) {
    $output = Join-Path $root "build/sanitizers/asan/$name"
    $log = python (Join-Path $harness 'run_scenario.py') (Join-Path $harness "scenarios/$name.txt") `
        --game $GameDir --output $output `
        --recomp (Join-Path $root 'build/windows-x86-asan/RelWithDebInfo/fun_tracks_recomp.exe') 2>&1
    $exitCode = $LASTEXITCODE
    $alerts = ($log | Select-String 'ERROR: AddressSanitizer').Count
    if ($exitCode -ne 0) { $log | Select-Object -Last 3 | ForEach-Object { "    $_" } }
    Write-Output "  ${name} : $alerts alerte(s)"
    if ($exitCode -ne 0 -or $alerts -ne 0) { $failed += "asan $name" }
}

Write-Output '== UndefinedBehaviorSanitizer'
& (Join-Path $PSScriptRoot 'run_in_vcvars32.ps1') cmake --preset windows-x86-ubsan | Out-Null
& (Join-Path $PSScriptRoot 'run_in_vcvars32.ps1') cmake --build --preset windows-x86-ubsan 2>&1 | Out-Null
if ($LASTEXITCODE -ne 0) { $failed += 'ubsan (compilation)' }
foreach ($name in $scenarios) {
    $output = Join-Path $root "build/sanitizers/ubsan/$name"
    New-Item -ItemType Directory -Force $output | Out-Null
    $env:FT_UBSAN_LOG = Join-Path $output 'ubsan.log'
    Remove-Item $env:FT_UBSAN_LOG -ErrorAction SilentlyContinue
    python (Join-Path $harness 'run_scenario.py') (Join-Path $harness "scenarios/$name.txt") `
        --game $GameDir --output $output `
        --recomp (Join-Path $root 'build/windows-x86-ubsan/fun_tracks_recomp.exe') | Out-Null
    $reports = 0
    if (Test-Path $env:FT_UBSAN_LOG) { $reports = (Get-Content $env:FT_UBSAN_LOG).Count }
    Write-Output "  ${name} : $reports défaut(s) (détail : $env:FT_UBSAN_LOG, llvm-symbolizer)"
    if ($LASTEXITCODE -ne 0 -or $reports -ne 0) { $failed += "ubsan $name" }
}
# Bancs d'essai de l'étape 8 (le C réécrit, face à l'assembleur d'origine) sous UBSan aussi.
$output = Join-Path $root 'build/sanitizers/ubsan/bancs'
New-Item -ItemType Directory -Force $output | Out-Null
$env:FT_UBSAN_LOG = Join-Path $output 'ubsan.log'
Remove-Item $env:FT_UBSAN_LOG -ErrorAction SilentlyContinue
& (Join-Path $root 'build/windows-x86-ubsan/ft_unit_tests.exe') | Out-Null
$benchExit = $LASTEXITCODE
$reports = 0
if (Test-Path $env:FT_UBSAN_LOG) { $reports = (Get-Content $env:FT_UBSAN_LOG).Count }
Write-Output "  bancs d'essai : $reports défaut(s) (détail : $env:FT_UBSAN_LOG, llvm-symbolizer)"
if ($benchExit -ne 0 -or $reports -ne 0) { $failed += 'ubsan bancs' }

if ($failed) {
    Write-Output "ÉCHEC : $($failed -join ', ')"
    exit 1
}
Write-Output 'Aucune alerte.'
exit 0
