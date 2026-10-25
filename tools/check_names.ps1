# Refuse les entités anonymes et les noms interdits (CONVENTIONS.md, « Aucune entité anonyme »).
#
# Parcourt les .c, .cpp et .h de game/, render/, platform/, tests/ et legacy/. Les fichiers importés
# du decomp pas encore renommés sont listés dans docs/NAME_EXCEPTIONS.txt (un chemin ou motif par
# ligne) ; cette liste doit être vide à la fin de l'étape 4 du plan. Dans legacy/, la règle
# FtAddress32 attend l'étape 8 (adresses 32 bits remplacées par de vrais pointeurs).
# Code de sortie : 0 si rien n'est trouvé, 1 sinon.
param([string]$Root = (Split-Path -Parent $PSScriptRoot))

$rules = @(
    @{ Name = 'nom tiré d''une adresse (ObservedAbsoluteData, OpaqueZeroFillRegion)'; Pattern = 'ObservedAbsoluteData|OpaqueZeroFillRegion|ObservedDataBlock|ObservedInitializedBlock' },
    @{ Name = 'nom contenant une adresse hexadécimale'; Pattern = '\b[A-Za-z_]\w*?(?:_|By|Offset)(?:0x)?[0-9A-Fa-f]{6,8}\b|\b[A-Za-z_]\w*[a-z][0-9A-F]{6,8}\b' },
    @{ Name = 'donnée nommée à la façon du decomp (g_Ft..., au lieu de g_<module>_<nom>)'; Pattern = '\bg_[A-Z]\w*' },
    @{ Name = 'marqueur du decomp (à convertir en « Origine : »)'; Pattern = '//\s*(?:FUNCTION|GLOBAL|STUB|LIBRARY|ABI BRIDGE):\s*FUNWIN' },
    @{ Name = 'fonction nommée à la façon du decomp (ft_<module>_..., ou verbe_objet si static)'; Pattern = '^(?!.*\bFT_DLLIMPORT\b)(?!.*\b(?:DirectSoundCreate|DirectInput8Create|DirectDrawCreate|DirectPlayCreate)\b)(?!\s*(?:return|else|typedef|case|goto)\b)\s*(?:[A-Za-z_]\w*\s+(?:\*\s*)*){1,5}\**\s*(?!WinMain\b)[A-Z][a-z][A-Za-z0-9]*\s*\(' },
    @{ Name = 'accès par décalage brut (FT_LONG_AT, FT_DWORD_AT, ...)'; Pattern = '\bFT_(?:LONG|DWORD|WORD|BYTE|DOUBLE|FLOAT)_(?:AT|IN)\s*\(' },
    @{ Name = 'champ sans nom (field_XX, unknown_XX)'; Pattern = '\b(?:field|unknown|unk|pad)_[0-9A-Fa-f]+\b' },
    @{ Name = 'structure, union ou enum anonyme'; Pattern = '\b(?:struct|union|enum)\s*\{' },
    @{ Name = 'adresse rangée dans un entier (FtAddress32)'; Pattern = '\bFtAddress32\b' }
)

$exceptionsFile = Join-Path $Root 'docs/NAME_EXCEPTIONS.txt'
$exceptions = @()
if (Test-Path $exceptionsFile) {
    $exceptions = Get-Content $exceptionsFile | Where-Object { $_ -and -not $_.StartsWith('#') } | ForEach-Object { $_.Trim().Replace('\', '/') }
}

$found = 0
foreach ($dir in 'game', 'render', 'platform', 'tests', 'legacy') {
    $path = Join-Path $Root $dir
    if (-not (Test-Path $path)) { continue }
    foreach ($file in Get-ChildItem $path -Recurse -Include *.c, *.cpp, *.h) {
        $relative = $file.FullName.Substring($Root.Length + 1).Replace('\', '/')
        if ($exceptions | Where-Object { $relative -like $_ }) { continue }
        $lineNumber = 0
        foreach ($line in Get-Content $file.FullName) {
            $lineNumber++
            # Les commentaires d'origine citent le nom du decomp, par définition.
            if ($line -match 'Origine : 0x[0-9A-Fa-f]{8}') { continue }
            foreach ($rule in $rules) {
                if ($rule.Name -like '*FtAddress32*' -and $relative.StartsWith('legacy/')) { continue }
                if ($line -cmatch $rule.Pattern) {
                    Write-Output ("{0}:{1}: {2}: {3}" -f $relative, $lineNumber, $rule.Name, $line.Trim())
                    $found++
                }
            }
        }
    }
}
if ($found) {
    Write-Output "$found nom(s) interdit(s)."
    exit 1
}
Write-Output 'Noms : aucun nom interdit.'
exit 0
