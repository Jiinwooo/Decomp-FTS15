/* Campo tático com cores por posição e destaque dos onze jogadores. */
#ifndef UVRIA_CFEPITCH_H
#define UVRIA_CFEPITCH_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    void *time;
    uint8_t desconhecido_a8[4 + UVRIA_PONTEIROS(1)];
    bool mostrar_nome;
    bool mostrar_nota;
    bool substituicoes;
    bool mostrar_extra;
    uint8_t desconhecido_b0;
    bool mostrar_estatisticas;
    int32_t lado;
    int32_t estatistica;
    int32_t estatistica_secundaria;
    bool mostrar_destaques;
    bool destaques[11];
    uint8_t desconhecido_cc;
    bool compacto;
} uvria_CFEPitch;
UVRIA_LAYOUT32(uvria_CFEPitch, time, 0xa4);
UVRIA_LAYOUT32(uvria_CFEPitch, mostrar_nome, 0xac);
UVRIA_LAYOUT32(uvria_CFEPitch, mostrar_nota, 0xad);
UVRIA_LAYOUT32(uvria_CFEPitch, substituicoes, 0xae);
UVRIA_LAYOUT32(uvria_CFEPitch, mostrar_extra, 0xaf);
UVRIA_LAYOUT32(uvria_CFEPitch, mostrar_estatisticas, 0xb1);
UVRIA_LAYOUT32(uvria_CFEPitch, lado, 0xb4);
UVRIA_LAYOUT32(uvria_CFEPitch, estatistica, 0xb8);
UVRIA_LAYOUT32(uvria_CFEPitch, estatistica_secundaria, 0xbc);
UVRIA_LAYOUT32(uvria_CFEPitch, mostrar_destaques, 0xc0);
UVRIA_LAYOUT32(uvria_CFEPitch, destaques, 0xc1);
UVRIA_LAYOUT32(uvria_CFEPitch, compacto, 0xcd);
#endif
