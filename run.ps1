param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
& (Join-Path $PSScriptRoot 'build.ps1') -Configuration $Configuration
$executable = Join-Path $PSScriptRoot "build/$Configuration/OpenGLStarter.exe"
if (-not (Test-Path -LiteralPath $executable)) {
    $executable = Join-Path $PSScriptRoot 'build/OpenGLStarter.exe'
}
& $executable
if ($LASTEXITCODE -ne 0) { throw "The application exited with code $LASTEXITCODE." }
