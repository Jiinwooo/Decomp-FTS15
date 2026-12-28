/* Tela de carregamento: painéis, dados da partida e desenho. */
#include "uvria_CFEPanel.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_CFETable_14.h"
#include "uvria_CFETitle.h"
#include "uvria_CFEKitSelector.h"
#include "uvria_CFEHelpTextManager.h"
#include "uvria_FTS2D.h"

enum { UVRIA_PAINEIS_CARGA = 7 };       /* 0 casa, 2 partida, 4 fora, 5 e 6 simulação e craque */
typedef struct { int32_t time; uint8_t desconhecido_4[0x10f8 - 4 + UVRIA_PONTEIROS(3)]; } uvria_TimeCarga_14;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_TimeCarga_14 times[2];        /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab: que time joga em casa */
    uint8_t desconhecido_8aac[4];
    int32_t tipo;                       /* 0x8ab0 */
} uvria_TGame_carga_14;
UVRIA_LAYOUT32(uvria_TGame_carga_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_carga_14, lado, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_carga_14, tipo, 0x8ab0);
typedef struct {
    uint8_t desconhecido_0[0x2c74 + UVRIA_PONTEIROS(6)];
    uint8_t torneio;                    /* 0x2c74: 0xff amistoso, 0xfe torneio sem nome próprio */
    uint8_t rodada, jogos, jogo;        /* 0x2c75 */
} uvria_TReplayInfo_carga_14;
UVRIA_LAYOUT32(uvria_TReplayInfo_carga_14, torneio, 0x2c74);
typedef struct { uint8_t desconhecido_0[0x28]; int32_t ano, mes, dia; } uvria_DesafioDiario_14;
UVRIA_LAYOUT_FIXO(uvria_DesafioDiario_14, ano, 0x28);
typedef struct { uvria_CFEComponent peca; uvria_CFEComponent *tabela; } uvria_TabelaCarga_14;
UVRIA_LAYOUT32(uvria_TabelaCarga_14, tabela, 0xa4);
typedef struct { uint8_t desconhecido_0[4]; } uvria_Trava_carga_14;

UVRIA_JOGO(tGame) extern uvria_TGame_carga_14 uvria_tGame;
UVRIA_JOGO(MR_pCurReplayInfo) extern uvria_TReplayInfo_carga_14 uvria_MR_pCurReplayInfo;
UVRIA_JOGO(DMC_tDailyMatchChallengeInfo) extern uvria_DesafioDiario_14 uvria_DMC_tDailyMatchChallengeInfo;
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pPanelE) extern uvria_CFEPanel *uvria_CLoadingScreen_ms_pPanel[7];
UVRIA_JOGO(_ZN14CLoadingScreen8m_pTableE) extern uvria_CFETable_14 *uvria_CLoadingScreen_m_pTable;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pPlayerTableE) extern uvria_TabelaCarga_14 *uvria_CLoadingScreen_ms_pPlayerTable[2];
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uvria_Trava_carga_14 uvria_CContext_s_tRenderMutex;
UVRIA_JOGO(_ZN13CXNetworkGame13ms_eErrorTypeE) extern int32_t uvria_CXNetworkGame_ms_eErrorType;
UVRIA_JOGO(s_tRectKit) extern uvria_TRect uvria_s_tRectKit[2];
UVRIA_JOGO(_ZN8CFEPanelC1Ev) extern uvria_CFEPanel *uvria_CFEPanel_cria(uvria_CFEPanel *este);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_14 *uvria_CFETable_cria(uvria_CFETable_14 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFEPanel5SetupEiib) extern int32_t uvria_CFEPanel_Setup(uvria_CFEPanel *este, int32_t y, int32_t altura, bool refazer);
UVRIA_JOGO(_ZN8CFEPanel9SetIntialEiiif) extern void uvria_CFEPanel_SetIntial(uvria_CFEPanel *este, int32_t partes, int32_t largura, int32_t posicao, float alfa);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_14 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_14 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool maiusculas, int32_t opcoes);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, const char *formato, ...);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino, const uvria_CDateInfo *data, bool regional);
UVRIA_JOGO(_ZN14CXGSServerTime14GetCurDateTimeEPiS0_S0_S0_S0_S0_S0_S0_) extern void uvria_CXGSServerTime_GetCurDateTime(int32_t *ano, int32_t *mes, int32_t *dia, int32_t *dia_semana, int32_t *hora, int32_t *minuto, int32_t *segundo, int32_t *milesimo);
UVRIA_JOGO(_ZN11CTournament14GetRoundStringE13ETournamentIDibii) extern const uvria_letra *uvria_CTournament_GetRoundString(int32_t torneio, int32_t rodada, bool curto, int32_t jogos, int32_t jogo);
UVRIA_JOGO(_ZN11CTournament14HasRoundStringE13ETournamentID) extern bool uvria_CTournament_HasRoundString(int32_t torneio);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP11CXGSTextureffff) extern void uvria_FTS2D_DrawTexScale(uvria_CXGSTexture *textura, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_Trava_carga_14 *trava);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Trava_carga_14 *trava);

UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext11SetViewportEv) extern void uvria_CContext_SetViewport(void);
UVRIA_JOGO(_ZN13CXNetworkGame11RenderErrorEv) extern void uvria_CXNetworkGame_RenderError(void);

static float altura_util(void)
{
    return uvria_CContext_s_fViewportHeight + -22.0f + -22.0f;
}

UVRIA_JOGO(_ZN14CLoadingScreen16m_bSimulatePanelE) extern bool uvria_CLoadingScreen_m_bSimulatePanel;
UVRIA_JOGO(_ZN14CLoadingScreen18m_bStarPlayerPanelE) extern bool uvria_CLoadingScreen_m_bStarPlayerPanel;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bNumberTeamsE) extern int32_t uvria_CLoadingScreen_ms_bNumberTeams;
/* _ZN14CLoadingScreen13SetPanelSizesEv @001a4e98
*/
void uvria_CLoadingScreen_SetPanelSizes(void)
{
    bool simula = uvria_CLoadingScreen_m_bSimulatePanel, craque = uvria_CLoadingScreen_m_bStarPlayerPanel;
    int32_t rodape = simula && craque ? 48 : simula || craque ? 24 : 0;
    int32_t altura = (int32_t)altura_util(), inteiro = (int32_t)(altura_util() + -4.0f);
    int32_t metade = (inteiro - 48) / 2;
    int32_t y = 22;
    for (int32_t i = 0; i < UVRIA_PAINEIS_CARGA; ++i) {
        uvria_CFEPanel *painel = uvria_CLoadingScreen_ms_pPanel[i];
        if (!painel) continue;
        if (uvria_CLoadingScreen_ms_bNumberTeams == 1) {
            switch (i) {
            case 0: case 3: case 4: y = 22; altura = (int32_t)altura_util(); break;
            case 1: y = 22; altura = (int32_t)(altura_util() * 0.5f); break;
            case 2: y = (int32_t)(altura_util() * 0.5f + 22.0f); altura = (int32_t)(altura_util() * 0.5f); break;
            }
        } else {
            switch (i) {
            case 0: case 4: y = 24; altura = inteiro; break;
            case 1: case 3: y = 24; altura = metade; break;
            case 2:
                y = (int32_t)((float)(metade + 24) + 2.0f);
                altura = (int32_t)((float)metade + -2.0f);
                if (!uvria_CLoadingScreen_m_bStarPlayerPanel) altura += 24;
                if (!uvria_CLoadingScreen_m_bSimulatePanel) altura += 24;
                break;
            case 5:
                y = inteiro + 24 - rodape;
                altura = uvria_CLoadingScreen_m_bStarPlayerPanel && uvria_CLoadingScreen_m_bSimulatePanel ? rodape / 2 : rodape;
                break;
            case 6: y = inteiro + 24 - rodape / 2; altura = rodape / 2; break;
            }
        }
        uvria_CFEPanel_Setup(painel, y, altura, true);
    }
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static void poe_linha(int32_t linha, int32_t texto)
{
    uvria_CFETable_14 *tabela = uvria_CLoadingScreen_m_pTable;
    uvria_CFETable_SetCellLabel(tabela, 0, linha, uvria_FTSstring(texto), false, 0);
}

UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z14GetDayFromDate9CDateInfo) extern int uvria_GetDayFromDate(uvria_CDateInfo data);
static void poe_data(void)
{
    uvria_letra texto[256];
    uvria_CDateInfo data;
    uvria_CFETable_14 *tabela;
    if (uvria_CMatchSetup_IsAnyTournMode()) {
        data = uvria_CSeason_GetCurrentDate();
    } else if (uvria_CMatchSetup_ms_tInfo.modo == 1) {      /* desafio do dia */
        const uvria_DesafioDiario_14 *desafio = &uvria_DMC_tDailyMatchChallengeInfo;
        data = (uvria_CDateInfo){ desafio->dia, 0, desafio->mes, desafio->ano };
        data.dia_semana = uvria_GetDayFromDate(data);
    } else {
        int32_t mes = 0, hora = 0, minuto = 0, milesimo = 0;
        data = (uvria_CDateInfo){ 0 };
        uvria_CXGSServerTime_GetCurDateTime(&data.ano, &mes, &data.dia, NULL, &hora, &minuto, NULL, &milesimo);
        data.mes = mes;
        data.dia_semana = uvria_GetDayFromDate(data);
    }
    tabela = uvria_CLoadingScreen_m_pTable;
    uvria_CFETable_SetCellLabel(tabela, 1, 0, uvria_FESU_GetDateString(texto, &data, true), false, 0);
}

/* No amistoso o jogo começa sempre na hora cheia ou na meia hora. */
static int32_t minuto_do_jogo(void)
{
    int32_t minuto = uvria_CMatchSetup_ms_tInfo.minuto;
    if (uvria_CMatchSetup_ms_tInfo.modo != UVRIA_MODO_AMISTOSO) return minuto;
    int32_t resto = minuto % 30;
    if (resto <= 14) return minuto - resto;
    minuto += 30 - resto;
    return minuto == 60 ? 30 : minuto;
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void poe_horario(void)
{
    uvria_letra horas[32], minutos[32];
    int32_t minuto = minuto_do_jogo(), hora = uvria_CMatchSetup_ms_tInfo.hora;
    uvria_xsnprintf(horas, 32, hora > 9 ? u"%i" : u"0%i", hora);
    uvria_xsnprintf(minutos, 32, minuto > 9 ? u"%i" : u"0%i", minuto);
    uvria_CFETable_SetCellLabel_formato(uvria_CLoadingScreen_m_pTable, 1, 1, "%s:%s", horas, minutos);
}

static void poe_clima(void)
{
    uvria_CFETable_14 *tabela = uvria_CLoadingScreen_m_pTable;
    int32_t texto;
    switch (uvria_CMatchSetup_ms_tInfo.clima) {
    case UVRIA_CLIMA_SOL: texto = 0x6e; break;
    case UVRIA_CLIMA_CHUVA: texto = 0x6f; break;
    case UVRIA_CLIMA_NEVE: texto = 0x70; break;
    default: return;
    }
    uvria_CFETable_SetCellLabel(tabela, 1, 2, uvria_FTSstring(texto), false, 0);
}

UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN14CLoadingScreen12SetMatchInfoEv @001a48c0 : data, horário, clima, temperatura e público na tabela do painel central.
 * versão segura: horário e temperatura com limite nos textos locais.
 * ignora: a original chama GetDayFromDate com o dia da semana ainda sem valor; a chamada não lê esse campo, e a data vai conferida em FESU_GetDateString.

 *        uvria_CMatchSetup_ms_tInfo.minuto=0..59 uvria_CMatchSetup_ms_tInfo.hora=0..23 uvria_CMatchSetup_ms_tInfo.clima=0..3 ret(uvria_FTSstring)=texto:%d~C|%i
 *        uvria_CLoadingScreen_ms_pPanel=! ignora=uvria_GetDayFromDate.data */
void uvria_CLoadingScreen_SetMatchInfo(void)
{
    if (uvria_CMatchSetup_ms_tInfo.retomada || uvria_MR_bReplayViewer || uvria_tGame.tipo == 2) return;
    uvria_CFETable_14 *tabela = uvria_novo(sizeof *tabela, 0, 0);
    tabela = uvria_CFETable_cria(tabela, 5, 2, 0, 0, NULL);
    uvria_CFEPanel *painel = uvria_CLoadingScreen_ms_pPanel[2];
    uvria_CLoadingScreen_m_pTable = tabela;
    uvria_CFETable_SetRowHeight(tabela, -2, (uvria_CFEComponent_GetDrawH(&painel->peca) + -20.0f + -15.0f) / 5.0f);
    tabela = uvria_CLoadingScreen_m_pTable;
    uvria_CFETable_SetColWidth(tabela, -2, (uvria_CFEComponent_GetDrawW(&uvria_CLoadingScreen_ms_pPanel[2]->peca) + -15.0f) * 0.5f);
    poe_linha(0, 0x1e4);
    poe_linha(1, 0x1e5);
    poe_linha(2, 0x1b3);
    poe_linha(3, 0xab3);
    poe_linha(4, 0x80e);
    poe_data();
    poe_horario();
    poe_clima();

    uvria_letra temperatura[256];
    uvria_xsnprintf(temperatura, 256, uvria_FTSstring(0x970), uvria_CMatchSetup_ms_tInfo.temperatura);
    uvria_CFETable_SetCellLabel(uvria_CLoadingScreen_m_pTable, 1, 3, temperatura, false, 0);
    uvria_CFETable_SetCellLabel_formato(uvria_CLoadingScreen_m_pTable, 1, 4, "%i", uvria_CMatchSetup_ms_tInfo.publico);

    painel = uvria_CLoadingScreen_ms_pPanel[2];
    tabela = uvria_CLoadingScreen_m_pTable;
    float largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    float largura_tabela = uvria_CFEComponent_GetDrawW((const uvria_CFEComponent *)uvria_CLoadingScreen_m_pTable);
    uvria_CFEPanel_AddComponent(painel, (uvria_CFEComponent *)tabela, largura * 0.5f - largura_tabela * 0.5f, 27.5f, 0, false, false);
}

static void cria_paineis(void)
{
    for (int32_t i = 0; i < UVRIA_PAINEIS_CARGA; ++i) {
        bool simula = uvria_CLoadingScreen_m_bSimulatePanel, craque = uvria_CLoadingScreen_m_bStarPlayerPanel;
        if (i >= 5 && !simula && !craque) continue;
        if (i == 6 && !(simula && craque)) continue;
        uvria_CLoadingScreen_ms_pPanel[i] = uvria_CFEPanel_cria(uvria_novo(sizeof(uvria_CFEPanel), 0, 0));
    }
}

static void ajusta(int32_t painel, int32_t partes, int32_t largura, int32_t posicao)
{
    uvria_CFEPanel_SetIntial(uvria_CLoadingScreen_ms_pPanel[painel], partes, largura, posicao, 1.0f);
}

/* Os painéis da simulação e do craque: um só fica no 5, os dois no 5 e no 6. */
static void ajusta_paineis_de_baixo(void)
{
    if (uvria_CLoadingScreen_m_bSimulatePanel) {
        ajusta(5, 6, 1, 2);
        if (!uvria_CLoadingScreen_m_bStarPlayerPanel) uvria_CLoadingScreen_ms_pPanel[6] = NULL;
    }
    bool simula = uvria_CLoadingScreen_m_bSimulatePanel;
    if (uvria_CLoadingScreen_m_bStarPlayerPanel) {
        if (simula) {
            ajusta(6, 6, 1, 3);
        } else {
            ajusta(5, 6, 1, 2);
            uvria_CLoadingScreen_ms_pPanel[6] = NULL;
        }
    } else if (!simula) {
        uvria_CLoadingScreen_ms_pPanel[5] = NULL;
        uvria_CLoadingScreen_ms_pPanel[6] = NULL;
    }
}

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
static void nome_do_time(uvria_letra *destino, int32_t time)
{
    uvria_xsprintf_c(destino, "%s", uvria_CDataBase_GetTeamName(time, 2, true, -1));
}

static const uvria_letra *rodada_do_replay(int32_t torneio)
{
    const uvria_TReplayInfo_carga_14 *info = &uvria_MR_pCurReplayInfo;
    return uvria_CTournament_GetRoundString(torneio, info->rodada, false, info->jogos, info->jogo);
}

UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
static void titulo_do_replay(uvria_letra titulo[256])
{
    int32_t torneio = uvria_MR_pCurReplayInfo.torneio;
    if (torneio == 0xff) {
        uvria_xsnprintf(titulo, 256, uvria_FTSstring(0x70e));
    } else if (torneio == 0xfe) {
        const uvria_letra *nome = uvria_FTSstring(0xa5b);
        uvria_xsnprintf(titulo, 256, u"%s - %s", nome, rodada_do_replay(torneio));
    } else {
        uvria_xsnprintf(titulo, 256, uvria_FESU_GetTournamentName_id(torneio, false));
        if (uvria_CTournament_HasRoundString(torneio)) uvria_xsnprintf(titulo, 256, u"%s - %s", titulo, rodada_do_replay(torneio));
    }
}

UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_Z19FESU_GetMatchStringPwi) extern void uvria_FESU_GetMatchString(uvria_letra *texto,int32_t limite);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
static void prepara_partida(void)
{
    uvria_letra time[128], titulo[256];
    int32_t casa = uvria_tGame.times[uvria_tGame.lado & 1].time;
    ajusta(0, 1, 0, 0);
    nome_do_time(time, casa);
    if (!uvria_MR_bReplayViewer) uvria_CFEPanel_SetTitle(uvria_CLoadingScreen_ms_pPanel[0], time);
    ajusta(1, 2, 1, 0);
    ajusta(2, 6, 1, 1);
    ajusta(3, 4, 2, 0);
    ajusta(4, 8, 3, 0);
    ajusta_paineis_de_baixo();
    nome_do_time(time, uvria_tGame.times[(uvria_tGame.lado ^ 1) & 1].time);
    if (!uvria_MR_bReplayViewer) uvria_CFEPanel_SetTitle(uvria_CLoadingScreen_ms_pPanel[4], time);
    if (uvria_MR_bReplayViewer) titulo_do_replay(titulo);
    else uvria_FESU_GetMatchString(titulo, 256);
    uvria_CFEPanel_SetTitle(uvria_CLoadingScreen_ms_pPanel[2], titulo);
    if (titulo[0]) {
        uvria_FESU_Capitalize(titulo, titulo, 256);
        if (!uvria_MR_bReplayViewer) uvria_CFEPanel_SetTitle(uvria_CLoadingScreen_ms_pPanel[2], titulo);
    }
}

static void prepara_time_unico(void)
{
    uvria_letra time[256];
    int32_t qual = uvria_tGame.times[0].time;
    ajusta(3, 1, 0, 0);
    ajusta(1, 2, 1, 0);
    ajusta(2, 2, 1, 1);
    ajusta(0, 4, 2, 0);
    nome_do_time(time, qual);
    uvria_CFEPanel_SetTitle(uvria_CLoadingScreen_ms_pPanel[0], time);
    ajusta(4, 8, 3, 0);
}

/* _ZN14CLoadingScreen11SetupPanelsEv @001a3e34
 * versão segura: o título cabe em 256 letras; o lado do time só vale 0 ou 1.

 *        ret(uvria_FTSstring)=texto:Amistoso|Copa ret(uvria_FESU_GetTournamentName_id)=texto:Copa|Liga ret(uvria_CTournament_GetRoundString)=texto:Final|Semi ret(uvria_CDataBase_GetTeamName)=texto:Real|Ajax
 *        uvria_FESU_GetMatchString.texto=texto:Final|a| */
void uvria_CLoadingScreen_SetupPanels(void)
{
    cria_paineis();
    if (uvria_CLoadingScreen_ms_bNumberTeams == 1) prepara_time_unico();
    else prepara_partida();
    uvria_CLoadingScreen_SetPanelSizes();
}

UVRIA_JOGO(_ZN14CLoadingScreen15ms_pKitSelectorE) extern uvria_CFEKitSelector *uvria_CLoadingScreen_ms_pKitSelector;
static void desenha_uniformes(void)
{
    uvria_CFEComponent *seletor = (uvria_CFEComponent *)uvria_CLoadingScreen_ms_pKitSelector;
    if (seletor) seletor->vt->Render(seletor);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN14CLoadingScreen15ms_fLoadPercentE) extern float uvria_CLoadingScreen_ms_fLoadPercent;
static void desenha_barra(float largura, float y)
{
    uvria_Imagem_2d moldura;
    uvria_FETU_GetImage(&moldura, "PKG:/Data/FE/loading/FE_Loading_Bar_Overlay.png", false, -1, false, false);
    uvria_FTS2D_DrawRectCol(8.0f, y, largura * uvria_CLoadingScreen_ms_fLoadPercent / 100.0f, 7.0f, 0xff00ff00);
    uvria_FTS2D_DrawTexScale_imagem(&moldura, 8.0f, y, largura, (float)(moldura.meia_altura - 1));
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t,float,const uvria_letra *,...);
UVRIA_JOGO(_ZN14CLoadingScreen14ms_iHintAndTipE) extern int32_t uvria_CLoadingScreen_ms_iHintAndTip;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
/* A dica do dia: a letra encolhe de 5 em 5% até caber no painel central. */
static void desenha_dica(void)
{
    uvria_CFEComponent_GetDrawX(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    uvria_CFEComponent_GetDrawW(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    float y = uvria_CFEComponent_GetDrawY(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    float largura = uvria_CFEComponent_GetDrawW(&uvria_CLoadingScreen_ms_pPanel[2]->peca) + -10.0f;
    float altura = uvria_CFEComponent_GetDrawH(&uvria_CLoadingScreen_ms_pPanel[2]->peca);
    float escala = 1.0f;
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_FESU_SetFontScale(escala, -1.0f);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura + -16.0f, uvria_FTSstring(uvria_CLoadingScreen_ms_iHintAndTip));
    while (tamanho.y > altura + -16.0f) {
        escala += -0.05f;
        uvria_FESU_SetFontScale(escala, -1.0f);
        tamanho = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura + -16.0f, uvria_FTSstring(uvria_CLoadingScreen_ms_iHintAndTip));
    }
    float x = uvria_CContext_s_fViewportWidth * 0.5f;
    y = y + altura * 0.5f - tamanho.y * 0.5f + 8.0f;
    uvria_XGSFont_PrintWrapfUnicode(x, y, 2, largura + -8.0f, altura + -8.0f, uvria_FTSstring(uvria_CLoadingScreen_ms_iHintAndTip));
}

UVRIA_JOGO(_ZN14CLoadingScreen12RenderPanelsEv) extern void uvria_CLoadingScreen_RenderPanels(void);
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pTitleE) extern uvria_CFETitle *uvria_CLoadingScreen_ms_pTitle;
UVRIA_JOGO(_Z22FEBU_BlurredBackgroundffffffjj) extern void uvria_FEBU_BlurredBackground(float x,float y,float w,float h,float alpha,float extra,uint32_t c1,uint32_t c2);
UVRIA_JOGO(_ZN14CLoadingScreen21RenderInitialFlowTextEv) extern void uvria_CLoadingScreen_RenderInitialFlowText(void);
UVRIA_JOGO(_ZN14CLoadingScreen10RenderInfoEv) extern void uvria_CLoadingScreen_RenderInfo(void);
static void desenha_carga(void)
{
    uvria_CLoadingScreen_RenderPanels();
    uvria_CFEComponent *titulo = (uvria_CFEComponent *)uvria_CLoadingScreen_ms_pTitle;
    titulo->vt->Render(titulo);
    float y = uvria_CContext_s_fViewportHeight + -22.0f, largura = uvria_CContext_s_fViewportWidth;
    uvria_FEBU_BlurredBackground(0.0f, y, largura, 22.0f, 1.0f, 0.1f, 0xffffffff, 0xffffffff);
    if (uvria_CLoadingScreen_ms_bNumberTeams < 1) {
        uvria_CLoadingScreen_RenderInitialFlowText();
        return;
    }
    if (uvria_CLoadingScreen_ms_bNumberTeams == 1) uvria_CFEComponent_GetDrawY(uvria_CLoadingScreen_ms_pPlayerTable[0]->tabela);
    desenha_uniformes();
    uvria_CLoadingScreen_RenderInfo();
    if (uvria_CLoadingScreen_ms_fLoadPercent > 0.0f) {
        bool dica = uvria_CLoadingScreen_ms_bNumberTeams != 1;
        desenha_barra(largura + -16.0f, y + 7.0f);
        if (dica) desenha_dica();
    }
}

UVRIA_JOGO(_ZN14CLoadingScreen13ms_pKitRenderE) extern uvria_CXGSTexture *uvria_CLoadingScreen_ms_pKitRender[2];
/* As camisas viram um quadrado apoiado embaixo da área de cada uma. */
static void desenha_camisa(int32_t lado)
{
    uvria_CXGSTexture *textura = uvria_CLoadingScreen_ms_pKitRender[lado];
    if (!textura) return;
    const uvria_TRect *area = &uvria_s_tRectKit[lado];
    float tamanho = area->largura;
    if (area->largura > area->altura + -20.0f) tamanho = area->altura + -20.0f;
    uvria_FTS2D_DrawTexScale(textura, area->x + (area->largura - tamanho) * 0.5f, area->y + (area->altura - tamanho), tamanho, tamanho);
}

UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN14CLoadingScreen19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CLoadingScreen_ms_pHelpTextManager;
UVRIA_JOGO(_ZN14CLoadingScreen10ms_bInitedE) extern bool uvria_CLoadingScreen_ms_bInited;
UVRIA_JOGO(_Z13XGSBeginSceneP16CXGSRenderTarget) extern bool uvria_XGSBeginScene(void *alvo);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,unsigned,bool,bool,int);
UVRIA_JOGO(_ZN8CContext12Begin2DSceneEv) extern void uvria_CContext_Begin2DScene(void);
UVRIA_JOGO(_ZN14CLoadingScreen11ms_bStartedE) extern bool uvria_CLoadingScreen_ms_bStarted;
UVRIA_JOGO(_Z14GFXFADE_Updateb) extern void uvria_GFXFADE_Update(bool permitir_troca);
UVRIA_JOGO(_Z14GFXFADE_Renderv) extern void uvria_GFXFADE_Render(void);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z11XGSEndScenev) extern void uvria_XGSEndScene(void);
UVRIA_JOGO(_Z15XGSPresentSceneb) extern void uvria_XGSPresentScene(bool finalizar);
/* _ZN14CLoadingScreen6RenderEb @001a1d1c

 *        uvria_CLoadingScreen_ms_pPanel=! uvria_CLoadingScreen_ms_fLoadPercent=-10.0..100.0 ret(uvria_FTSstring)=texto:Dica|Passe ret(uvria_CFEComponent_GetDrawH)=60.0..100.0
 *        ret(uvria_XGSFont_GetUnicodeTextDimensionsWrapf.y)=20.0..90.0 uvria_XNET_bAreLinked=0,1 uvria_CXNetworkGame_ms_eErrorType=0,1 */
void uvria_CLoadingScreen_Render(bool cena)
{
    if (!uvria_CLoadingScreen_ms_bInited) return;
    if (!cena) {
        uvria_CLoadingScreen_RenderPanels();
        uvria_CFEComponent *titulo = (uvria_CFEComponent *)uvria_CLoadingScreen_ms_pTitle;
        if (titulo) titulo->vt->Render(titulo);
        if (uvria_CLoadingScreen_ms_bNumberTeams == 1) uvria_CFEComponent_GetDrawY(uvria_CLoadingScreen_ms_pPlayerTable[0]->tabela);
        desenha_uniformes();
        uvria_CLoadingScreen_RenderInfo();
        return;
    }
    uvria_XGSMutex_Lock(&uvria_CContext_s_tRenderMutex);
    uvria_XGSBeginScene(NULL);
    uvria_CContext_SetViewport();
    uvria_XGSClear(true, 0xff000000, true, true, 0);
    uvria_CContext_Begin2DScene();
    desenha_carga();
    if (!uvria_CLoadingScreen_ms_bStarted) uvria_CFEHelpTextManager_Render(uvria_CLoadingScreen_ms_pHelpTextManager);
    uvria_GFXFADE_Update(false);
    uvria_GFXFADE_Render();
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_ms_eErrorType != 0) uvria_CXNetworkGame_RenderError();
    desenha_camisa(0);
    desenha_camisa(1);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
    uvria_XGSEndScene();
    uvria_XGSPresentScene(true);
    uvria_XGSMutex_Unlock(&uvria_CContext_s_tRenderMutex);
}
