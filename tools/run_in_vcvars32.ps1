# Lance une commande dans l'environnement 32 bits de Visual Studio (vcvars32.bat) : en-têtes,
# bibliothèques, ml.exe et link.exe x86. Sert au build clang-cl (preset windows-x86-ubsan).
#   powershell -File tools\run_in_vcvars32.ps1 cmake --preset windows-x86-ubsan
$Command = $args
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat'
# vcvars32.bat appelle vswhere.exe par le PATH.
$env:PATH = "$(Split-Path $vswhere);$env:PATH"
cmd /c "`"$vcvars`" >nul && set" | ForEach-Object {
    if ($_ -match '^([^=]+)=(.*)$') { Set-Item -Path "env:$($Matches[1])" -Value $Matches[2] }
}
$env:PATH = "$env:ProgramFiles\LLVM\bin;$env:PATH"
& $Command[0] $Command[1..($Command.Count - 1)]
exit $LASTEXITCODE
