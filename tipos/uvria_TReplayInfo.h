#ifndef UVRIA_TREPLAYINFO_H
#define UVRIA_TREPLAYINFO_H
#include "uvria_CTeam.h"
typedef struct { uint8_t desconhecido_0[0x10]; uvria_CTeam times[2]; } uvria_TReplayInfo;
UVRIA_LAYOUT32(uvria_TReplayInfo, times, 0x10);
#endif
