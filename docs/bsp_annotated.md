# BSP 逐行讲解

本文档逐行解释板级支持包文件：`components/bsp/bsp.c` 与 `components/bsp/include/bsp.h`。

## bsp.c 原始代码（带行号）
```c
001 | #include "bsp.h"
002 |
003 | #include "driver/gpio.h"
004 | #include "esp_log.h"
005 |
006 | #define LOG_TAG "BSP"
007 |
008 | #define BSP_GPIO_BACKLIGHT GPIO_NUM_20
009 | #define BSP_GPIO_BUTTON GPIO_NUM_10
010 |
011 | esp_err_t bsp_init(void)
012 | {
013 |     /* 配置背光输出：默认推挽输出，不启用上下拉 */
014 |     gpio_config_t output_cfg = {
015 |         .pin_bit_mask = 1ULL << BSP_GPIO_BACKLIGHT,
016 |         .mode = GPIO_MODE_OUTPUT,
017 |         .pull_up_en = GPIO_PULLUP_DISABLE,
018 |         .pull_down_en = GPIO_PULLDOWN_DISABLE,
019 |         .intr_type = GPIO_INTR_DISABLE,
020 |     };
021 |     esp_err_t err = gpio_config(&output_cfg);
022 |     if (err != ESP_OK) {
023 |         ESP_LOGE(LOG_TAG, "Backlight GPIO config failed: %s", esp_err_to_name(err));
024 |         return err;
025 |     }
026 |
027 |     /* 配置按键输入：使用内部上拉，按下时电平为低 */
028 |     gpio_config_t input_cfg = {
029 |         .pin_bit_mask = 1ULL << BSP_GPIO_BUTTON,
030 |         .mode = GPIO_MODE_INPUT,
031 |         .pull_up_en = GPIO_PULLUP_ENABLE,
032 |         .pull_down_en = GPIO_PULLDOWN_DISABLE,
033 |         .intr_type = GPIO_INTR_DISABLE,
034 |     };
035 |     err = gpio_config(&input_cfg);
036 |     if (err != ESP_OK) {
037 |         ESP_LOGE(LOG_TAG, "Button GPIO config failed: %s", esp_err_to_name(err));
038 |         return err;
039 |     }
040 |
041 |     /* 上电默认关闭背光，避免上电即亮导致误判 */
042 |     bsp_backlight_set(false);
043 |     return ESP_OK;
044 | }
045 |
046 | void bsp_backlight_set(bool on)
047 | {
048 |     /* 统一背光控制入口，方便后续扩展 PWM 或亮度控制 */
049 |     gpio_set_level(BSP_GPIO_BACKLIGHT, on ? 1 : 0);
050 | }
051 |
052 | bool bsp_button_is_pressed(void)
053 | {
054 |     /* 低电平表示按下：与上拉配置匹配 */
055 |     int level = gpio_get_level(BSP_GPIO_BUTTON);
056 |     return level == 0;
057 | }
```

## bsp.c 逐行注释版代码（带行号）
```c
001 | #include "bsp.h"                         // 引入 BSP 头文件
002 |                                          // 空行：分隔包含区
003 | #include "driver/gpio.h"                 // GPIO 驱动头文件
004 | #include "esp_log.h"                     // 日志接口
005 |                                          // 空行：分隔包含区与宏定义
006 | #define LOG_TAG "BSP"                    // BSP 日志标签
007 |                                          // 空行：分隔宏定义
008 | #define BSP_GPIO_BACKLIGHT GPIO_NUM_20   // 背光 GPIO 定义
009 | #define BSP_GPIO_BUTTON GPIO_NUM_10      // 按键 GPIO 定义
010 |                                          // 空行：分隔宏定义与函数
011 | esp_err_t bsp_init(void)                 // BSP 初始化函数声明
012 | {                                        // 函数体开始
013 |     /* 配置背光输出：默认推挽输出，不启用上下拉 */ // 背光输出说明
014 |     gpio_config_t output_cfg = {         // 背光 GPIO 配置结构体
015 |         .pin_bit_mask = 1ULL << BSP_GPIO_BACKLIGHT, // 设置输出引脚位掩码
016 |         .mode = GPIO_MODE_OUTPUT,        // 输出模式
017 |         .pull_up_en = GPIO_PULLUP_DISABLE, // 禁用上拉
018 |         .pull_down_en = GPIO_PULLDOWN_DISABLE, // 禁用下拉
019 |         .intr_type = GPIO_INTR_DISABLE,  // 禁用中断
020 |     };                                   // 结构体初始化结束
021 |     esp_err_t err = gpio_config(&output_cfg); // 应用背光 GPIO 配置
022 |     if (err != ESP_OK) {                 // 判断配置是否成功
023 |         ESP_LOGE(LOG_TAG, "Backlight GPIO config failed: %s", esp_err_to_name(err)); // 输出错误原因
024 |         return err;                      // 失败返回错误码
025 |     }                                    // if 结束
026 |                                          // 空行：分隔逻辑块
027 |     /* 配置按键输入：使用内部上拉，按下时电平为低 */ // 按键输入说明
028 |     gpio_config_t input_cfg = {          // 按键 GPIO 配置结构体
029 |         .pin_bit_mask = 1ULL << BSP_GPIO_BUTTON, // 设置按键引脚位掩码
030 |         .mode = GPIO_MODE_INPUT,         // 输入模式
031 |         .pull_up_en = GPIO_PULLUP_ENABLE, // 启用内部上拉
032 |         .pull_down_en = GPIO_PULLDOWN_DISABLE, // 禁用下拉
033 |         .intr_type = GPIO_INTR_DISABLE,  // 禁用中断
034 |     };                                   // 结构体初始化结束
035 |     err = gpio_config(&input_cfg);       // 应用按键 GPIO 配置
036 |     if (err != ESP_OK) {                 // 判断配置是否成功
037 |         ESP_LOGE(LOG_TAG, "Button GPIO config failed: %s", esp_err_to_name(err)); // 输出错误原因
038 |         return err;                      // 失败返回错误码
039 |     }                                    // if 结束
040 |                                          // 空行：分隔逻辑块
041 |     /* 上电默认关闭背光，避免上电即亮导致误判 */ // 默认关闭背光说明
042 |     bsp_backlight_set(false);            // 关闭背光
043 |     return ESP_OK;                       // 返回初始化成功
044 | }                                        // 函数结束
045 |                                          // 空行：分隔函数
046 | void bsp_backlight_set(bool on)          // 背光控制函数声明
047 | {                                        // 函数体开始
048 |     /* 统一背光控制入口，方便后续扩展 PWM 或亮度控制 */ // 控制入口说明
049 |     gpio_set_level(BSP_GPIO_BACKLIGHT, on ? 1 : 0); // 设置 GPIO 电平
050 | }                                        // 函数结束
051 |                                          // 空行：分隔函数
052 | bool bsp_button_is_pressed(void)         // 按键读取函数声明
053 | {                                        // 函数体开始
054 |     /* 低电平表示按下：与上拉配置匹配 */ // 按键电平语义说明
055 |     int level = gpio_get_level(BSP_GPIO_BUTTON); // 读取 GPIO 电平
056 |     return level == 0;                   // 低电平为按下
057 | }                                        // 函数结束
```

## bsp.h 原始代码（带行号）
```c
001 | #pragma once
002 |
003 | #include <stdbool.h>
004 | #include "esp_err.h"
005 |
006 | /* 初始化板级 GPIO：背光输出与按键输入，失败返回错误码 */
007 | esp_err_t bsp_init(void);
008 | /* 控制背光开关：true 亮，false 灭 */
009 | void bsp_backlight_set(bool on);
010 | /* 读取按键是否按下：内部已按“低电平按下”处理 */
011 | bool bsp_button_is_pressed(void);
```

## bsp.h 逐行注释版代码（带行号）
```c
001 | #pragma once                             // 头文件防重复包含
002 |                                          // 空行：分隔区域
003 | #include <stdbool.h>                     // bool 类型定义
004 | #include "esp_err.h"                     // ESP-IDF 错误码定义
005 |                                          // 空行：分隔包含与声明区
006 | /* 初始化板级 GPIO：背光输出与按键输入，失败返回错误码 */ // 接口说明
007 | esp_err_t bsp_init(void);                // BSP 初始化函数声明
008 | /* 控制背光开关：true 亮，false 灭 */     // 接口说明
009 | void bsp_backlight_set(bool on);         // 背光控制函数声明
010 | /* 读取按键是否按下：内部已按“低电平按下”处理 */ // 接口说明
011 | bool bsp_button_is_pressed(void);        // 按键读取函数声明
```
