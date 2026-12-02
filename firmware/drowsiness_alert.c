/*
 * Drowsiness alert logic - UNTESTED on hardware until you complete docs/test-results.md.
 * Non-blocking: uses HAL_GetTick(), no HAL_Delay().
 */
#include "drowsiness_alert.h"

static GPIO_PinState last_raw;
static uint32_t      raw_changed_at;
static uint8_t       stable_closed;      /* debounced state: 1 = closed */
static uint32_t      closed_since;
static uint8_t       alert_on;

static void set_alert(uint8_t on)
{
    GPIO_PinState s = on ? GPIO_PIN_SET : GPIO_PIN_RESET;
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, s);
    HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, s);
    alert_on = on;
}

void DrowsinessAlert_Init(void)
{
    set_alert(0);                         /* outputs start in safe (off) state */
    last_raw       = HAL_GPIO_ReadPin(SENSOR_GPIO_Port, SENSOR_Pin);
    raw_changed_at = HAL_GetTick();
    stable_closed  = (last_raw == SENSOR_CLOSED_LEVEL);
    closed_since   = HAL_GetTick();
}

void DrowsinessAlert_Update(void)
{
    uint32_t now = HAL_GetTick();
    GPIO_PinState raw = HAL_GPIO_ReadPin(SENSOR_GPIO_Port, SENSOR_Pin);

    if (raw != last_raw) {                /* input moved: restart debounce window */
        last_raw = raw;
        raw_changed_at = now;
    }

    if ((now - raw_changed_at) >= DEBOUNCE_MS) {
        uint8_t closed = (raw == SENSOR_CLOSED_LEVEL);
        if (closed && !stable_closed) {
            closed_since = now;           /* closed-eye indication begins */
        }
        stable_closed = closed;
    }

    if (stable_closed) {
        if (!alert_on && (now - closed_since) >= CLOSED_THRESHOLD_MS) {
            set_alert(1);
        }
    } else if (alert_on) {
        set_alert(0);                     /* clears when sensor returns to open state */
    }
}
