/* Escolha de um time só: carreira nova, copa, amistoso, proposta de emprego e busca de transferências. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETeamSelectGrid.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_CMyProfile_15.h"

enum { MODO_CARREIRA = 3, MODO_COPA = 4, MODO_TORNEIO = 5, MODO_UM_TIME = 7, MODO_CARREIRA_2 = 12, IDIOMA_SEM_ORDEM = 5 };
enum { GRADE_EMPREGO = 0x40, GRADE_CARREIRA = 0x80 };           /* para que a grade foi aberta */
enum { TEMPORADA_NOVA = 0x1003, NA_COPA_A = 4, NA_COPA_B = 8 };
typedef struct { uvria_CFEPanelScreen tela; bool primeira_vez; } uvria_CFESSingleTeamSelect_15;
UVRIA_LAYOUT32(uvria_CFESSingleTeamSelect_15, primeira_vez, 0xec);
typedef struct {
    int32_t semente, time, temporada, torneio;
    int32_t posicao;                    /* -1 = ainda não há */
    uvria_CDateInfo data;
    uint8_t desconhecido_24[0x400 - 0x24];
} uvria_Proposta_de_emprego_15;
UVRIA_LAYOUT_FIXO(uvria_Proposta_de_emprego_15, data, 0x14);
UVRIA_TAMANHO_FIXO(uvria_Proposta_de_emprego_15, 0x400);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_do_time_15;
typedef struct { uint8_t desconhecido_0[0x18]; int32_t copas[2]; uint8_t desconhecido_20[0x2e4 - 0x20]; } uvria_Temporada_do_time_15;
UVRIA_TAMANHO_FIXO(uvria_Temporada_do_time_15, 0x2e4);
typedef struct { int32_t desconhecido_0, total; uint8_t desconhecido_8[8]; uint16_t times[144]; } uvria_Torneio_do_time_15;
UVRIA_TAMANHO_FIXO(uvria_Torneio_do_time_15, 0x130);
typedef struct { uint8_t desconhecido_0[0x20]; int32_t time; uint8_t desconhecido_24[0x4c - 0x24]; } uvria_Busca_do_time_15;
typedef struct { int32_t segundo, minuto, hora, dia, mes, ano; } uvria_Data_do_time_15;      /* struct tm */

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_do_time_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_Temporada_do_time_15 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_Torneio_do_time_15 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_Busca_do_time_15 uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect15m_pTeamSelectorE) extern uvria_CFETeamSelectGrid *uvria_CFESSingleTeamSelect_m_pTeamSelector;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect15m_tJobOfferInfoE) extern uvria_Proposta_de_emprego_15 uvria_CFESSingleTeamSelect_m_tJobOfferInfo;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(_ZN17CFETeamSelectGridC1Ev) extern uvria_CFETeamSelectGrid *uvria_CFETeamSelectGrid_cria(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid4InitEibb) extern void uvria_CFETeamSelectGrid_Init(uvria_CFETeamSelectGrid *este, int32_t time, bool a, bool b);
UVRIA_JOGO(_ZN7CSeason9ChangeJobEi9ESeasonIDi9CDateInfoi) extern void uvria_CSeason_ChangeJob(int32_t semente, int32_t temporada, int32_t time, uvria_CDateInfo data, int32_t temporadas);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason21JobOfferFindExtraInfoER13TJobOfferInfo) extern void uvria_CSeason_JobOfferFindExtraInfo(uvria_Proposta_de_emprego_15 *proposta);
UVRIA_JOGO(_ZN17CFEJobOfferDialog11SetJobOfferE13TJobOfferInfo) extern void uvria_CFEJobOfferDialog_SetJobOffer(const uvria_Proposta_de_emprego_15 *proposta);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *titulo, ...);
UVRIA_JOGO(localtime) extern uvria_Data_do_time_15 *uvria_localtime(const intptr_t *quando);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_Z23MCU_GetFavTeamAndLeagueRiS_) extern void uvria_MCU_GetFavTeamAndLeague(int32_t *time, int32_t *liga);
UVRIA_JOGO(_ZN17CFEJobOfferDialog4InitEP11CMessageBox) extern void uvria_CFEJobOfferDialog_Init(void *caixa);
UVRIA_JOGO(_ZN17CFEJobOfferDialog8ShutdownEv) extern void uvria_CFEJobOfferDialog_Shutdown(void);
UVRIA_JOGO(_ZN17CFEJobOfferDialog6RenderEPv) extern void uvria_CFEJobOfferDialog_Render(void *caixa);
UVRIA_JOGO(_ZN17CFEJobOfferDialog7ProcessEv) extern int32_t uvria_CFEJobOfferDialog_Process(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento, bool final, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(void *este, int32_t time);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(void *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CCompAgents20GetAgentPriceCreditsEP10TAgentInfo) extern int32_t uvria_CCompAgents_GetAgentPriceCredits(void *info);
UVRIA_JOGO(_ZN7CSeason11GetCurAgentEv) extern void * uvria_CSeason_GetCurAgent(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason8UseAgentEv) extern void uvria_CSeason_UseAgent(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a, const char *nome);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantia);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CSeason14GetManagerNameEv) extern uvria_letra * uvria_CSeason_GetManagerName(void);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int etapa);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(void *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int jogador, int lado);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(void *este, void *item);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(void *este, void *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_ZN17CFETeamSelectGrid8SetFlagsEi) extern void uvria_CFETeamSelectGrid_SetFlags(void *este, int32_t opcoes);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(void *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason7GetSeedEv) extern int32_t uvria_CSeason_GetSeed(void);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect13SetupScrollerEv) extern void uvria_CFESSingleTeamSelect_SetupScroller(void *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(void *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid24GetSeasonIDFromSelectionEv) extern int32_t uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(void *este);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN7CSeason9NewSeasonEib9ESeasonIDiiibb) extern void uvria_CSeason_NewSeason(int32_t semente, bool gerente, int32_t temporada, int32_t indice, int32_t time, int32_t tipo, bool a, bool b);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao, uvria_letra *sufixo);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN7CSeason21GetSeasonIDFromTeamIDEibb) extern int32_t uvria_CSeason_GetSeasonIDFromTeamID(int32_t time, bool original, bool gerada);
UVRIA_JOGO(_ZN17CFETeamSelectGrid10GetTournIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTournID(void *este);
UVRIA_JOGO(_ZN19CFESTransfersSearch6SearchEv) extern void uvria_CFESTransfersSearch_Search(void);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect21SetupSingleTournamentEv) extern void uvria_CFESSingleTeamSelect_SetupSingleTournament(void);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);

static void registra_time(int32_t evento, int32_t time)
{
    uvria_letra texto[256];
    uvria_xsprintf_c(texto, "%i", time);
    uvria_FootballAnalytics_LogEvent_valor(evento, 0, texto, uvria_aEvents[evento]);
}

static void guarda_favorito(int32_t time)
{
    uvria_CMyProfile_SetFavTeamID(&uvria_MP_cMyProfile, time);
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

/* _ZN20CFESSingleTeamSelect22AcceptJobOfferCallbackEiPv @002733ec : a pessoa aceitou o emprego
*/
bool uvria_CFESSingleTeamSelect_AcceptJobOfferCallback(int32_t escolha, void *dados)
{
    (void)dados;
    if (escolha != 0) return false;
    const uvria_Proposta_de_emprego_15 *proposta = &uvria_CFESSingleTeamSelect_m_tJobOfferInfo;
    uvria_letra texto[256];
    uvria_CSeason_GetUserTeamID();
    guarda_favorito(proposta->time);
    registra_time(0x52, proposta->time);
    const int32_t preco = uvria_CCompAgents_GetAgentPriceCredits(uvria_CSeason_GetCurAgent());
    uvria_CSeason_GetCurrentDate();
    uvria_CSeason_ChangeJob(proposta->semente, proposta->temporada, proposta->time, proposta->data, uvria_CSeason_GetSeasonCount());
    uvria_CSeason_UseAgent();
    uvria_CSeason_Save(0, 0);
    uvria_CCredits_SubtractCredits(preco);
    const uvria_letra *formato = uvria_FTSstring(0x90d);
    uvria_xsnprintf(texto, 256, formato, uvria_CSeason_GetManagerName());
    uvria_CSeason_NewEmail(0, 15, 0, uvria_FTSstring(0x90e), texto);
    uvria_FE_SetFlowStep(1);
    uvria_FE_FlowForward();
    return false;
}

static bool modo_de_carreira(int32_t modo) { return (modo >= MODO_CARREIRA && modo <= MODO_TORNEIO) || modo == MODO_CARREIRA_2; }

/* _ZN20CFESSingleTeamSelect4InitEPvS0_ @002736b0
*/
void uvria_CFESSingleTeamSelect_Init(uvria_CFESSingleTeamSelect_15 *este, void *a, void *b)
{
    (void)a;
    (void)b;
    uvria_CFETeamSelectGrid **grade = &uvria_CFESSingleTeamSelect_m_pTeamSelector;
    int32_t time, liga;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    este->primeira_vez = !uvria_MP_cMyProfile.teclado.viu_treino[0];
    if (uvria_CContext_ms_pThis->direcao == 1) {
        uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela, 6, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela, 8, 1, 1.0f);
    }
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, uvria_FE_eMode == MODO_COPA ? 0xa5b : uvria_FE_eMode == MODO_TORNEIO ? 0x16f : 0x1e8, -1);
    uvria_MCU_GetFavTeamAndLeague(&time, &liga);
    uvria_CGameSetup_SetPlayerSide(0, 0);
    if (*grade) {
        uvria_CFEPanel_NullComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0), &(*grade)->peca);
        (*grade)->peca.vt->destroi_e_apaga(&(*grade)->peca);
        *grade = 0;
    }
    *grade = uvria_CFETeamSelectGrid_cria(uvria_novo(sizeof **grade, 0, 0));
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0), &(*grade)->peca, 0.0f, 0.0f, 0, 0, 0);
    uvria_CFETeamSelectGrid_SetFlags(*grade, uvria_CFESSingleTeamSelect_ms_eTSFlags);
    uvria_CFETeamSelectGrid_Init(*grade, time, 1, 0);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x1e8));
    uvria_CFESSingleTeamSelect_m_tJobOfferInfo.semente = -1;
    if (modo_de_carreira(uvria_FE_eMode) && uvria_CSeason_GetIsManagerMode() == 1) uvria_CFESSingleTeamSelect_m_tJobOfferInfo.semente = uvria_CSeason_GetSeed();
    uvria_CFESSingleTeamSelect_SetupScroller(este);
}

static bool esta_no_torneio(int32_t torneio, int32_t total, int32_t time)
{
    for (int32_t i = 0; i < total; ++i) if (uvria_MC_tTournamentGeneratedInfo[torneio].times[i] == time) return true;
    return false;
}

static void comeca_carreira(void)
{
    const int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    const int32_t temporada = uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    guarda_favorito(time);
    const int32_t *copas = uvria_MC_tSeasonInfo[temporada].copas;
    int32_t opcoes = TEMPORADA_NOVA;
    if (copas[0] != -1) {
        /* a original usa o total de times da primeira copa também na segunda, e não vê que duas temporadas (14 e 15) só têm a primeira:
         * lá ela lê antes do começo da lista. Aqui a segunda só conta se existe */
        const int32_t total = uvria_MC_tTournamentGeneratedInfo[copas[0]].total;
        if (esta_no_torneio(copas[0], total, time)) opcoes |= NA_COPA_A;
        if (copas[1] != -1 && esta_no_torneio(copas[1], total, time)) opcoes |= NA_COPA_B;
    }
    registra_time(0x4b, time);
    const intptr_t agora = uvria_CXGSServerTime_GetDateTime(1, 0);
    const uvria_Data_do_time_15 *data = uvria_localtime(&agora);
    uvria_CSeason_NewSeason(data->mes + data->dia + data->ano, 1, temporada, 0, time, opcoes, 1, 1);
    uvria_FE_FlowForward();
}

static void texto_da_posicao(const uvria_Proposta_de_emprego_15 *proposta, uvria_letra *texto)
{
    uvria_letra posicao[256];
    uvria_FESU_GetTeamPositionText((uint16_t)(proposta->posicao + 1), posicao);
    const int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    const uvria_letra *formato = uvria_FTSstring(0x967);
    const uvria_letra *time = uvria_CDataBase_GetTeamName(proposta->time, 2, 1, -1);
    const uvria_letra *torneio = uvria_FESU_GetTournamentName_id(proposta->torneio, 0);
    if (idioma == IDIOMA_SEM_ORDEM) uvria_xsnprintf(texto, 512, formato, time, torneio, posicao);
    else uvria_xsnprintf(texto, 512, formato, time, posicao, torneio);
}

static void mostra_proposta(void)
{
    uvria_Proposta_de_emprego_15 *proposta = &uvria_CFESSingleTeamSelect_m_tJobOfferInfo;
    uvria_letra texto[512];
    const int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    if (time == uvria_CSeason_GetUserTeamID()) {
        const uvria_letra *titulo = uvria_FTSstring(0x8a7);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, titulo, uvria_FTSstring(0x968), 0, 0, 0, 128, 0);
        return;
    }
    proposta->time = time;
    proposta->temporada = uvria_CSeason_GetSeasonIDFromTeamID(time, 0, 0);
    proposta->torneio = uvria_CFETeamSelectGrid_GetTournID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    uvria_MC_bSearchJobs = true;
    uvria_CSeason_JobOfferFindExtraInfo(proposta);
    uvria_MC_bSearchJobs = false;
    /* o texto é montado e nunca aparece: a caixa mostra a própria proposta */
    if (proposta->torneio != -1) {
        if (proposta->posicao != -1) texto_da_posicao(proposta, texto);
        else uvria_xsnprintf(texto, 512, u"%s", uvria_FTSstring(0x9ba));
    }
    const uvria_Proposta_de_emprego_15 copia = *proposta;
    uvria_CFEJobOfferDialog_SetJobOffer(&copia);
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESSingleTeamSelect_AcceptJobOfferCallback, 0, uvria_CFEJobOfferDialog_Init, uvria_CFEJobOfferDialog_Shutdown,
        uvria_CFEJobOfferDialog_Render, uvria_CFEJobOfferDialog_Process, uvria_FTSstring(0x37), 0, 1);
}

/* _ZN20CFESSingleTeamSelect13AcceptProcessEv @00273e44
*/
void uvria_CFESSingleTeamSelect_AcceptProcess(void)
{
    switch (uvria_FE_eMode) {
    case MODO_CARREIRA:
    case MODO_CARREIRA_2:
        if (uvria_CFESSingleTeamSelect_ms_eTSFlags == GRADE_CARREIRA) comeca_carreira();
        else if (uvria_CFESSingleTeamSelect_ms_eTSFlags == GRADE_EMPREGO) mostra_proposta();
        else {
            uvria_CTransfers_ms_tSearchCriteria.time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
            uvria_CFESTransfersSearch_Search();
        }
        break;
    case MODO_COPA:
    case MODO_TORNEIO:
        uvria_CFESSingleTeamSelect_SetupSingleTournament();
        uvria_FE_FlowForward();
        break;
    case MODO_UM_TIME: {
        const int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
        uvria_CGameSetup_SetTeams(time, time);
        guarda_favorito(time);
        uvria_FE_FlowForward();
        uvria_CXGSBannerAds_RemoveBanner();
        break;
    }
    }
}
