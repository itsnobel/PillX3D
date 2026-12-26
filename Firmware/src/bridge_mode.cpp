#include "bridge_mode.h"
#include "board_pins.h"
#include <Arduino.h>

namespace {
// Hardware USART1 on PA9 (TX) / PA10 (RX)
HardwareSerial SerialESP(ESP_RX_ZIN_PIN, ESP_TX_ZPWM_PIN);
bool esp_uart_active = false;
} // namespace

void bridgeApplyMode(MachineMode mode) {
  if (mode == MachineMode::ONSTEP) {
    if (!esp_uart_active) {
      SerialESP.begin(115200);
      esp_uart_active = true;
    }
  } else {
    if (esp_uart_active) {
      SerialESP.end();
      esp_uart_active = false;
    }
    pinMode(ESP_TX_ZPWM_PIN, OUTPUT);
    pinMode(ESP_RX_ZIN_PIN, INPUT_PULLUP);
    analogWrite(ESP_TX_ZPWM_PIN, 0);
  }
}

void bridgePoll(MachineMode mode) {
  if (mode != MachineMode::ONSTEP || !esp_uart_active) return;
  // Transparent byte bridge between USB CDC and ESP32-S3 (U11)
  while (SerialESP.available() > 0) {
    Serial.write(static_cast<uint8_t>(SerialESP.read()));
  }
}

void bridgeSend(const char* text) {
  if (esp_uart_active) {
    SerialESP.print(text);
  }
}

bool bridgeReadProbeTriggered() {
  if (esp_uart_active) return false;
  return digitalRead(ESP_RX_ZIN_PIN) == LOW;
}

void bridgeSetServoDuty(uint8_t duty) {
  if (esp_uart_active) return;
  analogWrite(ESP_TX_ZPWM_PIN, duty);
}
