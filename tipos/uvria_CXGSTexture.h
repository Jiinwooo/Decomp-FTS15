/* Textura, parâmetros de carregamento e lista de formatos de arquivo. */
#ifndef UVRIA_CXGSTEXTURE_H
#define UVRIA_CXGSTEXTURE_H
#include "uvria_fts15_tipos.h"
typedef struct {
 uint16_t largura; uint8_t desconhecido_02[2];
 uint16_t altura; uint8_t desconhecido_06[10]; int32_t niveis;
 int32_t formato; uint8_t desconhecido_18[8]; uint8_t estado;
 void *dados; uint8_t desconhecido_28[16 + UVRIA_PONTEIROS(1)];
 unsigned marcas; int minimo, maximo;
} uvria_CXGSTexture;
UVRIA_LAYOUT32(uvria_CXGSTexture, dados, 0x24);
UVRIA_LAYOUT32(uvria_CXGSTexture, marcas, 0x38);
typedef struct {
 int32_t desconhecido_00,desconhecido_04; uint32_t *erro; uint8_t desconhecido_0c[6]; uint8_t opcao8,opcao4,marcas,opcao2;
 int minimo,maximo;
} uvria_OpcoesTextura;
UVRIA_LAYOUT32(uvria_OpcoesTextura, minimo,0x18);
typedef struct uvria_FormatoTextura {
 const char *extensao; int prioridade; uint32_t marcas; void *funcoes[4]; struct uvria_FormatoTextura *proximo;
} uvria_FormatoTextura;
UVRIA_LAYOUT32(uvria_FormatoTextura, proximo, 0x1c);
#endif

