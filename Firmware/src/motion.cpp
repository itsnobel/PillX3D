#include "motion.h"
#include "board_pins.h"
#include "config.h"
#include <Arduino.h>
#include <stdlib.h>

namespace {
inline void pulseStep(uint8_t step_pin, uint8_t dir_pin, long delta, uint32_t delay_us) {
  if (delta == 0) return;
  digitalWrite(dir_pin, delta > 0 ? HIGH : LOW);
  long count = labs(delta);
  for (long i = 0; i < count; ++i) {
    digitalWrite(step_pin, HIGH);
    delayMicroseconds(3);
    digitalWrite(step_pin, LOW);
    delayMicroseconds(delay_us);
  }
}
} // namespace

void motionInit() {
  const uint8_t out_pins[] = {
      X_DIR_PIN, X_STEP_PIN, Y_DIR_PIN, Y_STEP_PIN,
      Z_DIR_PIN, Z_STEP_PIN, E0_DIR_PIN, E0_STEP_PIN,
      E1_DIR_PIN, E1_STEP_PIN, MOT_EN_PIN
  };
  for (uint8_t p : out_pins) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  pinMode(X_DIAG_PIN, INPUT_PULLDOWN);
  pinMode(Y_DIAG_PIN, INPUT_PULLDOWN);

  // Active-LOW enable -> start disabled
  digitalWrite(MOT_EN_PIN, HIGH);
}

void motionEnable(bool enable) {
  digitalWrite(MOT_EN_PIN, enable ? LOW : HIGH);
}

void motionMoveRelative(long dx, long dy, long dz, long de0, long de1,
                        float hotend_c, bool allow_cold_extrude) {
  motionEnable(true);
  pulseStep(X_STEP_PIN, X_DIR_PIN, dx, DEFAULT_STEP_DELAY_US);
  pulseStep(Y_STEP_PIN, Y_DIR_PIN, dy, DEFAULT_STEP_DELAY_US);
  pulseStep(Z_STEP_PIN, Z_DIR_PIN, dz, Z_STEP_DELAY_US);

  if (allow_cold_extrude || hotend_c >= COLD_EXTRUDE_MIN_C) {
    pulseStep(E0_STEP_PIN, E0_DIR_PIN, de0, DEFAULT_STEP_DELAY_US);
    pulseStep(E1_STEP_PIN, E1_DIR_PIN, de1, DEFAULT_STEP_DELAY_US);
  }
}

void motionHomeXY() {
  motionEnable(true);
  digitalWrite(X_DIR_PIN, LOW);
  digitalWrite(Y_DIR_PIN, LOW);

  for (int i = 0; i < 4000; ++i) {
    bool x_hit = (digitalRead(X_DIAG_PIN) == HIGH);
    bool y_hit = (digitalRead(Y_DIAG_PIN) == HIGH);
    if (!x_hit) {
      digitalWrite(X_STEP_PIN, HIGH);
      delayMicroseconds(3);
      digitalWrite(X_STEP_PIN, LOW);
    }
    if (!y_hit) {
      digitalWrite(Y_STEP_PIN, HIGH);
      delayMicroseconds(3);
      digitalWrite(Y_STEP_PIN, LOW);
    }
    delayMicroseconds(700);
    if (x_hit && y_hit) break;
  }
}
