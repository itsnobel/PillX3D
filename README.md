# PillX3D

The pillX3d is a compact, affordable motion control board built around an STM32F411CEU6 (Black Pill) microcontroller, designed to run 3D printers, pen plotters, CNC machines, and OnStep telescope mounts. It supports five quiet TMC2209 stepper motor drivers (4 of them via UART), a 2.8” SPI touchscreen, and a built-in microSD card slot, powered by a dedicated voltage regulator  (24V input to 5V) for the microcontroller and display. T the board is equipped with a main fuse, back-feed prevention diodes, surge protection on the motor power lines, and clamped thermistor and probe inputs. Main purpose of this is to make a affordable and custom 3D printer.

It's a 2-layer board meant to be easy to fabricate locally (Walton PCB) and hand-solder at home. No 220V AC touches the PCB—if you want an AC heated bed, the board just outputs a 24V DC control signal to an external SSR.

---

## What's on the board

- MCU: It would be blackpill(as it has wnough GPIO pins and processing power for my board)[After removing 32.768 kHz LSE crystal]
- Drivers: 5× TMC2209 (X, Y, Z, E0, E1) silent stepper drivers. 4 of them shared by same URAT wire and the last stepper motor works standalone.
  -Sensorless homing for X and Y
  -Shared Z probe system for Z axix
- Display & Storage: 2.8" SPI Touch TFT (`320x240`) with onboard SD card slot (`SD_CS` on `PA7`)
- Power: 24V DC input via fuse and safety diodes. Modules get power from MP1584EN Buck Converter Module (5V Reg).
- Efficiency: Can handle 10 stepper motors. Each driver has twice output for stepper motors, if same stepper motor with same rotation needed, it can provide it.
- Outputs (3× Isolated MOSFETs):
  - `CN4` (`J_HOTEND`): 24V hotend heater
  - `CN3` (`J_FAN`): Part cooling fan
  - `CN5` (`J_BED_OUT`): 24V DC trigger output for an external `SSR-40DA` (to switch a separate 220V AC bed)
- Thermistors: `CN1` (`TEMP_E0` / `PA5`) and `CN2` (`TEMP_BED` / `PA4`)
- Protection: Diodes, capacitors and Fuse
- Specialty: Can connect to a different microcontroller(for Wi-Fi) via shared z probe and work.

### More features:

- Multi-Machine Versatility on One PCB: Built to run as a 3D printer, a pen plotter/CNC, or an OnStep astronomical telescope mount controller without swapping boards.
- No Mains AC on the PCB: By outputting a low-voltage 24V trigger signal (CN5) to an external SSR-40DA, dangerous 220V AC heated-bed wiring stays completely off the board.
- Graphics: The firmware will being up modern graphics system via TFT dislay.

---

## Images

### Schematic:

<img width="3750" height="2879" alt="Schematic_PillX3d_2026-12-15" src="https://github.com/user-attachments/assets/8c956783-d241-4ad2-9061-7f03a7b599b3" />



### PCB:
  routed:  
  <img width="1108" height="702" alt="image" src="https://github.com/user-attachments/assets/e3ca6128-9a12-47e5-8a29-7b4861519904" />

  Toplayer
  <img width="1267" height="828" alt="PCB_PCB_PillX3D_2026-12-25 (1)" src="https://github.com/user-attachments/assets/2a8de8d2-7769-43a4-8744-3419f4b7523e" />

  Bottom layer:
  <img width="1267" height="828" alt="PCB_PCB_PillX3D_2026-12-25 (2)" src="https://github.com/user-attachments/assets/c5e20ab5-4ffb-4ca6-8ee3-e8b4cc92e237" />
  Both layer:
  <img width="1267" height="828" alt="PCB_PCB_PillX3D_2026-12-25" src="https://github.com/user-attachments/assets/6e003538-194d-4b89-919d-4f3a10926912" />


Top side:

  <img width="1093" height="710" alt="image" src="https://github.com/user-attachments/assets/de534e7f-9906-41ef-b369-3efd163ffd9b" />

Bottom Side:

  <img width="1079" height="706" alt="image" src="https://github.com/user-attachments/assets/70700f8c-d39e-4bcc-8be8-c7f29e0c89ed" />

3D overview
  <img width="1313" height="752" alt="image" src="https://github.com/user-attachments/assets/c1e6d9a9-39ca-40de-ba66-ef393633ba8c" />



### Credits:

Based on MaxSTM3.6 by hdutton (CC-BY-NC-SA 3.0) which was modified by Gammastellapasta. Gammastellapasta's schematic for this project schematic. 30% of the schematic matches to the original model. 
Original project link:
https://oshwlab.com/gammastellapasta/project_rwiatxym

## 3D printer CAD:

The main purpose of this board to make and use the controller properly. Its initial project would be to make a Actual 3D printer by this 3D printer controller mainboard. In Half life project I will build just the mainboard. After a successful test, I will make the first prototypes using the CAD models I submitted to half life. 

First prototype has several steps.

### Step 1
Firstly I will make the base of the 3d printer and add a stepper motor. Thats the Y axis. 
<img width="765" height="704" alt="image" src="https://github.com/user-attachments/assets/5a98ddac-e369-4154-8b7a-6cda9c03b055" />
<img width="1077" height="591" alt="image" src="https://github.com/user-attachments/assets/cfcf4ed3-63cb-4d4c-98a4-f7efdd80e351" />

The bed like printed plastic will move back and forth(by smooth rods and linear bearings) and the homing feature of stepper driver will work properly. 

### Step 2
I will draw the full base and add the Z axis. Then The Y and Z axis will move properly and the Z probe will work finely. For the Z axis I will use threaded rod that will move the Z axis up and down with proper power.
<img width="951" height="824" alt="image" src="https://github.com/user-attachments/assets/a8f93628-af56-407a-b38d-66d448205cbe" />
<img width="776" height="846" alt="image" src="https://github.com/user-attachments/assets/bce0e313-a621-45e0-b786-33ea735ade64" />

The weight balance should be perfect. Thats why I kept the stepper motor on the other side of the rod. This change may balance the whole system when x axis would be added.

### Step 3
I will add the X axis if it remained at proper weight balance, otherwise I have to design a new version. It will look like this after adding the X axis.-

<img width="1031" height="844" alt="image" src="https://github.com/user-attachments/assets/374fcc84-f12c-4cc7-8ad0-f683abff7ef2" />
<img width="979" height="796" alt="image" src="https://github.com/user-attachments/assets/a33c86c2-eeeb-409e-afdd-c1998d1eabed" />


Then 3 axial stepper motors will be run at the same time locating various points of build volume. the print volume is expected uptp 280X280X280 mm^3
### step 4 Extruder and Bed Setup:
This is the final tasks if everything remain right. 

<img width="975" height="710" alt="image" src="https://github.com/user-attachments/assets/b490af03-0567-4f69-81f2-bca4805c16df" />


I believe I have to change the cad files too much that the original file would not stand a change. Thats why I didnt ended the CAD project. Those need modification over time and tries. So This single project cant hold the whole thing in single half life project.











