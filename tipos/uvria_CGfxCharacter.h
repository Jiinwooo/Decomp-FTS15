/* Campos do personagem e sua transformação temporária de sombra. */
#ifndef UVRIA_CGFXCHARACTER_H
#define UVRIA_CGFXCHARACTER_H
#include "uvria_CXGSModel.h"
typedef struct {
    uvria_CXGSModel *modelo; uint8_t desconhecido_04[0x78 + UVRIA_PONTEIROS(30)];
    int detalhe, detalhe_atual, detalhe_destino; uint8_t desconhecido_88[4];
    int equipe; uint8_t desconhecido_90[16 + UVRIA_PONTEIROS(1)]; bool goleiro;
    uint8_t desconhecido_a1[19]; float fase;
    uint8_t desconhecido_b8[32]; uvria_CXGSMatrix32 transformacao;
    uint8_t desconhecido_118[0x8e8]; int uniforme;
} uvria_CGfxCharacter;
UVRIA_LAYOUT32(uvria_CGfxCharacter,detalhe,0x7c);
UVRIA_LAYOUT32(uvria_CGfxCharacter,equipe,0x8c);
UVRIA_LAYOUT32(uvria_CGfxCharacter,goleiro,0xa0);
UVRIA_LAYOUT32(uvria_CGfxCharacter,fase,0xb4);
UVRIA_LAYOUT32(uvria_CGfxCharacter,transformacao,0xd8);
UVRIA_LAYOUT32(uvria_CGfxCharacter,uniforme,0xa00);
#endif
