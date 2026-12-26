#pragma once
#include <stdint.h>

void tmcInitBus();
bool tmcCheckDriverComm(uint8_t idx);
void tmcSetCurrent(uint8_t idx, uint16_t current_ma);
void tmcSetStallGuard(uint8_t idx, uint8_t threshold);
void tmcPrintStatus();
