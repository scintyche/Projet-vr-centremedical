param(
    [ValidateSet('Debug','Release')] [string] $Configuration = 'Release',
    [string] $Archives,
    [string] $NKCode = (Join-Path $env:LOCALAPPDATA 'Programs/NKCode')
)

$ErrorActionPreference = 'Stop'
$racine = Split-Path -Parent $PSScriptRoot
$projet = if (Test-Path -LiteralPath (Join-Path $racine 'VR06.jenga')) { $racine } else { Join-Path $racine 'Sources' }
$jenga = Join-Path $NKCode 'tools/jenga.cmd'
if (!(Test-Path -LiteralPath $jenga)) { throw "Jenga absent : $jenga" }
if (!$Archives) {
    $bureau = [Environment]::GetFolderPath('DesktopDirectory')
    $dossier = Get-ChildItem -LiteralPath $bureau -Directory -Filter 'Nkentseu-kits-*-windows-x86_64-clang18-libcxx-statique' |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if (!$dossier) { throw 'Indiquer le dossier des ZIP Nkentseu avec -Archives.' }
    $Archives = $dossier.FullName
}
if (!(Test-Path -LiteralPath (Join-Path $projet 'VR06.jenga'))) { throw 'Sources VR-06 introuvables.' }

$cache = Join-Path ([IO.Path]::GetTempPath()) ('VR06-compilation-' + [Guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($cache) | Out-Null
Add-Type -AssemblyName System.IO.Compression.FileSystem
$anciensChemins = @{}
try {
    foreach ($module in 'NKXR','NKRenderer','NKCollision') {
        $zip = Get-ChildItem -LiteralPath $Archives -Filter "$module-*-windows-x86_64-clang18-libcxx-statique.zip" |
            Sort-Object LastWriteTime -Descending | Select-Object -First 1
        if (!$zip) { throw "Archive introuvable pour $module" }
        [IO.Compression.ZipFile]::ExtractToDirectory($zip.FullName, $cache, $true)
        $variable = "VR06_$($module.ToUpper())_KIT"
        $anciensChemins[$variable] = [Environment]::GetEnvironmentVariable($variable, 'Process')
        [Environment]::SetEnvironmentVariable($variable, (Join-Path $cache $module), 'Process')
    }
    Push-Location $projet
    try {
        & $jenga build --config $Configuration
        if ($LASTEXITCODE -ne 0) { throw "Jenga a échoué avec le code $LASTEXITCODE." }
        Write-Host "Programme : Build/Bin/$Configuration-Windows/CabinetFictif/CabinetFictif.exe"
    } finally { Pop-Location }
} finally {
    foreach ($variable in $anciensChemins.Keys) {
        [Environment]::SetEnvironmentVariable($variable, $anciensChemins[$variable], 'Process')
    }
}
