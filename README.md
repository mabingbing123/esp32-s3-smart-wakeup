# ESP32-S3 智能唤醒器

![version](https://img.shields.io/badge/version-0.1.2-blue)

基于 **微雪 ESP32-S3-Touch-AMOLED-2.16** 开发板的智能唤醒终端项目，使用 **VS Code + PlatformIO（Arduino 框架）** 开发。

项目目标是把 2.16 英寸 AMOLED 触控屏、AXP2101 电源管理、Wi-Fi/MQTT 与 BLE 唤醒整合为一个可扩展的桌面智能终端骨架。

> **当前版本**：`0.1.2`（2026-12-02 18:42 +0800）— 详见 [CHANGELOG.md](CHANGELOG.md)
>
> **当前状态**：骨架阶段，**已完整编译通过**（RAM 7.4% / Flash 4.9%）。已完成 PlatformIO 配置、引脚定义、共享 I2C 初始化、初始化状态返回、主循环钩子与各模块占位函数；屏幕点亮、触摸、网络与 BLE 的具体逻辑仍待实现。

## 硬件平台

| 部件 | 型号 / 规格 |
| --- | --- |
| 主控 | ESP32-S3R8，240MHz 双核，16MB Flash + 8MB OPI PSRAM |
| 显示屏 | 2.16 英寸 AMOLED，CO5300 驱动，480×480，QSPI 接口 |
| 触摸 | CST9220 电容触摸，I2C + INT + RST |
| 电源管理 | AXP2101，电池/USB 供电检测与充放电管理 |
| 其他板载 | QMI8658 六轴 IMU、PCF85063 RTC、ES8311/ES7210 音频、microSD 卡槽 |
| 通信 | 2.4GHz Wi-Fi、BLE 5、共享 I2C 总线 |

## 功能规划

- **LVGL 图形界面**：基于 LVGL 8.4.0，显示缓冲区使用 PSRAM，支持触摸输入设备。
- **触摸交互**：CST9220 中断驱动触点读取，支持点击/滑动事件。
- **电源管理**：AXP2101 初始化、电量读取、屏幕与外设供电控制、低功耗策略。
- **Wi-Fi 配网**：WiFiManager 实现无屏幕/首次配置入网。
- **MQTT 通信**：PubSubClient 连接 Broker，订阅唤醒/控制主题。
- **BLE 唤醒**：使用 Arduino-ESP32 内置 BLE 广播并接收唤醒事件。
- **可扩展外设**：IMU 姿态、RTC 时钟、音频播放/采集、SD 卡存储。

## 引脚速查

| 功能 | 引脚 |
| --- | --- |
| AMOLED QSPI 数据 | GPIO4 / 5 / 6 / 7 |
| AMOLED QSPI 时钟 / 片选 / 复位 | GPIO38 / 12 / 39 |
| 共享 I2C | SCL = GPIO14，SDA = GPIO15 |
| 触摸中断 / 复位 | GPIO11 / GPIO40 |
| 用户按键（Key3） | GPIO18（按下接地） |
| microSD 片选 | GPIO41 |
| USB D- / D+ | GPIO19 / GPIO20（不要复用为普通 GPIO） |
| UART0 TX / RX | GPIO43 / GPIO44 |

> AXP2101、CST9220、QMI8658、PCF85063 与音频 Codec 共用同一路 I2C 总线，扩展设备时注意地址冲突。

## 目录结构

```text
include/
  app_config.h      全局常量、版本号与功能开关
  board_pins.h      板级引脚与屏幕分辨率定义
  i2c_bus.h         板载共享 I2C 总线接口
  lv_conf.h         LVGL 8.4 最小配置（时基使用 millis()）
  power_manager.h   AXP2101 电源管理接口
  display_driver.h  CO5300 显示驱动接口
  touch_manager.h   CST9220 触摸接口
  ui_manager.h      LVGL 页面与输入设备接口
  network_mgr.h     Wi-Fi / MQTT 接口
  ble_wake.h        BLE 唤醒接口
src/
  main.cpp          启动顺序编排与主循环
  i2c_bus.cpp       共享 I2C 初始化（400kHz）
  *_manager.cpp     各模块占位实现（TODO，含 loop 钩子）
lib/                本地驱动库（微雪适配版 Arduino_GFX 等）
platformio.ini      PlatformIO 构建配置
CHANGELOG.md        版本变更记录（每次改动必须登记）
```

## 版本与更新日志

所有改动——无论是代码、配置还是文档——在提交前都必须先写入 [CHANGELOG.md](CHANGELOG.md)，并同步 `include/app_config.h` 中的 `kVersion`：

1. 修复或调试类改动 → 递增修订号（`0.1.1` → `0.1.2`）
2. 新增功能模块 → 递增次版本号（`0.1.1` → `0.2.0`）
3. 硬件方案或架构调整 → 递增主版本号（`0.1.1` → `1.0.0`）
4. 条目格式：`## [版本号] - YYYY-MM-DD HH:MM (+0800)`，正文按 `新增 / 变更 / 修复 / 移除 / 文档 / 构建` 分类列出

版本历史速览：

| 版本 | 时间（+0800） | 说明 |
| --- | --- | --- |
| 0.1.2 | 2026-12-02 18:42 | 修复依赖解析与中文路径问题，首次编译通过 |
| 0.1.1 | 2026-12-02 17:31 | 建立更新日志机制，README 补充版本规范 |
| 0.1.0 | 2026-12-02 17:27 | 重构模块接口，统一 I2C 与启动流程 |
| 0.0.2 | 2026-12-02 17:21 | 新增项目介绍 README |
| 0.0.1 | 2026-12-02 17:14 | 项目骨架初始化 |

## 开发环境

- VS Code + PlatformIO 插件
- `platform = espressif32 @ ~8.0.0`（Arduino-ESP32 3.3.12，与微雪官方 Arduino 示例 3.3.11 同代）
- `board = esp32-s3-devkitc-1` + `qio_opi` PSRAM + 16MB 分区覆盖
- 串口监视器波特率：115200（Serial 走 USB CDC）

## 依赖库

| 库 | 用途 |
| --- | --- |
| `lvgl/lvgl@8.4.0` | 图形界面 |
| `lewisxhe/XPowersLib@^0.3.3` | AXP2101 电源管理 |
| `lewisxhe/SensorLib@^0.5.2` | CST92xx 触摸、QMI8658 IMU |
| `knolleary/PubSubClient@^2.8` | MQTT 客户端 |
| `tzapu/WiFiManager@2.0.17` | Wi-Fi 配网 |
| Arduino_GFX（微雪适配版，手动放入 `lib/`） | CO5300 QSPI AMOLED 显示驱动 |
| Arduino-ESP32 内置 BLE | BLE 唤醒，无需额外依赖 |

## 快速开始

> **路径要求**：项目必须放在**纯 ASCII 路径**下（如 `D:\wx-wakeup`）。ESP32 工具链的 `ld.exe` 无法处理中文绝对路径，会报 `cannot open map file ... No such file or directory`。

1. 安装 VS Code 与 PlatformIO 插件，克隆本仓库到 ASCII 路径。
2. 将微雪官方示例中适配过的 `Arduino_GFX`（v1.6.4，含 `Arduino_CO5300`）复制到 `lib/`：
   <https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.16/tree/main/examples/arduino/libraries/GFX_Library_for_Arduino>
3. 先确认能编译（不需要开发板）：
   ```bash
   pio run
   ```
   当前基线结果：`RAM 7.4% (24,248 / 327,680 bytes)`、`Flash 4.9% (322,956 / 6,553,600 bytes)`，`firmware.bin` 约 321KB。
4. 连接开发板 USB 口，烧录并看日志：
   ```bash
   pio run -t upload
   pio device monitor
   ```
5. 当前 `setup()` 仅调用各模块占位函数；从 `display_driver.cpp`、`touch_manager.cpp`、`ui_manager.cpp` 的 TODO 开始实现即可。

## 已知注意事项

- **路径不能含中文**：工具链 `ld.exe` 会按旧代码页解析 UTF-8 路径导致链接失败，这是本项目从 `D:\微雪唤醒小爱` 迁到 `D:\wx-wakeup` 的原因。
- **`lib_ldf_mode` 必须为 `chain`**：`deep+` 会漏掉 `WiFi → Network` 的传递依赖，在 core 3.x 下报 `Network.h: No such file or directory`。
- **不要使用 TFT_eSPI**：它不支持 CO5300 的 QSPI AMOLED，必须使用微雪适配版 Arduino_GFX。
- 启用 OPI PSRAM 时 Flash 与 PSRAM 共用总线，PlatformIO 会把 Flash 模式自动降为 DIO。
- `WiFiManager 2.0.17` 在 Arduino core 3.x 下若出现 `FS`/WebServer 编译错误，可改用 `WiFiManager=https://github.com/tzapu/WiFiManager.git#master`。
- GPIO19/20 是 USB，GPIO43/44 是 UART0，请勿作为普通外设复用。

## 路线图

- [ ] 屏幕点亮与纯色填充测试
- [ ] 触摸坐标读取与 LVGL 输入设备注册
- [ ] AXP2101 供电初始化与电量显示
- [ ] WiFiManager 配网 + MQTT 连接
- [ ] BLE 唤醒服务
- [ ] IMU / RTC / 音频等扩展外设

## 许可证

项目当前未指定开源许可证，可按后续需要补充。
