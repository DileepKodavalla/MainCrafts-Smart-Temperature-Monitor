# MainCrafts Task 1 — Smart Temperature Monitor

ESP32 DevKit-C V4 smart temperature monitor validated in Wokwi across `24.99°C` to `51.09°C` using a 10 kΩ NTC thermistor (β = 3950), 8x ADC averaging, EMA filtering (α = 0.25), three-state alerts with `1.5°C` hysteresis, and non-blocking `millis()` LED/buzzer outputs.

## Hardware & Pinout
- **NTC Sensor (`S`)**: `GPIO34` (`ADC1_CH6`, `ADC_11db`)
- **Green LED (`NORMAL`, < 32.0°C)**: `GPIO25` (220 Ω resistor)
- **Yellow LED (`WARNING`, 32.0°C–37.9°C; clears < 30.5°C)**: `GPIO26` (220 Ω resistor)
- **Red LED (`CRITICAL`, ≥ 38.0°C; clears < 36.5°C)**: `GPIO27` (220 Ω resistor)
- **Piezo Buzzer (2 kHz, 400 ms pulse in `CRITICAL`)**: `GPIO14`

## Files
- `smart_temperature_monitor.ino` — Firmware source
- `Dileep_Task1.pdf` — Internship report and simulation log
- `assets/wokwi-simulation.png` — Wokwi wiring and serial output
