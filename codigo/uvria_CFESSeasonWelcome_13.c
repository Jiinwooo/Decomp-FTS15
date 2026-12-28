/* Começo de carreira: escolha do time, proposta de emprego e abertura da temporada. */
#include "uvria_CFESSeasonWelcome.h"
#include "uvria_CFEEmailReader_13.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CFETeamSelectGrid.h"
#include "uvria_CMyProfile.h"

enum { TEXTO = 256, NENHUM = -1 };
enum { UVRIA_COMPETICOES_BASE = 0x1003, UVRIA_COMPETICAO_COPA_1 = 4, UVRIA_COMPETICAO_COPA_2 = 8 };
typedef struct { uint8_t desconhecido_0[0x18]; int32_t copa_1, copa_2; uint8_t desconhecido_20[0x2e4 - 0x20]; } uvria_Temporada_copas_13;
UVRIA_TAMANHO32(uvria_Temporada_copas_13, 0x2e4);
typedef struct { int32_t desconhecido_0, total; uint8_t desconhecido_8[8]; uint16_t times[(0x130 - 0x10) / 2]; } uvria_TorneioGerado_13;
UVRIA_TAMANHO32(uvria_TorneioGerado_13, 0x130);
typedef struct { int32_t segundo, minuto, hora, dia, mes, ano, dia_semana, dia_ano, verao; } uvria_Calendario_13;     /* struct tm */
typedef struct { void (*destroi)(uvria_CFEScreen *), (*destroi_e_apaga)(uvria_CFEScreen *), (*Init)(uvria_CFEScreen *, void *, void *); } uvria_CFEScreen_vt_13;

UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid24GetSeasonIDFromSelectionEv) extern int32_t uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(uvria_CMyProfile *este, int32_t time);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN7CSeason9NewSeasonEib9ESeasonIDiiibb) extern void uvria_CSeason_NewSeason(int32_t semente,bool gerente,int32_t temporada,int32_t indice,int32_t time,int32_t tipo,bool a,bool b);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN17CFESSeasonWelcome14m_bUnlockedVIPE) extern bool uvria_CFESSeasonWelcome_m_bUnlockedVIP;
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern bool uvria_CGfxKits_BeginBuildKit(int32_t time);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(void *perfil,int32_t area);
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *este, int32_t item);
UVRIA_JOGO(_ZN14CFEPanelScreen15DeleteAllPanelsEv) extern void uvria_CFEPanelScreen_DeleteAllPanels(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFEPanel6SetVipEv) extern void uvria_CFEPanel_SetVip(uvria_CFEPanel *este);
UVRIA_JOGO(_ZN17CFESSeasonWelcome16InitTeamSelectorEb) extern void uvria_CFESSeasonWelcome_InitTeamSelector(uvria_CFEPanelScreen *este,bool permitido);
UVRIA_JOGO(_ZN7CSeason14NewSeasonBasicEib9ESeasonIDiiib) extern void uvria_CSeason_NewSeasonBasic(int32_t semente, bool tecnico, int32_t temporada, int32_t ano, int32_t time, int32_t competicoes, bool reserva);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN7CSeason17GetInitialBalanceEv) extern int32_t uvria_CSeason_GetInitialBalance(void);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern uint32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi) extern int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t,int32_t);
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, void *personalizado, uvria_TPlayerInfo *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetBestPlayerER11TPlayerInfo10EPlayerPos) extern void uvria_CTeamLineup_GetBestPlayer_setor(uvria_CTeamLineup *este, uvria_TPlayerInfo *sai, int32_t setor);
UVRIA_JOGO(_ZN7CSeason12FreePointersEv) extern void uvria_CSeason_FreePointers(void);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN17CFETeamSelectGrid10GetTournIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTournID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN17CFEJobOfferDialog8ShutdownEv) extern void uvria_CFEJobOfferDialog_Shutdown(void);
UVRIA_JOGO(_ZN17CFESSeasonWelcome13SetupScrollerEv) extern void uvria_CFESSeasonWelcome_SetupScroller(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid11GetLeagueIDEv) extern int32_t uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_Temporada_copas_13 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_13 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(localtime) extern uvria_Calendario_13 *uvria_localtime(const intptr_t *instante);
UVRIA_JOGO(_ZN17CFESSeasonWelcome15m_tJobOfferInfoE) extern uvria_AnexoEmprego_13 uvria_CFESSeasonWelcome_m_tJobOfferInfo;
UVRIA_JOGO(_ZN17CFESSeasonWelcome15m_pTeamSelectorE) extern uvria_CFETeamSelectGrid *uvria_CFESSeasonWelcome_m_pTeamSelector;
UVRIA_JOGO(_ZN17CFESSeasonWelcome7m_pMenuE) extern uvria_CFEPanelMenu_13 *uvria_CFESSeasonWelcome_m_pMenu;
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_CFEPanelMenu_13 *uvria_CFEPanelMenu_cria(void *este, uvria_CFEPanel **paineis, const int32_t *titulos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN17CFEJobOfferDialog11SetJobOfferE13TJobOfferInfo) extern void uvria_CFEJobOfferDialog_SetJobOffer(const uvria_AnexoEmprego_13 *oferta);
UVRIA_JOGO(_ZN17CFEJobOfferDialog4InitEP11CMessageBox) extern void uvria_CFEJobOfferDialog_Init(void *caixa);
UVRIA_JOGO(_ZN17CFEJobOfferDialog7ProcessEv) extern int32_t uvria_CFEJobOfferDialog_Process(void);
UVRIA_JOGO(_ZN17CFEJobOfferDialog6RenderEPv) extern void uvria_CFEJobOfferDialog_Render(void *dados);

/* Em que competições o time entra: as de sempre e as duas copas do ano, se ele estiver na lista delas. */
static int32_t competicoes(int32_t temporada, int32_t time)
{
    const uvria_Temporada_copas_13 *ano = &uvria_MC_tSeasonInfo[temporada];
    int32_t quais = UVRIA_COMPETICOES_BASE;
    if (ano->copa_1 == NENHUM) return quais;
    int32_t total = uvria_MC_tTournamentGeneratedInfo[ano->copa_1].total;       /* vale para as duas listas */
    for (int32_t i = 0; i < total; ++i)
        if (uvria_MC_tTournamentGeneratedInfo[ano->copa_1].times[i] == time) { quais |= UVRIA_COMPETICAO_COPA_1; break; }
    if (ano->copa_2 == NENHUM) return quais;        /* a original não confere, e em alguns anos lê o que vem antes da lista */
    for (int32_t i = 0; i < total; ++i)
        if (uvria_MC_tTournamentGeneratedInfo[ano->copa_2].times[i] == time) { quais |= UVRIA_COMPETICAO_COPA_2; break; }
    return quais;
}

/* _ZN17CFESSeasonWelcome22AcceptJobOfferCallbackEiPv @0025fc50

 * uvria_MC_tTournamentGeneratedInfo.total=0..8 uvria_MC_tTournamentGeneratedInfo.times=0..6 ret(uvria_localtime)=! */
bool uvria_CFESSeasonWelcome_AcceptJobOfferCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    uvria_letra texto[TEXTO];
    int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSeasonWelcome_m_pTeamSelector);
    int32_t temporada = uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(uvria_CFESSeasonWelcome_m_pTeamSelector);
    uvria_CMyProfile_SetFavTeamID(&uvria_MP_cMyProfile, time);
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    int32_t quais = competicoes(temporada, time);
    uvria_xsnprintf(texto, TEXTO, u"%i", time);
    uvria_FootballAnalytics_LogEvent_valor(75, false, texto, uvria_aEvents[75]);
    intptr_t agora = uvria_CXGSServerTime_GetDateTime(true, false);
    const uvria_Calendario_13 *hoje = uvria_localtime(&agora);
    uvria_CSeason_NewSeason(hoje->mes + hoje->dia + hoje->ano, true, temporada, 0, time, quais, true, true);
    uvria_FE_FlowForward();
    return false;
}

/* _ZN17CFESSeasonWelcome4InitEPvS0_ @0025f1b8
*/
void uvria_CFESSeasonWelcome_Init(uvria_CFESSeasonWelcome *este, void *dados, void *extra)
{
    (void)dados; (void)extra;
    uvria_CFEPanelScreen *tela = &este->tela;
    uvria_CFESSeasonWelcome_m_bUnlockedVIP = false;
    uvria_CGfxKits_BeginBuildKit(0);
    uvria_CFETitle_Setup_texto(tela->tela.titulo, uvria_FTSstring(0x794), -1);
    bool todos = uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, 4) || uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0);
    uvria_CFEPanelScreen_DeleteAllPanels(tela);
    uvria_CFEPanelScreen_AddPanel(tela, 1, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 6, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 8, 1, 1.0f);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 1, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x66f));
    if (uvria_CFESSeasonWelcome_m_pMenu) {
        uvria_CFESSeasonWelcome_m_pMenu->peca.vt->destroi_e_apaga(&uvria_CFESSeasonWelcome_m_pMenu->peca);
        uvria_CFESSeasonWelcome_m_pMenu = NULL;
    }
    if (!todos) {       /* o botão que libera os outros times */
        int32_t titulo = 0xa96;
        uvria_CFEPanelScreen_AddPanel(tela, 15, 1, 0.2f);
        uvria_PonteiroPainel_13 *paineis = uvria_novo_vetor(sizeof *paineis, 0, 0);
        paineis->painel = uvria_CFEPanelScreen_GetPanel(tela, 0, 1);
        uvria_CFESSeasonWelcome_m_pMenu = uvria_CFEPanelMenu_cria(uvria_novo(sizeof(uvria_CFEPanelMenu_13), 0, 0), &paineis->painel, &titulo, 1, 90, false, -1);
        uvria_CFEPanel_SetVip(uvria_CFEPanelScreen_GetPanel(tela, 0, 1));
    }
    uvria_CFESSeasonWelcome_InitTeamSelector(tela, todos);
    uvria_CFESSeasonWelcome_m_tJobOfferInfo.desconhecido_0 = -1;
}

/* Monta uma temporada de rascunho só para saber o que o time escolhido tem a oferecer. */
/* _ZN17CFESSeasonWelcome16SetSeasonJobInfoEii @0025fee4
*/
void uvria_CFESSeasonWelcome_SetSeasonJobInfo(uvria_CFESSeasonWelcome *este, int32_t temporada, int32_t time)
{
    (void)este;
    uvria_AnexoEmprego_13 *oferta = &uvria_CFESSeasonWelcome_m_tJobOfferInfo;
    int32_t quais = competicoes(temporada, time);
    uvria_CSeason_NewSeasonBasic(uvria_XSYS_Random(100), true, temporada, 0, time, quais, false);
    uvria_xsprintf_c(oferta->dinheiro, "%s", uvria_FESU_GetMoneyString(uvria_CSeason_GetInitialBalance(), -1, -1, time, true));
    oferta->torneios = uvria_CSeason_GetCurCompMask();
    oferta->temporada = uvria_CSeason_GetSeasonID();
    oferta->pais = uvria_CSeason_GetTeamLeagueInTree(oferta->temporada, oferta->time);
    oferta->nivel = uvria_CSeason_GetCycleYearIndex();
    oferta->colocacao = -1;
    uvria_CTeamManagement gestao;
    uvria_CTeamManagement_cria(&gestao);
    uvria_CTeamManagement_SetDefaults(&gestao, oferta->time, 1, NULL, NULL, NULL);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(&gestao);
    for (int32_t setor = 0; setor < 4; ++setor) uvria_CTeamLineup_GetBestPlayer_setor(escalacao, &oferta->destaques[setor], setor);
    uvria_CSeason_FreePointers();
    uvria_CTeamManagement_destroi(&gestao);
}

/* A original monta aqui dois textos (preço do passe) que ninguém usa: ficaram só as buscas de texto e a mensagem que aparece. */
static void oferece_passe(void)
{
    uvria_letra texto[TEXTO], sobra[TEXTO];
    uvria_xsnprintf(sobra, TEXTO, u"%s", uvria_FTSstring(0xe7));
    const uvria_letra *passe = uvria_FTSstring(0x9c0);
    int32_t preco = uvria_CConfig_GetVar(0x91);
    uvria_xsnprintf(sobra, TEXTO, u"%s - %i %s", passe, preco, uvria_FTSstring(0x758));
    const uvria_letra *titulo = uvria_FTSstring(0xa96);
    uvria_xsnprintf(texto, TEXTO, u"%s\n\n%s", titulo, uvria_FTSstring(0x994));
    uvria_UNLOCKABLES_eVIPUnlockTrigger = 8;
    uvria_CContext_PurchaseVIPPassMessage(texto);
}

static void propoe_emprego(uvria_CFESSeasonWelcome *este, int32_t temporada, int32_t time, int32_t torneio)
{
    uvria_AnexoEmprego_13 *oferta = &uvria_CFESSeasonWelcome_m_tJobOfferInfo;
    uvria_letra texto[TEXTO];
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    oferta->torneio = uvria_CFETeamSelectGrid_GetTournID(uvria_CFESSeasonWelcome_m_pTeamSelector);
    oferta->time = time;
    oferta->temporada = temporada;
    uvria_CFESSeasonWelcome_SetSeasonJobInfo(este, temporada, time);
    const uvria_letra *frase = uvria_FTSstring(0x904), *nome = uvria_CDataBase_GetTeamName(time, 2, true, -1);
    uvria_xsnprintf(texto, TEXTO, frase, nome, uvria_FESU_GetTournamentName_id(torneio, false));
    uvria_AnexoEmprego_13 copia = *oferta;
    uvria_CFEJobOfferDialog_SetJobOffer(&copia);
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESSeasonWelcome_AcceptJobOfferCallback, NULL, uvria_CFEJobOfferDialog_Init, uvria_CFEJobOfferDialog_Shutdown,
                                                 uvria_CFEJobOfferDialog_Render, uvria_CFEJobOfferDialog_Process, uvria_FTSstring(0x37), 1, true);
}

/* _ZN17CFESSeasonWelcome7ProcessEv @0025f650
 * SetSeasonJobInfo recebe na original o que sobrou no r0; ela não usa o parâmetro.

 * ret(uvria_CFEHelpTextManager_Process)=-1,0,0,1 ignora=uvria_CFESSeasonWelcome_SetSeasonJobInfo.este ret(uvria_FTSstring)@0x904=texto:%s~%s */
void uvria_CFESSeasonWelcome_Process(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen *tela = &este->tela;
    if (uvria_CFESSeasonWelcome_m_pTeamSelector->peca.vt->Process(&uvria_CFESSeasonWelcome_m_pTeamSelector->peca)) {
        uvria_CFESSeasonWelcome_SetupScroller(tela);
        int32_t liga = uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFESSeasonWelcome_m_pTeamSelector);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 1, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(liga < 0 ? 0x66f : 0x1e8));
    }
    uvria_CFEHelpTextManager_SetActive(tela->tela.ajuda, 0, uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSeasonWelcome_m_pTeamSelector) >= 0);
    int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSeasonWelcome_m_pTeamSelector);
    int32_t temporada = uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(uvria_CFESSeasonWelcome_m_pTeamSelector);
    int32_t torneio = uvria_CFETeamSelectGrid_GetTournID(uvria_CFESSeasonWelcome_m_pTeamSelector);
    uvria_CFEPanelMenu_13 *menu = uvria_CFESSeasonWelcome_m_pMenu;
    if (menu && menu->peca.vt->Process(&menu->peca) && uvria_CFESSeasonWelcome_m_pMenu->selecao == 0) oferece_passe();
    int32_t botao = uvria_CFEHelpTextManager_Process(tela->tela.ajuda);
    if (botao == 1) {
        uvria_FE_FlowBack();
        return;
    }
    if (botao == 0) propoe_emprego(este, temporada, time, torneio);
    if (uvria_CFESSeasonWelcome_m_bUnlockedVIP) {       /* comprou o passe agora: monta a tela de novo */
        ((const uvria_CFEScreen_vt_13 *)(const void *)tela->tela.vt)->Init(&tela->tela, NULL, NULL);
        uvria_CFESSeasonWelcome_m_bUnlockedVIP = false;
    }
}
