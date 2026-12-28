/* Tela de créditos com a lista e a posição de rolagem. */
#ifndef UVRIA_CFESCREDITS_H
#define UVRIA_CFESCREDITS_H
#include "uvria_CFEPanelScreen.h"
typedef struct {
    uvria_CFEPanelScreen tela;
    float toque_inicial_y;
    void *linhas,*categorias;
    int32_t altura_lista;
    uint8_t desconhecido_fc[4];
    float posicao;
    uint8_t desconhecido_104[4];
    float velocidade;
} uvria_CFESCredits;
UVRIA_LAYOUT32(uvria_CFESCredits,toque_inicial_y,0xec);
UVRIA_LAYOUT32(uvria_CFESCredits,linhas,0xf0);
UVRIA_LAYOUT32(uvria_CFESCredits,categorias,0xf4);
UVRIA_LAYOUT32(uvria_CFESCredits,altura_lista,0xf8);
UVRIA_LAYOUT32(uvria_CFESCredits,posicao,0x100);
UVRIA_LAYOUT32(uvria_CFESCredits,velocidade,0x108);
#endif
