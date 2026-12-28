/* Malhas dos modelos: vértices, normais, triângulos e ossos. */
#ifndef UVRIA_MODELO_12_H
#define UVRIA_MODELO_12_H
#include "uvria_fts15_tipos.h"
#include "uvria_pontos.h"

typedef struct {                    /* Parte da malha: uma tira e uma lista de triângulos. */
    uint16_t *tira;                         /* 0x0 */
    uint16_t na_tira;                       /* 0x4 */
    uint16_t triangulos;                    /* 0x6 */
    uint8_t desconhecido_8[4];
} uvria_ParteMalha_12;
UVRIA_TAMANHO32(uvria_ParteMalha_12, 0xc);

typedef struct {                    /* TXGSModel */
    uint8_t desconhecido_0[0xc];
    uint16_t vertices;                      /* 0xc */
    uint8_t desconhecido_e[2];
    uint16_t partes;                        /* 0x10 */
    uint8_t desconhecido_12[0x1c - 0x12];
    uvria_CXGSVector32 *posicoes;           /* 0x1c */
    uvria_CXGSVector32 *normais;            /* 0x20 */
    uint16_t *indices;                      /* 0x24 */
    uvria_ParteMalha_12 *lista_partes;      /* 0x28 */
} uvria_Malha_12;
UVRIA_LAYOUT32(uvria_Malha_12, lista_partes, 0x28);

typedef struct { uint16_t *vertices_por_osso; uint16_t ossos; uint8_t desconhecido_6[2]; } uvria_OssosMalha_12;
UVRIA_TAMANHO32(uvria_OssosMalha_12, 8);

typedef struct {                    /* CXGSModel */
    uint8_t desconhecido_0[0x38 + UVRIA_PONTEIROS(2)];
    void *animacao;                         /* 0x38 */
    uvria_CXGSMatrix32 **matrizes;          /* 0x3c */
    uint8_t desconhecido_40[0x5c - 0x40];
    uvria_OssosMalha_12 *ossos;             /* 0x5c */
    uint8_t desconhecido_60[0x80 - 0x60 + UVRIA_PONTEIROS(7)];
    uint16_t malhas;                        /* 0x80 */
    uint8_t desconhecido_82[0x88 - 0x82];
    uvria_Malha_12 **lista_malhas;          /* 0x88 */
} uvria_Modelo_12;
UVRIA_LAYOUT32(uvria_Modelo_12, ossos, 0x5c);
UVRIA_LAYOUT32(uvria_Modelo_12, lista_malhas, 0x88);
#endif
