# Architecture and proposed pin map

```mermaid
flowchart LR
    P[BMP180 absolute pressure] -->|I2C| U[Arduino Uno]
    M[Digital metal-proximity signal] -->|D7 proposed| U
    U --> L[16x2 LCD]
    U --> B[Active-HIGH buzzer module]
```

Conceptual diagram, not a photograph or a verified wiring schematic. The report's code establishes the LCD and buzzer pins; D7 is a new choice. The metal sensor model is not given.

| Device signal | Uno signal | Basis |
|---|---|---|
| BMP180 SDA / SCL | A4 / A5 | Uno I2C bus; appendix uses BMP085 library |
| LCD RS / E | D12 / D11 | Original sketch |
| LCD D4 / D5 / D6 / D7 | D5 / D4 / D3 / D2 | Original sketch |
| LCD contrast | D9 PWM | Original sketch; contrast circuit not validated |
| Buzzer module logic | D8 | Original sketch; active-HIGH assumed |
| Metal module digital output | D7 | New proposed mapping; active-LOW assumed |
| LCD RW | GND | Write-only interface assumption |
| Logic ground reference | GND | Common reference for compatible modules |

Power and interface compatibility depend on the exact breakout/module. BMP180 bare chip VDD is 1.8–3.6 V and VDDIO is 1.62–3.6 V; do not assume a 5 V-tolerant breakout. A module must have suitable regulation/logic-level compatibility. The metal sensor must provide a correctly biased, Uno-compatible driven digital output; a disconnected or floating input is not a valid clear indication. The buzzer output is a logic signal for a compatible module, not a direct load-current design. LCD supply, backlight current limiting and contrast circuit require module-specific verification. Do not use unspecified automotive sensors or vehicle power with this bench design.

The firmware checks initialization and numerical range; an in-range erroneous reading, stuck signal or I2C lockup may remain undetected. No sensor calibration, fault-tolerance or automotive qualification has been established.

## References

- Bosch BMP180 datasheet: https://www.sigmaelectronica.net/wp-content/uploads/2024/06/BST-BMP180-DS000-1509579.pdf
- Adafruit BMP085/BMP180 library and dependency documentation: https://github.com/adafruit/Adafruit-BMP085-Library
- Arduino Uno I2C example for BMP180 breakout: https://github.com/adafruit/Adafruit-BMP180-PCB
