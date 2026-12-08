param(
    [ValidateSet('debug', 'asan', 'release')]
    [string]$Preset = 'debug',
    [switch]$Configure,
    [switch]$Run
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    $vsPath = & $vswhere -latest -products * `
        -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        -property installationPath
    if (-not $vsPath) { throw 'Visual Studio con gli strumenti C++ non trovato.' }

    $env:PATH = "$(Split-Path $vswhere);$env:PATH"

    Import-Module "$vsPath\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"
    Enter-VsDevShell -VsInstallPath $vsPath -SkipAutomaticLocation `
        -DevCmdArguments '-arch=x64 -host_arch=x64' | Out-Null
}

Set-Location $root
$buildDir = "out/build/$Preset"

if ($Configure -or -not (Test-Path "$buildDir/CMakeCache.txt")) {
    cmake --preset $Preset
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
}

cmake --build --preset $Preset
if ($LASTEXITCODE) { exit $LASTEXITCODE }

if ($Run) {
    Set-Location $buildDir
    ./raytracer.exe
    exit $LASTEXITCODE
}
