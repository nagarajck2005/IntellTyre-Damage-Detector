// Revised educational bench demonstration based on the report appendix.
// Not hardware validated; do not use on a vehicle or a pressurized tyre.
#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <LiquidCrystal.h>
#include "AlertLogic.h"

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
Adafruit_BMP085 bmp;
constexpr uint8_t contrastPin = 9;
constexpr uint8_t buzzerPin = 8;
constexpr uint8_t metalPin = 7;
// Assumed compatible, actively driven digital output; model unknown.
constexpr uint8_t metalDetectedLevel = LOW;
bool bmpReady = false;

void clearRow(uint8_t row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
  lcd.setCursor(0, row);
}

void setup() {
  pinMode(contrastPin, OUTPUT);
  analogWrite(contrastPin, 35); // Preserved from the report; bench LCD contrast.
  lcd.begin(16, 2);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Assumes active-HIGH buzzer module.
  pinMode(metalPin, INPUT); // Requires a valid driven logic signal.
  Serial.begin(9600);
  Wire.begin();
  bmpReady = bmp.begin();
}

void loop() {
  // Retry initialization after a missing sensor or out-of-range reading.
  if (!bmpReady) bmpReady = bmp.begin();
  const long pa = bmpReady ? bmp.readPressure() : 0L;
  const bool metal = digitalRead(metalPin) == metalDetectedLevel;
  const AlertState state = evaluateAlert(pa, bmpReady, metal);
  digitalWrite(buzzerPin, state.alarm ? HIGH : LOW);
  if (!state.valid) bmpReady = false;

  clearRow(0);
  if (state.valid) {
    lcd.print(pa * PA_TO_PSI, 3);
    lcd.print(" PSI abs");
  } else {
    lcd.print("BMP180 ERROR");
  }
  clearRow(1);
  lcd.print(state.message);

  Serial.print("Pressure Pa: "); Serial.print(pa);
  Serial.print(" | valid: "); Serial.print(state.valid);
  Serial.print(" | metal: "); Serial.print(state.metal);
  Serial.print(" | alarm: "); Serial.println(state.alarm);
  delay(500); // Processing time is additional; not a hard real-time guarantee.
}
