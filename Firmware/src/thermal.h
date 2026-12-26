#pragma once
#include <stdint.h>

void thermalInit();
void thermalUpdate(bool allow_heating);
void thermalServiceBedSSR(); // Must be called frequently in loop() (PB2 has no HW timer)
float thermalGetHotendC();
float thermalGetBedC();
void thermalSetHotendTarget(float target_c);
void thermalSetBedTarget(float target_c);
void thermalSetFanDuty(uint8_t duty);
void thermalEmergencyStop();
void thermalResetFault();
bool thermalHasFault();
