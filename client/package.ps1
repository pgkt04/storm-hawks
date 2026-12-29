# Shared by build.ps1 and check.ps1: static release checks that read bytes and never load an image.
Set-StrictMode -Version Latest

$Programs = 'SkyRace.exe', 'app/SkyClient.exe', 'app/SkyGuard.exe'
# Anything else must be linked in. A C runtime, an interpreter and every network library are absent on purpose.
$WindowsDlls = 'advapi32', 'd3d11', 'd3dcompiler_47', 'dwmapi', 'dxgi', 'gdi32', 'gdiplus', 'imm32', 'kernel32',
               'ole32', 'user32', 'userenv', 'winmm' | ForEach-Object { $_ + '.dll' }
# A name given to LoadLibrary never reaches the import table.
$ForeignDll = [regex]'(?i)(?:python\d|msvc[rp]|vcruntime|ucrtbase|concrt|api-ms-win-crt-|ws2_|wsock|winhttp|wininet|urlmon|mswsock|dnsapi|iphlpapi)[A-Za-z0-9_-]{0,40}\.dll'
# Text every statically linked CPython carries, whatever its version.
$Interpreter = [regex]'PYTHON(?:HOME|PATH)|Py_Initialize|Py(?:Eval|ThreadState|Import)_|Fatal Python error|__builtin__'
$Leftover = [regex]'(?i)(?:\.(?:dll|exe|pyd|py|pyc|pyo|pyw)|\.py\.txt|\.pyc\.bin)$|python'
$Receipt = 'zero network capabilities, no loopback exemption, one-process job, children blocked'

function Assert-That( [bool]$Condition, [string]$Message )
{
    if ( -not $Condition ) { throw $Message }
}

function Get-Layout( [string]$OutputRoot, [string]$BuildDir )
{
    $repo = Split-Path -Parent $PSScriptRoot
    $here = ( Get-Location ).ProviderPath
    if ( -not $OutputRoot ) { $OutputRoot = [IO.Path]::Combine( $repo, 'out' ) }
    if ( -not $BuildDir ) { $BuildDir = [IO.Path]::Combine( $here, $OutputRoot, 'build-client' ) }
    $build = [IO.Path]::GetFullPath( [IO.Path]::Combine( $here, $BuildDir ) ).TrimEnd( '\' )
    $root = [IO.Path]::GetDirectoryName( $build )
    # CMakeLists.txt stages the package beside its build tree, so a disposable output root isolates everything.
    $package = [IO.Path]::Combine( $root, 'client' )
    @{ Repo = $repo; Source = $PSScriptRoot; Build = $build; Package = $package; App = [IO.Path]::Combine( $package, 'app' )
       Checks = [IO.Path]::Combine( $root, 'checks' ); Launcher = [IO.Path]::Combine( $package, 'SkyRace.exe' ) }
}

function Find-CMake( [string]$Path )
{
    if ( $Path ) { return ( Resolve-Path -LiteralPath $Path ).ProviderPath }
    $installed = Get-Command cmake.exe -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ( $installed ) { return $installed.Path }
    # Visual Studio's CMake component is usually absent from the shell PATH.
    $tail = 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
    foreach ( $edition in @( Get-ChildItem -Directory ( Join-Path $env:ProgramFiles 'Microsoft Visual Studio\2022' ) -ErrorAction SilentlyContinue ) )
    {
        $candidate = Join-Path $edition.FullName $tail
        if ( Test-Path -LiteralPath $candidate -PathType Leaf ) { return $candidate }
    }
    throw 'Requires Windows with Visual Studio 2022 x86 tools; pass -CMake PATH'
}

# Neither the staged package nor any folder above it may be a link: the launcher grants access by path.
function Assert-Plain( [string]$Path )
{
    for ( $at = $Path; $at; $at = Split-Path -Parent $at )
    {
        $item = Get-Item -LiteralPath $at -Force -ErrorAction SilentlyContinue
        Assert-That ( -not $item -or -not ( $item.Attributes -band [IO.FileAttributes]::ReparsePoint ) ) "Refusing linked path: $at"
    }
}

function Get-Digest( [string]$Path )
{
    if ( -not ( Test-Path -LiteralPath $Path -PathType Leaf ) ) { return $null }
    ( Get-FileHash -LiteralPath $Path -Algorithm SHA256 ).Hash.ToLowerInvariant()
}

function Read-Image( [string]$Name, [byte[]]$Bytes )
{
    Assert-That ( $Bytes.Length -gt 0x40 -and $Bytes[ 0 ] -eq 0x4D -and $Bytes[ 1 ] -eq 0x5A ) "$Name is not an executable"
    $pe = [BitConverter]::ToInt32( $Bytes, 0x3C )
    Assert-That ( $pe -gt 0 -and $pe + 0x18 + 0xE0 -le $Bytes.Length -and [BitConverter]::ToUInt32( $Bytes, $pe ) -eq 0x4550 ) "$Name has no PE header"
    $optional = $pe + 24
    Assert-That ( [BitConverter]::ToUInt16( $Bytes, $pe + 4 ) -eq 0x14C -and [BitConverter]::ToUInt16( $Bytes, $optional ) -eq 0x10B ) "$Name is not a 32-bit x86 image"
    $count = [BitConverter]::ToUInt16( $Bytes, $pe + 6 )
    $table = $optional + [BitConverter]::ToUInt16( $Bytes, $pe + 20 )
    Assert-That ( $count -gt 0 -and $table + 40 * $count -le $Bytes.Length ) "$Name has a truncated section table"
    $sections = foreach ( $i in 0..( $count - 1 ) )
    {
        $at = $table + 40 * $i
        @{ Size = [BitConverter]::ToUInt32( $Bytes, $at + 8 ); Address = [BitConverter]::ToUInt32( $Bytes, $at + 12 )
           Raw = [BitConverter]::ToUInt32( $Bytes, $at + 16 ); File = [BitConverter]::ToUInt32( $Bytes, $at + 20 ) }
    }
    # Address of each data directory: 0 exports, 1 imports, 13 delayed imports.
    $present = [BitConverter]::ToUInt32( $Bytes, $optional + 92 )
    $directories = foreach ( $i in 0..15 )
    {
        if ( $i -lt $present ) { [BitConverter]::ToUInt32( $Bytes, $optional + 96 + 8 * $i ) } else { [uint32]0 }
    }
    @{ Name = $Name; Bytes = $Bytes; Sections = @( $sections ); Directories = @( $directories )
       Base = [BitConverter]::ToUInt32( $Bytes, $optional + 28 ) }
}

function Get-FileOffset( $Image, [uint32]$Address, [int]$Size )
{
    foreach ( $section in $Image.Sections )
    {
        $delta = [int64]$Address - $section.Address
        if ( $delta -ge 0 -and $delta + $Size -le $section.Raw )
        {
            $at = $section.File + $delta
            Assert-That ( $at + $Size -le $Image.Bytes.Length ) "$( $Image.Name ) has a truncated section"
            return [int]$at
        }
    }
    throw "$( $Image.Name ) has an import table outside its file"
}

function Get-ImageString( $Image, [uint32]$Address )
{
    $start = Get-FileOffset $Image $Address 1
    $end = [Array]::IndexOf( $Image.Bytes, [byte]0, $start )
    Assert-That ( $end -gt $start -and $end - $start -lt 260 ) "$( $Image.Name ) has an unterminated module name"
    [Text.Encoding]::ASCII.GetString( $Image.Bytes, $start, $end - $start ).ToLowerInvariant()
}

# Both the ordinary and the delay-load table: a delayed DLL is still a dependency.
function Get-ImportedModules( $Image )
{
    $bytes = $Image.Bytes
    $table = $Image.Directories[ 1 ]
    for ( $row = $table; $table; $row += 20 )
    {
        $at = Get-FileOffset $Image $row 20
        $name = [BitConverter]::ToUInt32( $bytes, $at + 12 )
        if ( -not $name -and -not [BitConverter]::ToUInt32( $bytes, $at ) -and -not [BitConverter]::ToUInt32( $bytes, $at + 16 ) ) { break }
        Get-ImageString $Image $name
    }
    $table = $Image.Directories[ 13 ]
    for ( $row = $table; $table; $row += 32 )
    {
        $at = Get-FileOffset $Image $row 32
        $name = [BitConverter]::ToUInt32( $bytes, $at + 4 )
        if ( -not $name ) { break }
        # Attribute bit 0 clear: the linker stored virtual addresses, not RVAs.
        if ( -not ( [BitConverter]::ToUInt32( $bytes, $at ) -band 1 ) ) { $name -= $Image.Base }
        Get-ImageString $Image $name
    }
}

function Get-Imports( [string]$Name, [byte[]]$Bytes )
{
    $image = Read-Image $Name $Bytes
    Assert-That ( -not $image.Directories[ 0 ] ) "$Name exports symbols; the client is one private program"
    $used = @( Get-ImportedModules $image | Sort-Object -Unique )
    $texts = [Text.Encoding]::GetEncoding( 28591 ).GetString( $Bytes ), [Text.Encoding]::Unicode.GetString( $Bytes )
    $named = @( $texts | ForEach-Object { $ForeignDll.Matches( $_ ) } | ForEach-Object { $_.Value.ToLowerInvariant() } )
    $foreign = @( $used + $named | Where-Object { $WindowsDlls -notcontains $_ } | Sort-Object -Unique )
    Assert-That ( -not $foreign ) "$Name depends on a DLL outside Windows: $( $foreign -join ', ' )"
    $embedded = @( $texts | ForEach-Object { $Interpreter.Matches( $_ ) } | ForEach-Object { $_.Value } | Sort-Object -Unique )
    Assert-That ( -not $embedded ) "$Name still links a Python interpreter: $( $embedded -join ', ' )"
    $used
}

# Executables, scripts and interpreter files this build does not produce. Never looks inside a profile.
function Get-Leftovers( [string]$Package )
{
    if ( -not ( Test-Path -LiteralPath $Package ) ) { return }
    $files = @( Get-ChildItem -LiteralPath $Package -File -Force ) +
             @( Get-ChildItem -LiteralPath ( Join-Path $Package 'app' ) -File -Force -Recurse -ErrorAction SilentlyContinue )
    $files | ForEach-Object { $_.FullName.Substring( $Package.Length + 1 ).Replace( '\', '/' ) } |
        Where-Object { $Leftover.IsMatch( $_ ) -and $Programs -notcontains $_ } | Sort-Object
}

# Staged game data is plain files only, and every listed model was staged with it.
function Test-Staging( [string]$App )
{
    $data = Join-Path $App 'data'
    Assert-That ( Test-Path -LiteralPath $data -PathType Container ) "No staged game data: $data"
    $entries = @( Get-ChildItem -LiteralPath $App -Force -Recurse )
    $linked = @( $entries | Where-Object { $_.Attributes -band [IO.FileAttributes]::ReparsePoint } )
    Assert-That ( -not $linked ) "Refusing linked game data: $( ( $linked | ForEach-Object { $_.FullName } ) -join ', ' )"
    $list = Join-Path $data 'actors.txt'
    Assert-That ( Test-Path -LiteralPath $list -PathType Leaf ) 'Staged data has no actors.txt'
    $keys = @( ( Get-Content -LiteralPath $list -Raw ) -split '\s+' | Where-Object { $_ } )
    Assert-That ( $keys.Count -gt 0 ) 'No actors staged'
    foreach ( $key in $keys )
    {
        Assert-That ( $key -cmatch '^[a-z0-9_]{1,64}$' ) "Invalid actor key: $key"
        Assert-That ( Test-Path -LiteralPath ( Join-Path $data "$key.scene" ) -PathType Leaf ) "Actor model was not staged: $key"
    }
    @{ files = @( $entries | Where-Object { -not $_.PSIsContainer } ).Count; actors = $keys.Count }
}

function Test-Package( [string]$Package )
{
    Assert-Plain ( Join-Path $Package 'app' )
    $imports = [ordered]@{}
    foreach ( $name in $Programs )
    {
        $path = Join-Path $Package $name
        Assert-Plain $path
        Assert-That ( Test-Path -LiteralPath $path -PathType Leaf ) "Missing program: $path"
        $imports[ $name ] = @( Get-Imports $name ( [IO.File]::ReadAllBytes( $path ) ) )
    }
    $imports
}

# Returns the exit code and combined console output; the launcher's own job ends the game if this times out.
function Invoke-Launcher( [string]$Launcher, [string]$Option, [int]$Seconds )
{
    $start = New-Object Diagnostics.ProcessStartInfo $Launcher, $Option
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    $start.WorkingDirectory = Split-Path -Parent $Launcher
    $process = [Diagnostics.Process]::Start( $start )
    try
    {
        $output = $process.StandardOutput.ReadToEndAsync()
        $errors = $process.StandardError.ReadToEndAsync()
        if ( -not $process.WaitForExit( $Seconds * 1000 ) )
        {
            $process.Kill()
            throw "SkyRace.exe $Option did not finish within $Seconds seconds"
        }
        $process.WaitForExit()
        @{ Code = $process.ExitCode; Output = $output.Result + $errors.Result }
    }
    finally
    {
        $process.Dispose()
    }
}
