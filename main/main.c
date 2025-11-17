/******************************************************************************
 * @Author                : adolnb<loro.lorenzonunez@gmail.com>               *
 * @CreatedDate           : 2025-11-13 17:48:19                               *
 * @LastEditors           : adolnb<loro.lorenzonunez@gmail.com>               *
 * @LastEditDate          : 2025-11-14 19:25:17                               *
 * @FilePath              : main.c                                            *
 * @CopyRight             : © 2025 Adonai LN - B0MB0                          *
 *****************************************************************************/



#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/touch_pad.h"
#include "driver/gpio.h"
#include "esp_err.h"

#define TOUCH_PIN TOUCH_PAD_NUM5 // T4 = GPIO13
#define LED_GPIO 2
#define TOUCH_THRESHOLD_PERCENT 90 // 80% del valor base = umbral de toque

static const char *TAG = "Touch_LED";
static uint16_t touch_base_value = 0;
static uint16_t touch_threshold = 0;

void app_main(void)
{
    ESP_LOGI(TAG, "Inicializando Touch Pad y LED...");

    // Inicializar LED
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    // Inicializar touch pad
    ESP_ERROR_CHECK(touch_pad_init());
    ESP_ERROR_CHECK(touch_pad_config(TOUCH_PIN, 0)); // Umbral 0 por ahora

    // Configurar filtro para lecturas más estables
    touch_pad_filter_start(10); // filtro con 10 muestras

    // Calibración inicial
    ESP_LOGI(TAG, "Calibrando sensor táctil...");
    uint32_t sum = 0;
    uint16_t value;

    for (int i = 0; i < 10; i++)
    {
        touch_pad_read_filtered(TOUCH_PIN, &value);
        sum += value;
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    touch_base_value = sum / 10;
    touch_threshold = (touch_base_value * TOUCH_THRESHOLD_PERCENT) / 100;

    ESP_LOGI(TAG, "Valor base: %d | Umbral: %d", touch_base_value, touch_threshold);

    while (1)
    {
        touch_pad_read_filtered(TOUCH_PIN, &value);

        if (value < touch_threshold)
        {
            gpio_set_level(LED_GPIO, 1);
            ESP_LOGI(TAG, "Tocado! Valor: %d", value);
        }
        else
        {
            gpio_set_level(LED_GPIO, 0);
            ESP_LOGI(TAG, "Sin toque. Valor: %d", value);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
