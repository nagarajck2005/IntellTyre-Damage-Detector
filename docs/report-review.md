# Technical review and corrected project description

Source: supplied 27-page INTELLTYRE DAMAGE DETECTOR academic report. PDF page numbers below refer to the uploaded file, not the printed chapter page numbers. Original PDF is retained separately, unmodified. This is a corrected portfolio technical note, not a replacement for the signed college submission.

## Corrected abstract

IntellTyre is a single-channel academic bench prototype illustrating embedded monitoring and alert logic. The recovered Arduino Uno firmware reads absolute pressure from a BMP180 digital barometric sensor through I2C, converts it into PSI, displays it on a 16×2 LCD and activates a buzzer below a 13 PSI demonstration threshold. The report also proposes metal-proximity monitoring; the recovered code does not implement it. The revised portfolio code introduces a compatible digital metal input, combined alerts and pressure-reading validity checks. A browser simulation demonstrates the expected decision states. It does not establish automotive tyre suitability, physical detection accuracy or actual hardware performance.

## Discrepancies and resolution

| Source pages | Problem | Corrected portfolio treatment |
|---|---|---|
| 6, 14 | Analog pressure conversion and A0 conflict with appendix | BMP180 digital I2C; A4/A5; library returns Pa |
| 26–27 | No metal input or combined condition in original sketch | Archive original; add D7 digital input in separately labelled revision |
| 19–20 | Metal detection presented as puncture risk, but absence implies no risk | Metal proximity is only an indication; clear input does not establish tyre integrity |
| 7–27 | Unrelated gesture-system running header | Correct project title throughout new documentation |
| 9, 13–18, 22 | Unverified or unrelated figures, placeholder captions and non-flowchart images | Original conceptual architecture, explicit captions; no claim of original prototype photographs |
| 21 | Claimed 100 tests and 90–95% individual accuracy; no raw records supplied | Omit measured claims; supply reproducible software checks and expected bench cases |
| 26–27 | 13 PSI alarm lacks absolute/gauge distinction | Absolute barometric demo threshold; 89,632 Pa integer boundary |
| 7, 20, 24 | Broad vehicle deployment and safety claims | Bench-only scope; no actual automotive installation or safety guarantee |
| 25 | Bibliography not verified | Do not reuse citations as verified; link actual sensor/library documentation |

## Methodology

Initialization → read pressure and metal signal → validate sensor reading → evaluate alert → display message and set buzzer → repeat after nominal 500 ms delay. The revised sketch retries initialization if the sensor cannot initialize or a reading falls outside the nominal range. The exact metal module and its polarity are unknown, so active-LOW digital output is a design assumption rather than recovered hardware information.

Pressure conversion: PSI = Pa × 0.00014503773773. Valid readings are 30,000 to 110,000 Pa inclusive. For valid readings, low pressure is Pa < 89,632. The alarm is ON if invalid/unavailable pressure, low pressure, or metal indication is present. The revised sketch adds the invalid-reading case; it is not part of the original appendix logic.

## Results and limitations

No physical accuracy, calibration, response-time, or detection-distance claims are made. The software verification record describes exactly which checks ran. Actual metal sensing depends on the module, mounting and nearby materials; ordinary metal proximity is not proof of puncture. BMP180 is unsuitable for measuring normal inflated tyre pressure. No vehicle or compressed-air tests are required or proposed for this academic demo.

## Conclusion

The portfolio documents the recovered pressure-only project and an explicitly labelled software extension for two-input alert logic. Further professional engineering and validation would be required for any automotive product. The original report and its team attribution remain separate.
