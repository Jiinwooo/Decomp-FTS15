/* Tela do torneio (resultados, jogos, tabela, nosso time, destaques), com o tipo de cada página. */
#ifndef UVRIA_CFESSEASONOPTIONS_13_H
#define UVRIA_CFESSEASONOPTIONS_13_H
#include "uvria_CFESSeasonOptions_3.h"
#include "uvria_CFESeasonViewTables.h"
#include "uvria_CFESeasonMyTeamStats.h"
#include "uvria_CFESeasonTournamentStats.h"
enum { UVRIA_PAGINA_RESULTADOS, UVRIA_PAGINA_JOGOS, UVRIA_PAGINA_TABELA, UVRIA_PAGINA_TIME, UVRIA_PAGINA_DESTAQUES };
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t selecao;                            /* 0xec */
    uvria_CFESeasonFixtures *jogos;
    uvria_CFESeasonResults *resultados;
    uvria_CFESeasonViewTables *tabelas;
    uvria_CFESeasonMyTeamStats *time;
    uvria_CFESeasonTournamentStats *destaques;
} uvria_CFESSeasonOptions_13;
UVRIA_LAYOUT32(uvria_CFESSeasonOptions_13, selecao, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions_13, destaques, 0x100);
#endif
