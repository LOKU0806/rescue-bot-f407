# flash.ps1 -- 烧录 STM32F407（pyOCD + ST-Link / DAPLink）
# 用法: powershell -ExecutionPolicy Bypass -File tools\flash.ps1 [-Target stm32f407vetx] [-Build]
param(
    [string]$Target = 'stm32f407vetx',
    [string]$Probe = '',
    [switch]$Build
)

$ErrorActionPreference = 'Continue'

$root = Split-Path -Parent $PSScriptRoot
$fw   = Join-Path $root 'firmware'
$elf  = Join-Path $fw 'build\rescue-bot.elf'

$pyocd = Join-Path $env:LOCALAPPDATA 'Programs\Python\Python312\Scripts\pyocd.exe'
if (-not (Test-Path $pyocd)) {
    $cmd = Get-Command pyocd -ErrorAction SilentlyContinue
    if ($cmd) { $pyocd = $cmd.Source } else {
        Write-Host '找不到 pyocd，请先 pip install pyocd' -ForegroundColor Red
        exit 1
    }
}

if ($Build) {
    & (Join-Path $PSScriptRoot 'build.ps1')
    if ($LASTEXITCODE -ne 0) { exit 1 }
}

if (-not (Test-Path $elf)) {
    Write-Host "找不到固件: $elf  （先运行 tools\build.ps1）" -ForegroundColor Red
    exit 1
}

Write-Host '--- 检测调试器 ---'
$probes = & $pyocd list 2>&1
$probes | ForEach-Object { Write-Host $_ }
if ($probes -match 'No available debug probes') {
    Write-Host ''
    Write-Host '没有检测到调试器。检查：' -ForegroundColor Yellow
    Write-Host '  1. ST-Link / DAPLink 是否插好，USB 线是不是只有充电功能'
    Write-Host '  2. 设备管理器里有没有 "STMicroelectronics STLink dongle" 或 "CMSIS-DAP"'
    Write-Host '  3. 是否装了 ST-Link 的 WinUSB 驱动（Zadig 可强制替换）'
    exit 2
}

Write-Host ''
Write-Host "--- 烧录 $Target ---"
& $pyocd flash -t $Target $elf 2>&1 | ForEach-Object { Write-Host $_ }
if ($LASTEXITCODE -ne 0) {
    Write-Host '烧录失败' -ForegroundColor Red
    exit 1
}

Write-Host '--- 复位 ---'
& $pyocd reset -t $Target 2>&1 | ForEach-Object { Write-Host $_ }

Write-Host ''
Write-Host '烧录完成。用 python tools\monitor.py COMx 看串口输出（115200）。' -ForegroundColor Green
exit 0
