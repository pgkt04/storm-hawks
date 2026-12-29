# Synthetic edge cases for client\package.ps1: builds byte arrays only; starts and loads nothing.
$ErrorActionPreference = 'Stop'
. ( Join-Path $PSScriptRoot '..\..\client\package.ps1' )

$Rva = 0x1000
$Header = 0x58

function Set-Words( [byte[]]$Image, [int]$At, [uint32[]]$Words )
{
    foreach ( $word in $Words )
    {
        [BitConverter]::GetBytes( $word ).CopyTo( $Image, $At )
        $At += 4
    }
}

# A one-section PE32 image whose import tables name one ordinal per module.
function New-Program( [string[]]$Modules = @( 'KERNEL32.dll' ), [string[]]$Delayed = @(), [byte[]]$Extra = @(), [switch]$Exports )
{
    $body = New-Object Collections.Generic.List[byte]
    $put = {
        param( [byte[]]$data )
        while ( $body.Count % 4 ) { $body.Add( 0 ) }
        $at = $Rva + $body.Count
        $body.AddRange( $data )
        $at
    }
    $words = { param( [uint32[]]$values ) $values | ForEach-Object { [BitConverter]::GetBytes( $_ ) } }
    $rows = {
        param( [string[]]$names, [bool]$late )
        foreach ( $name in $names )
        {
            $text = & $put ( [Text.Encoding]::ASCII.GetBytes( $name ) + [byte]0 )
            $thunks = & $put ( [byte[]]@( & $words 2147483649, 0 ) )
            if ( $late ) { & $words 1, $text, 0, $thunks, $thunks, 0, 0, 0 } else { & $words $thunks, 0, 0, $text, $thunks }
        }
    }
    $table = & $put ( [byte[]]@( & $rows $Modules $false ) + ( New-Object byte[] 20 ) )
    $delay = 0
    if ( $Delayed ) { $delay = & $put ( [byte[]]@( & $rows $Delayed $true ) + ( New-Object byte[] 32 ) ) }
    [void]( & $put $Extra )
    $image = New-Object byte[] 0x200
    $image[ 0 ] = 0x4D; $image[ 1 ] = 0x5A
    Set-Words $image 60 0x40
    Set-Words $image 0x40 0x4550, 0x0001014C
    Set-Words $image 0x54 0x010200E0
    Set-Words $image $Header 0x10B
    Set-Words $image ( $Header + 28 ) 0x400000
    Set-Words $image ( $Header + 56 ) ( $Rva + $body.Count ), 0x200
    Set-Words $image ( $Header + 92 ) 16
    if ( $Exports ) { Set-Words $image ( $Header + 96 ) $Rva, 40 }
    Set-Words $image ( $Header + 96 + 8 ) $table, 40
    if ( $delay ) { Set-Words $image ( $Header + 96 + 13 * 8 ) $delay, 64 }
    [Text.Encoding]::ASCII.GetBytes( '.rdata' ).CopyTo( $image, $Header + 224 )
    Set-Words $image ( $Header + 232 ) $body.Count, $Rva, $body.Count, 0x200
    , [byte[]]( $image + $body.ToArray() )
}

function Assert-Refused( [string]$Pattern, [scriptblock]$Action )
{
    try { & $Action | Out-Null }
    catch
    {
        Assert-That ( "$_" -match $Pattern ) "refused for another reason: $_"
        return
    }
    throw "accepted, expected refusal: $Pattern"
}

function Assert-Same( $Actual, $Expected )
{
    Assert-That ( ( @( $Actual ) -join ' ' ) -ceq ( @( $Expected ) -join ' ' ) ) "expected '$( @( $Expected ) -join ' ' )', got '$( @( $Actual ) -join ' ' )'"
}

function Test-WindowsOnlyProgramIsAccepted
{
    $data = New-Program 'KERNEL32.dll', 'WINMM.dll' -Delayed 'dwmapi.dll'
    Assert-Same ( Get-Imports 'SkyClient.exe' $data ) 'dwmapi.dll', 'kernel32.dll', 'winmm.dll'
}

function Test-RuntimeAndNetworkLibrariesAreRefused
{
    foreach ( $library in 'python25.dll', 'msvcr71.dll', 'msvcrt.dll', 'vcruntime140.dll', 'msvcp140.dll', 'ucrtbase.dll',
                          'api-ms-win-crt-runtime-l1-1-0.dll', 'ws2_32.dll' )
    {
        $refusal = 'SkyClient\.exe depends on.*' + [regex]::Escape( $library )
        Assert-Refused $refusal { Get-Imports 'SkyClient.exe' ( New-Program 'KERNEL32.dll', $library.ToUpperInvariant() ) }
        Assert-Refused $refusal { Get-Imports 'SkyClient.exe' ( New-Program -Delayed $library ) }
    }
}

function Test-ExportedApiIsRefused
{
    Assert-Refused 'SkyGuard\.exe exports symbols' { Get-Imports 'SkyGuard.exe' ( New-Program -Exports ) }
}

function Test-LibraryLoadedByNameIsRefused
{
    $ascii = [Text.Encoding]::ASCII
    Assert-Refused 'depends on.*python25\.dll' { Get-Imports 'SkyClient.exe' ( New-Program -Extra $ascii.GetBytes( "`0python25.dll`0" ) ) }
    Assert-Refused 'depends on.*msvcr71\.dll' { Get-Imports 'SkyClient.exe' ( New-Program -Extra ( [Text.Encoding]::Unicode.GetBytes( "`0MSVCR71.dll`0" ) ) ) }
    Assert-Refused 'depends on.*winhttp\.dll' { Get-Imports 'SkyClient.exe' ( New-Program -Extra $ascii.GetBytes( "`0winhttp.dll`0" ) ) }
    # A guard may compare loaded module names with these prefixes. They name no file.
    $prefixes = $ascii.GetBytes( "`0python`0msvcr`0msvcp`0vcruntime`0ucrtbase`0api-ms-win-crt-`0kernel32.dll`0" )
    Assert-Same ( Get-Imports 'SkyClient.exe' ( New-Program -Extra $prefixes ) ) 'kernel32.dll'
}

function Test-LinkedInterpreterIsRefused
{
    foreach ( $marker in 'Py_Initialize', 'PYTHONHOME', 'Fatal Python error', '__builtin__' )
    {
        $extra = [Text.Encoding]::ASCII.GetBytes( "`0$marker`0" )
        Assert-Refused 'SkyClient\.exe still links a Python interpreter' { Get-Imports 'SkyClient.exe' ( New-Program -Extra $extra ) }
    }
}

function Test-WholePackageIsCheckedAndProfilesAreNotSearched
{
    $root = Join-Path ( [IO.Path]::GetTempPath() ) ( 'skyrace-package-' + [Guid]::NewGuid().ToString( 'N' ) )
    $save = { param( $name, [byte[]]$data )
        $path = Join-Path $root $name
        New-Item -ItemType Directory -Path ( Split-Path -Parent $path ) -Force | Out-Null
        [IO.File]::WriteAllBytes( $path, $data )
    }
    try
    {
        $plain = New-Program
        foreach ( $name in 'SkyRace.exe', 'app/SkyClient.exe', 'profile/private.dll' ) { & $save $name $plain }
        Assert-Refused 'Missing program.*SkyGuard\.exe' { Test-Package $root }
        & $save 'app/SkyGuard.exe' $plain
        $checked = Test-Package $root
        Assert-Same $checked.Keys 'SkyRace.exe', 'app/SkyClient.exe', 'app/SkyGuard.exe'
        Assert-Same $checked[ 'app/SkyClient.exe' ] 'kernel32.dll'
        Assert-Same $checked[ 'app/SkyGuard.exe' ] 'kernel32.dll'
        Assert-Same ( Get-Leftovers $root ) @()
        & $save 'app/python25.dll' $plain
        Assert-Same ( Get-Leftovers $root ) 'app/python25.dll'
        foreach ( $file in 'script.py', 'external.pyc', 'source.py.txt', 'plugin.pyd' )
        {
            & $save "app/data/$file" ( [Text.Encoding]::ASCII.GetBytes( 'not executable' ) )
        }
        & $save 'app/python-LICENSE.txt' ( [Text.Encoding]::ASCII.GetBytes( 'text' ) )
        Assert-Same ( Get-Leftovers $root ) 'app/data/external.pyc', 'app/data/plugin.pyd', 'app/data/script.py',
                                             'app/data/source.py.txt', 'app/python25.dll', 'app/python-LICENSE.txt'
        & $save 'app/SkyGuard.exe' ( New-Program 'python25.dll' )
        Assert-Refused 'SkyGuard\.exe' { Test-Package $root }
    }
    finally
    {
        Remove-Item -LiteralPath $root -Recurse -Force -ErrorAction SilentlyContinue
    }
}

function Test-StagedModelsAreComplete
{
    $app = Join-Path ( [IO.Path]::GetTempPath() ) ( 'skyrace-staging-' + [Guid]::NewGuid().ToString( 'N' ) )
    $data = Join-Path $app 'data'
    try
    {
        Assert-Refused 'No staged game data' { Test-Staging $app }
        New-Item -ItemType Directory -Path $data | Out-Null
        [IO.File]::WriteAllText( ( Join-Path $data 'actors.txt' ), "pilot`nbike`n" )
        [IO.File]::WriteAllText( ( Join-Path $data 'pilot.scene' ), 'model' )
        Assert-Refused 'not staged: bike' { Test-Staging $app }
        [IO.File]::WriteAllText( ( Join-Path $data 'bike.scene' ), 'model' )
        Assert-Same ( Test-Staging $app ).actors 2
        [IO.File]::WriteAllText( ( Join-Path $data 'actors.txt' ), "..\pilot`n" )
        Assert-Refused 'Invalid actor key' { Test-Staging $app }
    }
    finally
    {
        Remove-Item -LiteralPath $app -Recurse -Force -ErrorAction SilentlyContinue
    }
}

$cases = 'Test-WindowsOnlyProgramIsAccepted', 'Test-RuntimeAndNetworkLibrariesAreRefused', 'Test-ExportedApiIsRefused',
         'Test-LibraryLoadedByNameIsRefused', 'Test-LinkedInterpreterIsRefused',
         'Test-WholePackageIsCheckedAndProfilesAreNotSearched', 'Test-StagedModelsAreComplete'
foreach ( $case in $cases ) { & $case }
Write-Host "Passed: $( $cases.Count ) package checks"
