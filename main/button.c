#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"

#include "board.h"
#include "button.h"

#define BUTTON_POLL_MS 50

#define EVENT_BUTTON 0x01UL

static TaskHandle_t controller_task_handle;

static void button_task(void *pvParameters)
{
    int previous_state = 1;

    while (1)
    {
        int current_state = gpio_get_level(BUTTON_GPIO);

        if (previous_state == 1 && current_state == 0)
        {
            xTaskNotify(
                controller_task_handle,
                EVENT_BUTTON,
                eSetBits
            );

            vTaskDelay(pdMS_TO_TICKS(200));
        }

        previous_state = current_state;

        vTaskDelay(
            pdMS_TO_TICKS(BUTTON_POLL_MS)
        );
    }
}

void button_start(TaskHandle_t controller_task)
{
    controller_task_handle = controller_task;

    gpio_config_t config = {
        .pin_bit_mask = 1ULL << BUTTON_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&config);

    xTaskCreate(
        button_task,
        "ButtonTask",
        2048,
        NULL,
        5,
        NULL
    );
}