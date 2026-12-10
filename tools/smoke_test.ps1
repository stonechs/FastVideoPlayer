param(
    [Parameter(Mandatory = $true)]
    [string]$Executable,
    [switch]$SelectPath
)

$projectRoot = Split-Path -Parent (Split-Path -Parent $PSCommandPath)
$exePath = (Resolve-Path -LiteralPath $Executable).Path
$sampleDirectory = Join-Path $projectRoot '4test'
$workingDirectory = $projectRoot
if (Test-Path -LiteralPath $sampleDirectory -PathType Container) {
    $sample = Get-ChildItem -LiteralPath $sampleDirectory -Filter '*.mp4' -File | Select-Object -First 1
    if ($sample) { $workingDirectory = $sampleDirectory }
}

$arguments = if ($SelectPath) { '--smoke-test --smoke-select' } else { '--smoke-test' }
$process = Start-Process -FilePath $exePath -ArgumentList $arguments `
    -WorkingDirectory $workingDirectory -WindowStyle Hidden -PassThru
if (-not $process.WaitForExit(20000)) {
    Stop-Process -Id $process.Id -Force -ErrorAction SilentlyContinue
    throw '无头冒烟测试超时（20 秒）'
}
$process.Refresh()
if ($process.ExitCode -ne 0) {
    throw "无头冒烟测试失败，退出码：$($process.ExitCode)"
}
$scenario = if ($SelectPath) { '选中文件路径' } else { '播放与窗口切换' }
Write-Output "无头冒烟测试通过（$scenario）：$([IO.Path]::GetFileName($exePath))"
