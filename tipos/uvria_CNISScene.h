#ifndef UVRIA_CNISSCENE_H
#define UVRIA_CNISSCENE_H
#include "uvria_CNISAct.h"
#include "uvria_CNISExpression.h"
typedef struct {
    uvria_CNISExpression *expressoes;
    uint8_t total;
    int tipo;
} uvria_CNISRelVariable;
typedef struct { uvria_CNISRelVariable *variavel; } uvria_CNISDirection;
struct uvria_CNISScene {
    uvria_CNISAct *ato;
    int total_sequencias;
    int16_t inicio, duracao;
    uint8_t desconhecido_c[4];
    void *sequencias;
    void *objetos[33];
    void *atores;
    uint8_t desconhecido_9c[0x20 + UVRIA_PONTEIROS(2)];
    uint32_t opcoes;
    uvria_CNISRelVariable fogos, fontes[2], podio;
    uvria_CNISDirection direcao_podio;
    uvria_CNISRelVariable confete;
    uvria_CNISDirection direcao_base;
    uvria_CNISRelVariable base;
};
UVRIA_LAYOUT32(uvria_CNISScene, fogos, 0xc0);
UVRIA_LAYOUT32(uvria_CNISScene, fontes, 0xcc);
UVRIA_LAYOUT32(uvria_CNISScene, podio, 0xe4);
UVRIA_LAYOUT32(uvria_CNISScene, direcao_podio, 0xf0);
UVRIA_LAYOUT32(uvria_CNISScene, confete, 0xf4);
UVRIA_LAYOUT32(uvria_CNISScene, direcao_base, 0x100);
UVRIA_LAYOUT32(uvria_CNISScene, base, 0x104);
#endif
