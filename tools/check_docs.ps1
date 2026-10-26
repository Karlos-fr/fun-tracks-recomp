# Contrôle de la documentation du code (CONVENTIONS.md, « Commentaires ») dans game/, render/ et platform/.
#
# Chaque fichier .c/.cpp/.h commence par un en-tête Doxygen avec @file et @brief ; chaque fonction et
# chaque globale déclarées dans un .h sont précédées d'un commentaire /** ... */ (ou suivies de
# /**< ... */) ; chaque fonction définie dans un .c/.cpp a un commentaire juste avant sa définition
# (la ligne « Origine : » seule ne suffit pas) ; les commentaires sont en français (heuristique : un commentaire où les mots anglais
# courants dominent est signalé). Tout le code du jeu est contrôlé depuis l'étape 8.5 du plan.
# Code de sortie : 0 si rien n'est trouvé, 1 sinon.
param([string]$Root = (Split-Path -Parent $PSScriptRoot))

$english = '\b(the|and|is|are|of|with|this|that|which|returns?|keeps?|original|when|from|into|only|each|must|before|after)\b'
$french = '\b(le|la|les|des|du|une|un|est|sont|avec|pour|dans|qui|que|chaque|avant|après|sans|par|au|aux)\b|[éèêàùçôî]'
$found = 0

function Report([string]$file, [int]$line, [string]$message) {
    Write-Output ("{0}:{1}: {2}" -f $file, $line, $message)
    $script:found++
}

foreach ($dir in 'game', 'render', 'platform') {
    $path = Join-Path $Root $dir
    if (-not (Test-Path $path)) { continue }
    foreach ($file in Get-ChildItem $path -Recurse -Include *.c, *.cpp, *.h) {
        $relative = $file.FullName.Substring($Root.Length + 1).Replace('\', '/')
        $text = [IO.File]::ReadAllText($file.FullName)
        $lines = $text -split "`r?`n"

        # En-tête de fichier.
        $head = ($lines | Select-Object -First 15) -join "`n"
        if ($head -notmatch '@file\s+' + [regex]::Escape($file.Name) -or $head -notmatch '@brief\s+\S') {
            Report $relative 1 "en-tête Doxygen absent ou incomplet (@file $($file.Name), @brief)"
        }

        # Entités publiques des en-têtes : un commentaire Doxygen juste avant (ou /**< après).
        if ($file.Extension -eq '.h') {
            for ($i = 0; $i -lt $lines.Count; $i++) {
                $line = $lines[$i]
                $isFunction = $line -match '^[A-Za-z_][\w \*]*\b(ft_\w+)\s*\(' -and $line -notmatch '^\s*(typedef|#|return)'
                $isGlobal = $line -match '^extern\s+[^()]*\b(g_\w+)\b'
                if (-not ($isFunction -or $isGlobal)) { continue }
                $name = $matches[1]
                if ($line -match '/\*\*<') { continue }
                $j = $i - 1
                while ($j -ge 0 -and $lines[$j].Trim() -eq '') { $j-- }
                if ($j -lt 0 -or $lines[$j] -notmatch '\*/\s*$') {
                    Report $relative ($i + 1) "entité publique sans commentaire Doxygen : $name"
                    continue
                }
                # Le commentaire qui finit en $j doit commencer par /**.
                $k = $j
                while ($k -ge 0 -and $lines[$k] -notmatch '/\*') { $k-- }
                if ($k -lt 0 -or $lines[$k] -notmatch '/\*\*') {
                    Report $relative ($i + 1) "commentaire de $name non Doxygen (/** ... */)"
                }
            }
        }

        # Définitions de fonctions des .c/.cpp : un commentaire juste avant (une ligne « Origine : »
        # seule ne compte pas ; le commentaire qui la précède alors, si).
        if ($file.Extension -ne '.h') {
            for ($i = 0; $i -lt $lines.Count; $i++) {
                $line = $lines[$i]
                if ($line -notmatch '^(?!(if|while|for|switch|return|else|do|typedef|struct|enum|union)\b)[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\(') { continue }
                if ($line.Split('(')[0] -match '=') { continue }
                $name = $matches[2]
                # Signature jusqu'à « { » sans « ; » avant.
                $j = $i; $signature = $line
                while ($signature -notmatch '[{;]' -and $j + 1 -lt $lines.Count -and $j - $i -lt 15) {
                    $j++; $signature += "`n" + $lines[$j]
                }
                $head = $signature.Split('{')[0]
                if ($signature -notmatch '\{' -or $head -match ';' -or $head.TrimEnd() -notmatch '\)$') { continue }
                $k = $i - 1
                $described = $false
                while ($true) {
                    while ($k -ge 0 -and $lines[$k].Trim() -eq '') { $k-- }
                    if ($k -lt 0 -or $lines[$k] -notmatch '\*/\s*$') { break }
                    $start = $k
                    while ($start -ge 0 -and $lines[$start] -notmatch '/\*') { $start-- }
                    if ($start -eq $k -and $lines[$k] -match 'Origine :') { $k = $start - 1; continue }
                    $described = $true
                    break
                }
                if (-not $described) {
                    Report $relative ($i + 1) "fonction sans commentaire : $name"
                }
            }
        }

        # Langue des commentaires.
        foreach ($comment in [regex]::Matches($text, '/\*.*?\*/|//[^\r\n]*', 'Singleline')) {
            $body = $comment.Value
            $englishCount = [regex]::Matches($body, $english, 'IgnoreCase').Count
            $frenchCount = [regex]::Matches($body, $french, 'IgnoreCase').Count
            if ($englishCount -ge 3 -and $englishCount -gt $frenchCount) {
                $line = ($text.Substring(0, $comment.Index) -split "`n").Count
                Report $relative $line 'commentaire en anglais (les commentaires sont en français)'
            }
        }
    }
}

if ($found -eq 0) {
    Write-Output 'Documentation : rien à signaler.'
    exit 0
}
Write-Output "$found défaut(s) de documentation."
exit 1
