/* Modo Editar: o link de uma imagem (escudo, uniforme, escudo da liga ou placas) e o download dela. */
#ifndef UVRIA_CFESCUSTOMDATAIMPORTIMAGE_16_H
#define UVRIA_CFESCUSTOMDATAIMPORTIMAGE_16_H
#include "uvria_CFESCustomDataHub_16.h"
#include "uvria_CFEKeyboard.h"
#include "uvria_FTS2D.h"
#include "uvria_CXGSTextureManager.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_letra copiado[512];           /* 0xec: o texto que estava na área de transferência */
    int32_t letras_copiadas;            /* 0x4ec */
    int32_t titulo;                     /* 0x4f0: id do texto */
} uvria_TelaDeImagem_16;
UVRIA_LAYOUT32(uvria_TelaDeImagem_16, copiado, 0xec);
UVRIA_LAYOUT32(uvria_TelaDeImagem_16, titulo, 0x4f0);
UVRIA_TAMANHO32(uvria_TelaDeImagem_16, 0x4f4);

#endif
