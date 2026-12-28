/* Calendário, seletor do torneio e as tabelas que pertencem ao painel. */
#ifndef UVRIA_CFESEASONFIXTURES_H
#define UVRIA_CFESEASONFIXTURES_H
#include "uvria_CFETable.h"
#include "uvria_CFEPanel.h"
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb4-0xa4];float altura;
    uint8_t desconhecido_b8[0xf0-0xb8 + UVRIA_PONTEIROS(2)];
} uvria_Menu_calendario;
UVRIA_TAMANHO32(uvria_Menu_calendario,0xf0);
UVRIA_LAYOUT32(uvria_Menu_calendario,altura,0xb4);
typedef struct {
    const uvria_CFEComponent_vt *vt;uvria_TRect desenho;uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;
    bool visivel;
} uvria_Visibilidade_calendario;
UVRIA_LAYOUT32(uvria_Visibilidade_calendario,visivel,0x1c);
typedef struct {
    uvria_CFEComponent peca;
    uvria_CFETable *tabelas[12];
    uvria_Menu_calendario *menu;
    uint8_t desconhecido_d8[4];int32_t total,atual;
    uvria_CFEPanel *painel;
} uvria_CFESeasonFixtures;
UVRIA_LAYOUT32(uvria_CFESeasonFixtures,tabelas,0xa4);
UVRIA_LAYOUT32(uvria_CFESeasonFixtures,menu,0xd4);
UVRIA_LAYOUT32(uvria_CFESeasonFixtures,total,0xdc);
UVRIA_LAYOUT32(uvria_CFESeasonFixtures,painel,0xe4);
#endif
