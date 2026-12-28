/* Campos da rolagem vistos no tratamento de toques. Não há ponteiros. */
#ifndef UVRIA_SCROLLER_AUX_H
#define UVRIA_SCROLLER_AUX_H
#include "uvria_pontos.h"
typedef struct {
    float x,y,origem_x,origem_y;
    uvria_TRect conteudo,janela;
    int estilo,direcao;
    float passo_x,passo_y,margem;
    uint8_t desconhecido_44[16],usa_fator,desconhecido_55[3];float fator;
    uint8_t desconhecido_5c[12];float vel_x,vel_y;
    float inicio_x,inicio_y,ultimo_x,ultimo_y,soltou_x,soltou_y;
    uint8_t arrasta_x,arrasta_y,rodou_x,rodou_y,desconhecido_8c[5],moveu;
} uvria_RolagemToque;
UVRIA_LAYOUT_FIXO(uvria_RolagemToque,conteudo,0x10);
UVRIA_LAYOUT_FIXO(uvria_RolagemToque,fator,0x58);
UVRIA_LAYOUT_FIXO(uvria_RolagemToque,vel_x,0x68);
UVRIA_LAYOUT_FIXO(uvria_RolagemToque,moveu,0x91);
UVRIA_TAMANHO_FIXO(uvria_RolagemToque,0x94);
#endif
