#include <Arduino.h>
#include "config.h"
#include "board_pins.h"
#include "tmc_drivers.h"
#include "thermal.h"
#include "motion.h"
#include "bridge_mode.h"

namespace {
MachineMode current_mode = DEFAULT_MODE;
uint32_t last_thermal_ms = 0;
uint32_t last_blink_ms   = 0;
bool     led_state       = false;
String   rx_line;

void handleCommand(const String& raw) {
  String cmd = raw;
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.length() == 0) return;

  if (cmd == "MODE:0") {
    current_mode = MachineMode::PRINT_3D;
    bridgeApplyMode(current_mode);
    Serial.println("OK MODE=PRINT_3D");
  } else if (cmd == "MODE:1") {
    current_mode = MachineMode::PLOTTER;
    thermalSetHotendTarget(0.0f);
    thermalSetBedTarget(0.0f);
    bridgeApplyMode(current_mode);
    Serial.println("OK MODE=PLOTTER");
  } else if (cmd == "MODE:2") {
    current_mode = MachineMode::ONSTEP;
    thermalSetHotendTarget(0.0f);
    thermalSetBedTarget(0.0f);
    bridgeApplyMode(current_mode);
    Serial.println("OK MODE=ONSTEP");
  } else if (cmd == "M122") {
    tmcPrintStatus();
  } else if (cmd == "G28") {
    motionHomeXY();
    Serial.println("OK G28");
  } else if (cmd == "M112") {
    thermalEmergencyStop();
    motionEnable(false);
    Serial.println("ERR M112 ESTOP");
  } else if (cmd == "M999") {
    thermalResetFault();
    Serial.println("OK M999");
  } else if (cmd.startsWith("M104 ")) {
    thermalSetHotendTarget(cmd.substring(5).toFloat());
    Serial.println("OK M104");
  } else if (cmd.startsWith("M140 ")) {
    thermalSetBedTarget(cmd.substring(5).toFloat());
    Serial.println("OK M140");
  } else if (cmd.startsWith("M106 ")) {
    thermalSetFanDuty(static_cast<uint8_t>(constrain(cmd.substring(5).toInt(), 0, 255)));
    Serial.println("OK M106");
  } else if (cmd == "M105") {
    Serial.print("T:");
    Serial.print(thermalGetHotendC(), 1);
    Serial.print(" B:");
    Serial.print(thermalGetBedC(), 1);
    Serial.print(" FAULT:");
    Serial.println(thermalHasFault() ? 1 : 0);
  } else if (cmd.startsWith("M280 ")) {
    bridgeSetServoDuty(static_cast<uint8_t>(constrain(cmd.substring(5).toInt(), 0, 255)));
    Serial.println("OK M280");
  } else if (cmd == "M119") {
    Serial.print("Z_PROBE:");
    Serial.println(bridgeReadProbeTriggered() ? "TRIGGERED" : "OPEN");
  } else if (cmd.startsWith("G1 ")) {
    long dx = 0, dy = 0, dz = 0, de0 = 0, de1 = 0;
    int ix = cmd.indexOf('X'), iy = cmd.indexOf('Y'), iz = cmd.indexOf('Z');
    int ie = cmd.indexOf('E'), ia = cmd.indexOf('A');
    if (ix >= 0) dx  = cmd.substring(ix + 1).toInt();
    if (iy >= 0) dy  = cmd.substring(iy + 1).toInt();
    if (iz >= 0) dz  = cmd.substring(iz + 1).toInt();
    if (ie >= 0) de0 = cmd.substring(ie + 1).toInt();
    if (ia >= 0) de1 = cmd.substring(ia + 1).toInt();
    motionMoveRelative(dx, dy, dz, de0, de1, thermalGetHotendC(),
                       current_mode != MachineMode::PRINT_3D);
    Serial.println("OK G1");
  } else {
    Serial.println("ERR UNKNOWN");
  }
}
} // namespace

void setup() {
  Serial.begin(115200);

  // Deassert all SPI2 chip-selects safely at boot
  pinMode(TFT_CS_PIN, OUTPUT);   digitalWrite(TFT_CS_PIN, HIGH);
  pinMode(TOUCH_CS_PIN, OUTPUT); digitalWrite(TOUCH_CS_PIN, HIGH);
  pinMode(SD_CS_PIN, OUTPUT);    digitalWrite(SD_CS_PIN, HIGH);
  pinMode(TFT_DC_PIN, OUTPUT);   digitalWrite(TFT_DC_PIN, HIGH);
  pinMode(STATUS_LED_PIN, OUTPUT);

  thermalInit();
  motionInit();
  tmcInitBus();
  bridgeApplyMode(current_mode);
}

void loop() {
  uint32_t now = millis();

  // Software time-proportional SSR drive on PB2 (no HW timer)
  thermalServiceBedSSR();

  if (now - last_thermal_ms >= 100) {
    last_thermal_ms = now;
    thermalUpdate(current_mode == MachineMode::PRINT_3D);
  }

  if (now - last_blink_ms >= 500) {
    last_blink_ms = now;
    led_state = !led_state;
    digitalWrite(STATUS_LED_PIN, led_state ? LOW : HIGH); // PC13 active-LOW
  }

  bridgePoll(current_mode);

  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      handleCommand(rx_line);
      rx_line = "";
    } else if (rx_line.length() < 120) {
      rx_line += c;
    }
  }
}
