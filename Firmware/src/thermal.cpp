#include "thermal.h"
#include "board_pins.h"
#include "config.h"
#include <Arduino.h>
#include <math.h>

namespace {
float    hotend_target_c = 0.0f;
float    bed_target_c    = 0.0f;
float    hotend_temp_c   = 25.0f;
float    bed_temp_c      = 25.0f;
uint8_t  bed_duty        = 0;
bool     fault_latched   = false;
uint32_t ssr_window_start_ms = 0;

float readThermistorC(uint8_t pin) {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < ADC_OVERSAMPLE_COUNT; ++i) {
    sum += static_cast<uint32_t>(analogRead(pin));
  }
  float raw = static_cast<float>(sum) / static_cast<float>(ADC_OVERSAMPLE_COUNT);
  if (raw <= 8.0f || raw >= 4087.0f) {
    return NAN; // Open or shorted thermistor
  }
  float frac = raw / 4095.0f;
  float r_ntc = SERIES_PULL_UP_OHMS * (frac / (1.0f - frac));
  float steinhart = logf(r_ntc / THERMISTOR_R0) / THERMISTOR_BETA;
  steinhart += 1.0f / 298.15f;
  return (1.0f / steinhart) - 273.15f;
}

uint8_t computePid(float current_c, float target_c, float& integral, float kp, float ki) {
  if (target_c <= 1.0f) {
    integral = 0.0f;
    return 0;
  }
  float err = target_c - current_c;
  integral = constrain(integral + err * 0.1f * ki, -100.0f, 100.0f);
  float out = err * kp + integral;
  return static_cast<uint8_t>(constrain(out, 0.0f, 255.0f));
}
} // namespace

void thermalInit() {
  analogReadResolution(12);
  pinMode(HOTEND_PWM_PIN, OUTPUT);
  pinMode(FAN_PWM_PIN, OUTPUT);
  pinMode(BED_PWM_PIN, OUTPUT);

  digitalWrite(HOTEND_PWM_PIN, LOW);
  digitalWrite(FAN_PWM_PIN, LOW);
  digitalWrite(BED_PWM_PIN, LOW);
  ssr_window_start_ms = millis();
}

void thermalUpdate(bool allow_heating) {
  static float e0_i  = 0.0f;
  static float bed_i = 0.0f;

  float e0  = readThermistorC(TEMP_E0_PIN);
  float bed = readThermistorC(TEMP_BED_PIN);

  if (!isnan(e0))  hotend_temp_c = 0.75f * hotend_temp_c + 0.25f * e0;
  if (!isnan(bed)) bed_temp_c    = 0.75f * bed_temp_c    + 0.25f * bed;

  if (allow_heating && (hotend_target_c > 1.0f)) {
    if (isnan(e0) || hotend_temp_c > MAX_HOTEND_TEMP_C || hotend_temp_c < MIN_VALID_TEMP_C) {
      fault_latched = true;
    }
  }
  if (allow_heating && (bed_target_c > 1.0f)) {
    if (isnan(bed) || bed_temp_c > MAX_BED_TEMP_C || bed_temp_c < MIN_VALID_TEMP_C) {
      fault_latched = true;
    }
  }

  if (!allow_heating || fault_latched) {
    analogWrite(HOTEND_PWM_PIN, 0);
    bed_duty = 0;
    digitalWrite(BED_PWM_PIN, LOW);
    return;
  }

  analogWrite(HOTEND_PWM_PIN, computePid(hotend_temp_c, hotend_target_c, e0_i, 18.0f, 1.0f));
  bed_duty = computePid(bed_temp_c, bed_target_c, bed_i, 22.0f, 0.8f);
}

void thermalServiceBedSSR() {
  if (fault_latched || bed_duty == 0) {
    digitalWrite(BED_PWM_PIN, LOW);
    return;
  }
  if (bed_duty >= 255) {
    digitalWrite(BED_PWM_PIN, HIGH);
    return;
  }
  uint32_t now = millis();
  uint32_t elapsed = now - ssr_window_start_ms;
  if (elapsed >= BED_SSR_WINDOW_MS) {
    ssr_window_start_ms = now;
    elapsed = 0;
  }
  uint32_t on_ms = (static_cast<uint32_t>(bed_duty) * BED_SSR_WINDOW_MS) / 255U;
  digitalWrite(BED_PWM_PIN, elapsed < on_ms ? HIGH : LOW);
}

float thermalGetHotendC() { return hotend_temp_c; }
float thermalGetBedC()    { return bed_temp_c; }

void thermalSetHotendTarget(float target_c) {
  hotend_target_c = constrain(target_c, 0.0f, MAX_HOTEND_TEMP_C);
}

void thermalSetBedTarget(float target_c) {
  bed_target_c = constrain(target_c, 0.0f, MAX_BED_TEMP_C);
}

void thermalSetFanDuty(uint8_t duty) {
  analogWrite(FAN_PWM_PIN, duty);
}

void thermalEmergencyStop() {
  fault_latched = true;
  hotend_target_c = 0.0f;
  bed_target_c = 0.0f;
  bed_duty = 0;
  analogWrite(HOTEND_PWM_PIN, 0);
  digitalWrite(BED_PWM_PIN, LOW);
}

void thermalResetFault() { fault_latched = false; }
bool thermalHasFault()   { return fault_latched; }
