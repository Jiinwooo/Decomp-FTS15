#ifndef UVRIA_TGAME_H
#define UVRIA_TGAME_H
#include "uvria_CTeam.h"
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_TGame;
UVRIA_LAYOUT32(uvria_TGame, times, 0x2840);
#endif
