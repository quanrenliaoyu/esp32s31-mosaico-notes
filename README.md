# ESP-Mosaico (ESP32-S31) 上手踩坑记录

乐鑫 ESP-Mosaico **V1.2**（ESP32-S31NRV16，480×480 CO5300 QSPI 触摸屏）的引脚表、一个最小 ESP-IDF 工程，和开发中遇到的问题。记录时间 2026 年 10 月。

*English: pin map for ESP-Mosaico V1.2, a minimal ESP-IDF project, and notes on pitfalls, including a soft-reset DMA bug in ESP-IDF v6.1.0 (fixed upstream in v6.1.1).*

想要完整的语音助手固件，请用 [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)，它已经支持这块板。

## 踩过的坑

1. **ESP-IDF v6.1.0 软重启不复位外设。** 上一次开机的 I2S DMA 会继续写内存，表现为软重启后几秒随机崩溃，偶尔由看门狗复位。**v6.1.1 已在重启时复位 DMA，优先升级。** 停在 v6.1.0 时可以用 `firmware/components/s31_reset_fix`。
2. **ESP32-S31 是 preview 目标**，设置目标要带 `--preview`。
3. **项目路径含中文时 v6.1 编不过**，`scripts/idf.sh` 把构建目录固定在纯英文路径。
4. **版本差异**：V1.0 与 V1.2 的 LCD_RST / LCD_SCL 是互换的，按 V1.0 写的板级定义不能直接用于 V1.2。
5. **I2S 数据脚**：DOUT 是 GPIO52，DIN 是 GPIO40。记录时的用户指南表格写反了。
6. **首次烧录**可能要手动进下载模式：关机状态下按住 BOOT 再开机。

## 使用

```bash
scripts/idf.sh --preview set-target esp32s31
scripts/idf.sh build
scripts/idf.sh -p /dev/cu.usbmodemXXXX flash monitor
```

## 验证状态

- 引脚表与上述问题来自实机开发。
- 复位修复的做法在实机固件上用过；这里抽出来的独立组件**只做过编译验证，没有单独上板测试**。
- `sdkconfig.defaults` 里的芯片参数未用这个最小工程上板验证。

## 许可

MIT。
