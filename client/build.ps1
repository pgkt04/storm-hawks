# Build, test and probe the native Win32 client offline; -Play then opens the isolated game.
[CmdletBinding()]
param( [string]$CMake, [string]$OutputRoot, [string]$BuildDir, [switch]$NoProbe, [switch]$Play )
$ErrorActionPreference = 'Stop'
. ( Join-Path $PSScriptRoot 'package.ps1' )

function Invoke-Tool( [string]$Tool, [string[]]$Arguments )
{
    & $Tool $Arguments | Out-Host
    Assert-That ( $LASTEXITCODE -eq 0 ) "$( Split-Path -Leaf $Tool ) failed with exit code $LASTEXITCODE"
}

function Build-Client( $Layout, [string]$Tool )
{
    Assert-Plain $Layout.App
    foreach ( $name in $Programs )
    {
        Assert-Plain ( Join-Path $Layout.Package $name )
    }
    Invoke-Tool $Tool '-S', $Layout.Source, '-B', $Layout.Build, '-G', 'Visual Studio 17 2022', '-A', 'Win32'
    Invoke-Tool $Tool '--build', $Layout.Build, '--config', 'Release', '--parallel', '6'
    $imports = Test-Package $Layout.Package
    $staged = Test-Staging $Layout.App
    foreach ( $name in @( Get-Leftovers $Layout.Package ) )
    {
        Write-Warning "Not part of this build, remove by hand: $( Join-Path $Layout.Package $name )"
    }
    Invoke-Tool ( Join-Path ( Split-Path -Parent $Tool ) 'ctest.exe' ) '--test-dir', $Layout.Build, '-C', 'Release', '--output-on-failure', '--no-tests=error'
    foreach ( $name in $imports.Keys )
    {
        Write-Host "$name imports $( $imports[ $name ] -join ' ' )"
    }
    Write-Host "Staged $( $staged.files ) data files, $( $staged.actors ) actor models"
}

$layout = Get-Layout $OutputRoot $BuildDir
Build-Client $layout ( Find-CMake $CMake )
if ( -not $NoProbe )
{
    $probe = Invoke-Launcher $layout.Launcher '--probe' 30
    Write-Host $probe.Output.TrimEnd()
    Assert-That ( $probe.Code -eq 0 -and $probe.Output.Contains( $Receipt ) ) 'The confinement probe failed'
    Write-Host "Ready: $( $layout.Launcher )"
}
if ( $Play )
{
    & $layout.Launcher
    Assert-That ( $LASTEXITCODE -eq 0 ) "The game stopped with exit code $LASTEXITCODE"
}
