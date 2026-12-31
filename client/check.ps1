# Build and exercise the native client in a disposable folder, using only its isolated test pilot.
[CmdletBinding()]
param( [string]$CMake, [string]$OutputRoot, [string]$BuildDir, [switch]$SkipBuild )
$ErrorActionPreference = 'Stop'
. ( Join-Path $PSScriptRoot 'package.ps1' )

$Captures = @{
    menu     = 'splash', 'paused', 'quit'
    ghost    = 'leaderboard', 'ghost'
    smoke    = 'controls', 'turn', 'walk', 'bike', 'boost-turn', 'deploy', 'flight-turn', 'flight', 'retract', 'home'
    race     = 'race', 'result', 'crystal'
    rivals   = 'townsfolk', 'talk', 'grid', 'rivals-3', 'rivals-4', 'rivals-result'
    cave     = 'cave-countdown', 'cave-race', 'tunnel', 'cave-result', 'returned'
    abandon  = 'menu', 'world', 'screenshot', 'mounting', 'debug-render', 'debug-actors', 'debug-race',
               'loading-quit', 'countdown', 'abandoned', 'flight-quit'
    features = 'roster', 'creator', 'human-face', 'merb-face', 'wallop-face', 'wallop-turn', 'wallop-bald',
               'wallop-female', 'merb-female', 'merb-turn',
               'merb-equipped', 'wallop-creator', 'wallop-walk', 'wallop-bike', 'wallop-flight-turn', 'wallop-flight',
               'merb-walk', 'merb-bike', 'merb-flight-turn', 'merb-flight', 'new-pilot', 'inventory', 'shop', 'community', 'trade', 'town-actions', 'wave',
               'walking', 'times', 'console', 'kit-saharr', 'kit-walk', 'kit-course', 'restored-town'
    saved    = 'reload-gear', 'kit-drive', 'kit-pickup', 'kit-finish', 'kit-return'
}
$Hub = 'saharr_test_2'
$FrameLine = [regex]( '^t=(?<t>\S+) (?<mode>[^ ]*) (?<space>[^ ]*) (?<vehicle>[^ ]*) pilot=(?<pilot>.*?) gold=(?<gold>-?\d+)' +
                      ' position=(?<x>[^, ]+),(?<y>[^, ]+),(?<z>[^, ]+) yaw=(?<yaw>\S+) speed=(?<speed>\S+)' +
                      ' lap=(?<lap>-?\d+)/(?<laps>-?\d+) target=(?<target>-?\d+) actors=(?<actors>\d+) ?(?<tail>.*)$' )
$TrialLine = [regex]'(?m)^Trial track=(\d+) laps=(\d+) seconds=([0-9.]+) crystals=(\d+) boosts=(\d+) before=(-?\d+) after=(-?\d+)$'
$GateLine = [regex]'(?m)^Gate (-?\d+)$'
$PlaceLine = [regex]'(?m)^Rivals place=(\d+) of=(\d+) finished=(\d+)$'
$GoldField = [regex]',?\s*u?[''"]gold[''"]\s*:\s*(\d+)L?'

function Get-Stamp( [string]$Folder, [string]$Name )
{
    $item = Get-Item -LiteralPath ( Join-Path $Folder $Name ) -Force -ErrorAction SilentlyContinue
    if ( $item ) { $item.LastWriteTimeUtc.Ticks }
}

function ConvertTo-Number( [string]$Text )
{
    $value = 0.0
    $parsed = [double]::TryParse( $Text, [Globalization.NumberStyles]::Float, [Globalization.CultureInfo]::InvariantCulture, [ref]$value )
    Assert-That ( $parsed -and -not [double]::IsNaN( $value ) -and -not [double]::IsInfinity( $value ) ) "Frame value is not a finite number: $Text"
    $value
}

# A 32-bit framebuffer dump of the right size that is not one flat colour.
function Get-Capture( [string]$Folder, [string]$Name )
{
    $data = [IO.File]::ReadAllBytes( ( Join-Path $Folder "$Name.bmp" ) )
    Assert-That ( $data.Length -gt 54 -and $data[ 0 ] -eq 0x42 -and $data[ 1 ] -eq 0x4D ) "invalid framebuffer capture: $Name"
    $offset = [BitConverter]::ToUInt32( $data, 10 )
    $width = [BitConverter]::ToInt32( $data, 18 )
    $height = [Math]::Abs( [BitConverter]::ToInt32( $data, 22 ) )
    Assert-That ( $width -gt 0 -and $height -gt 0 -and $data.Length -eq [int64]$width * $height * 4 + $offset ) "invalid framebuffer capture: $Name"
    $seen = New-Object bool[] 256
    $levels = 0
    for ( $i = [int]$offset; $i -lt $data.Length; $i += 101 )
    {
        if ( -not $seen[ $data[ $i ] ] ) { $seen[ $data[ $i ] ] = $true; ++$levels }
    }
    Assert-That ( $levels -gt 32 ) "flat framebuffer: $Name"
    $sha = [Security.Cryptography.SHA256]::Create()
    try { [BitConverter]::ToString( $sha.ComputeHash( $data ) ).Replace( '-', '' ).ToLowerInvariant() }
    finally { $sha.Dispose() }
}

# The frames the game described in its own log, in order.
function Read-Frames( [string]$Mode, [string]$Session )
{
    $frames = foreach ( $line in $Session -split "`n" )
    {
        $found = $FrameLine.Match( $line )
        if ( -not $found.Success ) { continue }
        $field = $found.Groups
        [pscustomobject]@{
            Time = ConvertTo-Number $field[ 't' ].Value; Mode = $field[ 'mode' ].Value; Space = $field[ 'space' ].Value
            Vehicle = $field[ 'vehicle' ].Value; Pilot = $field[ 'pilot' ].Value; Gold = [int64]$field[ 'gold' ].Value
            X = ConvertTo-Number $field[ 'x' ].Value; Y = ConvertTo-Number $field[ 'y' ].Value; Z = ConvertTo-Number $field[ 'z' ].Value
            Speed = ConvertTo-Number $field[ 'speed' ].Value; Lap = [int]$field[ 'lap' ].Value; Laps = [int]$field[ 'laps' ].Value
            Target = [int]$field[ 'target' ].Value; Actors = [int]$field[ 'actors' ].Value; Tail = $field[ 'tail' ].Value
        }
    }
    $frames = @( $frames )
    Assert-That ( $frames.Count -gt 0 ) "${Mode}: the session logged no frame"
    $frames
}

function Get-Travel( $Frames )
{
    $total = 0.0
    for ( $i = 1; $i -lt $Frames.Count; ++$i )
    {
        $from, $to = $Frames[ $i - 1 ], $Frames[ $i ]
        $total += [Math]::Sqrt( [Math]::Pow( $to.X - $from.X, 2 ) + [Math]::Pow( $to.Y - $from.Y, 2 ) + [Math]::Pow( $to.Z - $from.Z, 2 ) )
    }
    $total
}

function Get-Values( $Frames, [string]$Property )
{
    @( $Frames | ForEach-Object { $_.$Property } | Sort-Object -Unique )
}

# Each purse shown once a pilot is in play, in order, without repeats.
function Get-Purses( $Frames )
{
    $last = $null
    $purses = foreach ( $frame in $Frames | Where-Object { $_.Mode -ne 'menu' } )
    {
        if ( $frame.Gold -ne $last ) { $last = $frame.Gold; $last }
    }
    $purses -join ' '
}

function Save-Observed( [string]$Mode, $Frames )
{
    $observed = [ordered]@{
        frames = $Frames.Count; modes = Get-Values $Frames 'Mode'; spaces = Get-Values $Frames 'Space'
        vehicles = Get-Values $Frames 'Vehicle'; pilots = Get-Values $Frames 'Pilot'; gold = Get-Values $Frames 'Gold'
        travelled = [Math]::Round( ( Get-Travel $Frames ), 2 ); last = $Frames[ -1 ]
    }
    [IO.File]::WriteAllText( ( Join-Path $layout.Checks "observed-$Mode.json" ), ( $observed | ConvertTo-Json -Depth 4 ) + "`n", [Text.Encoding]::ASCII )
}

# Start one confined session and return what it wrote: the probe text, or the frames of client.log.
function Invoke-Mode( [string]$Mode, [string]$Folder = $saves )
{
    $names = @( $Captures[ $Mode ] | Where-Object { $_ } )
    $log = 'client.log'
    if ( $Mode -eq 'probe' ) { $log = 'probe.txt' }
    $written = @( $log ) + @( $names | ForEach-Object { "$_.bmp" } )
    $before = @{}
    foreach ( $name in $written + 'python.log' ) { $before[ $name ] = Get-Stamp $Folder $name }
    $run = Invoke-Launcher $layout.Launcher "--$Mode" 190
    [IO.File]::WriteAllText( ( Join-Path $layout.Checks "launcher-$Mode.log" ), $run.Output )
    $copy = Join-Path $layout.Checks ( [IO.Path]::GetFileNameWithoutExtension( $log ) + "-$Mode.log" )
    if ( ( Get-Stamp $Folder $log ) -ne $before[ $log ] ) { Copy-Item -LiteralPath ( Join-Path $Folder $log ) $copy -Force }
    Assert-That ( $run.Code -eq 0 ) "${Mode}: launcher failed; see $Folder and $( $layout.Checks )"
    Assert-That ( $run.Output.Contains( $Receipt ) ) 'missing isolation receipt'
    Assert-That ( ( Get-Stamp $Folder 'python.log' ) -eq $before[ 'python.log' ] ) "${Mode}: the client wrote a Python log"
    foreach ( $name in $written )
    {
        $stamp = Get-Stamp $Folder $name
        Assert-That ( $null -ne $stamp -and $stamp -ne $before[ $name ] ) "${Mode}: missing or stale $name"
    }
    $text = [IO.File]::ReadAllText( $copy ).Replace( "`r`n", "`n" )
    if ( $Mode -eq 'probe' )
    {
        Assert-That ( $text.Contains( "AppContainer=1 capabilities=0 child_processes=disabled job=1`n" ) -and
                      $text.Contains( "runtime=read-only private_save=writable gameplay=native`n" ) -and
                      $text -notmatch '(?i)python|interpreter|source_modules' ) 'native confinement probe failed'
        return $text
    }
    Assert-That ( $text.EndsWith( "Session complete`n" ) -and $text.Contains( 'Private AppContainer;' ) -and
                  $text -notmatch '(?m)^Stopped: ' ) "${Mode}: client not complete"
    foreach ( $name in $names ) { $captured[ $name ] = Get-Capture $Folder $name }
    $frames = @( Read-Frames $Mode $text )
    Save-Observed $Mode $frames
    Write-Host "Passed: $Mode"
    @{ Text = $text; Frames = $frames }
}

# The saved test pilot: every recorded purse and the record with its purse left out.
function Get-Pilot
{
    $path = Join-Path $saves 'player.dat'
    if ( -not ( Test-Path -LiteralPath $path -PathType Leaf ) ) { return $null }
    $text = [IO.File]::ReadAllText( $path, [Text.Encoding]::ASCII )
    $gold = @( $GoldField.Matches( $text ) | ForEach-Object { [int64]$_.Groups[ 1 ].Value } | Sort-Object -Unique )
    @{ Gold = $gold; Character = $GoldField.Replace( $text, '' ) -replace '(?<=[{\[(])\s*,\s*' }
}

function Assert-InHub( [string]$Mode, $Frame, [int64]$Gold )
{
    Assert-That ( $Frame.Mode -eq 'world' -and $Frame.Space -eq $Hub -and $Frame.Gold -eq $Gold ) "${Mode}: did not end in town with $Gold gold: $( $Frame | ConvertTo-Json -Compress )"
}

function Test-Race( [string]$Track, $Run, [int64]$Balance )
{
    $cave = $Track -eq 'cave'
    $laps = 2
    $thresholds = 60, 75, 90
    if ( $cave ) { $laps = 1; $thresholds = 45, 60, 75 }
    $racing = @( $Run.Frames | Where-Object { $_.Mode -eq 'race' } )
    Assert-That ( $racing.Count -gt 0 -and ( @( $racing | Where-Object { $_.Space -eq 'cave_track' } ).Count -gt 0 ) -eq $cave ) 'incorrect course'
    Assert-That ( -not @( $racing | Where-Object { $_.Laps -ne $laps } ) ) 'incorrect lap count'
    $gates = @( $GateLine.Matches( $Run.Text ) | ForEach-Object { [int]$_.Groups[ 1 ].Value } | Where-Object { $_ -ge 0 } )
    $expected = @( 0, 1, 2 ) * $laps + 0
    Assert-That ( ( $gates -join ' ' ) -eq ( $expected -join ' ' ) ) "missing waypoint crossing: $( $gates -join ' ' )"
    $trials = $TrialLine.Matches( $Run.Text )
    Assert-That ( $trials.Count -eq 1 ) 'expected exactly one validated trial'
    $field = $trials[ 0 ].Groups
    $seconds = ConvertTo-Number $field[ 3 ].Value
    $crystals, $boosts = [int]$field[ 4 ].Value, [int]$field[ 5 ].Value
    $before, $after = [int64]$field[ 6 ].Value, [int64]$field[ 7 ].Value
    $credit = $after - $before
    Assert-That ( [int]$field[ 1 ].Value -eq [int]$cave -and [int]$field[ 2 ].Value -eq $laps ) 'trial names another course'
    # The driver steps 60 frames a second and logs one of them: a clock that outran the simulation shows here.
    Assert-That ( $seconds -gt 0 -and $racing.Count -ge [Math]::Floor( $seconds ) - 2 ) "finish time $seconds is not backed by $( $racing.Count ) race frames"
    Assert-That ( ( Get-Travel $racing ) -gt 100 ) 'the race was not ridden'
    $finish = @( $Run.Frames | Where-Object { $_.Mode -eq 'results' -and $_.Tail.StartsWith( 'FINISH!' ) } )
    Assert-That ( $finish.Count -gt 0 -and -not $Run.Text.Contains( 'GAVE UP' ) ) 'finish not observed'
    $purses = Get-Purses $Run.Frames
    Assert-That ( $purses -eq "$before $after" -and $finish[ -1 ].Gold -eq $after ) "purse changed other than by one reward: $purses"
    Assert-That ( $before -eq $Balance -and $credit -gt 0 ) 'reward or starting balance changed'
    Assert-InHub $Track $Run.Frames[ -1 ] $after
    $pilot = Get-Pilot
    Assert-That ( $pilot -and ( $pilot.Gold -join ' ' ) -eq "$after" ) 'saved reward differs'
    if ( $character ) { Assert-That ( $pilot.Character -ceq $character ) 'saved appearance or inventory differs' }
    $placement = ( 100, 75, 50, 25 )[ @( $thresholds | Where-Object { $seconds -ge $_ } ).Count ]
    if ( $Track -eq 'rivals' )
    {
        $place = $PlaceLine.Match( $Run.Text ).Groups
        Assert-That ( $place[ 2 ].Value -eq '6' -and [int]$place[ 3 ].Value -ge 1 ) 'the rivals did not take part'
        $placement = 25
        if ( [int]$place[ 1 ].Value -lt 4 ) { $placement = ( 100, 75, 50 )[ [int]$place[ 1 ].Value - 1 ] }
    }
    Assert-That ( $credit -eq $placement + $crystals * 10 + $boosts * 5 ) 'incorrect placement or pickup payout'
    Set-Variable -Scope Script -Name character -Value $pilot.Character
    [ordered]@{ laps = $laps; target_sequence = $gates; seconds = $seconds; crystals = $crystals; boosts = $boosts
                before = $before; after = $after; credited = $credit; race_frames = $racing.Count }
}

# Three forfeits, each ending on the unpaid result and each followed by the town.
function Test-Forfeits( $Run, [int64]$Balance )
{
    $quits = 0
    $returns = 0
    $pending = $false
    foreach ( $frame in $Run.Frames )
    {
        $quit = $frame.Mode -eq 'results' -and $frame.Tail.Contains( 'GAVE UP No gold awarded' )
        if ( $quit -and -not $pending ) { ++$quits }
        if ( $pending -and $frame.Mode -eq 'world' -and $frame.Space -eq $Hub ) { ++$returns; $pending = $false }
        if ( $quit ) { $pending = $true }
    }
    Assert-That ( $quits -eq 3 -and $returns -eq 3 ) "expected three clean forfeits: $quits abandoned, $returns returned"
    Assert-That ( $Run.Text.Contains( "Captured screenshot.bmp`n" ) ) 'no screenshot'
    Assert-That ( -not $Run.Text.Contains( 'FINISH!' ) -and -not $TrialLine.IsMatch( $Run.Text ) -and
                  ( Get-Purses $Run.Frames ) -eq "$Balance" ) 'forfeit wrote a reward'
    Assert-InHub 'abandon' $Run.Frames[ -1 ] $Balance
}

function Test-Workshop
{
    # This is neither the user's profile nor the cumulative stock time-trial pilot.
    $folder = Join-Path $layout.Package 'feature-profile'
    # Refuse to claim any pre-existing profile, including a redirected path.
    Assert-That ( -not ( Test-Path -LiteralPath $folder ) ) "Remove the unfinished $folder by hand"
    New-Item -ItemType Directory -Path $folder | Out-Null
    try
    {
        $features = Invoke-Mode 'features' $folder
        $pilot = Get-Digest ( Join-Path $folder 'player.dat' )
        $course = Get-Digest ( Join-Path $folder 'kit-01.map' )
        $saved = Invoke-Mode 'saved' $folder
        Assert-That ( $pilot -and $course -and $pilot -eq ( Get-Digest ( Join-Path $folder 'player.dat' ) ) -and
                      $course -eq ( Get-Digest ( Join-Path $folder 'kit-01.map' ) ) ) 'playtesting changed a saved pilot or authored course'
        Assert-That ( -not $TrialLine.IsMatch( $features.Text + $saved.Text ) ) 'workshop paid a stock prize'
        Assert-That ( @( $saved.Frames | Where-Object { $_.Mode -eq 'results' -and $_.Tail.StartsWith( 'FINISH!' ) } ).Count -gt 0 ) 'authored course was not finished'
        foreach ( $name in Get-Values $saved.Frames 'Pilot' )
        {
            $purse = Get-Purses @( $saved.Frames | Where-Object { $_.Pilot -eq $name } )
            Assert-That ( $purse -notmatch ' ' ) "authored course changed the purse of ${name}: $purse"
        }
        $pilots = @( Get-Values $features.Frames 'Pilot' | Where-Object { $_ } )
        Assert-That ( $pilots.Count -ge 2 ) 'second pilot not observed'
        [ordered]@{ pilots = $pilots.Count; pilot_sha256 = $pilot; map_sha256 = $course; course_completed_without_credit = $true }
    }
    finally
    {
        foreach ( $name in $Captures[ 'features' ] + $Captures[ 'saved' ] )
        {
            $bmp = Join-Path $folder "$name.bmp"
            if ( Test-Path -LiteralPath $bmp -PathType Leaf ) { Move-Item -LiteralPath $bmp ( Join-Path $saves "$name.bmp" ) -Force }
        }
        Remove-Item -LiteralPath $folder -Recurse -Force
    }
}

if ( -not $OutputRoot -and -not $BuildDir ) { $OutputRoot = Join-Path ( [IO.Path]::GetTempPath() ) 'skyrace-check' }
$layout = Get-Layout $OutputRoot $BuildDir
$saves = Join-Path $layout.Package 'test-profile'
# A package that was ever played holds a real pilot. This run neither opens nor shares a folder with one.
$played = Join-Path $layout.Package 'profile'
Assert-That ( -not ( Test-Path -LiteralPath $played ) ) "Refusing to test beside a real pilot ($played); use a disposable -OutputRoot"
$captured = @{}
$character = $null
New-Item -ItemType Directory -Path $layout.Checks -Force | Out-Null
$playReceipt = Join-Path $layout.Checks 'play.json'
# A failed run must not leave a passing receipt.
Remove-Item -LiteralPath $playReceipt -Force -ErrorAction SilentlyContinue
$extra = @( Get-Leftovers $layout.Package )
Assert-That ( -not $extra ) "not part of this build, remove by hand from $( $layout.Package ): $( $extra -join ', ' )"
$checks = [ordered]@{ build = 'reused' }
if ( -not $SkipBuild )
{
    & ( Join-Path $PSScriptRoot 'build.ps1' ) -CMake $CMake -BuildDir $layout.Build -NoProbe
    $checks.build = 'built and unit tested'
}
$checks.imports = Test-Package $layout.Package
$checks.staged = Test-Staging $layout.App
$extra = @( Get-Leftovers $layout.Package )
Assert-That ( -not $extra ) "the build staged interpreter or program files: $( $extra -join ', ' )"
$checks.probe = Invoke-Mode 'probe'

$menu = Invoke-Mode 'menu'
Assert-That ( @( $menu.Frames | Where-Object { $_.Mode -eq 'menu' -and $_.Pilot -and $_.Actors -gt 0 } ).Count -gt 0 ) 'menu: no offline pilot'
$pilot = Get-Pilot
if ( $pilot ) { $character = $pilot.Character }

$smoke = Invoke-Mode 'smoke'
$town = @( $smoke.Frames | Where-Object { $_.Mode -eq 'world' -and $_.Space -eq $Hub } )
Assert-That ( $town.Count -gt 0 ) 'smoke: never reached town'
$balance = $town[ -1 ].Gold
Assert-That ( -not $pilot -or -not $pilot.Gold -or ( $pilot.Gold -join ' ' ) -eq "$balance" ) 'town shows another purse than the saved pilot'
foreach ( $vehicle in 'avatar', 'bike', 'plane' )
{
    Assert-That ( @( $town | Where-Object { $_.Vehicle -eq $vehicle } ).Count -gt 0 ) "missing $vehicle"
}
$checks.movement = [ordered]@{ travelled = [Math]::Round( ( Get-Travel $town ), 2 ); vehicles = Get-Values $town 'Vehicle' }
Assert-That ( $checks.movement.travelled -gt 10 -and ( Get-Purses $smoke.Frames ) -eq "$balance" ) 'smoke: pilot did not move or purse changed'

foreach ( $track in 'race', 'cave', 'rivals' )
{
    $checks[ $track ] = Test-Race $track ( Invoke-Mode $track ) $balance
    $balance = $checks[ $track ].after
    Write-Host "$track $( $checks[ $track ] | ConvertTo-Json -Compress )"
}
$save = Get-Digest ( Join-Path $saves 'player.dat' )

$reload = Invoke-Mode 'reload'
Assert-InHub 'reload' $reload.Frames[ -1 ] $balance
Assert-That ( $save -eq ( Get-Digest ( Join-Path $saves 'player.dat' ) ) ) 'balance changed across cold launch'

Test-Forfeits ( Invoke-Mode 'abandon' ) $balance
Assert-That ( $save -eq ( Get-Digest ( Join-Path $saves 'player.dat' ) ) ) 'forfeit lost or changed the pilot'
$records = 'saharr', 'cave' | ForEach-Object { Join-Path $saves "$_.times" }
$bests = @( $records | ForEach-Object { Get-Digest $_ } )
Assert-That ( @( $bests | Where-Object { $_ } ).Count -eq 2 ) 'race did not save both recorded paths'

$ghost = Invoke-Mode 'ghost'
Assert-That ( ( $bests -join ' ' ) -eq ( @( $records | ForEach-Object { Get-Digest $_ } ) -join ' ' ) -and
              $save -eq ( Get-Digest ( Join-Path $saves 'player.dat' ) ) -and
              ( Get-Purses $ghost.Frames ) -eq "$balance" ) 'abandoning a ghost challenge changed the personal best or the pilot'
$checks.recorded_rivals = $true
$checks.workshop = Test-Workshop

Assert-That ( -not ( Test-Path -LiteralPath $played ) ) 'test session created a real pilot'
Assert-That ( @( $captured.Values | Sort-Object -Unique ).Count -eq $captured.Count ) 'duplicate capture'
$checks.captures = [ordered]@{}
foreach ( $name in $captured.Keys | Sort-Object ) { $checks.captures[ $name ] = $captured[ $name ] }
$checks.binaries = [ordered]@{}
foreach ( $name in $checks.imports.Keys ) { $checks.binaries[ $name ] = Get-Digest ( Join-Path $layout.Package $name ) }
$checks.gameplay = 'native'
$checks.python = 'not linked, not imported, not staged, no script log'
$checks.user_save_untouched = $true
$checks.network_observation = 'not_measured'
$checks.inventory_preserved = $true
$checks.forfeits = 'loading', 'countdown', 'flight'
[IO.File]::WriteAllText( $playReceipt, ( $checks | ConvertTo-Json -Depth 6 ) + "`n", [Text.Encoding]::ASCII )
Write-Host "Passed isolated client scenarios: $( $captured.Count ) frames. Receipt: $playReceipt"
