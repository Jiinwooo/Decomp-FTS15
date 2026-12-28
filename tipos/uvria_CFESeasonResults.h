/* Resultados das rodadas e tabelas correspondentes no painel da temporada. */
#ifndef UVRIA_CFESEASONRESULTS_H
#define UVRIA_CFESEASONRESULTS_H
#include "uvria_CFESeasonFixtures.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_TTournamentRoundInfo uvria_TTournamentRoundInfo;
typedef struct {uvria_CFEPanel *painel;} uvria_ReferenciaPainelResultado;
UVRIA_TAMANHO32(uvria_ReferenciaPainelResultado,4);
typedef struct {
    uvria_CFEComponent peca;uvria_CFETable *tabelas[12];
    uvria_TTournamentRoundInfo *rodadas[12];uvria_Menu_calendario *menu;
    uint8_t desconhecido_108[4];int32_t total,atual;uvria_CFEPanel *painel;
} uvria_CFESeasonResults;
UVRIA_LAYOUT32(uvria_CFESeasonResults,tabelas,0xa4);
UVRIA_LAYOUT32(uvria_CFESeasonResults,rodadas,0xd4);
UVRIA_LAYOUT32(uvria_CFESeasonResults,menu,0x104);
UVRIA_LAYOUT32(uvria_CFESeasonResults,total,0x10c);
UVRIA_LAYOUT32(uvria_CFESeasonResults,painel,0x114);
#endif
