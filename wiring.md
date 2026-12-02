# Wiring (planning guide)

Proposed pin map, **not verified on hardware**. Change it if your build differs.

| Signal | Connects to | STM32 pin | Notes |
|---|---|---|---|
| Sensor VCC | 3.3 V from the board (module supports 3.3–5 V) | 3V3 | Must be supported by the board setup |
| Sensor GND | STM32 GND | GND | Common ground is required |
| Sensor OUT | GPIO input (label `SENSOR`) | PA0 | Output must be 3.3 V-safe unless the pin is documented 5 V tolerant |
| LED anode | GPIO output (label `LED`) via resistor | PB0 | 220 Ω–1 kΩ; cathode to GND |
| Buzzer signal | GPIO output (label `BUZZER`) | PB1 | Use a transistor driver + flyback protection if current exceeds GPIO limit |

Board model: STM32F103C8T6 Blue Pill (proposed)
Sensor model: IR reflective eye-blink module, digital OUT (proposed)
