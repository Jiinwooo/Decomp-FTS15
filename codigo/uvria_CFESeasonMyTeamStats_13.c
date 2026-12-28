/* Estatísticas do próprio clube no torneio escolhido: uma linha por jogador. */
#include "uvria_CFESeasonMyTeamStats.h"
#include "uvria_CFETable_13.h"
#include "uvria_CFESSeasonSummary_3.h"
#include "uvria_CDataBase.h"
#include "uvria_TPlayerInfo.h"

enum { COLUNAS = 6, JOGADORES = 32, SEM_JOGADOR = 0xffff, NOME = 256 };
typedef struct { const uvria_Tabela_time_vt *vt; uint8_t restante[sizeof(uvria_CFETable_13) - sizeof(void *)]; } uvria_TabelaDoElenco_13;      /* a CFETable vista por quem só chama SetPosition */
typedef struct {
    uint16_t jogador;
    uint8_t desconhecido_2[3];
    uint8_t titular, reserva;           /* 5: jogos desde o começo e entrando depois */
    uint8_t gols, assistencias, amarelos, vermelhos, desconhecido_b;
} uvria_LinhaElenco_13;                                                 /* TTournamentPlayerStat */
UVRIA_TAMANHO_FIXO(uvria_LinhaElenco_13, 12);
typedef struct { uint8_t desconhecido_0[8]; uvria_LinhaElenco_13 jogadores[JOGADORES]; } uvria_NumerosElenco_13;
UVRIA_LAYOUT_FIXO(uvria_NumerosElenco_13, jogadores, 8);

UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *este,int32_t coluna,int32_t linha,const char *fmt,...);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern const uvria_NumerosElenco_13 *uvria_CTournament_GetTeamStats(void *torneio, int32_t time);
UVRIA_JOGO(_ZN8CFETable4SortE10EGroupTypeibPi) extern void uvria_CFETable_Sort(uvria_CFETable *este, int32_t grupo, int32_t coluna, bool inverter, int32_t *ordem);

static void numero(uvria_CFETable *tabela, int32_t coluna, int32_t linha, int32_t valor) { uvria_CFETable_SetCellLabel_formato(tabela, coluna, linha, "%i", valor); }

/* _ZN20CFESeasonMyTeamStats22SetupAndFillStatsTableEP8CFEPanel @002093e4
*/
void uvria_CFESeasonMyTeamStats_SetupAndFillStatsTable(uvria_CFESeasonMyTeamStats *este, uvria_CFEPanel *painel)
{
    static const int32_t titulos[COLUNAS] = { 0x1ad, 0x1e1, 0xc0, 0x243, 0x1e2, 0x1e3 };
    void *torneio = uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex());
    const uvria_NumerosElenco_13 *numeros = uvria_CTournament_GetTeamStats(torneio, uvria_CSeason_GetUserTeamID());
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(uvria_CSeason_GetUserTeamID(), NULL, 0);
    float largura = uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel);
    uvria_CFETable_13 *nova = uvria_novo(sizeof *nova, 0, 0);
    este->tabela = uvria_CFETable_cria((uvria_CFETable *)(void *)nova, elenco->total, COLUNAS, 0, 0, NULL);
    uvria_CFETable_SetSelection(este->tabela, 0, 0);
    uvria_CFETable_SetColWidth(este->tabela, 0, largura - 230.0f - 2.0f);
    uvria_CFETable_SetColTextAlign(este->tabela, 0, 0);
    for (int32_t i = 1; i < COLUNAS; ++i) uvria_CFETable_SetColWidth(este->tabela, i, 46.0f);
    uvria_CFETable_SetRowHeight(este->tabela, -2, 16.0f);
    for (int32_t i = 0; i < COLUNAS; ++i) uvria_CFETable_SetCellLabel(este->tabela, i, -1, uvria_FTSstring(titulos[i]), false, 0);
    float x = (uvria_CContext_s_fViewportWidth - uvria_CFEComponent_GetDrawW(&este->tabela->peca)) * 0.5f;
    ((const uvria_TabelaDoElenco_13 *)(const void *)este->tabela)->vt->SetPosition(este->tabela, x, 62.0f, 0);

    int32_t linha = 0;
    for (int32_t i = 0; i < JOGADORES && linha < elenco->total; ++i) {  /* a original não confere o fim da lista */
        const uvria_LinhaElenco_13 *j = &numeros->jogadores[i];
        if (j->jogador == SEM_JOGADOR) continue;
        uvria_TPlayerInfo ficha;
        uvria_letra nome[NOME];
        if (uvria_CDataBase_GetPlayerInfo(&ficha, j->jogador, -2, true, NULL, -1)) {
            uvria_CFETable_SetCellLabel(este->tabela, 0, linha, uvria_FESU_GetPlayerName(nome, &ficha, 120.0f), false, 0);
            if (j->reserva) uvria_CFETable_SetCellLabel_formato(este->tabela, 1, linha, "%i (%i)", j->titular, j->reserva);
            else numero(este->tabela, 1, linha, j->titular);
            numero(este->tabela, 2, linha, j->gols);
            numero(este->tabela, 3, linha, j->assistencias);
            numero(este->tabela, 4, linha, j->amarelos);
            numero(este->tabela, 5, linha, j->vermelhos);
        }
        ++linha;
    }
    este->inverter = true;
    este->coluna = 0;
    uvria_CFETable_Sort(este->tabela, 2, 0, true, NULL);
}
