# Hello World 示例（ESP-IDF）

## 简介
本项目是 ESP-IDF 的入门示例，用最小代码展示“能编译、能烧录、能输出”。运行后会在串口中打印信息，适合用来验证开发环境与板卡连接是否正常。

### 支持的目标
| 支持目标 | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-H21 | ESP32-H4 | ESP32-P4 | ESP32-S2 | ESP32-S3 | Linux |
| -------- | ----- | -------- | -------- | -------- | -------- | --------- | -------- | --------- | -------- | -------- | -------- | -------- | ----- |

## 功能概览
- 启动一个 FreeRTOS 任务并打印 `Hello world!`。
- 输出芯片型号、CPU 核心数、无线特性与硅版本信息。
- 读取并打印 Flash 容量与类型（内置/外置）。
- 打印最小可用堆内存。
- 倒计时后重启设备，便于观察重复启动流程。

## 配置说明
- 配置文件为 `sdkconfig`，可通过 `idf.py menuconfig` 修改并重新生成。
- 串口相关配置通常包括控制台端口与波特率，例如 `CONFIG_ESP_CONSOLE_UART_NUM` 与 `CONFIG_ESP_CONSOLE_UART_BAUDRATE`。
- 如果监视器无输出，先确认串口号与波特率一致，并检查是否进入下载模式或被其他程序占用。

## 构建与烧录
按常见流程执行以下命令（替换串口号）：

```
idf.py set-target esp32s3
idf.py menuconfig
idf.py build
idf.py -p COM3 flash
idf.py -p COM3 monitor
idf.py -p COM3 monitor --no-reset
idf.py flash monitor
```

## 连接方式说明
- USB-UART（常见为 CH340/CP210x）：板载 USB 转串口芯片连接到 UART0，监视器直接使用对应的 COM 口。
- USB Serial/JTAG：使用板载 USB 口直连芯片的 USB-Serial/JTAG 控制器，常会枚举出不同的 COM 口。
- 两者差异：USB-UART 走 UART0 引脚，USB Serial/JTAG 走芯片内部 USB；若串口无输出，请确认连接方式与控制台配置一致。

## 目录结构
```
├── CMakeLists.txt
├── pytest_hello_world.py      自动化测试脚本
├── main
│   ├── CMakeLists.txt
│   └── hello_world_main.c
├── sdkconfig                 构建配置
├── build/                    构建产物
└── README.md                 当前说明文件
```

## 常见问题
| 现象 | 可能原因 | 处理方式 |
| --- | --- | --- |
| 监视器无输出 | 串口号不对或被占用 | 更换正确的 COM 口，关闭其他串口工具后重试 |
| 进入下载模式（`DOWNLOAD(USB/UART0)`） | BOOT 被按住或 GPIO0 被外设拉低 | 松开 BOOT，断开外设后复位 |
| 烧录失败或超时 | 波特率过高或线材不稳定 | 在 `idf.py menuconfig` 降低下载波特率，换线再试 |
| 输出乱码 | 监视器波特率不一致 | 确认 `CONFIG_ESP_CONSOLE_UART_BAUDRATE` 与监视器一致 |
| 仅 USB 口有输出但 UART 无 | 连接方式与控制台配置不匹配 | 改用对应端口或切换控制台配置 |
| 监视器一连接就进入下载模式 | 打开串口触发 DTR/RTS 自动复位，导致 GPIO0 被拉低 | 使用 `idf.py -p COM3 monitor --no-reset` 或检查自动复位线路 |

## 何时使用 --no-reset
当 `idf.py monitor` 一连接就进入下载模式、或串口打开后设备持续复位时，可以使用 `--no-reset` 避免监视器通过 DTR/RTS 触发自动复位。常见成因包括：自动下载线路接反、DTR/RTS 直连而无反相电路、BOOT/IO0 被外设拉低或按键卡住。

## 快速上手流程
```
连接设备
   |
   v
idf.py set-target esp32s3
   |
   v
idf.py menuconfig  (可选)
   |
   v
idf.py build
   |
   v
idf.py -p COM3 flash
   |
   v
idf.py -p COM3 monitor
   |
   v
idf.py -p COM3 monitor --no-reset
```

## 参考链接
- ESP32 入门指南：https://docs.espressif.com/projects/esp-idf/en/stable/get-started/index.html
- ESP32-S2 入门指南：https://docs.espressif.com/projects/esp-idf/en/latest/esp32s2/get-started/index.html
- ESP-IDF 构建系统说明：https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/build-system.html
- 技术支持论坛：https://esp32.com/
- 缺陷与需求反馈：https://github.com/espressif/esp-idf/issues
