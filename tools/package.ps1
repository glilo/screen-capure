# Prepara dist\Patchcast: una carpeta que se copia a otro PC y funciona sin instalar nada.
# Antes hay que compilar en Release x64.
$ErrorActionPreference = 'Stop'

$root   = Split-Path $PSScriptRoot -Parent
$build  = Join-Path $root 'x64\Release'
$dist   = Join-Path $root 'dist\Patchcast'
$deploy = 'C:\Qt\6.8.0\msvc2022_64\bin\windeployqt.exe'

if (-not (Test-Path "$build\Patchcast.exe")) { throw 'Falta x64\Release\Patchcast.exe. Compila en Release x64.' }

# Empezar de cero, para no arrastrar archivos viejos
if (Test-Path $dist) { Remove-Item $dist -Recurse -Force }
New-Item $dist -ItemType Directory | Out-Null

# 1. La app, con las DLL de FFmpeg y NDI que la compilacion deja a su lado
Copy-Item "$build\Patchcast.exe", "$build\*.dll" $dist

# 2. Qt
& $deploy --release --no-translations --no-compiler-runtime --no-opengl-sw --no-system-d3d-compiler "$dist\Patchcast.exe" | Out-Null
if ($LASTEXITCODE -ne 0) { throw 'windeployqt ha fallado.' }

# 3. Las librerias de Visual C++
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -property installationPath
$crt = Get-ChildItem "$vs\VC\Redist\MSVC\*\x64\Microsoft.VC143.CRT" -Directory | Select-Object -Last 1
if (-not $crt) { throw 'No se encuentran las librerias de Visual C++.' }
Copy-Item "$($crt.FullName)\*.dll" $dist

$size = (Get-ChildItem $dist -Recurse -File | Measure-Object Length -Sum).Sum / 1MB
Write-Output ("Listo: {0} ({1:N0} MB)" -f $dist, $size)
