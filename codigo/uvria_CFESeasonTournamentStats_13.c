/* Os quatro quadros de destaques de um torneio: gols, assistências, amarelos e vermelhos, com três jogadores em cada. */
#include "uvria_CFESeasonTournamentStats.h"
#include "uvria_CFETable_13.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_CStat_13.h"

enum { TEXTO = 256, QUANTOS = 3, NINGUEM = -1 };
enum { UVRIA_COLUNA_JOGADOR, UVRIA_COLUNA_ESCUDO, UVRIA_COLUNA_TIME, UVRIA_COLUNA_VALOR };

UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_13 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_13 *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,int32_t flag);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN11CTournament16GetHighStatsInfoEiP13THighStatInfoS1_S1_S1_) extern void uvria_CTournament_GetHighStatsInfo(void *este, int32_t total, uvria_Destaques_13 *gols, uvria_Destaques_13 *assistencias, uvria_Destaques_13 *amarelos, uvria_Destaques_13 *vermelhos);

static uvria_CFETable_13 *cria_quadro(int32_t titulo, float altura)
{
    uvria_CFETable_13 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), QUANTOS, 4, 2, 0, NULL);
    uvria_CFETable_SetSelection(t, 0, 0);
    uvria_CFETable_SetColWidth(t, UVRIA_COLUNA_JOGADOR, 120.0f);
    uvria_CFETable_SetColWidth(t, UVRIA_COLUNA_ESCUDO, 20.0f);
    uvria_CFETable_SetColWidth(t, UVRIA_COLUNA_TIME, 120.0f);
    uvria_CFETable_SetColTextAlign(t, UVRIA_COLUNA_JOGADOR, 0);
    uvria_CFETable_SetColTextAlign(t, UVRIA_COLUNA_ESCUDO, 1);
    uvria_CFETable_SetColTextAlign(t, UVRIA_COLUNA_TIME, 0);
    uvria_CFETable_SetColWidth(t, UVRIA_COLUNA_VALOR, 120.0f);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_JOGADOR, -1, uvria_FTSstring(0x1ad), false, 0);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_TIME, -1, uvria_FTSstring(0x887), false, 0);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_VALOR, -1, uvria_FTSstring(titulo), false, 0);
    uvria_CFETable_SetRowHeight(t, -2, altura);
    t->interativa = false;
    return t;
}

static void linha_vazia(uvria_CFETable_13 *t, int32_t linha)
{
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_JOGADOR, linha, uvria_FTSstring(0x717), false, 0);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_TIME, linha, uvria_FTSstring(0x717), false, 0);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_VALOR, linha, uvria_FTSstring(0x717), false, 0);
}

static void linha_jogador(uvria_CFETable_13 *t, int32_t linha, const uvria_Destaque_temporada_3 *d, uvria_TPlayerInfo *ficha)
{
    uvria_letra texto[TEXTO];
    uvria_xsprintf_c(texto, "%s", uvria_FESU_GetPlayerName(texto, ficha, 256.0f));
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_JOGADOR, linha, texto, false, 0);
    uvria_CFETable_SetCellImageOverride(t, UVRIA_COLUNA_ESCUDO, linha, 0, NULL, d->equipe, -1.0f, -1.0f, -1);
    uvria_xsprintf_c(texto, "%s", uvria_CDataBase_GetTeamName(d->equipe, 2, true, -1));
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_TIME, linha, texto, false, 0);
    uvria_xsnprintf(texto, TEXTO, u"%i", d->valor);
    uvria_CFETable_SetCellLabel(t, UVRIA_COLUNA_VALOR, linha, texto, false, 0);
}

/* sempre: o quadro de gols mostra a linha mesmo quando a ficha não é achada (aqui, em branco). vermelhos: zero conta como vazio. */
static uvria_CFETable_13 *quadro(int32_t titulo, float altura, const uvria_Destaque_temporada_3 *lista, bool sempre, bool vermelhos)
{
    uvria_CFETable_13 *t = cria_quadro(titulo, altura);
    for (int32_t i = 0; i < QUANTOS; ++i) {
        uvria_TPlayerInfo ficha = {0};
        if (lista[i].jogador == NINGUEM || (vermelhos && lista[i].valor == 0)) linha_vazia(t, i);
        else if (uvria_CDataBase_GetPlayerInfo(&ficha, lista[i].jogador, -2, true, NULL, -1) || sempre) linha_jogador(t, i, &lista[i], &ficha);
    }
    uvria_CFETable_SetCellFlag(t, -2, 0, 0x400);
    return t;
}

/* _ZN24CFESeasonTournamentStats22SetupAndFillStatsTableEP8CFEPanel @0020abe4

 * ret(uvria_CDataBase_GetPlayerInfo)=0,1,1 uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 */
void uvria_CFESeasonTournamentStats_SetupAndFillStatsTable(uvria_CFESeasonTournamentStats *este, uvria_CFEPanel *painel)
{
    uvria_Destaques_13 gols, assistencias, amarelos, vermelhos;
    float quarto = uvria_CFEComponent_GetDrawH(&painel->peca) * 0.25f, altura = quarto * 0.25f;
    uvria_CTournament_GetHighStatsInfo(uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex()), QUANTOS, &gols, &assistencias, &amarelos, &vermelhos);
    uvria_CFETable_13 *t0 = quadro(0x242, altura, gols.itens, true, false);
    este->quadros[0] = &t0->peca;
    uvria_CFETable_13 *t1 = quadro(0x243, altura, assistencias.itens, false, false);
    este->quadros[1] = &t1->peca;
    uvria_CFETable_13 *t3 = quadro(0x8c, altura, amarelos.itens, false, false);
    este->quadros[3] = &t3->peca;
    uvria_CFETable_13 *t2 = quadro(0x8d, altura, vermelhos.itens, false, true);
    este->quadros[2] = &t2->peca;
    uvria_CFETable_SetSelection(t0, -3, -3);
    uvria_CFETable_SetSelection(t1, -3, -3);
    uvria_CFETable_SetSelection(t2, -3, -3);
    uvria_CFETable_SetSelection(t3, -3, -3);
    float y = 0.0f;
    uvria_CFEPanel_AddComponent(painel, &t0->peca, 0.0f, y, 0, true, false);
    y = quarto + y;
    uvria_CFEPanel_AddComponent(painel, &t1->peca, 0.0f, y, 0, true, false);
    y = quarto + y;
    uvria_CFEPanel_AddComponent(painel, &t3->peca, 0.0f, y, 0, true, false);
    y = quarto + y;
    uvria_CFEPanel_AddComponent(painel, &t2->peca, 0.0f, y, 0, true, false);
}
