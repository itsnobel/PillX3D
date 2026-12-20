# PillX3D

A single-board 24V motion controller built around the **STM32F411CEU6 (Black Pill)**. I designed this to cover three different builds without having to spin three separate PCBs: a 3D printer, a pen plotter / light CNC, and an OnStep telescope mount.

It's a 2-layer board meant to be easy to fabricate locally (Walton PCB, JLCPCB, etc.) and hand-solder at home. No 220V AC touches the PCB—if you want an AC heated bed, the board just outputs a 24V DC control signal to an external SSR.

---

## What's on the board

- **MCU:** STM32F411CEU6 (Black Pill) on female/male headers
- **Drivers:** 5× TMC2209 (X, Y, Z, E0, E1) on single-wire UART (`TX2`/`RX2`) with hardware `MS1`/`MS2` addressing
  - Sensorless homing (`DIAG`) kept on **X** (`PC14`) and **Y** (`PC15`)
  - Z-axis `DIAG` left unconnected on purpose
- **Display & Storage:** 2.8" SPI Touch TFT (`320x240`) with onboard SD card slot (`SD_CS` on `PA7`)
- **Power:** 24V SMPS input (`DC1` / XT30PW-M) → `FH2` blade fuse → `D3` reverse-polarity Schottky (`MBR1645`) → `MP1584EN` buck module for `+5V`
- **Outputs (3× Isolated MOSFETs):**
  - `CN4` (`J_HOTEND`): 24V hotend heater (use a heavy screw terminal like `KF301-2P` / `HT5.08-2P`)
  - `CN3` (`J_FAN`): Part cooling fan
  - `CN5` (`J_BED_OUT`): 24V DC trigger output for an external `SSR-40DA` (to switch a separate 220V AC bed)
  - All three channels use `PC817C` optocouplers, `AOD4184A` N-FETs, `12V` Zener gate clamps, and `SS310Q` flyback diodes
- **Thermistors:** `CN1` (`TEMP_E0` / `PA5`) and `CN2` (`TEMP_BED` / `PA4`), each with `4.7kΩ` pull-up to `3.3V`, `100Ω` series resistor, `100nF` filter cap, and `1N5819` clamp diode
- **Protection:** Bidirectional TVS diodes (`D17–D21`) on every driver's `VM` rail

---

## The shared `PA9`/`PA10` pins

To avoid wasting pins, `PA9` (`ESP_TX_ZPWM`) and `PA10` (`ESP_RX_ZIN`) pull double duty:
- **Telescope mode (`U11`):** 3.3V isolated UART header (TX, RX, GND) for plugging in an external ESP32-S3 companion board.
- **3D Printer / Plotter mode (`U16` / `J_ZPROBE`):** 5V power, GND, probe input (clamped via `D13` `1N5819`), and PWM out for a BLTouch / servo pen lift.

Just plug into whichever header you need for that session.

---

## Images

Schematic:

<img width="3750" height="3254" alt="Schematic_StepSTM_2026-12-15" src="https://github.com/user-attachments/assets/30bbdb51-fe19-4473-b697-f21ebe42bb72" />

PCB:
  routed:  
  <img width="1101" height="726" alt="image" src="https://github.com/user-attachments/assets/1a1e8dcc-1015-4250-b339-a348c1339729" />
  Toplayer
  <img width="1097" height="744" alt="image" src="https://github.com/user-attachments/assets/ce931e3b-49a8-476f-a9de-6428124e9cdf" />
  Bottom layer:
  <img width="1064" height="740" alt="image" src="https://github.com/user-attachments/assets/198663df-2bdc-4665-bbfa-5a80f88b2b6e" />

Top side:
<img width="1040" height="748" alt="image" src="https://github.com/user-attachments/assets/e42baca9-61aa-4819-aeb1-d000eed51e28" />
Bottom Side:
<img width="1112" height="746" alt="image" src="https://github.com/user-attachments/assets/611367b0-b7d5-42bc-8e1e-d3d3d0eea983" />






## Pinout Quick Reference

| Function | Net / Label | STM32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| Stepper UART | `TX2` / `RX2` | `PA2` / `PA3` | TMC2209 single-wire UART |
| X / Y DIAG | `X_DIAG` / `Y_DIAG` | `PC14` / `PC15` | Sensorless homing |
| Hotend PWM | `HOTEND_PWM` | `PA8` | `U12` + `Q1` → `CN4` |
| Fan PWM | `FAN_PWM` | `PB0` | `U13` + `Q3` → `CN3` |
| Bed SSR PWM | `BED_PWM` | `PB2` | `U14` + `Q4` → `CN5` (keep `10kΩ` pull-down for `BOOT1`) |
| Hotend Temp | `TEMP_E0` | `PA5` | `CN1` |
| Bed Temp | `TEMP_BED` | `PA4` | `CN2` |
| SD Card CS | `SD_CS` | `PA7` | TFT onboard SD slot |
| Dual UART / Probe | `ESP_TX_ZPWM` / `ESP_RX_ZIN` | `PA9` / `PA10` | Shared between `U11` & `U16` |

---

## PCB & Fabrication Notes

These are the rules I used in EasyEDA (2-layer, 1oz copper) for Walton PCB:

- **Clearance:** `0.20 mm` (default) / `0.30 mm` on `VIN`
- **Track Widths:**
  - Default (GPIOs, SPI, UART, ADC): `0.25 mm`
  - `+5V` / `VCC` (`3.3V`): `0.70 mm`
  - `VM` & switched outputs (`HOTEND_OUT-`, `FAN_OUT-`, `BED_OUT-`): `1.50 mm`
  - `VIN` / `24V`: `2.50 mm`
- **Ground:** Copper pour on both layers, stitched with vias

**Before ordering:**
- Make sure `D7`, `D8`, `D9` (`SS310Q` flyback diodes) have their **cathode (banded end) on `Vin`** and anode on `OUT-`.
- Use a beefy screw terminal for `CN4` (`J_HOTEND`). Don't run hotend heater current through a standard `XH2.54` header.
- Set `Track Length (max)` to `0` (disabled) in EasyEDA DRC rules so it doesn't throw bogus length errors.

---

## AC Heated Bed Warning

This PCB is strictly **low-voltage DC**. If you hook up a 220V AC silicone bed heater:
1. Run the AC live wire through an external **SSR-40DA** triggered by `CN5` (`J_BED_OUT`).
2. Put a **135°C thermal fuse** in series with the heater pad.
3. Bolt mains **Earth** directly to the aluminum bed plate.

---



