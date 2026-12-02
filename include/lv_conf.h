/**
 * LVGL 8.4.0 最小配置（占位版）
 * 通过 platformio.ini 的 -DLV_CONF_INCLUDE_SIMPLE -Iinclude 生效。
 * 后续做屏幕/触摸时，建议直接参考微雪官方示例中的完整 lv_conf.h：
 * https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.16/blob/main/examples/arduino/libraries/lv_conf.h
 */
#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 0

/* 使用 millis() 作为 LVGL 时基，loop() 中无需额外 esp_timer */
#define LV_TICK_CUSTOM 1
#if LV_TICK_CUSTOM
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())
#endif

/* LVGL 内部堆；显示缓冲区后续建议用 PSRAM 单独分配 */
#define LV_MEM_SIZE (64U * 1024U)

#define LV_USE_LOG 0
#define LV_USE_PERF_MONITOR 0
#define LV_USE_MEM_MONITOR 0

#endif /* LV_CONF_H */
