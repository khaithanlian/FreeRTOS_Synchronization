#include "driver/gpio.h"

#include "board.h"
#include "buzzer.h"

void buzzer_init(void)
{
    gpio_config_t config = {
        .pin_bit_mask = 1ULL << BUZZER_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&config);
    gpio_set_level(BUZZER_GPIO, 0);
}

void buzzer_set(buzzer_state_t state)
{
    gpio_set_level(BUZZER_GPIO, state);
}
