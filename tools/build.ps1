# build.ps1 -- 编译 STM32F407 固件（GCC，无 HAL）
param(
    [switch]$Clean
)

$ErrorActionPreference = 'Continue'

$root = Split-Path -Parent $PSScriptRoot
$fw   = Join-Path $root 'firmware'
$out  = Join-Path $fw 'build'
$obj  = Join-Path $out 'obj'

$toolchain = 'D:\RescueBot\tools\gcc-arm\bin'
$gcc       = Join-Path $toolchain 'arm-none-eabi-gcc.exe'
$objcopy   = Join-Path $toolchain 'arm-none-eabi-objcopy.exe'
$sizeTool  = Join-Path $toolchain 'arm-none-eabi-size.exe'

if (-not (Test-Path $gcc)) {
    Write-Host "找不到编译器: $gcc" -ForegroundColor Red
    exit 1
}

if ($Clean -and (Test-Path $out)) { Remove-Item $out -Recurse -Force }
New-Item -ItemType Directory -Force -Path $obj | Out-Null

$incFlags = @()
foreach ($d in @('bsp', 'drv', 'app', 'protocol')) {
    $incFlags += @('-I', (Join-Path $fw $d))
}

$commonFlags = @(
    '-mcpu=cortex-m4', '-mthumb', '-mfpu=fpv4-sp-d16', '-mfloat-abi=hard',
    '-std=gnu11', '-Os', '-g3',
    '-Wall', '-Wextra', '-Wno-unused-parameter',
    '-ffunction-sections', '-fdata-sections',
    '-ffreestanding', '-fno-common',
    '-MMD', '-MP'
) + $incFlags

$sources = @()
foreach ($dir in @('bsp', 'drv', 'app', 'protocol')) {
    $p = Join-Path $fw $dir
    if (Test-Path $p) { $sources += Get-ChildItem $p -Filter '*.c' -File }
}

$objects = @()
$failed  = $false

foreach ($src in $sources) {
    $name = [System.IO.Path]::GetFileNameWithoutExtension($src.Name)
    $o    = Join-Path $obj "$name.o"
    Write-Host ("[CC] " + $src.Name)
    $log = & $gcc -c $src.FullName -o $o @commonFlags 2>&1
    if ($log) { $log | ForEach-Object { Write-Host ("     " + $_) } }
    if ($LASTEXITCODE -ne 0) { $failed = $true; Write-Host ("!! 编译失败: " + $src.Name) -ForegroundColor Red }
    $objects += $o
}

foreach ($src in (Get-ChildItem (Join-Path $fw 'src') -Filter 'startup_stm32f407.s' -File)) {
    $name = [System.IO.Path]::GetFileNameWithoutExtension($src.Name)
    $o    = Join-Path $obj "$name.o"
    Write-Host ("[AS] " + $src.Name)
    $log = & $gcc -c $src.FullName -o $o -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -g3 2>&1
    if ($log) { $log | ForEach-Object { Write-Host ("     " + $_) } }
    if ($LASTEXITCODE -ne 0) { $failed = $true; Write-Host ("!! 汇编失败: " + $src.Name) -ForegroundColor Red }
    $objects += $o
}

if ($failed) { Write-Host '编译失败' -ForegroundColor Red; exit 1 }

$elf = Join-Path $out 'rescue-bot.elf'
$map = Join-Path $out 'rescue-bot.map'
$ld  = Join-Path $fw 'src\linker.ld'

Write-Host '[LD] rescue-bot.elf'
$linkArgs = @('-T', $ld, '-Wl,--gc-sections', "-Wl,-Map=$map", '-specs=nano.specs', '-specs=nosys.specs', '-o', $elf) + $objects + @('-mcpu=cortex-m4', '-mthumb', '-mfpu=fpv4-sp-d16', '-mfloat-abi=hard')
$linkLog = & $gcc @linkArgs 2>&1
if ($linkLog) { $linkLog | ForEach-Object { Write-Host ("     " + $_) -ForegroundColor Yellow } }
if ($LASTEXITCODE -ne 0) { Write-Host '链接失败' -ForegroundColor Red; exit 1 }

$hex = Join-Path $out 'rescue-bot.hex'
$bin = Join-Path $out 'rescue-bot.bin'
& $objcopy -O ihex $elf $hex
& $objcopy -O binary $elf $bin

Write-Host ''
& $sizeTool $elf
Write-Host ''
Write-Host ("产物: " + $elf) -ForegroundColor Green
exit 0
