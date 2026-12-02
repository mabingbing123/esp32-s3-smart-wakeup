# 更新日志

本文件记录项目的全部版本变更。**每次代码或文档改动都必须在此登记后再提交**，便于回溯每次烧录的固件到底改了什么。

## 记录规范

- 版本号遵循 [语义化版本](https://semver.org/lang/zh-CN/)：`主版本.次版本.修订号`
  - 主版本：硬件方案或架构级变更
  - 次版本：新增功能模块
  - 修订号：缺陷修复、文档与配置调整
- 每条记录必须包含：**版本号 + 日期时间（含时区）+ 变更分类 + 具体内容**
- 时间统一使用北京时间 `+0800`，精确到分钟
- 变更分类固定为：`新增` / `变更` / `修复` / `移除` / `文档` / `构建`
- 最新版本永远在最上方；未发布的改动先写进 `[未发布]` 段落
- 同一次提交涉及多处改动时，逐条列出，不要合并成一句话

---

## [未发布]

- 暂无

## [0.1.2] - 2026-12-02 18:42 (+0800)

首次真实编译验证版本：修复依赖解析错误，工程在 PlatformIO 下完整编译通过。

### 修复
- `platformio.ini`：`lib_ldf_mode` 由 `deep+` 改为 `chain`。`deep+` 会跳过 `WiFi → Network` 的传递依赖解析，导致 Arduino-ESP32 3.3.12 下报 `fatal error: Network.h: No such file or directory`。
- 工具链 `ld.exe` 无法处理含中文的绝对路径（把 UTF-8 字节按旧代码页解析成乱码），链接时报 `cannot open map file ...`；项目已迁移到纯 ASCII 路径 `D:\wx-wakeup` 后恢复正常。

### 构建
- 首次编译成功：`RAM 7.4% (24,248 / 327,680 bytes)`，`Flash 4.9% (322,956 / 6,553,600 bytes)`，`firmware.bin` 321KB。
- 验证分区表 `default_16MB.csv` 实际生效：双 app 分区各 6.25MB（OTA）+ 3.5MB SPIFFS，与 16MB Flash 匹配。
- 依赖解析结果确认：`lvgl 8.4.0`、`XPowersLib 0.3.3`、`SensorLib 0.5.2`、`PubSubClient 2.8.0`、`WiFiManager 2.0.17`、`Wire 3.3.12`（framework 内置）。
- 已知无害告警：`CORE_DEBUG_LEVEL` 重复定义（platformio.ini 与 core 各定义一次）；WiFiManager 内部 `%d` 格式化 `uint32_t` 的 format 告警。

### 文档
- `README.md`：新增“路径不能含中文”的硬性限制说明，补充编译验证状态与内存占用。
- `README.md`：版本号与版本历史表更新至 0.1.2。

### 变更
- `include/app_config.h`：`kVersion` 由 `0.1.1` 更新为 `0.1.2`。

## [0.1.1] - 2026-12-02 17:31 (+0800)

文档版本：建立更新日志机制，明确"每次改动先写文档再上传"的流程。

### 文档
- 新增 `CHANGELOG.md`：补齐 0.1.1 之前全部 4 次提交的变更记录，并写入记录规范。
- `README.md`：顶部增加当前版本号与更新日志入口；新增"版本与更新日志"章节，说明提交前必须同步 CHANGELOG。
- `README.md`：目录结构中补充 `CHANGELOG.md` 条目。

### 变更
- `include/app_config.h`：`kVersion` 由 `0.1.0` 更新为 `0.1.1`。

## [0.1.0] - 2026-12-02 17:27 (+0800)

代码结构优化版本：硬件方案不变，重构模块接口与启动流程。

### 新增
- `include/app_config.h`：集中版本号、串口/主循环/I2C 常量与 Wi-Fi/MQTT/BLE 功能开关。
- `include/i2c_bus.h`、`src/i2c_bus.cpp`：统一板载共享 I2C 初始化（SDA 15 / SCL 14 / 400kHz），避免各模块重复 `Wire.begin()`。

### 变更
- 全部模块 `*_init()` 返回值由 `void` 改为 `bool`，初始化结果可判断。
- `power_manager`、`network_mgr`、`ble_wake` 增加 `*_loop()` 钩子，为后续非阻塞轮询预留接口。
- `ui_manager` 增加 `ui_manager_is_ready()`；主循环仅在 LVGL 初始化完成后调用 `lv_timer_handler()`，避免访问未注册的显示设备。
- 重写 `src/main.cpp` 启动顺序：日志 → I2C → AXP2101 → 显示/触摸 → LVGL → 网络/BLE，并统一打印初始化结果。
- `include/board_pins.h`：I2C 引脚改为引用 `app_config.h` 中的统一定义。

### 构建
- `platformio.ini`：增加 `monitor_filters = esp32_exception_decoder`（崩溃堆栈解码）与 `lib_ldf_mode = deep+`（本地驱动库依赖解析）。

### 文档
- `README.md`：同步目录结构与当前进度说明。

## [0.0.2] - 2026-12-02 17:21 (+0800)

### 文档
- 新增 `README.md`：项目定位与当前状态、硬件平台、功能规划、引脚速查表、目录结构、开发环境与依赖库、快速开始、已知注意事项、路线图。

## [0.0.1] - 2026-12-02 17:14 (+0800)

项目初始化版本。

### 新增
- `platformio.ini`：ESP32-S3R8 构建配置，16MB Flash、`qio_opi`（OPI PSRAM）、`default_16MB.csv` 分区、115200 波特率、依赖库 `lvgl@8.4.0` / `XPowersLib@^0.3.3` / `SensorLib@^0.5.2` / `PubSubClient@^2.8` / `WiFiManager@2.0.17`。
- `include/board_pins.h`：AMOLED QSPI、触摸、I2C、按键、SD、USB 引脚定义。
- `include/lv_conf.h`：LVGL 8.4 最小配置，时基使用 `millis()`。
- 模块接口与占位实现：`power_manager`（AXP2101）、`display_driver`（CO5300）、`touch_manager`（CST9220）、`ui_manager`（LVGL 页面）、`network_mgr`（Wi-Fi/MQTT）、`ble_wake`（BLE 唤醒）。
- `src/main.cpp`：`setup()` 串口初始化 + 各模块占位调用，`loop()` 中 `lv_timer_handler()` 与 `delay(5)`。
- `.gitignore`：忽略 `.pio/`、编译产物、VS Code 临时文件与本地私密配置。
- `lib/.gitkeep`：保留本地驱动库目录。

### 备注
- 屏幕驱动需手动将微雪适配版 `Arduino_GFX`（v1.6.4，含 `Arduino_CO5300`）放入 `lib/`；`TFT_eSPI` 不支持该 QSPI AMOLED。
