/* Botões de ajuda no rodapé da tela. */
#ifndef UVRIA_CFEHELPTEXTMANAGER_H
#define UVRIA_CFEHELPTEXTMANAGER_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    uvria_letra texto[256];
} uvria_Botao_ajuda;
UVRIA_LAYOUT32(uvria_Botao_ajuda, tipo, 0xa4);
UVRIA_LAYOUT32(uvria_Botao_ajuda, texto, 0xa8);

typedef struct {
    uvria_Botao_ajuda *botoes[8];
    bool ligado, desenha_fundo, tela_superior;
    uint8_t desconhecido_23[5];
    uint8_t desconhecido_28[32];
    int32_t desvio_anuncio;
} uvria_CFEHelpTextManager;
UVRIA_LAYOUT32(uvria_CFEHelpTextManager, ligado, 0x20);
UVRIA_LAYOUT32(uvria_CFEHelpTextManager, desenha_fundo, 0x21);
UVRIA_LAYOUT32(uvria_CFEHelpTextManager, tela_superior, 0x22);
UVRIA_LAYOUT32(uvria_CFEHelpTextManager, desconhecido_28, 0x28);
UVRIA_LAYOUT32(uvria_CFEHelpTextManager, desvio_anuncio, 0x48);
UVRIA_TAMANHO32(uvria_CFEHelpTextManager, 0x4c);
#endif
