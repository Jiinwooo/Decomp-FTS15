/* Substituição temporária de um atleta renderizado na partida. */
#ifndef UVRIA_CGFXFAKEPLAYER_H
#define UVRIA_CGFXFAKEPLAYER_H
#include "uvria_TPlayerInfo.h"
typedef struct {
    int32_t time, substituto, titular;
    uint8_t goleiro, reservado[3];
} uvria_TFakePlayers;
UVRIA_TAMANHO_FIXO(uvria_TFakePlayers, 16);
#endif
