 ## How it works
```
IR eye-blink sensor -> STM32 GPIO input -> debounce + timer logic -> LED + buzzer
```
1. Initialise sensor input, LED and buzzer.
2. Read the sensor repeatedly (debounced).
3. When a closed-eye level begins, start a timer.
4. If it persists past `CLOSED_THRESHOLD_MS`, activate LED + buzzer.
5. When the sensor returns to open-eye, reset the timer and clear the alert.

The threshold is a prototype parameter, not a medical or automotive standard.

## Hardware
- STM32 dev board: **STM32F103C8T6 "Blue Pill"** (proposed configuration)
- IR eye-blink sensor module: **IR reflective eye-blink sensor with digital OUT (LM393 comparator type)** (proposed configuration)
- Active buzzer (use a transistor driver if it draws more than the GPIO can supply)
- LED + current-limiting resistor (220 Ω–1 kΩ)
- Breadboard, jumper wires, USB cable, cardboard/foam-board base

See [wiring.md). **Many STM32 GPIOs are not 5 V tolerant** – check your board.

## Software
STM32CubeIDE (HAL). Firmware lives in [`firmware/`](firmware/).

## Build and flash
1. In STM32CubeIDE, create a project for your board.
2. In the `.ioc`, set three pins with these **user labels**: `SENSOR` (GPIO input),
   `LED` (output), `BUZZER` (output). CubeMX then generates `SENSOR_Pin`, `LED_GPIO_Port`, etc. in `main.h`.
3. Copy `firmware/drowsiness_alert.c` into `Core/Src/` and `drowsiness_alert.h` into `Core/Inc/`.
4. In `main.c`: `#include "drowsiness_alert.h"`, call `DrowsinessAlert_Init();` after `MX_GPIO_Init();`
   and `DrowsinessAlert_Update();` inside `while (1)`.
5. Set `SENSOR_CLOSED_LEVEL` in `drowsiness_alert.h` from your bench test, then build and flash.

## Testing
Record real observations in [test-results.md). Do not submit expected
results as observed ones.

## Limitations
A basic IR module is affected by sunlight, glasses, head movement and alignment; a single sensor
cannot diagnose fatigue; there is no vehicle integration.

## Future work
Purpose-built or camera-based eye-state detection, calibration and filtering, vibration/display alerts,
event logging, systematic multi-user testing.

## Road-safety references
Use the exact edition/figures you cite in your final report:
- MoRTH, Government of India, *Road Accidents in India* (annual).
- WHO, *Road traffic injuries* fact sheet.

## Report
Full report: `dsmart_driver_drowsiness_project_report.pdf`

## License
MIT – see [LICENSE](LICENSE).
