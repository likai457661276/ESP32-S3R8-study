始终使用简体中文回复。
# 仓库指南

## 项目结构与模块组织
- `main/` 目录包含应用组件，参考 `main/hello_world_main.c` 与 `main/CMakeLists.txt`。
- 根目录的 `CMakeLists.txt` 定义 ESP-IDF 项目。
- `pytest_hello_world.py` 保存自动化测试。
- `sdkconfig` 与 `sdkconfig.ci` 记录构建配置；`build/` 为生成输出。

## 构建、测试与开发命令
- `idf.py set-target esp32s3` 选择本仓库芯片目标。
- `idf.py menuconfig` 调整配置并重新生成 `sdkconfig`。
- `idf.py build` 使用 ESP-IDF 编译固件。
- `idf.py -p COM3 flash` 烧录设备（替换 COM 端口）。
- `idf.py -p COM3 monitor` 打开串口监视器。
- `idf.py flash monitor` 一步完成构建、烧录与监视。
- `pytest pytest_hello_world.py` 运行 Python 测试（需要 ESP-IDF pytest 插件）。

## 编码风格与命名规范
- 遵循 `main/hello_world_main.c` 中 ESP-IDF C 规范：4 空格缩进、同一行大括号、显式类型。
- 文件名使用小写与下划线（例如 `hello_world_main.c`）。
- `app_main` 作为入口；新增任务/函数使用清晰的动词命名。

## 测试指南
- 测试使用 `pytest` 与 `pytest-embedded` 插件（`pytest_embedded_idf`、`pytest_embedded_qemu`）。
- 测试名称使用 `test_*`，放在 `pytest_*.py` 中。
- 硬件测试期望串口输出如 `Hello world!`；QEMU 测试校验 ELF SHA256 输出。

## 提交与拉取请求指南
- 该工作区无 `.git` 历史，提交规范无法推断。
- 提交标题使用简洁祈使句（例如 "新增 USB 监视器说明"），正文包含目标/板卡信息。
- 拉取请求描述硬件、包含运行的测试命令，并附上串口输出日志或截图（如适用）。

## 配置与环境说明
- 确保设置 ESP-IDF 环境变量（`IDF_PATH`、Python 环境）。
- 避免提交 `build/`；仅在配置变更明确时更新 `sdkconfig`。
