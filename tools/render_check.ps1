# Banc d'essai du rendu 3D (docs/RECOMP_LAYER_PLAN.md, étape 0) : rejoue tests/render en WebGPU 3D et
# compare les captures aux références de build/render_check/refs ; -Stress n enchaîne n courses.
#   powershell -File tools\render_check.ps1 -GameDir <dossier du jeu> [-Update] [-Only <scénario>] [-Stress <n>]
param(
    [string]$GameDir = $env:FT_GAME_DIR,
    [switch]$Update,
    [string]$Only,
    [int]$Stress = 0
)
if (-not $GameDir) { throw "Dossier du jeu absent : -GameDir ou FT_GAME_DIR." }
$arguments = @("$PSScriptRoot\..\tests\render\render_check.py", "--game", $GameDir)
if ($Update) { $arguments += "--update" }
if ($Only) { $arguments += @("--only", $Only) }
if ($Stress -gt 0) { $arguments += @("--stress", "$Stress") }
& python @arguments
exit $LASTEXITCODE
