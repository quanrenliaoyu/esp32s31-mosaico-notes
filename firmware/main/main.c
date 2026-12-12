/*
 * 阶段 0:最小可启动程序。只打印芯片信息和心跳,不碰任何外设引脚。
 * (特别是 GPIO60/GPIO57 是电源控制脚,在没核对行为前不去动。)
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_psram.h"
#include "esp_system.h"
#include "board_pins.h"

static const char *TAG = "mosaico_base";

void app_main(void)
{
    esp_chip_info_t info;
    esp_chip_info(&info);

    uint32_t flash_size = 0;
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "ESP-Mosaico base alive");
    ESP_LOGI(TAG, "chip model=%d cores=%d rev=v%d.%d", info.model, info.cores,
             info.revision / 100, info.revision % 100);
    ESP_LOGI(TAG, "flash=%u MB, psram=%u MB, free heap=%u KB",
             (unsigned)(flash_size >> 20),
             (unsigned)(esp_psram_get_size() >> 20),
             (unsigned)(esp_get_free_heap_size() >> 10));
    ESP_LOGI(TAG, "LCD %dx%d", BOARD_LCD_H_RES, BOARD_LCD_V_RES);

    for (int n = 0;; n++) {
        ESP_LOGI(TAG, "heartbeat %d", n);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
