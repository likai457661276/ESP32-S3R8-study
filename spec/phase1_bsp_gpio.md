# 规格：阶段1 BSP 与 GPIO 基础实现

目标
- 引入最小 `components/bsp` 组件，封装板级 GPIO 初始化与按键读取。
- `main/hello_world_main.c` 使用 ESP_LOG 输出系统信息，并演示 GPIO 输出翻转与按键轮询。

范围
- 允许修改/新增：
  - `components/bsp/CMakeLists.txt`
  - `components/bsp/include/bsp.h`
  - `components/bsp/bsp.c`
  - `docs/hello_world_main_annotated.md`
  - `docs/bsp_annotated.md`
  - `docs/README_phase1.md`
  - `main/hello_world_main.c`
  - `main/CMakeLists.txt`
- 不修改构建配置文件（如 `sdkconfig`）与测试文件。

硬件约定
- 背光输出：GPIO20
- 按键输入：GPIO10（按下为低电平，使用内部上拉）

功能要求
- BSP 提供初始化与读写接口：
  - `esp_err_t bsp_init(void)`
  - `void bsp_backlight_set(bool on)`
  - `bool bsp_button_is_pressed(void)`（按下返回 true）
- BSP 内部负责 GPIO 方向/上下拉配置。
- `app_main` 需要：
  - 使用 `ESP_LOGI` 打印芯片信息、Flash 大小、最小堆内存。
  - 500ms 翻转一次背光并记录状态日志。
  - 20~50ms 轮询按键状态，变化时输出“按下/松开”日志。

日志与错误处理
- 使用模块 TAG（例如 `MAIN`、`BSP`）。
- BSP 初始化失败需打印 `ESP_LOGE` 并在 `app_main` 停止后续流程。

编码与风格
- 遵循现有 ESP-IDF C 风格：4 空格缩进，同一行大括号。
- 仅添加必要注释，避免冗余说明。
- 逐行学习说明必须以单独文档形式提供（不在源文件内逐行注释）。
