#ifndef UVRIA_CNISPLAYERSEQ_H
#define UVRIA_CNISPLAYERSEQ_H
#include "uvria_CPlayer.h"
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct uvria_CNISHeadAction uvria_CNISHeadAction;
struct uvria_CNISHeadAction {
    uvria_CNISHeadAction *anterior, *proxima;
    uvria_CNISPlayerSeq *sequencia;
    uvria_CNISExpression *conta;        /* para onde olha, ou quanto gira */
    int16_t rotacao;
    uint16_t tempo;
    uint8_t tipo;
};
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint16_t tempo;
    uvria_CNISAction *primeira, *atual;
    uvria_CNISHeadAction *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, atual, 0xc);
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);
UVRIA_LAYOUT32(uvria_CNISHeadAction, sequencia, 8);
UVRIA_LAYOUT32(uvria_CNISHeadAction, tipo, 0x14);
#endif
