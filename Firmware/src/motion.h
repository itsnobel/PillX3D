#pragma once
#include <stdint.h>

void motionInit();
void motionEnable(bool enable);
void motionMoveRelative(long dx, long dy, long dz, long de0, long de1,
                        float hotend_c, bool allow_cold_extrude);
void motionHomeXY();
