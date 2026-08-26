#include "freertos/FreeRTOS.h"
#include "freertos/timers.h"

#include "alarm_timer.h"
#include "alarm_controller.h"

#define ALARM_DURATION_MS 5000

static TimerHandle_t alarm_timer;

static void alarm_timer_callback(TimerHandle_t timer)
{
    alarm_controller_timer_expired();
}

void alarm_timer_init(void)
{
    alarm_timer = xTimerCreate(
        "AlarmTimer",
        pdMS_TO_TICKS(ALARM_DURATION_MS),
        pdFALSE,
        NULL,
        alarm_timer_callback
    );
}

void alarm_timer_start(void)
{
    if (alarm_timer != NULL)
    {
        xTimerStart(
            alarm_timer,
            0
        );
    }
}