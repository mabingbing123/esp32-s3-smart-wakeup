#pragma once

// 网络管理：WiFiManager 配网、Wi-Fi 状态维护与 MQTT(PubSubClient) 连接。
bool network_mgr_init();
void network_mgr_loop();
