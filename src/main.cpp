/**
 * 微雪 ESP32-S3-Touch-AMOLED-2.16 智能唤醒器 - 主程序
 *
 * 启动顺序：日志 → 共享 I2C → 电源 → 显示/触摸 → LVGL → 网络/BLE
 * 各模块当前为占位实现，具体驱动逻辑在对应 .cpp 中补全。
 */
#include <Arduino.h>
#include <lvgl.h>

#include "app_config.h"
#include "i2c_bus.h"
#include "power_manager.h"
#include "display_driver.h"
#include "touch_manager.h"
#include "ui_manager.h"
#include "network_mgr.h"
#include "ble_wake.h"

namespace {

void log_init_result(const char* module, bool ok)
{
    Serial.printf("[BOOT] %-10s %s\n", module, ok ? "OK" : "未完成（占位/待实现）");
}

}  // namespace

void setup()
{
    Serial.begin(app::kSerialBaud);   // USB CDC
    delay(100);
    Serial.printf("\n[BOOT] %s v%s\n", app::kName, app::kVersion);

    // 共享 I2C 必须先于触摸/PMU/IMU 初始化
    if (!i2c_bus_init()) {
        Serial.println("[BOOT] I2C 不可用，依赖 I2C 的外设将被跳过");
    }

    // AXP2101 负责屏幕与外设供电，应在显示初始化之前
    log_init_result("AXP2101", power_manager_init());

    log_init_result("DISPLAY", display_driver_init());
    log_init_result("TOUCH", touch_manager_init());
    log_init_result("LVGL", ui_manager_init());

    if (app::kEnableWifi || app::kEnableMqtt) {
        log_init_result("NETWORK", network_mgr_init());
    }
    if (app::kEnableBle) {
        log_init_result("BLE", ble_wake_init());
    }

    Serial.println("[BOOT] setup done");
}

void loop()
{
    power_manager_loop();

    // 未完成 LVGL 初始化时不要调用 lv_timer_handler，避免访问未注册的显示设备
    if (ui_manager_is_ready()) {
        lv_timer_handler();
    }

    if (app::kEnableWifi || app::kEnableMqtt) {
        network_mgr_loop();
    }
    if (app::kEnableBle) {
        ble_wake_loop();
    }

    delay(app::kLoopDelayMs);   // 让出 CPU，避免看门狗复位
}
