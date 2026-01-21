# 任务：阶段1 BSP 与 GPIO 基础实现

前置
- 确认已阅读并同意 `spec/phase1_bsp_gpio.md`。

步骤
1. 创建 `components/bsp` 目录与 CMake 文件。
2. 新增 `bsp.h` 与 `bsp.c`，实现 GPIO 初始化、背光控制、按键读取。
3. 修改 `main/CMakeLists.txt` 依赖 `bsp` 组件。
4. 修改 `main/hello_world_main.c`，改用 `ESP_LOG*` 并添加演示循环。
5. `idf.py build` 验证编译通过。

验收
- 串口日志包含系统信息、背光翻转日志、按键变化日志。
- 代码结构符合 BSP 抽象要求。
