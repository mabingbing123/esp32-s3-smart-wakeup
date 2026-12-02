#include "touch_manager.h"

bool touch_manager_init()
{
    // 前置条件：i2c_bus_init() 与 power_manager_init() 已完成
    // TODO: TouchDrvCST92xx touch; touch.setPins(PIN_TP_RST, PIN_TP_INT);
    // TODO: touch.begin(Wire, CST92XX_SLAVE_ADDRESS);
    // TODO: attachInterrupt(digitalPinToInterrupt(PIN_TP_INT), onTouchInterrupt, FALLING);
    return false;
}
