/* Seleção e troca entre titulares, suplentes e reservas. */
#include "uvria_CFETeamTable.h"

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_ZN14CFEPlayerTable9FillTableE16eFETeamTableTypeP5CTeam) extern void uvria_CFEPlayerTable_FillTable(uvria_CFETable *tabela, int32_t tipo, void *time);
UVRIA_JOGO(_ZN19CFEPlayerStatsTable9FillTableEP5CTeamP21TPlayerTableSelection) extern void uvria_CFEPlayerStatsTable_FillTable(void *tabela, void *time, uvria_SelecaoTime *selecao);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *tabela, int32_t coluna, float largura);
UVRIA_JOGO(_ZN14CFEPlayerTable13UpdateRowInfoEiP11TPlayerInfo) extern void uvria_CFEPlayerTable_UpdateRowInfo(uvria_CFETable *tabela, int32_t linha, uvria_Jogador_tabela *jogador);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_Jogador_tabela *uvria_CTeam_GetPlayerInfo(void *time, int32_t indice);
UVRIA_JOGO(_ZN15CTeamManagement18CanSwapPlayersByIDEiiii) extern int32_t uvria_CTeamManagement_CanSwapPlayersByID(void *gestao, int32_t a, int32_t b, int32_t indice_a, int32_t indice_b);

/* _ZN12CFETeamTable10FillTablesEv @0022113c */
void uvria_CFETeamTable_FillTables(uvria_CFETeamTable *este)
{
    uvria_FESU_SetFont(1);
    for (int32_t i = 0; i < 3; ++i)
        if (este->tabelas[i])
            uvria_CFEPlayerTable_FillTable(este->tabelas[i], i, este->time);
    if (este->estatisticas)
        uvria_CFEPlayerStatsTable_FillTable(este->estatisticas, este->time, este->selecoes);
    if (este->opcoes & 0x10)
        uvria_CFETable_SetColWidth(este->tabelas[0], 5, 250.0f);
}

/* _ZN12CFETeamTable16GetSelectionInfoEi @00221348
*/
uvria_SelecaoTime *uvria_CFETeamTable_GetSelectionInfo(uvria_CFETeamTable *este, int32_t indice)
{
    return &este->selecoes[indice];
}

/* _ZN12CFETeamTable22GetSelectedPlayerIndexEi @00221358
*/
int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFETeamTable *este, int32_t indice)
{
    const uvria_SelecaoTime *s = &este->selecoes[indice];
    if (s->linha == -1) return -1;
    switch (s->tabela) {
    case 0: return s->linha;
    case 1: return s->linha + 11;
    case 2: return s->linha + 18;
    default: return -1;
    }
}

/* _ZN12CFETeamTable17GetSelectedPlayerEi @00221528
*/
uvria_Jogador_tabela *uvria_CFETeamTable_GetSelectedPlayer(uvria_CFETeamTable *este, int32_t indice)
{
    return este->selecoes[indice].jogador;
}

/* _ZN12CFETeamTable23UpdateSelectedPlayerRowEv @002215e8
*/
void uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFETeamTable *este)
{
    const uvria_SelecaoTime *s = &este->selecoes[0];
    uvria_CFEPlayerTable_UpdateRowInfo(este->tabelas[s->tabela], s->linha, s->jogador);
}

/* _ZN12CFETeamTable9UpdateRowEiiP11TPlayerInfo @00221600
*/
void uvria_CFETeamTable_UpdateRow(uvria_CFETeamTable *este, int32_t tabela, int32_t linha, uvria_Jogador_tabela *jogador)
{
    uvria_CFEPlayerTable_UpdateRowInfo(este->tabelas[tabela], linha, jogador);
}

/* _ZN12CFETeamTable9GetPlayerEi @00221614 */
uvria_Jogador_tabela *uvria_CFETeamTable_GetPlayer(uvria_CFETeamTable *este, int32_t indice)
{
    return uvria_CTeam_GetPlayerInfo(este->time, indice);
}

/* _ZN12CFETeamTable22CanSwapSelectedPlayersEv @0022161c
*/
bool uvria_CFETeamTable_CanSwapSelectedPlayers(uvria_CFETeamTable *este)
{
    if (!este->troca_consultada) {
        const uvria_SelecaoTime *a = &este->selecoes[0], *b = &este->selecoes[1];
        este->pode_trocar = uvria_CTeamManagement_CanSwapPlayersByID(
            este->gestao, a->jogador->id, b->jogador->id, a->indice, b->indice) == 0;
        este->troca_consultada = true;
    }
    return este->pode_trocar;
}

/* _ZN12CFETeamTable7GetTeamEv @0022168c */
void *uvria_CFETeamTable_GetTeam(uvria_CFETeamTable *este)
{
    return este->time;
}

/* _ZN12CFETeamTable17SetShowStatsTableEb @00221cbc */
void uvria_CFETeamTable_SetShowStatsTable(uvria_CFETeamTable *este, bool mostrar)
{
    este->mostra_estatisticas = mostrar;
}
