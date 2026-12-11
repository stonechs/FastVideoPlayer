param(
    [Parameter(Mandatory = $true)]
    [string]$Executable,
    [switch]$SelectPath,
    [switch]$AssociationLaunch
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
$scenario = if ($SelectPath) { '选中文件路径' } else { '播放与窗口切换' }
if ($AssociationLaunch) {
    $associationFile = Get-ChildItem -LiteralPath $sampleDirectory -File |
        Where-Object { $_.Extension -in '.mp4', '.mkv', '.mov', '.avi' } |
        Sort-Object -Property FullName | Select-Object -Last 1
    if (-not $associationFile) { throw '关联启动冒烟测试找不到支持的视频文件' }
    $arguments = '"{0}" --smoke-test --smoke-association' -f $associationFile.FullName
    $workingDirectory = $sampleDirectory
    $scenario = "文件关联起播（$($associationFile.Name)）"
}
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
Write-Output "无头冒烟测试通过（$scenario）：$([IO.Path]::GetFileName($exePath))"
