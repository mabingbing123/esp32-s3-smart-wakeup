#pragma once

#include <stdint.h>

// 全局常量与功能开关：集中在这里，避免魔法数字散落在各模块
namespace app {

constexpr char kName[] = "ESP32-S3 Smart Wakeup";
// 版本号：每次改动同步更新 CHANGELOG.md 与本常量
constexpr char kVersion[] = "0.1.1";

constexpr uint32_t kSerialBaud = 115200;
constexpr uint32_t kLoopDelayMs = 5;
constexpr uint32_t kI2cClockHz = 400000;

// 功能开关：调试单个模块时可临时关闭其他功能
constexpr bool kEnableWifi = true;
constexpr bool kEnableMqtt = true;
constexpr bool kEnableBle = true;

constexpr uint16_t kMqttBufferSize = 512;

}  // namespace app
