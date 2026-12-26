#pragma once
#include <stdint.h>

enum class MachineMode : uint8_t {
  PRINT_3D = 0,
  PLOTTER  = 1,
  ONSTEP   = 2
};

constexpr MachineMode DEFAULT_MODE = MachineMode::PRINT_3D;

// TMC2209 UART defaults (U1..U4 only; U5 is standalone)
constexpr uint16_t TMC_RMS_CURRENT_MA = 750;
constexpr uint16_t TMC_MICROSTEPS     = 16;
constexpr uint32_t TMC_UART_BAUD      = 115200;
constexpr float    TMC_R_SENSE        = 0.11f;
constexpr uint8_t  TMC_X_SGTHRS       = 80;
constexpr uint8_t  TMC_Y_SGTHRS       = 80;

// Thermal safety & NTC 100K 3950 settings
constexpr float   MAX_HOTEND_TEMP_C    = 280.0f;
constexpr float   MIN_VALID_TEMP_C     = -5.0f;
constexpr float   MAX_BED_TEMP_C       = 125.0f;
constexpr float   COLD_EXTRUDE_MIN_C   = 170.0f;
constexpr float   THERMISTOR_BETA      = 3950.0f;
constexpr float   THERMISTOR_R0        = 100000.0f;
constexpr float   SERIES_PULL_UP_OHMS  = 4700.0f;
constexpr uint8_t ADC_OVERSAMPLE_COUNT = 16;

// Software time-proportional window for SSR bed on PB2 (no HW timer)
constexpr uint32_t BED_SSR_WINDOW_MS   = 500;

// Motion defaults
constexpr uint32_t DEFAULT_STEP_DELAY_US = 450;
constexpr uint32_t Z_STEP_DELAY_US       = 900;
