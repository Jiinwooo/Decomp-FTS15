/* Título da tela, indicado por texto ou por chave de tradução. */
#ifndef UVRIA_CFETITLE_H
#define UVRIA_CFETITLE_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[16];
    bool ligado;
    uint8_t desconhecido_b5[7];
    int32_t modo;
    int32_t id_texto;
    uvria_letra texto[128];
    bool texto_proprio;
    uint8_t desconhecido_1c5[3];
    int32_t estilo;
    int32_t desvio_anuncio;
} uvria_CFETitle;
UVRIA_LAYOUT32(uvria_CFETitle, ligado, 0xb4);
UVRIA_LAYOUT32(uvria_CFETitle, modo, 0xbc);
UVRIA_LAYOUT32(uvria_CFETitle, id_texto, 0xc0);
UVRIA_LAYOUT32(uvria_CFETitle, texto, 0xc4);
UVRIA_LAYOUT32(uvria_CFETitle, texto_proprio, 0x1c4);
UVRIA_LAYOUT32(uvria_CFETitle, estilo, 0x1c8);
UVRIA_LAYOUT32(uvria_CFETitle, desvio_anuncio, 0x1cc);
UVRIA_TAMANHO32(uvria_CFETitle, 0x1d0);
#endif
