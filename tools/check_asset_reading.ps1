# Contrôle de l'étape 8.4 du plan : les fichiers du jeu sont lus de la même façon en 32 et en 64 bits.
#
# ft_asset_dump (tests/assets/asset_dump.c) lit chaque fichier structuré du jeu avec les lecteurs de
# game/ et imprime une empreinte de toutes les valeurs lues ; ses sorties des builds windows-x86 et
# windows-x64 doivent être identiques ligne pour ligne, et aucun fichier ne doit être refusé.
#   powershell -File tools\check_asset_reading.ps1 -GameDir <dossier du jeu>   (ou FT_GAME_DIR)
# Les deux builds doivent être faits (cmake --build --preset windows-x86 et windows-x64).
# Code de sortie : 0 si tout concorde, 1 sinon.
param([string]$GameDir = $env:FT_GAME_DIR)
$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent $PSScriptRoot
if (-not $GameDir -or -not (Test-Path $GameDir)) {
    Write-Output 'Dossier du jeu absent : -GameDir ou FT_GAME_DIR.'
    exit 1
}
$tools = @{
    '32 bits' = Join-Path $root 'build/windows-x86/Release/ft_asset_dump.exe'
    '64 bits' = Join-Path $root 'build/windows-x64/Release/ft_asset_dump.exe'
}
foreach ($tool in $tools.Values) {
    if (-not (Test-Path $tool)) {
        Write-Output "  absent : $tool"
        exit 1
    }
}

$pattern = '\.(srf|msh|pos|plc|psq|tri|lft|cdp|btz|gst|pfm|pat|xi|wav)$'
$files = Get-ChildItem $GameDir -Recurse -File |
    Where-Object { $_.Name -match $pattern } |
    ForEach-Object { $_.FullName.Substring((Resolve-Path $GameDir).Path.Length + 1).Replace('\', '/') } |
    Sort-Object

$outputs = @{}
Push-Location $GameDir
foreach ($name in $tools.Keys) {
    $outputs[$name] = $files | & $tools[$name] '.'
}
Pop-Location

$failed = $false
$refused = $outputs['32 bits'] | Where-Object { $_ -match 'refusé|court|différents|illisible' }
if ($refused) {
    $refused | ForEach-Object { "  $_" }
    $failed = $true
}
$differences = Compare-Object $outputs['32 bits'] $outputs['64 bits']
if ($differences) {
    $differences | Select-Object -First 10 | ForEach-Object { "  $($_.SideIndicator) $($_.InputObject)" }
    $failed = $true
}
Write-Output "  $($files.Count) fichiers lus, $(($outputs['32 bits']).Count) empreintes"
if ($failed) {
    Write-Output '  ÉCHEC : lectures différentes ou fichiers refusés'
    exit 1
}
Write-Output '  mêmes valeurs lues en 32 et en 64 bits'
exit 0
