#ifndef UVRIA_SAT_H
#define UVRIA_SAT_H
#include "uvria_pontos.h"
typedef struct { float q[4],posicao[3]; } uvria_AmostraSAT;
typedef struct { uint8_t filho,irmao; } uvria_NoSAT;
typedef struct { uint8_t desconhecido_00[8]; uint16_t total,raiz; uvria_NoSAT *nos; } uvria_HierarquiaSAT;
typedef struct { int16_t v[3]; } uvria_PosSAT;
typedef struct { int16_t v[7]; } uvria_ChaveSAT;
typedef struct { int16_t versao,passo; int8_t quadros,ossos,chaves_por_quadro,usar[40],pos_por_quadro,mapa[40]; } uvria_DescritorSAT;
typedef struct { uvria_DescritorSAT dados; uvria_PosSAT *posicoes; uvria_ChaveSAT *chaves; } uvria_AnimSAT;
UVRIA_TAMANHO_FIXO(uvria_DescritorSAT,0x58);
UVRIA_LAYOUT32(uvria_AnimSAT,posicoes,0x58);
UVRIA_LAYOUT32(uvria_AnimSAT,chaves,0x5c);
UVRIA_LAYOUT32(uvria_HierarquiaSAT,nos,0xc);
UVRIA_TAMANHO_FIXO(uvria_AmostraSAT,28);
#endif
