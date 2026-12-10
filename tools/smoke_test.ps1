param(
    [Parameter(Mandatory = $true)]
    [string]$Executable
)

$projectRoot = Split-Path -Parent (Split-Path -Parent $PSCommandPath)
$exePath = (Resolve-Path -LiteralPath $Executable).Path
$sampleDirectory = Join-Path $projectRoot '4test'
$workingDirectory = $projectRoot
if (Test-Path -LiteralPath $sampleDirectory -PathType Container) {
    $sample = Get-ChildItem -LiteralPath $sampleDirectory -Filter '*.mp4' -File | Select-Object -First 1
    if ($sample) { $workingDirectory = $sampleDirectory }
}

$process = Start-Process -FilePath $exePath -ArgumentList '--smoke-test' `
    -WorkingDirectory $workingDirectory -WindowStyle Hidden -PassThru
if (-not $process.WaitForExit(20000)) {
    Stop-Process -Id $process.Id -Force -ErrorAction SilentlyContinue
    throw '无头冒烟测试超时（20 秒）'
}
$process.Refresh()
if ($process.ExitCode -ne 0) {
    throw "无头冒烟测试失败，退出码：$($process.ExitCode)"
}
Write-Output "无头冒烟测试通过：$([IO.Path]::GetFileName($exePath))"
