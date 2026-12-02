#include "ble_wake.h"

bool ble_wake_init()
{
    // TODO: BLEDevice::init("WakeUp-Device"); 配置广播与唤醒服务
    // TODO: 注册连接/写入回调，收到唤醒指令后通知 UI 或电源模块
    return false;
}

void ble_wake_loop()
{
    // TODO: 处理 BLE 广播重启、连接状态维护等非阻塞逻辑
}
