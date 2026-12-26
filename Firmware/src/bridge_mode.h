#pragma once
#include "config.h"

void bridgeApplyMode(MachineMode mode);
void bridgePoll(MachineMode mode);
void bridgeSend(const char* text);
bool bridgeReadProbeTriggered();
void bridgeSetServoDuty(uint8_t duty);
