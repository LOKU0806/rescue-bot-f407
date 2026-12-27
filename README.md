# 智能救援 · 运动端 F407

立创·天空星 STM32F407VET6 青春版，Keil uVision5 工程。

## 打开工程

用 Keil 打开：

```
firmware/MDK-ARM/rescue-bot.uvprojx
```

器件：`STM32F407VETx`  
需要器件包：`Keil.STM32F4xx_DFP`

## 编译

Keil 里直接 Build，或：

```powershell
powershell -ExecutionPolicy Bypass -File tools\build_keil.ps1
```

`tools\build_keil.ps1` 里的 Keil 路径按本机安装位置填写。

## 接线

见 `docs/接线与使用.md`。
