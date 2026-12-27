# build_keil.ps1 -- 用 Keil uVision5 命令行编译
$ErrorActionPreference = 'Continue'

$root = Split-Path -Parent $PSScriptRoot
$proj = Join-Path $root 'firmware\MDK-ARM\rescue-bot.uvprojx'
$uvCandidates = @(
    'D:\dwrgxxxx\STM32\Keil5 MDK\UV4\UV4.exe',
    'C:\Keil_v5\UV4\UV4.exe',
    "$env:ProgramFiles\Keil_v5\UV4\UV4.exe"
)
$uv4 = $uvCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
$log  = Join-Path $root 'firmware\MDK-ARM\build_log.txt'

if (-not (Test-Path $uv4)) {
    Write-Host "找不到 Keil: $uv4" -ForegroundColor Red
    exit 1
}
if (-not (Test-Path $proj)) {
    Write-Host "找不到工程: $proj" -ForegroundColor Red
    exit 1
}

if (Test-Path $log) { Remove-Item $log -Force }

Write-Host "UV4 build $proj"
$p = Start-Process -FilePath $uv4 -ArgumentList @('-b', $proj, '-j0', '-o', $log) -Wait -PassThru
if (Test-Path $log) {
    Get-Content $log | ForEach-Object { Write-Host $_ }
}

$hex = Join-Path $root 'firmware\MDK-ARM\Objects\rescue-bot.hex'
$axf = Join-Path $root 'firmware\MDK-ARM\Objects\rescue-bot.axf'
if ((Test-Path $hex) -or (Test-Path $axf)) {
    Write-Host "Keil 编译完成" -ForegroundColor Green
    if (Test-Path $axf) { Write-Host $axf }
    if (Test-Path $hex) { Write-Host $hex }
    exit 0
}

Write-Host "Keil 编译失败，exit=$($p.ExitCode)" -ForegroundColor Red
exit 1
