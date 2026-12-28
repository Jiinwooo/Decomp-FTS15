#ifndef UVRIA_CNISACTIONMANAGERFOLLOW_H
#define UVRIA_CNISACTIONMANAGERFOLLOW_H
#include "uvria_CNISAction.h"

typedef struct {
    uvria_CNISAction acao;
    uint8_t desconhecido_14[2], canto_longe, canto_perto;
} uvria_CNISActionManagerFollow;
UVRIA_LAYOUT32(uvria_CNISActionManagerFollow, canto_longe, 0x16);
UVRIA_LAYOUT32(uvria_CNISActionManagerFollow, canto_perto, 0x17);
#endif
