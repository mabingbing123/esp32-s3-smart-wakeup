#include "i2c_bus.h"

#include <Arduino.h>
#include <Wire.h>

#include "app_config.h"
#include "board_pins.h"

namespace {
bool s_ready = false;
}

bool i2c_bus_init()
{
    if (s_ready) {
        return true;
    }

    if (!Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, app::kI2cClockHz)) {
        Serial.println("[I2C] 总线初始化失败");
        return false;
    }

    s_ready = true;
    Serial.printf("[I2C] SDA=%d SCL=%d @ %luHz\n",
                  PIN_I2C_SDA, PIN_I2C_SCL,
                  static_cast<unsigned long>(app::kI2cClockHz));
    return true;
}

bool i2c_bus_is_ready()
{
    return s_ready;
}
