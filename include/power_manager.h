#pragma once

// AXP2101 电源管理：初始化 PMIC、读取电量/充放电状态、维护低功耗策略。
bool power_manager_init();
void power_manager_loop();
