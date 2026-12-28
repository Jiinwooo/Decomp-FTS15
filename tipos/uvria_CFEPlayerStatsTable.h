/* Tabela de atributos e comparação dos jogadores selecionados. */
#ifndef UVRIA_CFEPLAYERSTATSTABLE_H
#define UVRIA_CFEPLAYERSTATSTABLE_H
#include "uvria_CFETable.h"
#include "uvria_TPlayerInfo.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho;
    uvria_Efeito_tabela *pulso;
    int32_t colunas;
    int32_t linhas;
    int32_t total;
    uvria_CFETableCell_tabela **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao;
    int32_t tipo_destaque;
    uvria_TPoint selecao;
    uvria_TPoint destaque;
    uint8_t desconhecido_d8[0xe8 - 0xd8];
    bool sinalizador_e8;
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente;
    uint8_t desconhecido_f9;
    bool efeitos_iniciados;
    uint8_t desconhecido_fb[5 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;
} uvria_TabelaEstatistica_base;
UVRIA_LAYOUT32(uvria_TabelaEstatistica_base,sinalizador_e8,0xe8);
UVRIA_TAMANHO32(uvria_TabelaEstatistica_base,0x110);
typedef struct uvria_CFETeamTable uvria_CFETeamTable;
typedef struct {
    uvria_TabelaEstatistica_base tabela;
    uint8_t desconhecido_110[8];
    uvria_CFETeamTable *time;
    int32_t *valores, *comparacao;
    bool resumida, primeiro_goleiro;
    int32_t selecoes[8];
} uvria_CFEPlayerStatsTable;
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable,time,0x118);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable,valores,0x11c);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable,primeiro_goleiro,0x125);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable,selecoes,0x128);
typedef struct {
    uint16_t id;
    uint8_t desconhecido_02[0x53-2];
    int8_t posicao;
    uint8_t desconhecido_54[3], atributo_57;
    uint8_t restante[0x74-0x58];
} uvria_FichaEstatistica;
UVRIA_LAYOUT_FIXO(uvria_FichaEstatistica,posicao,0x53);
UVRIA_LAYOUT_FIXO(uvria_FichaEstatistica,atributo_57,0x57);
typedef struct {int32_t valor,rotulo;} uvria_InfoEstatistica;
#endif
