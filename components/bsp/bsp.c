#include "bsp.h"

#include "driver/gpio.h"
#include "esp_log.h"

#define LOG_TAG "BSP"

#define BSP_GPIO_BACKLIGHT GPIO_NUM_20
#define BSP_GPIO_BUTTON GPIO_NUM_10

esp_err_t bsp_init(void)
{
    /* 配置背光输出：默认推挽输出，不启用上下拉 */
    gpio_config_t output_cfg = {
        .pin_bit_mask = 1ULL << BSP_GPIO_BACKLIGHT,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&output_cfg);
    if (err != ESP_OK) {
        ESP_LOGE(LOG_TAG, "Backlight GPIO config failed: %s", esp_err_to_name(err));
        return err;
    }

    /* 配置按键输入：使用内部上拉，按下时电平为低 */
    gpio_config_t input_cfg = {
        .pin_bit_mask = 1ULL << BSP_GPIO_BUTTON,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    err = gpio_config(&input_cfg);
    if (err != ESP_OK) {
        ESP_LOGE(LOG_TAG, "Button GPIO config failed: %s", esp_err_to_name(err));
        return err;
    }

    /* 上电默认关闭背光，避免上电即亮导致误判 */
    bsp_backlight_set(false);
    return ESP_OK;
}

void bsp_backlight_set(bool on)
{
    /* 统一背光控制入口，方便后续扩展 PWM 或亮度控制 */
    gpio_set_level(BSP_GPIO_BACKLIGHT, on ? 1 : 0);
}

bool bsp_button_is_pressed(void)
{
    /* 低电平表示按下：与上拉配置匹配 */
    int level = gpio_get_level(BSP_GPIO_BUTTON);
    return level == 0;
}
