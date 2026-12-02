#pragma once

// 板载共享 I2C 总线：由 main 在初始化外设前统一调用一次，避免各模块重复 Wire.begin。
bool i2c_bus_init();
bool i2c_bus_is_ready();
