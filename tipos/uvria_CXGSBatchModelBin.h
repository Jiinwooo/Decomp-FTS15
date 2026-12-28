#ifndef UVRIA_LOTE_CONSTANTES_H
#define UVRIA_LOTE_CONSTANTES_H
#include "uvria_CXGSIndexList.h"
typedef struct {float v[4];} uvria_VetorConstante;
typedef struct {uint8_t desconhecido_0[112 + UVRIA_PONTEIROS(5)]; uint16_t *destinos[3]; int capacidade; uvria_CXGSIndexList *indices[3]; uint8_t desconhecido_8c[320 + UVRIA_PONTEIROS(66)]; int constantes; unsigned chaves[3]; uvria_VetorConstante valores[3];} uvria_LoteConstantes;
UVRIA_LAYOUT32(uvria_LoteConstantes,constantes,0x1cc);
#endif
