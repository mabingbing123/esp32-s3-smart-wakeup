#include "display_driver.h"

bool display_driver_init()
{
    // 前置条件：i2c_bus_init() 与 power_manager_init() 已完成（屏幕供电就绪）
    // TODO: 使用 lib/ 中微雪适配版 Arduino_GFX 初始化 QSPI 总线
    //       CS=12, SCLK=38, SIO0..3=4/5/6/7, RST=39
    // TODO: Arduino_CO5300 gfx->begin(); gfx->setBrightness(...);
    return false;
}
