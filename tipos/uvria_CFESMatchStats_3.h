#ifndef UVRIA_CFESMATCHSTATS_3_H
#define UVRIA_CFESMATCHSTATS_3_H
#include "uvria_CFEPanelScreen.h"
typedef struct {uvria_CFEComponent peca;uint8_t desconhecido_a4[4];float altura;} uvria_Altura_adicional_stats_3;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *quadro_equipe,*quadro_partida;
    int32_t tipo;
    uvria_CFEComponent *tabelas[12];
    uvria_CFEComponent *tabelas_direita[12];
    float posicao_esquerda,posicao_direita;
    int32_t total;
    int32_t selecionada;
    uint8_t desconhecido_168[0x170-0x168 + UVRIA_PONTEIROS(1)];
    uvria_Altura_adicional_stats_3 *extra;
    int32_t modo;
    uint8_t desconhecido_178[0x1a8-0x178 + UVRIA_PONTEIROS(12)];
    bool rolagem_ativa;
} uvria_CFESMatchStats_3;
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,quadro_equipe,0xec);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,tipo,0xf4);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,tabelas,0xf8);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,tabelas_direita,0x128);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,posicao_esquerda,0x158);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,total,0x160);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,selecionada,0x164);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,extra,0x170);
UVRIA_LAYOUT32(uvria_CFESMatchStats_3,rolagem_ativa,0x1a8);
#endif
