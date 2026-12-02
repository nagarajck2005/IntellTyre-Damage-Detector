#pragma once
// Integer pressure in pascals; 13 psi = 89631.845 Pa (approximately).
// The first integer pressure at or above 13 psi is 89632 Pa.
constexpr long MIN_PA = 30000L;
constexpr long MAX_PA = 110000L;
constexpr long LOW_LIMIT_PA = 89632L;
constexpr double PA_TO_PSI = 0.00014503773773;
struct AlertState {
  bool valid;
  bool low;
  bool metal;
  bool alarm;
  const char* message;
};
inline AlertState evaluateAlert(long pa, bool sensorReady, bool metal) {
  const bool valid = sensorReady && pa >= MIN_PA && pa <= MAX_PA;
  const bool low = valid && pa < LOW_LIMIT_PA;
  const bool alarm = !valid || low || metal;
  const char* message = !valid ? (metal ? "ERROR + METAL" : "CHECK SENSOR")
    : low && metal ? "BOTH ALERTS"
    : low ? "LOW PRESSURE" : metal ? "METAL DETECTED" : "NORMAL (DEMO)";
  return {valid, low, metal, alarm, message};
}
