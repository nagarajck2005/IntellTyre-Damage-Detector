# IntellTyre Damage Detector

**Academic ECE team mini-project | 2025–2026 | Report-based portfolio**

A bench demonstration of pressure monitoring and metal-proximity alert logic using Arduino Uno, a BMP180 barometric sensor, a 16×2 LCD and an audible indicator. The original report describes both sensing functions; its recovered appendix implements pressure monitoring only. The revised sketch adds a digital metal input and combined alerts. It is newly prepared code, not the original tested implementation.

> Educational demonstration only. The BMP180 measures absolute atmospheric pressure, not inflated tyre gauge pressure. Do not install on vehicles, connect to pressurized tyres, or rely on this prototype for safety decisions. Metal proximity does not confirm a puncture.

## Repository contents

- Original pressure-only code: recovered from report PDF pp. 26–27 and retained in the private project package. The original team sketch is not redistributed here because team-wide permission has not been independently confirmed.
- [Revised firmware](firmware/revised/IntellTyre/IntellTyre.ino) and [shared alert logic](firmware/revised/IntellTyre/AlertLogic.h) — metal input, combined warning, range validation and initialization retry.
- [Browser simulation](demo/index.html) — fictional sensor inputs only; no hardware required.
- [Pin map and architecture](docs/hardware.md) — known versus proposed connections.
- [Technical report corrections](docs/report-review.md) — original report discrepancies and corrected description.
- [Verification record](docs/verification.md) — actual software checks and remaining limitations.
- [Automated test cases](tests/cases.csv) — expected outcomes; not historical hardware measurements.

## Alert logic

| Pressure reading | Metal input | Buzzer | LCD message |
|---|---|---|---|
| At or above threshold, in range | Clear | OFF | NORMAL (DEMO) |
| Below threshold, in range | Clear | ON | LOW PRESSURE |
| At or above threshold, in range | Detected | ON | METAL DETECTED |
| Below threshold, in range | Detected | ON | BOTH ALERTS |
| Invalid/unavailable | Clear | ON | CHECK SENSOR |
| Invalid/unavailable | Detected | ON | ERROR + METAL |

The report's nominal 13 PSI **absolute** demonstration threshold is retained. Internally the firmware uses integer pascals: low if below 89,632 Pa. Nominal sensor range 30,000–110,000 Pa. Rounded LCD values near the boundary can display 13.000 while the exact Pa value is still below threshold.

## Setup for software review

Open `demo/index.html` in a browser for a safe simulated demonstration. Firmware is written for Arduino Uno using Wire, LiquidCrystal, Adafruit BMP085 Library and its Adafruit BusIO dependency. See the hardware note for unverified module assumptions. The test scripts are for desktop verification, not hardware validation.

## Credits and scope

Based on the team's supplied IntellTyre academic report. The original sketch is recovered from the appendix. The revised implementation, simulation and documentation are subsequent AI-assisted portfolio additions. No individual sole-authorship claim, original team report, personal information, third-party images or unverified accuracy percentages are published in this package. No license is asserted for the original team's work. The original team sketch and report are not published here.
