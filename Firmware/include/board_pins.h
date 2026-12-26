#pragma once
#include <Arduino.h>

// ============================================================================
// PillX3d / StepSTM Rev 1.0 - Verified against Schematic_PillX3d_2026-12-15_2
// MCU: WeAct STM32F411CEU6 Black Pill (25 MHz HSE)
// ============================================================================

// Reserved / Do NOT assign:
// PA11 (USB_DM), PA12 (USB_DP), PA13 (SWDIO), PA14 (SWCLK), VBAT

// ---- Stepper Drivers (5x TMC2209: U1..U5 -> U6..U10) ----
// X-Axis (U1) - Address 0 (MS1=GND, MS2=GND). Note: PA0 shares Black Pill KEY button.
constexpr uint8_t X_DIR_PIN    = PA0;
constexpr uint8_t X_STEP_PIN   = PA1;
constexpr uint8_t X_DIAG_PIN   = PC14; // Remove 32.768 kHz LSE crystal Y1 on Black Pill!

// Y-Axis (U2) - Address 1 (MS1=VCC, MS2=GND). Note: PB5 is strictly 3.3V only (ES0299).
constexpr uint8_t Y_DIR_PIN    = PB4;
constexpr uint8_t Y_STEP_PIN   = PB5;
constexpr uint8_t Y_DIAG_PIN   = PC15; // Remove 32.768 kHz LSE crystal Y1 on Black Pill!

// Z-Axis (U3) - Address 2 (MS1=GND, MS2=VCC). Z DIAG intentionally unconnected.
constexpr uint8_t Z_DIR_PIN    = PB8;
constexpr uint8_t Z_STEP_PIN   = PB9;

// E0-Axis (U4) - Address 3 (MS1=VCC, MS2=VCC).
constexpr uint8_t E0_DIR_PIN   = PB6;
constexpr uint8_t E0_STEP_PIN  = PB7;

// E1-Axis (U5) - STANDALONE ONLY (PDN_UART pulled down by R19 10k to GND).
constexpr uint8_t E1_DIR_PIN   = PB10;
constexpr uint8_t E1_STEP_PIN  = PB1;

// Common Active-LOW Enable for all 5 drivers
constexpr uint8_t MOT_EN_PIN   = PB3;

// Shared single-wire UART2 bus for U1..U4 ONLY (R18 1k series resistor TX2 -> RX2)
constexpr uint8_t TMC_UART_TX  = PA2;
constexpr uint8_t TMC_UART_RX  = PA3;

// ---- Opto-Isolated PC817C + AOD4184A MOSFET Channels ----
constexpr uint8_t HOTEND_PWM_PIN = PA8;  // TIM1_CH1 -> U12/Q1 -> CN4 (J_HOTEND)
constexpr uint8_t FAN_PWM_PIN    = PB0;  // TIM3_CH3 -> U13/Q2 -> CN3 (J_FAN)
constexpr uint8_t BED_PWM_PIN    = PB2;  // NO HW TIMER (BOOT1) -> Software SSR PWM -> U14/Q3 -> CN5

// ---- Thermistors (ADC1, 4.7k pull-up to 3.3V, 100 ohm, 100nF, 1N5819 clamp) ----
constexpr uint8_t TEMP_BED_PIN   = PA4;  // ADC1_IN4 -> CN2 (J_TEMP_BED)
constexpr uint8_t TEMP_E0_PIN    = PA5;  // ADC1_IN5 -> CN1 (J_TEMP_E0)

// ---- Dual-Purpose Interface (U11 ESP32-S3 UART / U16 J_ZPROBE) ----
constexpr uint8_t ESP_TX_ZPWM_PIN = PA9;  // USART1_TX or TIM1_CH2 Servo/BLTouch PWM
constexpr uint8_t ESP_RX_ZIN_PIN  = PA10; // USART1_RX or Z-Probe trigger (D13 1N5819 clamped)

// ---- 2.8" SPI TFT (ILI9341 + XPT2046 + SD) on Hardware SPI2 ----
constexpr uint8_t TFT_CS_PIN     = PB12;
constexpr uint8_t SPI2_SCK_PIN   = PB13;
constexpr uint8_t SPI2_MISO_PIN  = PB14;
constexpr uint8_t SPI2_MOSI_PIN  = PB15;
constexpr uint8_t TFT_DC_PIN     = PA15;
constexpr uint8_t TOUCH_CS_PIN   = PA6;
constexpr uint8_t SD_CS_PIN      = PA7;
// Note: TFT_RST is wired to the Black Pill hardware NRST pin.

// ---- Status LED ----
constexpr uint8_t STATUS_LED_PIN = PC13; // Active-LOW blue LED (AUX0 / LED4)
