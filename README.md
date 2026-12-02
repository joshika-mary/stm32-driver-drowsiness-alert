# Smart Driver Drowsiness Alert System (STM32)

Course project for **B23ECP501 – Microprocessors and Microcontrollers**,
Dept. of Electronics and Communication Engineering,
KIT – Kalaignarkarunanidhi Institute of Technology, Coimbatore (Anna University, Chennai).
Supervisor: Mr. C Ramesh · Academic year 2026–27.

An STM32 reads an IR eye-blink sensor, times how long the "eye closed" signal persists,
and turns on an LED and buzzer when it exceeds a configurable threshold.

> **Educational prototype only.** Not a certified automotive safety device and must not be
> relied on while driving. If you feel sleepy, stop in a safe place and rest.

## Status
Reference design and firmware. Board, sensor and pin choices below are a **proposed configuration**
and have **not been verified on hardware**. Test results are pending in
[docs/test-results.md](docs/test-results.md). Confirm each value against your own build before relying on it.

## Team
| Name | Roll No. |
|---|---|
| Jeeva S | 711524BEC041 |
| Joshika Mary R | 711524BEC043 |
| Mahadevan R | 711524BEC054 |
| Rajalakshmi S | 711524BEC080 |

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

See [docs/wiring.md](docs/wiring.md). **Many STM32 GPIOs are not 5 V tolerant** – check your board.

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
Record real observations in [docs/test-results.md](docs/test-results.md). Do not submit expected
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

Total crash deaths are not drowsiness deaths; do not present them as such.

## Report
Full report: `docs/smart_driver_drowsiness_project_report.pdf`

## License
MIT – see [LICENSE](LICENSE).
