param(
    [ValidateSet('Debug','Release')] [string] $Configuration = 'Debug',
    [string] $Kit = $env:VR06_R3D_KIT,
    [string] $NKCode = (Join-Path $env:LOCALAPPDATA 'Programs/NKCode')
)

$ErrorActionPreference = 'Stop'
$projet = Split-Path -Parent $PSScriptRoot
$jenga = Join-Path $NKCode 'tools/jenga.cmd'
if (!(Test-Path -LiteralPath $jenga -PathType Leaf)) { throw "Jenga absent : $jenga" }
if (!$Kit) {
    $Kit = Join-Path $projet 'Kits/R3D'
    if (!(Test-Path -LiteralPath $Kit -PathType Container)) {
        $Kit = Join-Path $env:LOCALAPPDATA 'Jenga/kits/R3D'
    }
}
$Kit = (Resolve-Path -LiteralPath $Kit).Path
if (!(Test-Path -LiteralPath (Join-Path $Kit 'R3D.jenga') -PathType Leaf)) {
    throw "Le dossier indiqué doit contenir R3D.jenga : $Kit"
}

$ancien = $env:VR06_R3D_KIT
Push-Location -LiteralPath $projet
try {
    $env:VR06_R3D_KIT = $Kit
    & $jenga build --config $Configuration
    if ($LASTEXITCODE -ne 0) { throw "Jenga a échoué : $LASTEXITCODE" }
    Write-Host "Build/Bin/$Configuration-Windows/CabinetFictif/CabinetFictif.exe"
} finally {
    $env:VR06_R3D_KIT = $ancien
    Pop-Location
}
