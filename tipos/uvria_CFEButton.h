/* Texto e imagens dos botões do menu. */
#ifndef UVRIA_CFEBUTTON_H
#define UVRIA_CFEBUTTON_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb8 - 0xa4];
    uvria_letra texto[256];
    char imagem[257];
    char imagem_interna[256];
    bool tem_texto;
    uint8_t desconhecido_4ba[10];
} uvria_CFEButton;
UVRIA_LAYOUT32(uvria_CFEButton, texto, 0xb8);
UVRIA_LAYOUT32(uvria_CFEButton, imagem, 0x2b8);
UVRIA_LAYOUT32(uvria_CFEButton, imagem_interna, 0x3b9);
UVRIA_LAYOUT32(uvria_CFEButton, tem_texto, 0x4b9);
UVRIA_TAMANHO32(uvria_CFEButton, 0x4c4);
#endif
