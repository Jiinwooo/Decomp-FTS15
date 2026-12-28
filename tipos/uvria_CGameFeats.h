#ifndef UVRIA_CGAMEFEATS_H
#define UVRIA_CGAMEFEATS_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CGameFeats uvria_CGameFeats;
typedef struct { void (*destroi)(uvria_CGameFeats *); void (*destroi_e_apaga)(uvria_CGameFeats *); } uvria_CGameFeats_vt;
struct uvria_CGameFeats {
    const uvria_CGameFeats_vt *vt;
    uint8_t desconhecido_4, concluidas[30];
};
UVRIA_LAYOUT32(uvria_CGameFeats, concluidas, 5);
#endif
