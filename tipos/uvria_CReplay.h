#ifndef UVRIA_CREPLAY_H
#define UVRIA_CREPLAY_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint8_t desconhecido_0[0x303], marcacoes, desconhecido_304[0x18];
} uvria_QuadroReplay;
typedef struct {
    uvria_QuadroReplay quadros[240];
    uint8_t desconhecido_2ea40[8];
    int quadro_atual, total;
} uvria_DadosReplay;
UVRIA_TAMANHO32(uvria_QuadroReplay, 0x31c);
UVRIA_LAYOUT32(uvria_DadosReplay, quadro_atual, 0x2ea48);
UVRIA_LAYOUT32(uvria_DadosReplay, total, 0x2ea4c);
#endif
