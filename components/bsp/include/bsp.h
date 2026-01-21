#pragma once

#include <stdbool.h>
#include "esp_err.h"

/* 初始化板级 GPIO：背光输出与按键输入，失败返回错误码 */
esp_err_t bsp_init(void);
/* 控制背光开关：true 亮，false 灭 */
void bsp_backlight_set(bool on);
/* 读取按键是否按下：内部已按“低电平按下”处理 */
bool bsp_button_is_pressed(void);
