/* Entradas da tabela de texturas e trava do gerenciador. */
#ifndef UVRIA_CXGSTEXTUREMANAGER_H
#define UVRIA_CXGSTEXTUREMANAGER_H
#include "uvria_CXGSTexture.h"
typedef struct { int estado; uint32_t referencias; uvria_CXGSTexture *textura; uint8_t desconhecido_0c[140]; } uvria_EntradaTextura;
typedef struct { uvria_EntradaTextura *entradas; int total, capacidade; uint8_t desconhecido_0c[4]; uint8_t mutex[36 + UVRIA_PONTEIROS(9)]; } uvria_GestorTexturas;
typedef struct { uvria_CXGSTexture *item[3]; } uvria_TexturasReserva;
UVRIA_TAMANHO32(uvria_EntradaTextura,0x98);
UVRIA_LAYOUT32(uvria_GestorTexturas,mutex,0x10);
#endif
