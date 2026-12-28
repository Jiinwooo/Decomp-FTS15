/* Malhas do modelo e a cópia delas que vai para a placa de vídeo. */
#ifndef UVRIA_CXGSMODEL_3_H
#define UVRIA_CXGSMODEL_3_H
#include "uvria_CXGSModel.h"
typedef struct { uint16_t *indices; uint16_t quantos, triangulos, material, reserva; } uvria_TiraMalha_3;
typedef struct { float x, y; } uvria_PontoTextura_3;
typedef struct {
    uint8_t desconhecido_00[8]; float raio; uint16_t vertices, reserva_0e, tiras, camadas_textura;
    uint16_t quadros; uint8_t desconhecido_16[2]; int32_t marcas;             /* 0x18 */
    uvria_CXGSVector32 *posicoes, *normais;
    uint16_t *triangulos; uvria_TiraMalha_3 *lista_tiras;   /* 0x24 */
    uvria_PontoTextura_3 *textura; uvria_CXGSVector32 *tangentes;
    uint16_t *grupos; uint32_t *cores;                      /* 0x34 */
    float caixa[6];
} uvria_MalhaModelo_3;
typedef struct {
    uvria_CXGSModel base; uint8_t desconhecido_60[0x28 + UVRIA_PONTEIROS(7)];
    uvria_MalhaModelo_3 **malhas; uint8_t desconhecido_8c[0x50 + UVRIA_PONTEIROS(11)];
    uint32_t marcas;
} uvria_ModeloDesenho_3;
typedef struct { uint32_t forma, quantos, inicio; } uvria_TrechoIndices_3;     /* forma: 4 triângulos soltos, 5 tira */
typedef struct { uint16_t material, grupo; int32_t trechos; uvria_TrechoIndices_3 *lista; } uvria_ParteMalha_3;
typedef struct {
    uint8_t desconhecido_00[12]; float raio; int32_t marcas; float caixa[6];
    int32_t bytes_vertices, bytes_indices; void *descritor;                     /* 0x2c */
    int32_t partes; uvria_ParteMalha_3 *lista_partes; uint16_t passo, reserva_42;
    uint32_t reserva_vertices, reserva_indices; uint8_t desconhecido_4c[0x50];  /* 0x44: números dados pelo OpenGL */
    void *vertices;
} uvria_MalhaPlaca_3;
UVRIA_LAYOUT32(uvria_MalhaModelo_3, caixa, 0x3c);
UVRIA_LAYOUT32(uvria_ModeloDesenho_3, malhas, 0x88);
UVRIA_LAYOUT32(uvria_ModeloDesenho_3, marcas, 0xdc);
UVRIA_LAYOUT32(uvria_MalhaPlaca_3, reserva_vertices, 0x44);
UVRIA_LAYOUT32(uvria_MalhaPlaca_3, vertices, 0x9c);
#endif
