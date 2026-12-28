/* Seleção e troca entre titulares, suplentes e reservas. */
#ifndef UVRIA_CFETEAMTABLE_H
#define UVRIA_CFETEAMTABLE_H
#include "uvria_CFETable.h"

typedef struct { uint16_t id; } uvria_Jogador_tabela;

typedef struct {
    int32_t tabela;
    int32_t indice;
    uvria_Jogador_tabela *jogador;
    int32_t linha;
    uint8_t desconhecido_10[4];
} uvria_SelecaoTime;
UVRIA_LAYOUT32(uvria_SelecaoTime, tabela, 0);
UVRIA_LAYOUT32(uvria_SelecaoTime, indice, 4);
UVRIA_LAYOUT32(uvria_SelecaoTime, jogador, 8);
UVRIA_LAYOUT32(uvria_SelecaoTime, linha, 0xc);
UVRIA_TAMANHO32(uvria_SelecaoTime, 0x14);

typedef struct {
    uvria_CFEComponent peca;
    uvria_CFETable *tabelas[3];
    void *estatisticas;
    bool habilitada[4];
    uint32_t opcoes;
    void *time;
    void *gestao;
    uvria_SelecaoTime selecoes[2];
    uint8_t desconhecido_ec[5];
    bool mostra_estatisticas;
    bool troca_consultada;
    bool pode_trocar;
} uvria_CFETeamTable;
UVRIA_LAYOUT32(uvria_CFETeamTable, tabelas, 0xa4);
UVRIA_LAYOUT32(uvria_CFETeamTable, estatisticas, 0xb0);
UVRIA_LAYOUT32(uvria_CFETeamTable, habilitada, 0xb4);
UVRIA_LAYOUT32(uvria_CFETeamTable, opcoes, 0xb8);
UVRIA_LAYOUT32(uvria_CFETeamTable, time, 0xbc);
UVRIA_LAYOUT32(uvria_CFETeamTable, gestao, 0xc0);
UVRIA_LAYOUT32(uvria_CFETeamTable, selecoes, 0xc4);
UVRIA_LAYOUT32(uvria_CFETeamTable, mostra_estatisticas, 0xf1);
UVRIA_LAYOUT32(uvria_CFETeamTable, troca_consultada, 0xf2);
UVRIA_LAYOUT32(uvria_CFETeamTable, pode_trocar, 0xf3);
#endif
