# Verification record

## Checks executed

- Desktop C++ compiler (`g++`, C++11, `-Wall -Wextra -Werror`): 14/14 shared alert logic cases passed. This compiles AlertLogic.h, not the Arduino hardware sketch.
- Node.js: 14/14 matching JavaScript cases and two invalid-number cases passed.
- Chromium via Playwright: 14/14 actual UI cases passed, plus blank input, reset and slider behavior. Mobile viewport had no horizontal overflow; no JavaScript page errors. HTML was loaded directly into Chromium because local file URL navigation was restricted in the test environment. The mobile screenshot was visually inspected.
- Original pressure-only sketch was preserved from the report transcription. No original project files changed.
- New docs and simulator use the same range and threshold as revised firmware. Pin map checked against original and revised sketch; D7 is unused by the original LCD/buzzer/contrast assignments.

## Reproduce

From the repository root:

```sh
g++ -std=c++11 -Wall -Wextra -Werror tests/test_logic.cpp -o /tmp/intelltyre-test
/tmp/intelltyre-test tests/cases.csv
node tests/test_browser.cjs
```

Optional UI test: `python tests/test_ui.py` requires Python Playwright and Chromium installed at `/usr/bin/chromium` (Linux). This checks simulated controls, not hardware.

## Not verified

Actual Arduino AVR compilation (Arduino CLI and board libraries unavailable), physical sensor polarity/voltage, LCD contrast circuit, calibration, metal proximity distance, timing and real hardware operation. No automotive suitability claim. The original report's test percentages have not been independently verified. Full sensor-failure detection is not guaranteed by a numerical range check.
