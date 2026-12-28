/* Dados de animação e seções das oito arquibancadas. */
#ifndef UVRIA_CGFXCROWD_H
#define UVRIA_CGFXCROWD_H
#include "uvria_CXGSVertexList.h"
typedef struct { int tipo; float fase; uint8_t quadro, desconhecido_09[3]; } uvria_AnimacaoTorcida;
typedef struct { uvria_AnimacaoTorcida itens[2]; } uvria_AnimacoesTorcida;
typedef struct {
    uint8_t desconhecido_00[0x3c]; struct uvria_SecaoTorcida_3 *bloco_secoes; int secoes; void *lugares; uint32_t capacidade;
    uvria_CXGSVertexList *vertices,*indices; uint8_t desconhecido_54[8]; uvria_CXGSVertexList *detalhe;
    uint8_t desconhecido_60[16];
} uvria_Arquibancada;
typedef struct { uvria_Arquibancada *itens[8]; } uvria_Arquibancadas;
UVRIA_LAYOUT32(uvria_Arquibancada,capacidade,0x48);
UVRIA_TAMANHO32(uvria_Arquibancada,0x70);
#endif
