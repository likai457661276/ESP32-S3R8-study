# 阶段1学习讲解版 README

本说明面向“刚开始用 ESP-IDF + ESP32-S3”的学习场景，结合本仓库的阶段1实现，解释每个模块与代码片段的目的。

## 目录结构与角色
- `main/hello_world_main.c`：应用入口与业务逻辑。负责调用 BSP、输出日志、组织循环。
- `components/bsp/`：板级支持包（Board Support Package）。把“这块板子的硬件细节”集中封装，避免散落在 `main/`。
- `components/bsp/include/bsp.h`：对外接口声明，`main/` 只依赖这个头文件。
- `components/bsp/bsp.c`：具体 GPIO 配置与读写实现。

## 运行流程（从上电到循环）
1. 进入 `app_main()`  
   - 这是 ESP-IDF 的入口函数，相当于普通 C 工程的 `main()`。
2. 输出系统信息  
   - 用 `ESP_LOGI` 打印芯片、Flash、堆信息，确认环境正常。
3. 初始化 BSP  
   - `bsp_init()` 统一完成背光与按键 GPIO 配置。
4. 进入循环  
   - 定时翻转背光（验证输出），轮询按键变化（验证输入）。

## 关键接口讲解（BSP）
### `esp_err_t bsp_init(void)`
完成硬件初始化：
- 背光输出：GPIO20，推挽输出
- 按键输入：GPIO10，内部上拉，低电平表示按下
初始化失败返回错误码，`app_main` 会停止后续流程并输出错误日志。

### `void bsp_backlight_set(bool on)`
统一背光控制入口：
- `true` 表示点亮背光
- `false` 表示关闭背光  
后续想加 PWM 亮度控制，可在这个函数内部扩展。

### `bool bsp_button_is_pressed(void)`
按键读取函数：
- 读取 GPIO 电平
- 低电平返回 `true`，表示按下  
这样 `main/` 不需要关心“低电平按下”的硬件细节。

## 日志输出策略
本阶段使用 `ESP_LOGI` 作为主要输出方式：
- 比 `printf` 更适合嵌入式调试（等级、模块化、可控制）
- 便于以后用 `menuconfig` 控制日志级别

在 `main/hello_world_main.c` 中：
- `LOG_TAG` 为 `MAIN`
- 背光翻转与按键变化都会打印日志

在 `components/bsp/bsp.c` 中：
- `LOG_TAG` 为 `BSP`
- GPIO 初始化失败会输出 `ESP_LOGE`

## GPIO 选型说明
- 背光：`GPIO20`
  - 作为输出验证最直观（屏幕会亮/灭）
- 按键：`GPIO10`
  - 作为输入轮询即可看到按下/松开变化

如果你的板子硬件不同，只需要改 `components/bsp/bsp.c` 里的 GPIO 宏。

## 常见现象与排查
- 日志有系统信息但无“Backlight”日志  
  - 检查 `bsp_init()` 是否失败，确认 `bsp` 组件已被 `main/CMakeLists.txt` 依赖。
- 有背光日志但屏幕无变化  
  - 可能背光不在 GPIO20，或屏幕背光被硬件默认拉高。
- 按键无日志变化  
  - 检查按键 GPIO 是否正确，或确认是否需要上拉/下拉配置。

## 阶段1完成标准（自测）
- 能输出芯片信息、Flash 大小、最小堆内存
- 背光每 500ms 翻转一次并打印日志
- 按键按下/松开有日志变化
- `main/` 无硬件细节，所有硬件配置集中在 `components/bsp`
