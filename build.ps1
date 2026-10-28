param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
$buildDirectory = Join-Path $PSScriptRoot 'build'
$cmake = (Get-Command cmake -ErrorAction Stop).Source
$versionText = & $cmake --version
$cmakeVersion = [version]($versionText[0] -replace '^cmake version ', '')
if ($cmakeVersion -lt [version]'3.24') {
    throw 'The build script requires CMake 3.24 or newer (for --fresh).'
}

# Prefer the existing MinGW toolchain and bundled Ninja when available.
$ninja = Get-Command ninja -ErrorAction SilentlyContinue
$ninjaPath = Join-Path $PSScriptRoot 'tmp/tools/ninja.exe'
if ($ninja) { $ninjaPath = $ninja.Source }
$gcc = Get-Command gcc -ErrorAction SilentlyContinue
$gxx = Get-Command g++ -ErrorAction SilentlyContinue
$configureArguments = @('--fresh', '-S', $PSScriptRoot, '-B', $buildDirectory,
    "-DCMAKE_BUILD_TYPE=$Configuration")
if ($gcc -and $gxx -and (Test-Path -LiteralPath $ninjaPath)) {
    $configureArguments += @('-G', 'Ninja', "-DCMAKE_MAKE_PROGRAM=$ninjaPath",
        "-DCMAKE_C_COMPILER=$($gcc.Source)", "-DCMAKE_CXX_COMPILER=$($gxx.Source)")
}

# Recreate the cache so moving the project never leaves stale absolute paths.
& $cmake @configureArguments
if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }
& $cmake --build $buildDirectory --config $Configuration --parallel
if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
