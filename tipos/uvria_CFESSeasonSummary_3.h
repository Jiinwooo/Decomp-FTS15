#ifndef UVRIA_CFESSEASONSUMMARY_3_H
#define UVRIA_CFESSEASONSUMMARY_3_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[4 + UVRIA_PONTEIROS(1)];
    uvria_CFEComponent *quadro_inicio;
    uvria_CFETable *estatisticas;
    uvria_CFEComponent *quadro_outro;
    uvria_CFETable *estatisticas_usuarios,*estatisticas_torneio;
} uvria_CFESSeasonSummary_3;
UVRIA_LAYOUT32(uvria_CFESSeasonSummary_3,quadro_inicio,0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonSummary_3,estatisticas_usuarios,0xfc);
UVRIA_LAYOUT32(uvria_CFESSeasonSummary_3,estatisticas_torneio,0x100);
typedef struct {uvria_CFETable tabela;uint8_t restante[8];} uvria_Tabela_temporada_resumo_3;
UVRIA_TAMANHO32(uvria_Tabela_temporada_resumo_3,0x118);
typedef struct {int32_t jogador;int16_t equipe;uint8_t desconhecido_6[2];int32_t valor;} uvria_Destaque_temporada_3;
UVRIA_TAMANHO_FIXO(uvria_Destaque_temporada_3,12);
typedef struct {
    uint16_t jogador;
    uint8_t desconhecido_2[5];
    uint8_t gols,assistencias,amarelos,vermelhos,desconhecido_b;
} uvria_Estatistica_jogador_3;
UVRIA_TAMANHO_FIXO(uvria_Estatistica_jogador_3,12);
typedef struct {uint8_t desconhecido_0[8];uvria_Estatistica_jogador_3 jogadores[32];} uvria_Estatisticas_equipe_3;
UVRIA_TAMANHO_FIXO(uvria_Estatisticas_equipe_3,0x188);
#endif
