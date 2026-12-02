/**
 * 微雪 ESP32-S3-Touch-AMOLED-2.16 智能唤醒器 - 主程序骨架
 * 当前仅保留初始化调用与 TODO，具体驱动逻辑在后续模块中实现。
 */
#include <Arduino.h>
#include <lvgl.h>

#include "board_pins.h"
#include "power_manager.h"
#include "display_driver.h"
#include "touch_manager.h"
#include "ui_manager.h"
#include "network_mgr.h"
#include "ble_wake.h"

void setup()
{
    Serial.begin(115200);   // USB CDC，波特率设置保持 115200 以便日志一致
    delay(100);
    Serial.println("Booting ESP32-S3-Touch-AMOLED-2.16...");

    // TODO: AXP2101 电源初始化（屏幕/触摸供电 prerequisite）
    power_manager_init();

    // TODO: CO5300 QSPI 屏幕点亮 + CST9220 触摸初始化（下一步优先实现）
    display_driver_init();
    touch_manager_init();

    // TODO: LVGL 初始化、显示缓冲与输入设备注册
    ui_manager_init();

    // TODO: WiFiManager 配网 + MQTT 连接 / BLE 唤醒服务
    network_mgr_init();
    ble_wake_init();
}

void loop()
{
    lv_timer_handler();     // LVGL 定时处理（时基见 include/lv_conf.h 的 millis()）
    delay(5);               // 让出 CPU，避免看门狗复位
}
