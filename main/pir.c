#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"

#include "board.h"
#include "pir.h"

#define PIR_POLL_MS 100

#define EVENT_MOTION 0x02UL

static TaskHandle_t controller_task_handle;

static void pir_task(void *pvParameters)
{
    int previous_state = 0;

    while (1)
    {
        int current_state = gpio_get_level(PIR_GPIO);

        if (previous_state == 0 && current_state == 1)
        {
            xTaskNotify(
                controller_task_handle,
                EVENT_MOTION,
                eSetBits
            );
        }

        previous_state = current_state;

        vTaskDelay(
            pdMS_TO_TICKS(PIR_POLL_MS)
        );
    }
}

void pir_start(TaskHandle_t controller_task)
{
    controller_task_handle = controller_task;

    gpio_config_t config = {
        .pin_bit_mask = 1ULL << PIR_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&config);

    xTaskCreate(
        pir_task,
        "PIRTask",
        2048,
        NULL,
        5,
        NULL
    );
}