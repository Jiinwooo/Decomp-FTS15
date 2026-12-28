/* Painel de estatísticas: linhas dos dois times e cores do destaque da partida. */
#ifndef UVRIA_CFEMATCHSTATS_H
#define UVRIA_CFEMATCHSTATS_H
#include "uvria_CFEPanel.h"
typedef struct { uint32_t fundo,texto; } uvria_Paleta_partida;
typedef struct {
    uvria_CFEComponent peca;
    bool compacto;
    int32_t estatisticas[2][25];
    int32_t equipe_destaque,jogador_destaque;
    uvria_Paleta_partida cores[2];
} uvria_CFEMatchStats;
UVRIA_LAYOUT32(uvria_CFEMatchStats,compacto,0xa4);
UVRIA_LAYOUT32(uvria_CFEMatchStats,estatisticas,0xa8);
UVRIA_LAYOUT32(uvria_CFEMatchStats,equipe_destaque,0x170);
UVRIA_LAYOUT32(uvria_CFEMatchStats,jogador_destaque,0x174);
UVRIA_LAYOUT32(uvria_CFEMatchStats,cores,0x178);
typedef struct {
    void (*destroi)(uvria_CFEMatchStats*);void (*destroi_e_apaga)(uvria_CFEMatchStats*);
    bool (*Process)(uvria_CFEMatchStats*);void (*Render)(uvria_CFEMatchStats*);
    void (*SetW)(uvria_CFEMatchStats*,float);void (*SetH)(uvria_CFEMatchStats*,float);
    float (*GetXOffset)(uvria_CFEMatchStats*);float (*GetYOffset)(uvria_CFEMatchStats*);
} uvria_CFEMatchStats_vt;
UVRIA_TAMANHO32(uvria_CFEMatchStats_vt,0x20);
#endif
