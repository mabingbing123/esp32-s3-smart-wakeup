#pragma once

// 微雪 ESP32-S3-Touch-AMOLED-2.16 板级引脚定义
// 来源：官方产品文档（GPIO14=SCL, GPIO15=SDA，I2C 总线由触摸/AXP2101/IMU/RTC/Codec 共用）

// ---- 2.16" AMOLED / CO5300 (QSPI) ----
#define PIN_LCD_CS       12
#define PIN_LCD_SCLK     38
#define PIN_LCD_SIO0     4
#define PIN_LCD_SIO1     5
#define PIN_LCD_SIO2     6
#define PIN_LCD_SIO3     7
#define PIN_LCD_RST      39
#define LCD_WIDTH        480
#define LCD_HEIGHT       480

// ---- 板载共享 I2C（触摸 / AXP2101 / IMU / RTC / Codec 共用）----
#define PIN_I2C_SCL      14
#define PIN_I2C_SDA      15

// ---- CST9220 触摸 (I2C + INT + RST) ----
#define PIN_TP_SCL       PIN_I2C_SCL
#define PIN_TP_SDA       PIN_I2C_SDA
#define PIN_TP_INT       11
#define PIN_TP_RST       40

// ---- AXP2101 电源管理 (与触摸共用 I2C) ----
#define PIN_PMU_SCL      PIN_I2C_SCL
#define PIN_PMU_SDA      PIN_I2C_SDA

// ---- 其他常用引脚 ----
#define PIN_USER_KEY     18   // 板载 Key3，按下接地
#define PIN_SD_CS        41
#define PIN_RTC_INT      13
#define PIN_IMU_INT1     17
#define PIN_IMU_INT2     21

// 注意：GPIO19/20 为 USB D-/D+，GPIO43/44 为 UART0 TX/RX，请勿复用作普通外设。
