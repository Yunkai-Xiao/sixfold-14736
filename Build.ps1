[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$Engine,
    [ValidateSet('starter','reference')][string]$Part='reference',
    [switch]$Package,
    [switch]$Play,
    [switch]$Walk
)
$ErrorActionPreference='Stop'
$top=$PSScriptRoot
$enginePath=(Resolve-Path -LiteralPath $Engine).Path
if (Test-Path -LiteralPath (Join-Path $enginePath 'Engine/Build/Build.version')) { $enginePath=Join-Path $enginePath 'Engine' }
$info=Get-Content -LiteralPath (Join-Path $enginePath 'Build/Build.version') -Raw | ConvertFrom-Json
if ($info.MajorVersion -ne 5 -or $info.MinorVersion -ne 9) { throw 'Use Unreal Engine 5.9.' }
$build=Join-Path $enginePath 'Build/BatchFiles/Build.bat'
$uat=Join-Path $enginePath 'Build/BatchFiles/RunUAT.bat'
$editor=Join-Path $enginePath 'Binaries/Win64/UnrealEditor-Cmd.exe'
$starter=$Part -eq 'starter'
$name=if($starter){'BudLab'}else{'Sixfold'}
$workspace=Join-Path $top "$Part/$name"
$file=Join-Path $workspace ($name+'.uproject')
if (!(Test-Path -LiteralPath $file)) { throw "Missing $file" }
if ($Package -and ($starter -or $Play -or $Walk)) { throw 'Use -Package alone with -Part reference.' }
if ($Play -and $Walk) { throw 'Choose -Play or -Walk.' }
if ($Package) {
    $archive=Join-Path $top 'package'
    if (Test-Path -LiteralPath $archive) { throw 'Move the previous package before building a new one.' }
    & $uat BuildCookRun "-project=$file" -noP4 -utf8output -unattended -platform=Win64 -clientconfig=Shipping -target=Sixfold -build -cook -map=/Engine/Maps/Entry -stage -pak -compressed -archive "-archivedirectory=$archive" -nodebuginfo -NoSign '-AdditionalCookerOptions=-NoAudio -NoAnalytics -NoSteam -NoLiveCoding -NullRHI' '-UbtArgs=-MaxParallelActions=4 -NoUBA -NoUBALocal'
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    if (!(Test-Path -LiteralPath (Join-Path $archive 'Windows/Sixfold.exe'))) { throw 'Missing Windows executable' }
    Write-Output "Local test build in $archive. See RIGHTS.md before redistribution."
    exit 0
}
& $build ($name+'Editor') Win64 Development "-Project=$file" -NoHotReloadFromIDE -WaitMutex -NoUBA -NoUBALocal -MaxParallelActions=4
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
if (!($Play -or $Walk)) { exit 0 }
$flags=@(('"' + $file + '"'),'-game','-windowed','-ResX=1280','-ResY=720','-ForceRes','-d3d11','-nosplash','-NoP4','-NoAnalytics','-NoSteam','-NoLiveCoding','-NoScreenMessages')
if ($Play) {
    Start-Process -FilePath $editor -ArgumentList $flags -WorkingDirectory $workspace
    exit 0
}
$output=Join-Path $top ('test-output/editor-'+[Guid]::NewGuid().ToString('N'))
New-Item -Path $output -ItemType Directory | Out-Null
$flags+=@('-RenderOffscreen','-unattended',('-AbsLog="' + (Join-Path $output 'play.log') + '"'))
$flags+=@('-nosound','-BloomWalk')
$time=[datetime]::UtcNow
$p=Start-Process -FilePath $editor -ArgumentList $flags -WorkingDirectory $workspace -WindowStyle Hidden -PassThru
if (!$p.WaitForExit(240000)) { throw "Replay timed out. PID $($p.Id)" }
$p.Refresh()
if ($p.ExitCode -ne 0) { throw "Exit code $($p.ExitCode)" }
$report=Join-Path $workspace "Saved/Walk.csv"
if ((Get-Item -LiteralPath $report).LastWriteTimeUtc -lt $time -or (Get-Content $report -Tail 1) -ne "PASS,$name") { throw "Failed replay $report" }
Write-Output "$name PASS $report"

