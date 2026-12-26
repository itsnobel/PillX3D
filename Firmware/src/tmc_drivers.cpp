#include "tmc_drivers.h"
#include "board_pins.h"
#include "config.h"
#include <HardwareSerial.h>
#include <TMCStepper.h>

namespace {
// Hardware USART2 shared bus with R18 (1 kOhm) TX2 -> RX2 isolation
HardwareSerial SerialTMC(TMC_UART_RX, TMC_UART_TX);

// Only U1..U4 are on the UART bus! U5 (E1) is strictly standalone.
constexpr uint8_t UART_DRIVER_COUNT = 4;
constexpr uint8_t ADDRS[UART_DRIVER_COUNT] = {0, 1, 2, 3}; // X=00, Y=01, Z=10, E0=11
const char* NAMES[UART_DRIVER_COUNT] = {"X(U1)", "Y(U2)", "Z(U3)", "E0(U4)"};

TMC2209Stepper drvX(&SerialTMC, TMC_R_SENSE, ADDRS[0]);
TMC2209Stepper drvY(&SerialTMC, TMC_R_SENSE, ADDRS[1]);
TMC2209Stepper drvZ(&SerialTMC, TMC_R_SENSE, ADDRS[2]);
TMC2209Stepper drvE0(&SerialTMC, TMC_R_SENSE, ADDRS[3]);

TMC2209Stepper* drivers[UART_DRIVER_COUNT] = {&drvX, &drvY, &drvZ, &drvE0};
} // namespace

void tmcInitBus() {
  SerialTMC.begin(TMC_UART_BAUD);
  delay(20);

  for (uint8_t i = 0; i < UART_DRIVER_COUNT; ++i) {
    TMC2209Stepper* d = drivers[i];
    d->begin();
    d->toff(4);
    d->blank_time(24);
    d->rms_current(TMC_RMS_CURRENT_MA);
    d->microsteps(TMC_MICROSTEPS);
    d->en_spreadCycle(false); // StealthChop2 silent mode
    d->pwm_autoscale(true);
    d->intpol(true);
  }

  // Sensorless homing ONLY on X (U1) and Y (U2). Z DIAG is unconnected for gear safety.
  drvX.TCOOLTHRS(0xFFFFF);
  drvY.TCOOLTHRS(0xFFFFF);
  drvX.SGTHRS(TMC_X_SGTHRS);
  drvY.SGTHRS(TMC_Y_SGTHRS);
}

bool tmcCheckDriverComm(uint8_t idx) {
  if (idx >= UART_DRIVER_COUNT) return false;
  return drivers[idx]->test_connection() == 0;
}

void tmcSetCurrent(uint8_t idx, uint16_t current_ma) {
  if (idx >= UART_DRIVER_COUNT) return;
  drivers[idx]->rms_current(current_ma);
}

void tmcSetStallGuard(uint8_t idx, uint8_t threshold) {
  if (idx >= 2) return; // Only X and Y have DIAG wired
  drivers[idx]->SGTHRS(threshold);
}

void tmcPrintStatus() {
  for (uint8_t i = 0; i < UART_DRIVER_COUNT; ++i) {
    uint8_t result = drivers[i]->test_connection();
    Serial.print("TMC ");
    Serial.print(NAMES[i]);
    Serial.print(" addr=");
    Serial.print(ADDRS[i]);
    Serial.print(" -> ");
    Serial.println(result == 0 ? "OK" : "ERR");
  }
  Serial.println("TMC E1(U5) -> STANDALONE (R19 10k pull-down)");
}
