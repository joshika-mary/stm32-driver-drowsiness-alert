#ifndef DROWSINESS_ALERT_H
#define DROWSINESS_ALERT_H

#include "main.h"   /* CubeMX-generated; needs pins labelled SENSOR, LED, BUZZER */

/* ---- Prototype parameters: tune after bench testing ---- */
#define CLOSED_THRESHOLD_MS  1500U  /* closed-eye time before alert (prototype value, not a standard) */
#define DEBOUNCE_MS            50U  /* input must be stable this long to count */

/* ASSUMPTION, not bench-verified: many IR modules go LOW when reflection is detected.
   Swap to GPIO_PIN_SET if your module behaves the opposite way. */
#define SENSOR_CLOSED_LEVEL  GPIO_PIN_RESET

void DrowsinessAlert_Init(void);
void DrowsinessAlert_Update(void);  /* call every loop iteration; non-blocking */

#endif
