/*
 * ESP-Mosaico CoreBoard/BaseBoard V1.2 —— 引脚与 I2C 地址的唯一事实源
 *
 * 来源:乐鑫官方 ESP-Mosaico V1.2 用户指南(2026-10-02 读取)
 *   https://docs.espressif.com/projects/esp-dev-kits/zh_CN/latest/esp32s31/esp-mosaico/user_guide.html
 *
 * ⚠️ 只适用于 V1.2 丝印的板子。V1.0 的 LCD_RST/LCD_SCL 互换,且 GPIO3(LED)、GPIO56(codec 电源)
 *    的用途不同。ESP Board Manager 里的 espressif/esp_boards 0.6.2 `esp_mosaico` 定义是按 V1.0 写的,
 *    不能直接用于 V1.2(会把 I2C 线当 LED/电源脚去驱动)。
 */
#pragma once

/* ---- I2C ----------------------------------------------------------------- */
/* I2C0 对内:触摸、ES8311、BMI270、BMM150 x2、BQ27220 */
#define BOARD_I2C0_SDA          56
#define BOARD_I2C0_SCL          3
/* I2C1 对外:模块 EEPROM 及外扩设备(左右模块口的 pin16/pin14 都接在这条总线上) */
#define BOARD_I2C1_SDA          0
#define BOARD_I2C1_SCL          1

/* I2C0 上的 7-bit 地址 */
#define BOARD_I2C_ADDR_BMM150_2     0x11
#define BOARD_I2C_ADDR_BMM150_3     0x12
#define BOARD_I2C_ADDR_ES8311       0x19
#define BOARD_I2C_ADDR_BQ27220      0x55
#define BOARD_I2C_ADDR_CST9220      0x5A
#define BOARD_I2C_ADDR_BMI270       0x69
/* I2C1 上的 7-bit 地址(在外接模块上,不在主板) */
#define BOARD_I2C_ADDR_EEPROM_LEFT  0x50    /* 左槽 H2,GPIO14 低电平选通 */
#define BOARD_I2C_ADDR_EEPROM_RIGHT 0x51    /* 右槽 H1,GPIO39 高电平选通 */

/* ---- 中断 / 按键 / 马达 ---------------------------------------------------- */
#define BOARD_PIN_SENSOR_INT    2       /* IMU / 磁力计 */
#define BOARD_PIN_TOUCH_INT     6
#define BOARD_PIN_AI_BUTTON     7       /* 低电平有效 */
#define BOARD_PIN_MOTOR         8       /* 高电平开启 */

/* ---- LCD:CO5300 QSPI 480x480 + CST9220 触摸 -------------------------------- */
#define BOARD_LCD_H_RES         480
#define BOARD_LCD_V_RES         480
#define BOARD_PIN_LCD_DATA0     36
#define BOARD_PIN_LCD_DATA1     51
#define BOARD_PIN_LCD_DATA2     35
#define BOARD_PIN_LCD_DATA3     9
#define BOARD_PIN_LCD_SCL       42      /* V1.2:与 V1.0 互换 */
#define BOARD_PIN_LCD_RST       44      /* V1.2:与 V1.0 互换 */
#define BOARD_PIN_LCD_CS        50
#define BOARD_PIN_LCD_TE        43      /* 防撕裂同步 */

/* ---- 音频:ES8311 + NS4150B ------------------------------------------------- */
#define BOARD_PIN_I2S_MCLK      54
#define BOARD_PIN_I2S_BCK       37
#define BOARD_PIN_I2S_WS        49
#define BOARD_PIN_I2S_DOUT      52      /* 到 DAC。用户指南的表把 40/52 写反了,以官方 BSP 和实测为准 */
#define BOARD_PIN_I2S_DIN       40      /* 来自 ADC(板载麦克风) */
#define BOARD_PIN_PA_CTRL       45      /* 功放使能 */

/* ---- 电源控制 -------------------------------------------------------------- */
/* 低电平有效:屏幕供电 + 左右模块口对外 3V3/5V 输出。不拉低则屏幕不亮、模块口无电。 */
#define BOARD_PIN_VCC_3V3_CTRL  60
/* 关机请求:正常运行保持高阻,关机时以开漏方式拉低。 */
#define BOARD_PIN_POWER_SWITCH  57

/* ---- SPI NAND(1 Gbit) ----------------------------------------------------- */
#define BOARD_PIN_NAND_CLK      20
#define BOARD_PIN_NAND_D        21
#define BOARD_PIN_NAND_Q        22
#define BOARD_PIN_NAND_CS       23
#define BOARD_PIN_NAND_HOLD     24
#define BOARD_PIN_NAND_WP       25

/* ---- 模块口 ---------------------------------------------------------------- */
#define BOARD_PIN_SLOT_LEFT_EEPROM_SEL   14   /* 低电平选通;摄像头模块会复用为 DVP D4 */
#define BOARD_PIN_SLOT_RIGHT_EEPROM_SEL  39   /* 高电平选通 */
#define BOARD_PIN_UART_TX0      58            /* 右槽 */
#define BOARD_PIN_UART_RX0      59            /* 右槽 */
#define BOARD_PIN_USJ_DN        33            /* 左槽 USB Serial/JTAG D- */
#define BOARD_PIN_USJ_DP        34            /* 左槽 USB Serial/JTAG D+ */
/* 右槽 GPIO37/40/49/52/54 与板载 codec 的 I2S 复用:用板载音频就不能拿去做扩展。 */
