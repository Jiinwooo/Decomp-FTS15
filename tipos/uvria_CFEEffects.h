/* Partículas e animações dos menus. */
#ifndef UVRIA_CFEEFFECTS_H
#define UVRIA_CFEEFFECTS_H
#include "uvria_pontos.h"

typedef struct {
    uint32_t tipo;
    uint8_t desconhecido_4[0x40 - 4];
    int32_t ativo;
    uint8_t desconhecido_44[0x68 - 0x44];
} uvria_Particula_efeitos;
UVRIA_LAYOUT32(uvria_Particula_efeitos, ativo, 0x40);
UVRIA_TAMANHO32(uvria_Particula_efeitos, 0x68);

typedef struct {
    bool ativo;
    uint8_t desconhecido_1[0x28 - 1];
    uvria_Particula_efeitos *primeira, *segunda;
} uvria_Tracado_efeitos;
UVRIA_LAYOUT32(uvria_Tracado_efeitos, primeira, 0x28);
UVRIA_LAYOUT32(uvria_Tracado_efeitos, segunda, 0x2c);
UVRIA_TAMANHO32(uvria_Tracado_efeitos, 0x30);

typedef struct {
    uvria_Particula_efeitos *particula;
    uint8_t desconhecido_4[0x1c - 4];
} uvria_AnimacaoBilhete;
UVRIA_TAMANHO32(uvria_AnimacaoBilhete, 0x1c);

typedef struct {
    bool ativa, iniciando;
    uint8_t desconhecido_2[2];
    int32_t duracao;
    uint8_t desconhecido_8[4];
    int32_t quadro, intervalo, minimo, maximo;
} uvria_CompraVIP;
UVRIA_LAYOUT32(uvria_CompraVIP, iniciando, 1);
UVRIA_LAYOUT32(uvria_CompraVIP, duracao, 4);
UVRIA_LAYOUT32(uvria_CompraVIP, quadro, 0xc);
UVRIA_LAYOUT32(uvria_CompraVIP, intervalo, 0x10);
UVRIA_LAYOUT32(uvria_CompraVIP, minimo, 0x14);
UVRIA_LAYOUT32(uvria_CompraVIP, maximo, 0x18);
UVRIA_TAMANHO32(uvria_CompraVIP, 0x1c);
#endif
