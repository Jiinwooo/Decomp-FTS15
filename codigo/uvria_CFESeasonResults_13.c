/* Resultados da última rodada: uma tabela por grupo, com os gols de cada partida nas linhas ímpares. */
#include "uvria_CFESeasonResults.h"
#include "uvria_CFETable_13.h"
#include "uvria_CSeason.h"

enum { TEXTO = 256, VAZIO = 0xffff, GRUPOS = 12, LANCES = 30 };
enum { UVRIA_PASSOU_NOS_PENALTIS = 1, UVRIA_PASSOU_NA_PRORROGACAO = 2 };       /* bits de como a partida foi decidida */
typedef struct { uint16_t jogador; uint8_t minuto, tipo; } uvria_Lance_13;
typedef struct { uvria_Lance_13 itens[LANCES]; } uvria_Lances_13;
struct uvria_TTournamentRoundInfo {
    uint8_t desconhecido_0[2], quantos, grupos;
    uint16_t *times;
    uint8_t *gols, *decisao, *quantidades;
    uvria_Lances_13 **lances;
};
UVRIA_TAMANHO32(uvria_TTournamentRoundInfo, 0x18);
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { int32_t desconhecido_0, jogos, desconhecido_8, desconhecido_c; } uvria_Turno_resultados_13;     /* TScheduleTurnInfo; jogos: 2 = volta de ida e volta */

UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_13 *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_13 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable_13 *este, int32_t linha, void *dados, int32_t parametro);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_TTournamentRoundInfo *uvria_CTournament_GetPrevRoundInfo(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament20GetPrevPrevRoundInfoEv) extern uvria_TTournamentRoundInfo *uvria_CTournament_GetPrevPrevRoundInfo(uvria_CTournament *este);
UVRIA_JOGO(_Z26MCU_StorePrevPrevRoundInfo13ETournamentID) extern bool uvria_MCU_StorePrevPrevRoundInfo(int32_t torneio);
UVRIA_JOGO(_ZN20TTournamentRoundInfoC2Ehhb) extern uvria_TTournamentRoundInfo *uvria_TTournamentRoundInfo_cria(uvria_TTournamentRoundInfo *este, uint8_t times, uint8_t grupos, bool completa);
UVRIA_JOGO(_ZN7CSeason38GetSpecificTournamentPrevTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi) extern void uvria_CSeason_GetSpecificTournamentPrevTurnMatchInfo(int32_t indice, uvria_Turno_resultados_13 *turno, int32_t *encontrado);

static uvria_CFETable_13 *cria_tabela(int32_t linhas, float largura)
{
    static const float meio[7] = { 20.0f, 30.0f, 20.0f, 20.0f, 20.0f, 30.0f, 20.0f };
    uvria_CFETable_13 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), linhas, 9, 2, 2, NULL);
    uvria_CFETable_SetColWidth(t, 0, largura);
    for (int32_t i = 0; i < 7; ++i) uvria_CFETable_SetColWidth(t, i + 1, meio[i]);
    uvria_CFETable_SetColWidth(t, 8, largura);
    return t;
}

/* Os times do grupo, com gols e lances, para a tabela desenhar por conta própria. */
static void copia_grupo(uvria_TTournamentRoundInfo *d, const uvria_TTournamentRoundInfo *o, int32_t primeiro)
{
    int32_t quantos = (uint8_t)(o->quantos - primeiro);
    for (int32_t i = 0; i < quantos; ++i) {
        d->times[i] = o->times[primeiro + i];
        if (o->times[primeiro + i] == VAZIO) {
            d->gols[i] = 0;
            continue;
        }
        d->gols[i] = o->gols[primeiro + i];
        for (int32_t k = 0; k < LANCES; ++k) d->lances[i]->itens[k] = o->lances[primeiro + i]->itens[k];
    }
}

static void poe_time(uvria_CFESeasonResults *este, uvria_CFETable_13 *t, const uvria_TTournamentRoundInfo *r, const uvria_TTournamentRoundInfo *ida, int32_t grupo, int32_t linha, int32_t i, bool fora)
{
    uvria_letra texto[TEXTO], gols[TEXTO];
    int32_t time = r->times[i];
    if (time == VAZIO) {
        uvria_xsprintf_c(texto, "%s", uvria_FTSstring(0x717));
        uvria_xsnprintf(gols, TEXTO, u"");
    } else {
        int32_t frase = r->decisao[i] & UVRIA_PASSOU_NOS_PENALTIS ? 0x3cd : r->decisao[i] & UVRIA_PASSOU_NA_PRORROGACAO ? 0x390 : 0;
        if (!frase) uvria_xsprintf_c(texto, "%s", uvria_CDataBase_GetTeamName(time, 2, true, -1));
        else if (fora) {
            const uvria_letra *como = uvria_FTSstring(frase);
            uvria_xsnprintf(texto, TEXTO, u"(%s) %s", como, uvria_CDataBase_GetTeamName(time, 2, true, -1));
        } else {
            const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, true, -1);
            uvria_xsnprintf(texto, TEXTO, frase == 0x3cd ? u"%s (%s)" : u"%s (%s) ", nome, uvria_FTSstring(frase));
        }
        uvria_xsnprintf(gols, TEXTO, u"%i", r->gols[i]);
        uvria_CFETable_SetCellImageOverride(t, fora ? 7 : 1, linha, 0, NULL, time, -1.0f, -1.0f, -1);
    }
    if (time == uvria_CSeason_GetUserTeamID() && t->linhas > 1) {
        uvria_CFETable_SetSelection(t, fora ? 8 : 0, linha);
        este->atual = grupo;
    }
    uvria_CFETable_SetCellLabel(t, fora ? 8 : 0, linha, texto, false, 0);
    uvria_CFETable_SetCellLabel(t, fora ? 5 : 3, linha, gols, false, 0);
    if (ida) {      /* o agregado: na ida o mando era trocado */
        uvria_xsnprintf(texto, TEXTO, u"(%i)", ida->gols[i ^ 1] + r->gols[i]);
        uvria_CFETable_SetCellLabel(t, fora ? 6 : 2, linha, texto, false, 0);
    }
}

/* _ZN16CFESeasonResults25SetupAndFillResultsTablesEP8CFEPanel @00209ce8

 * jogos=1,2,2 ret(uvria_CTournament_GetID)=0,24 ret(uvria_CSeason_GetUserTeamID)=0,1,2 grupos=0,1,2,3 quantos=0..12 quantidades=0..6 times=1,2,3,65535 decisao=0..3 lances=! */
void uvria_CFESeasonResults_SetupAndFillResultsTables(uvria_CFESeasonResults *este, uvria_CFEPanel *painel)
{
    static const int32_t alinhamentos[9] = { 1, 0, 1, 1, 2, 0, 0, 0, 0 };
    int32_t indice = uvria_CSeason_GetDisplayTournamentIndex(), encontrado = -1;
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(indice);
    uvria_CTournament_HasStarted(torneio);
    const uvria_TTournamentRoundInfo *r = uvria_CTournament_GetPrevRoundInfo(torneio), *ida = NULL;
    uvria_Turno_resultados_13 turno = { -1, -1, -1, -1 };
    uvria_CSeason_GetSpecificTournamentPrevTurnMatchInfo(indice, &turno, &encontrado);
    if (turno.jogos == 2 && uvria_MCU_StorePrevPrevRoundInfo(uvria_CTournament_GetID(torneio))) ida = uvria_CTournament_GetPrevPrevRoundInfo(torneio);
    este->total = r->grupos;
    este->atual = 0;
    for (int32_t i = 0; i < GRUPOS; ++i)
        este->rodadas[i] = i < este->total ? uvria_TTournamentRoundInfo_cria(uvria_novo(sizeof(uvria_TTournamentRoundInfo), 0, 0), 48, 12, true) : NULL;
    float largura = (uvria_CFEComponent_GetDrawW(&painel->peca) - 4.0f - 120.0f) * 0.5f;
    int32_t primeiro = 0;
    for (int32_t g = 0; g < este->total; ++g) {
        int32_t linhas = r->quantidades[g] & ~1;
        uvria_CFETable_13 *t = cria_tabela(linhas, largura);
        este->tabelas[g] = (uvria_CFETable *)(void *)t;
        for (int32_t i = 0; i < linhas; ++i) {
            if (i & 1) {
                uvria_CFETable_SetRowHeight(t, i, 64.0f);
                copia_grupo(este->rodadas[g], r, primeiro);
                uvria_CFETable_SetCustomRowRenderData(t, i, este->rodadas[g], 4);
            } else {
                uvria_CFETable_SetRowHeight(t, i, 16.0f);
                uvria_CFETable_SetCellLabel(t, 4, i, u"-", false, 0);
            }
        }
        for (int32_t i = 0; i < 9; ++i) uvria_CFETable_SetColTextAlign(t, i, alinhamentos[i]);
        int32_t id = uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex()));
        uvria_CFETable_SetCellLabel(t, 4, -1, este->total < 2 ? uvria_FESU_GetTournamentName_id(id, false) : uvria_FTSstring(id == 24 ? 0x799 + g : 0xda + g), false, 0);
        for (int32_t i = 0; i < linhas; i += 2) {
            int32_t casa = g * r->quantidades[0] + i;       /* conta que os grupos têm o mesmo tamanho */
            poe_time(este, t, r, ida, g, i, casa, false);
            poe_time(este, t, r, ida, g, i, casa + 1, true);
            t->interativa = false;
        }
        primeiro += r->quantidades[g];
    }
}
