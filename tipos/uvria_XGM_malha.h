/* Malha do XGM: cabeçalho nativo seguido dos dados do arquivo. */
#ifndef UVRIA_XGM_MALHA_H
#define UVRIA_XGM_MALHA_H
#include "uvria_CXGS_XGMLoader.h"
#include "uvria_pontos.h"
typedef struct { uint16_t *materiais; uint16_t total,faces; uint32_t inicio; } uvria_TrechoXGM;
typedef struct {
    uint32_t desconhecido_00,bytes,desconhecido_08;
    uint16_t total_vertices,total_faces,total_trechos,total_uv;
    uint32_t desconhecido_14,flags;
    uvria_CXGSVector32 *posicoes,*normais; void *indices; uvria_TrechoXGM *trechos;
    void *uv,*tangentes,*faces,*cores;
    uint32_t extras[6];
} uvria_MalhaXGM;
UVRIA_LAYOUT32(uvria_MalhaXGM,posicoes,0x1c);
UVRIA_LAYOUT32(uvria_MalhaXGM,extras,0x3c);
UVRIA_TAMANHO32(uvria_MalhaXGM,0x54);
/* No arquivo, cada ponteiro é a distância até o começo, em 4 bytes. */
typedef struct { uint32_t materiais; uint16_t total,faces; uint32_t inicio; } uvria_TrechoDisco;
typedef struct {
    uint32_t desconhecido_00,bytes,desconhecido_08;
    uint16_t total_vertices,total_faces,total_trechos,total_uv;
    uint32_t desconhecido_14,flags,lugares[8],extras[6];
} uvria_MalhaDisco;
UVRIA_TAMANHO_FIXO(uvria_TrechoDisco,12);
UVRIA_TAMANHO_FIXO(uvria_MalhaDisco,0x54);
#endif
