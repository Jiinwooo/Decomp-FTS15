/* Quadro de estatísticas: área disponível, lista e estado da rolagem. */
#ifndef UVRIA_CFESTATSBOX_H
#define UVRIA_CFESTATSBOX_H
#include "uvria_CFEPanel.h"
typedef struct {
    uint32_t conteudo[0x7c04 / sizeof(uint32_t)]; /* carga variante, copiada integralmente pelo jogo */
    float altura, largura;
    int32_t tipo;
} uvria_Estatistica_caixa;
UVRIA_LAYOUT32(uvria_Estatistica_caixa, altura, 0x7c04);
UVRIA_TAMANHO32(uvria_Estatistica_caixa, 0x7c10);
typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    uvria_Estatistica_caixa *itens;
    int32_t total;
    uvria_TRect area;
    int32_t direcao, pausa;
    uint8_t flag_a, flag_b, desconhecido_ca[2];
    int32_t atual, quadro, fase;
    float x, y;
} uvria_CFEStatsBox;
UVRIA_LAYOUT32(uvria_CFEStatsBox, itens,0xa8);
UVRIA_LAYOUT32(uvria_CFEStatsBox, area,0xb0);
UVRIA_LAYOUT32(uvria_CFEStatsBox, fase,0xd4);
UVRIA_TAMANHO32(uvria_CFEStatsBox,0xe0);
typedef struct {
    void (*destroi)(uvria_CFEStatsBox *); void (*destroi_e_apaga)(uvria_CFEStatsBox *);
    bool (*Process)(uvria_CFEStatsBox *); void (*Render)(uvria_CFEStatsBox *);
    void (*SetW)(uvria_CFEStatsBox *,float); void (*SetH)(uvria_CFEStatsBox *,float);
    float (*GetXOffset)(uvria_CFEStatsBox *); float (*GetYOffset)(uvria_CFEStatsBox *);
} uvria_CFEStatsBox_vt;
UVRIA_TAMANHO32(uvria_CFEStatsBox_vt,0x20);
#endif
