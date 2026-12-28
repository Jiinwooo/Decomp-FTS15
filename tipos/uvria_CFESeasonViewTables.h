/* Classificação de liga e opção de grupo da tabela em exibição. */
#ifndef UVRIA_CFESEASONVIEWTABLES_H
#define UVRIA_CFESEASONVIEWTABLES_H
#include "uvria_CFESeasonFixtures.h"
#include "uvria_CFEPanelMenu.h"
typedef struct {uvria_CFEPanel *painel;} uvria_ReferenciaPainelClassificacao;
UVRIA_TAMANHO32(uvria_ReferenciaPainelClassificacao,4);
typedef struct {
    uvria_CFEComponent peca;uvria_CFETable *tabelas[12];
    uvria_Menu_calendario *menu;uint8_t desconhecido_d8[4];int32_t total,atual;
    uint8_t desconhecido_e4[4];uvria_CFEPanel *painel;
} uvria_CFESeasonViewTables;
UVRIA_LAYOUT32(uvria_CFESeasonViewTables,tabelas,0xa4);
UVRIA_LAYOUT32(uvria_CFESeasonViewTables,menu,0xd4);
UVRIA_LAYOUT32(uvria_CFESeasonViewTables,total,0xdc);
UVRIA_LAYOUT32(uvria_CFESeasonViewTables,painel,0xe8);
#endif
