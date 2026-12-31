[CmdletBinding()]
param([string]$GameFolder='', [string]$Output='', [switch]$Film, [switch]$Audio, [switch]$Compact)
$ErrorActionPreference='Stop'
if (!$GameFolder) { $GameFolder=Join-Path $PSScriptRoot 'Windows' }
if (!$Output) { $Output=Join-Path $PSScriptRoot 'test-output' }
$exe=Join-Path $GameFolder 'Sixfold/Binaries/Win64/Sixfold-Win64-Shipping.exe'
if (!(Test-Path -LiteralPath $exe)) {throw 'Unpack the Windows archive first.'}
if ($Film -and $Compact){throw 'Record in 1280 x 720 only.'}
$session=Join-Path ([IO.Path]::GetFullPath($Output)) ([Guid]::NewGuid().ToString('N'))
$saved=Join-Path $session 'Saved'
New-Item -ItemType Directory -Path $saved|Out-Null
$flags=@('-game','-windowed','-d3d11','-ForceRes','-RenderOffscreen','-NoScreenMessages','-NoSteam','-NoP4','-unattended','-NoAnalytics','-nosplash','-BloomWalk',('-UserDir="'+$session+'"'))
if($Film){$flags+='-BloomFilm'}
if($Audio){$flags+='-BloomAudio'}else{$flags+='-nosound'}
if($Compact){$flags+=@('-ResX=1024','-ResY=768')}else{$flags+=@('-ResX=1280','-ResY=720')}
$p=Start-Process -FilePath $exe -WorkingDirectory $GameFolder -ArgumentList $flags -WindowStyle Hidden -PassThru
if(!$p.WaitForExit(360000)){throw "Timeout $($p.Id)"}
$p.Refresh()
if($p.ExitCode -ne 0){throw "Game exit $($p.ExitCode)"}
$file=Join-Path $saved 'Walk.csv'
$expect=Get-Content -LiteralPath (Join-Path $PSScriptRoot 'evidence/Walk.csv')
$got=Get-Content -LiteralPath $file
if($got.Count -ne 17 -or $got[-1] -ne 'PASS,Sixfold' -or ($expect -join '|') -cne ($got -join '|')){throw "Replay mismatch $file"}
$png=@(Get-ChildItem -LiteralPath $saved -Filter '*.png')
$count=if($Film){896}else{15}
if($png.Count -ne $count){throw "Expected $count frames, got $($png.Count)"}
Write-Output "PASS $count images and 15 state checks. $saved"

