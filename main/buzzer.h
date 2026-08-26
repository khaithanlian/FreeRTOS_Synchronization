#ifndef BUZZER_H
#define BUZZER_H

typedef enum
{
    BUZZER_OFF = 0,
    BUZZER_ON
} buzzer_state_t;

void buzzer_init(void);
void buzzer_set(buzzer_state_t state);

#endif