#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "freertos/semphr.h"

#include "led.h"
#include "buzzer.h"
#include "button.h"
#include "pir.h"
#include "alarm_timer.h"
#include "alarm_controller.h"

#define EVENT_BUTTON 0x01UL
#define EVENT_MOTION 0x02UL

#define ARMED_BIT (1 << 0)

static EventGroupHandle_t system_events;
static TaskHandle_t controller_task_handle;
static SemaphoreHandle_t output_mutex;

static void controller_task(void *pvParameters)
{
    uint32_t events;

    while (1)
    {
        if (xTaskNotifyWait(
                0,
                EVENT_BUTTON | EVENT_MOTION,
                &events,
                portMAX_DELAY
            ) == pdTRUE)
        {
            if (events & EVENT_BUTTON)
            {
                EventBits_t bits =
                    xEventGroupGetBits(system_events);

                if (bits & ARMED_BIT)
                {
                    xEventGroupClearBits(
                        system_events,
                        ARMED_BIT
                    );

                    printf("Controller: SYSTEM DISARMED\n");

                    if (xSemaphoreTake(output_mutex, portMAX_DELAY) == pdTRUE)
                    {
                        led_set(LED_ON);
                        buzzer_set(BUZZER_ON);

                        xSemaphoreGive(output_mutex);
                    }

                }
                else
                {
                    xEventGroupSetBits(
                        system_events,
                        ARMED_BIT
                    );

                    printf("Controller: SYSTEM ARMED\n");
                }
            }

            if (events & EVENT_MOTION)
            {
                EventBits_t bits =
                    xEventGroupGetBits(system_events);

                if (bits & ARMED_BIT)
                {
                    printf(
                        "Controller: MOTION DETECTED - ALARM!\n"
                    );

                    led_set(LED_ON);
                    buzzer_set(BUZZER_ON);

                    alarm_timer_start();
                }
                else
                {
                    printf(
                        "Controller: MOTION DETECTED - SYSTEM DISARMED\n"
                    );
                }
            }
        }
    }
}

void alarm_controller_timer_expired(void)
{
    printf("Controller: ALARM TIMER EXPIRED\n");

    led_set(LED_OFF);
    buzzer_set(BUZZER_OFF);
}

static void alarm_monitor_task(void *pvParameters)
{
    while (1)
    {
        if (xSemaphoreTake(
                output_mutex,
                portMAX_DELAY
            ) == pdTRUE)
        {
            printf("Monitor Task: checking alarm outputs\n");

            vTaskDelay(pdMS_TO_TICKS(1000));

            xSemaphoreGive(output_mutex);
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}


void alarm_controller_start(void)
{
    led_init();
    buzzer_init();

    system_events = xEventGroupCreate();
    output_mutex = xSemaphoreCreateMutex();

    if (output_mutex == NULL)
    {
        printf("ERROR: Output mutex creation failed\n");
        return;
    }

    if (system_events == NULL)
    {
        printf("ERROR: Event group creation failed\n");
        return;
    }

    xTaskCreate(
        controller_task,
        "ControllerTask",
        4096,
        NULL,
        5,
        &controller_task_handle
    );
    xTaskCreate(
        alarm_monitor_task,
        "AlarmMonitor",
        2048,
        NULL,
        5,
        NULL
    );
    alarm_timer_init();

    button_start(controller_task_handle);
    pir_start(controller_task_handle);

    printf(
        "Alarm response controller started\n"
    );
}

