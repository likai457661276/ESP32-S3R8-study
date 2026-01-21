/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_log.h"
#include "esp_system.h"
#include "bsp.h"

#define LOG_TAG "MAIN"

#define BACKLIGHT_TOGGLE_MS 500
#define BUTTON_POLL_MS 20

void app_main(void)
{
    /* 程序入口：先用日志打一个标记，确认系统启动与串口输出正常 */
    ESP_LOGI(LOG_TAG, "Hello world!");

    /* 读取并打印芯片与 Flash 信息，便于确认硬件类型与运行环境 */
    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    ESP_LOGI(LOG_TAG, "This is %s chip with %d CPU core(s), %s%s%s%s",
             CONFIG_IDF_TARGET,
             chip_info.cores,
             (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? "WiFi/" : "",
             (chip_info.features & CHIP_FEATURE_BT) ? "BT" : "",
             (chip_info.features & CHIP_FEATURE_BLE) ? "BLE" : "",
             (chip_info.features & CHIP_FEATURE_IEEE802154) ? ", 802.15.4 (Zigbee/Thread)" : "");

    unsigned major_rev = chip_info.revision / 100;
    unsigned minor_rev = chip_info.revision % 100;
    ESP_LOGI(LOG_TAG, "silicon revision v%d.%d", major_rev, minor_rev);
    if (esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
        ESP_LOGE(LOG_TAG, "Get flash size failed");
        return;
    }

    ESP_LOGI(LOG_TAG, "%" PRIu32 "MB %s flash",
             flash_size / (uint32_t)(1024 * 1024),
             (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    ESP_LOGI(LOG_TAG, "Minimum free heap size: %" PRIu32 " bytes",
             esp_get_minimum_free_heap_size());

    /* 初始化板级支持包：配置背光与按键 GPIO */
    if (bsp_init() != ESP_OK) {
        ESP_LOGE(LOG_TAG, "BSP init failed");
        return;
    }

    bool backlight_on = false;
    /* 记录按键上一次状态，用于检测“状态变化”并减少日志噪声 */
    bool last_pressed = bsp_button_is_pressed();
    /* 记录背光翻转时刻，避免阻塞延时 */
    TickType_t last_toggle = xTaskGetTickCount();

    while (true) {
        TickType_t now = xTaskGetTickCount();
        if ((now - last_toggle) >= pdMS_TO_TICKS(BACKLIGHT_TOGGLE_MS)) {
            backlight_on = !backlight_on;
            bsp_backlight_set(backlight_on);
            /* 周期性翻转背光，验证 GPIO 输出是否生效 */
            last_toggle = now;
        }

        bool pressed = bsp_button_is_pressed();
        if (pressed != last_pressed) {
            /* 仅在状态变化时记录日志：按下/松开 */
            ESP_LOGI(LOG_TAG, "Button %s", pressed ? "PRESSED" : "RELEASED");
            last_pressed = pressed;
        }

        /* 轮询按键，避免过高频率占用 CPU */
        vTaskDelay(pdMS_TO_TICKS(BUTTON_POLL_MS));
    }
}
