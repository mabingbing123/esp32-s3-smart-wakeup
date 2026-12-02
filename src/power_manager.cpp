#include "power_manager.h"

bool power_manager_init()
{
    // TODO: XPowersAXP2101 PMU; PMU.begin(Wire, AXP2101_SLAVE_ADDRESS);
    // TODO: 配置屏幕/触摸供电、电池检测与充电参数
    return false;
}

void power_manager_loop()
{
    // TODO: 周期性读取电量/充电状态，低于阈值时触发 UI 提示或低功耗策略
}
