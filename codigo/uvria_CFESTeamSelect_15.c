/* Escolha dos times do amistoso: a abertura da tela e o acompanhamento, sozinho ou com outro aparelho. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETeamSelectGrid.h"
#include "uvria_CTeam.h"
#include "uvria_CMyProfile_15.h"

enum { CASA, FORA, TIME_PADRAO = 0xd4, ACAO_AVANCAR = 0, ACAO_VOLTAR = 1, ACAO_AJUDA = 6, INTERVALO_DA_REDE = 16 };
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t rival;                      /* 0xec: o que a tela propôs; -1 = a pessoa já trocou */
    int32_t favorito;
    int32_t jogadores;
} uvria_CFESTeamSelect_15;
UVRIA_LAYOUT32(uvria_CFESTeamSelect_15, rival, 0xec);
typedef struct { bool voltar[2], avancar[2]; uint8_t desconhecido_4[4]; } uvria_Pronto_da_escolha_15;      /* CXSyncPacket: por jogador */
typedef struct {
    uvria_Pronto_da_escolha_15 pronto;
    int32_t times[2];
    uint16_t soma[2], ataque[2], meio[2], defesa[2];
} uvria_Escolha_de_times_15;
UVRIA_TAMANHO32(uvria_Escolha_de_times_15, 0x20);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_da_escolha_15;

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_da_escolha_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(g_cTeamSelectLink) extern uvria_Escolha_de_times_15 uvria_g_cTeamSelectLink[2];
UVRIA_JOGO(_ZN14CFESTeamSelect15m_pTeamSelectorE) extern uvria_CFETeamSelectGrid *uvria_CFESTeamSelect_grades[2];
UVRIA_JOGO(_ZN14CFESTeamSelect14m_bAllSameSideE) extern bool uvria_CFESTeamSelect_mesmo_lado;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_bAllHome) extern bool uvria_XNET_bAllHome;
UVRIA_JOGO(XNET_bAllAway) extern bool uvria_XNET_bAllAway;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket7s_uTickE) extern uint32_t uvria_CXSyncPacket_tick;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14s_bDataSharingE) extern bool uvria_CXNetworkDataShareManager_compartilhando;
UVRIA_JOGO(_ZN17CFETeamSelectGridC1Ev) extern uvria_CFETeamSelectGrid *uvria_CFETeamSelectGrid_cria(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid4InitEibb) extern void uvria_CFETeamSelectGrid_Init(uvria_CFETeamSelectGrid *este, int32_t time, bool a, bool b);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_Pronto_da_escolha_15 *este);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket15SetReadyForwardEib) extern void uvria_CXSyncPacket_SetReadyForward(uvria_Pronto_da_escolha_15 *este, int32_t jogador, bool pronto);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket12SetReadyBackEib) extern void uvria_CXSyncPacket_SetReadyBack(uvria_Pronto_da_escolha_15 *este, int32_t jogador, bool pronto);
UVRIA_JOGO(_ZN14CFESTeamSelect13SetupScrollerEi) extern void uvria_CFESTeamSelect_SetupScroller(uvria_CFESTeamSelect_15 *este, int32_t lado);
UVRIA_JOGO(_ZN14CFESTeamSelect11LinkProcessEv) extern void uvria_CFESTeamSelect_LinkProcess(uvria_CFESTeamSelect_15 *este);
UVRIA_JOGO(_Z20TS_PlayTutorialQueryiPv) extern bool uvria_TS_PlayTutorialQuery(int32_t escolha, void *equipe);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(void *este, const uvria_letra *texto);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(void *este, void *item);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(void *este, void *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_ZN9CDataBase14GetTeamRivalIDEi) extern int uvria_CDataBase_GetTeamRivalID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN9CDataBase16GetLeagueTeamIDsE7ELeague) extern int32_t *uvria_CDataBase_GetLeagueTeamIDs(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi) extern bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t time);
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int uvria_CGameSetup_GetPlayerSide(int jogador);
UVRIA_JOGO(_ZN13CXNetworkGame17GameGetNumPlayersEv) extern int32_t uvria_CXNetworkGame_GameGetNumPlayers(void);
UVRIA_JOGO(_ZN13CXNetworkGame16GameGetFavTeamIDEi) extern int32_t uvria_CXNetworkGame_GameGetFavTeamID(int32_t p0);
UVRIA_JOGO(_ZN13CXNetworkGame21GameSetWaitingMessageEb) extern void uvria_CXNetworkGame_GameSetWaitingMessage(bool ativo);
UVRIA_JOGO(_ZN10CMyProfile12GetFavTeamIDEv) extern int32_t uvria_CMyProfile_GetFavTeamID(void *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(void *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager21DataShareCheckTimeoutEi) extern void uvria_CXNetworkDataShareManager_DataShareCheckTimeout(int32_t limite);
UVRIA_JOGO(_Z7XGSHashPKc) extern int uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZN17CXNetworkGameFlow23GameFlowGetHashIteratorEv) extern uint32_t uvria_CXNetworkGameFlow_GameFlowGetHashIterator(void);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager13DataShareInitEPvS0_jjbPFvvE) extern void uvria_CXNetworkDataShareManager_DataShareInit(void *local,void *outro,uint32_t bytes,uint32_t id,bool espera,void (*fim)(void));
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowDataShareSentUpdateEv) extern void uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN14CFESTeamSelect13AcceptProcessEiPv) extern bool uvria_CFESTeamSelect_AcceptProcess(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(void *este);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(void *este, int32_t id, bool ativo);
UVRIA_JOGO(_ZN17CXNetworkGameFlow21GameFlowSyncCheckBackEPKvi) extern int32_t uvria_CXNetworkGameFlow_GameFlowSyncCheckBack(const void *p0, int32_t p1);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(void *este, int32_t time);
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowSyncCheckAllForwardEPKvi) extern int32_t uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(const void *p0, int32_t p1);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);

static void limpa_escolhas(void)
{
    for (int32_t i = 0; i < 2; ++i) {
        uvria_Escolha_de_times_15 *escolha = &uvria_g_cTeamSelectLink[i];
        uvria_CXSyncPacket_Clear(&escolha->pronto);
        escolha->times[CASA] = escolha->times[FORA] = 0;
        escolha->soma[CASA] = escolha->soma[FORA] = 0;
    }
}

static void titulo_do_painel(uvria_CFESTeamSelect_15 *este, int32_t coluna, int32_t texto)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, coluna, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(texto));
}

static void recria_grades(uvria_CFESTeamSelect_15 *este)
{
    for (int32_t lado = CASA; lado <= FORA; ++lado) if (uvria_CFESTeamSelect_grades[lado]) {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, lado * 2, 0);
        uvria_CFEPanel_NullComponent(painel, &uvria_CFESTeamSelect_grades[lado]->peca);
        uvria_CFEComponent *grade = &uvria_CFESTeamSelect_grades[lado]->peca;
        grade->vt->destroi_e_apaga(grade);
    }
    for (int32_t lado = CASA; lado <= FORA; ++lado) uvria_CFESTeamSelect_grades[lado] = uvria_CFETeamSelectGrid_cria(uvria_novo(sizeof(uvria_CFETeamSelectGrid), 0, 0));
    for (int32_t lado = CASA; lado <= FORA; ++lado) {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, lado * 2, 0);
        uvria_CFEPanel_AddComponent(painel, &uvria_CFESTeamSelect_grades[lado]->peca, 0.0f, 0.0f, 0, 0, 0);
    }
}

/* o adversário que combina com o time: o rival ou o primeiro da liga */
static int32_t adversario(int32_t time)
{
    const int32_t rival = uvria_CDataBase_GetTeamRivalID(time);
    if (uvria_CDataBase_IsTeamIDValid(rival)) return rival;
    return uvria_CDataBase_GetLeagueTeamIDs(uvria_CDataBase_GetTeamByID(time)->liga)[0];
}

/* fora do amistoso não vale: fica o primeiro da liga, ou o segundo se o primeiro é o próprio time */
static int32_t adversario_permitido(int32_t rival, int32_t time, int32_t liga)
{
    if (!uvria_CDataBase_IsTeamExcludedFromExhibitionMode(rival) && (liga == 0 || rival != 0)) return rival;
    const int32_t primeiro = uvria_CDataBase_GetLeagueTeamIDs(liga)[0];
    return primeiro != time ? primeiro : uvria_CDataBase_GetLeagueTeamIDs(liga)[1];
}

static void notas_do_time(uvria_Escolha_de_times_15 *escolha, int32_t lado)
{
    const uvria_CTeam *time = uvria_CDataBase_GetTeamByID(escolha->times[lado]);
    escolha->soma[lado] = (uint16_t)(time->meio + time->defesa + time->ataque);
    escolha->ataque[lado] = (uint16_t)time->ataque;
    escolha->meio[lado] = (uint16_t)time->meio;
    escolha->defesa[lado] = (uint16_t)time->defesa;
}

/* com outro aparelho, cada lado começa com o favorito de quem joga nele */
static void escolhe_em_rede(uvria_CFESTeamSelect_15 *este, int32_t times[2])
{
    int32_t casa = 0, fora = 0;
    uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
    este->jogadores = uvria_CXNetworkGame_GameGetNumPlayers();
    for (int32_t i = 0; i < este->jogadores; ++i) {
        if (uvria_CGameSetup_GetPlayerSide(i) == CASA) casa = uvria_CXNetworkGame_GameGetFavTeamID(i);
        if (uvria_CGameSetup_GetPlayerSide(i) == FORA) fora = uvria_CXNetworkGame_GameGetFavTeamID(i);
    }
    if (este->jogadores > 0) {
        if (casa == -1) {
            if (fora == -1) fora = 0;
            casa = adversario(fora);
        } else if (fora == -1) fora = adversario(casa);
    }
    for (int32_t i = 0; i < este->jogadores; ++i) {
        uvria_g_cTeamSelectLink[i].times[CASA] = casa;
        uvria_g_cTeamSelectLink[i].times[FORA] = fora;
        notas_do_time(&uvria_g_cTeamSelectLink[i], CASA);
        notas_do_time(&uvria_g_cTeamSelectLink[i], FORA);
    }
    times[CASA] = casa;
    times[FORA] = fora;
    recria_grades(este);
    const int32_t eu = uvria_XNET_iLinkNumber;
    if (uvria_XNET_bAllAway || uvria_XNET_bAllHome) {
        if (eu == 0) return;
        /* os dois do mesmo lado: só o primeiro escolhe */
        uvria_CXNetworkGame_GameSetWaitingMessage(1);
        uvria_CXSyncPacket_SetReadyForward(&uvria_g_cTeamSelectLink[eu].pronto, eu, 1);
    } else uvria_CGameSetup_GetPlayerSide(eu);
}

static void escolhe_sozinho(uvria_CFESTeamSelect_15 *este, int32_t times[2])
{
    este->jogadores = 1;
    int32_t time = uvria_CMyProfile_GetFavTeamID(&uvria_MP_cMyProfile);
    if (time < 0) time = TIME_PADRAO;
    int32_t rival = uvria_CDataBase_GetTeamRivalID(time);
    const uvria_CTeam *dados = uvria_CDataBase_GetTeamByID(time);
    if (!uvria_CDataBase_IsTeamIDValid(rival)) rival = uvria_CDataBase_GetLeagueTeamIDs(uvria_CDataBase_GetTeamByID(time)->liga)[0];
    uvria_CDataBase_GetTeamByID(rival);
    rival = adversario_permitido(rival, time, dados->liga);
    este->rival = rival;
    este->favorito = time;
    times[CASA] = time;
    times[FORA] = rival;
    recria_grades(este);
}

/* _ZN14CFESTeamSelect4InitEPvS0_ @00274a48
*/
void uvria_CFESTeamSelect_Init(uvria_CFESTeamSelect_15 *este, void *a, void *b)
{
    (void)a;
    (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) {
        uvria_CXSyncPacket_SetReadyForward(&uvria_g_cTeamSelectLink[uvria_XNET_iLinkNumber].pronto, uvria_XNET_iLinkNumber, 0);
        uvria_CXNetworkGame_GameSetWaitingMessage(1);
        return;
    }
    int32_t times[2];
    limpa_escolhas();
    uvria_CFEPanelScreen_AddPanel(&este->tela, 3, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 12, 1, 1.0f);
    titulo_do_painel(este, 0, 0x973);
    titulo_do_painel(este, 2, 0x974);
    if (uvria_XNET_bAreLinked) escolhe_em_rede(este, times);
    else escolhe_sozinho(este, times);
    uvria_CFETeamSelectGrid_Init(uvria_CFESTeamSelect_grades[CASA], times[CASA], 1, 0);
    uvria_CFETeamSelectGrid_Init(uvria_CFESTeamSelect_grades[FORA], times[FORA], 0, 0);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x21f, -1);
    uvria_CFESTeamSelect_mesmo_lado = uvria_XNET_bAllHome || uvria_XNET_bAllAway;
    este->tela.tela.vt->InitCompControl(&este->tela.tela);
    uvria_CFESTeamSelect_SetupScroller(este, CASA);
    uvria_CFESTeamSelect_SetupScroller(este, FORA);
}

static int32_t time_escolhido(int32_t lado) { return uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESTeamSelect_grades[lado]); }

/* manda a minha escolha ao outro aparelho de tempos em tempos */
static void troca_escolhas(uvria_CFESTeamSelect_15 *este)
{
    if (uvria_CXSyncPacket_tick++ % INTERVALO_DA_REDE) return;
    uvria_CFESTeamSelect_LinkProcess(este);
    if (uvria_CXNetworkDataShareManager_compartilhando) {
        uvria_CXNetworkDataShareManager_DataShareCheckTimeout(5);
        return;
    }
    const int32_t eu = uvria_XNET_iLinkNumber;
    const uint32_t nome = uvria_XGSHash("CTeamSelectLink");
    const uint32_t id = uvria_CXNetworkGameFlow_GameFlowGetHashIterator() + nome;
    uvria_CXNetworkDataShareManager_DataShareInit(&uvria_g_cTeamSelectLink[eu], &uvria_g_cTeamSelectLink[1 - eu], sizeof uvria_g_cTeamSelectLink[0], id, 0, 0);
    uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate();
}

/* enquanto a pessoa não mexe no adversário, ele acompanha o time escolhido */
static void acompanha_rival(uvria_CFESTeamSelect_15 *este)
{
    if (este->rival == -1) return;
    if (time_escolhido(FORA) != este->rival && time_escolhido(FORA) != -1) {
        este->rival = -1;
        return;
    }
    if (time_escolhido(CASA) == este->favorito || time_escolhido(CASA) == -1) return;
    const int32_t time = time_escolhido(CASA);
    int32_t rival = uvria_CDataBase_GetTeamRivalID(time);
    const int32_t liga = uvria_CDataBase_GetTeamByID(time)->liga;
    if (uvria_CDataBase_IsTeamIDValid(rival) == 1) uvria_CDataBase_GetTeamByID(rival);
    else rival = uvria_CDataBase_GetLeagueTeamIDs(liga)[0];
    este->rival = adversario_permitido(rival, time, liga);
    este->favorito = time;
}

static void trata_acao(uvria_CFESTeamSelect_15 *este)
{
    const int32_t eu = uvria_XNET_iLinkNumber;
    const uvria_Pronto_da_escolha_15 *pronto = &uvria_g_cTeamSelectLink[eu].pronto;
    if (pronto->voltar[eu] || pronto->avancar[eu]) return;
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case ACAO_AJUDA: {
        const uvria_letra *titulo = uvria_FTSstring(0x21f);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, titulo, uvria_FTSstring(0x30d), 0, 0, 0, 128, 0);
        break;
    }
    case ACAO_VOLTAR:
        uvria_CXSyncPacket_SetReadyBack(&uvria_g_cTeamSelectLink[uvria_XNET_iLinkNumber].pronto, uvria_XNET_iLinkNumber, 1);
        break;
    case ACAO_AVANCAR:
        if (uvria_MP_cMyProfile.teclado.viu_escolha_de_times) uvria_CFESTeamSelect_AcceptProcess(0, 0);
        else {
            /* na primeira vez, oferece o treino */
            uvria_MP_cMyProfile.teclado.viu_escolha_de_times = true;
            uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
            const intptr_t time = time_escolhido(CASA);
            const uvria_letra *titulo = uvria_FTSstring(0x229);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_TS_PlayTutorialQuery, (void *)time, 1, titulo, uvria_FTSstring(0x6d9), 0, 0, 0, 128, 0);
        }
        break;
    }
}

static int32_t time_ou_sorteio(int32_t lado)
{
    return time_escolhido(lado) == -1 ? uvria_XSYS_Random(uvria_CDataBase_GetTeamCount()) : time_escolhido(lado);
}

/* _ZN14CFESTeamSelect7ProcessEv @0027561c

 * ignora=uvria_CFESTeamSelect_LinkProcess.este,uvria_CFESTeamSelect_AcceptProcess.escolha,uvria_CFESTeamSelect_AcceptProcess.dados */
void uvria_CFESTeamSelect_Process(uvria_CFESTeamSelect_15 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_XNET_bAreLinked) troca_escolhas(este);
    for (int32_t lado = CASA; lado <= FORA; ++lado) {
        uvria_CFEComponent *grade = &uvria_CFESTeamSelect_grades[lado]->peca;
        if (grade->vt->Process(grade)) uvria_CFESTeamSelect_SetupScroller(este, lado);
    }
    const bool completa = time_escolhido(CASA) >= 0 && time_escolhido(FORA) >= 0;
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, completa);
    acompanha_rival(este);
    trata_acao(este);

    if (uvria_CXNetworkGameFlow_GameFlowSyncCheckBack(uvria_g_cTeamSelectLink, sizeof uvria_g_cTeamSelectLink[0]) == 1) {
        if (uvria_FE_eMode == 1 || uvria_FE_eMode == 8) uvria_FE_BackToScreen(1, 0, 1);
        else uvria_FE_FlowBack();
        uvria_CMyProfile_SetFavTeamID(&uvria_MP_cMyProfile, time_escolhido(CASA));
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    } else if (uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(uvria_g_cTeamSelectLink, sizeof uvria_g_cTeamSelectLink[0]) == 1) {
        const int32_t casa = time_ou_sorteio(CASA);
        uvria_CGameSetup_SetTeams(casa, time_ou_sorteio(FORA));
        limpa_escolhas();
        uvria_FE_FlowForward();
    }
}
