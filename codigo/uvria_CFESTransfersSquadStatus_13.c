/* Situação do elenco: renovar contrato, dispensar, pôr na lista de transferências e trocar o número. */
#include "uvria_CFESTransfersSquadStatus.h"
#include "uvria_CFESLineup_3.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CFE3DPlayer_2.h"
#include "uvria_CCompFinance.h"
#include "uvria_CMyProfile.h"
#include "uvria_CTeam.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CDataBase.h"
#include "uvria_CTeamManagement.h"

enum { OPCOES = 4, TOTAL_FAIXAS = 10, NOME = 256 };
enum { UVRIA_SITUACAO_RENOVAR, UVRIA_SITUACAO_VENDER, UVRIA_SITUACAO_DISPENSAR, UVRIA_SITUACAO_NUMERO };
enum { UVRIA_EVENTO_DISPENSADO = 0x50, UVRIA_EVENTO_MULTA = 0x5b };
typedef struct { uint8_t dados[4]; } uvria_VinculoElenco_13;            /* TTeamSpecificPlayerData */
typedef struct {
    int32_t id;
    uint8_t desconhecido_4[0x2c - 4];
    uvria_TPlayerContractStatus contrato;       /* 0x2c */
    bool na_lista, emprestado;          /* 0x34 */
    uint8_t desconhecido_36[2];
    int32_t dono;                       /* 0x38, o time que emprestou */
    uint8_t recusas;                    /* 0x3c */
    uint8_t desconhecido_3d[3];
} uvria_EstadoElenco_13;
UVRIA_LAYOUT_FIXO(uvria_EstadoElenco_13, na_lista, 0x34);
UVRIA_LAYOUT_FIXO(uvria_EstadoElenco_13, dono, 0x38);
UVRIA_LAYOUT_FIXO(uvria_EstadoElenco_13, recusas, 0x3c);
UVRIA_TAMANHO_FIXO(uvria_EstadoElenco_13, 0x40);
typedef struct { uvria_TPlayerInfo ficha; uint8_t anos, desconhecido_75[7]; bool na_lista; uint8_t desconhecido_7d[3]; } uvria_AvisoRenovacao_13;
UVRIA_LAYOUT_FIXO(uvria_AvisoRenovacao_13, na_lista, 0x7c);
typedef struct { int32_t time, jogador, valor, salario; uint8_t desconhecido_10; bool a, b, dispensa; } uvria_AvisoDispensa_13;
UVRIA_LAYOUT_FIXO(uvria_AvisoDispensa_13, dispensa, 0x13);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t estado; } uvria_Contexto_elenco_13;
typedef struct { uint8_t desconhecido_0[0x1c]; int32_t tamanho_uniforme; } uvria_Especificacao_elenco_13;
typedef struct { uint32_t desconhecido_0; uint8_t opcoes[32 + UVRIA_PONTEIROS(1)]; } uvria_OpcoesTextura_elenco_13;
typedef struct { bool andando; } uvria_Destaque_elenco_13;

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15GetRenewalYearsEv) extern int32_t uvria_CFEPlayerContractDialog_GetRenewalYears(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog12GetWageOfferEv) extern int32_t uvria_CFEPlayerContractDialog_GetWageOffer(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo24SetRenewedPlayerContractEv) extern void uvria_CSeasonMonthlyInfo_SetRenewedPlayerContract(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus15ms_bSetupTablesE) extern bool uvria_CFESTransfersSquadStatus_atualiza_tabelas;
UVRIA_JOGO(_ZN7CSeason20GetNumWeeksRemainingEv) extern int32_t uvria_CSeason_GetNumWeeksRemaining(void);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_ZN7CSeason13SubtractMoneyE12EExpenseTypei) extern void uvria_CSeason_SubtractMoney(int32_t tipo, int32_t quantia);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor,bool converter,int32_t time);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,void *texturas,void *stats,int32_t qual,int32_t modo);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern bool uvria_CGfxKits_BeginBuildKit(int32_t time);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(void *time,uvria_KitTexturas_2 *kit,const void *opcoes,int32_t resolucao,int32_t mascara,bool a);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogC2Ev) extern uvria_CFEComponent *uvria_CFEPlayerInfoDialog_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect) extern void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent *este,int32_t tipo,int32_t modo,uvria_TRect r);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int32_t time);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog19SetDefaultWageOfferEi) extern void uvria_CFEPlayerContractDialog_SetDefaultWageOffer(int32_t salario);
UVRIA_JOGO(_ZN12CCompFinance20GetDefaultPlayerWageEii) extern int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador, int32_t time);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(uvria_CMessageBox *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog4InitEP11CMessageBox) extern void uvria_CFEPlayerContractDialog_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ShutdownEv) extern void uvria_CFEPlayerContractDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog6RenderEPv) extern void uvria_CFEPlayerContractDialog_Render(void *dado);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog7ProcessEv) extern int32_t uvria_CFEPlayerContractDialog_Process(void);
UVRIA_JOGO(_ZN20CFESelectShirtNumber9SetPlayerEP11TPlayerInfoP15TTeamPlayerLink) extern void uvria_CFESelectShirtNumber_SetPlayer(uvria_TPlayerInfo *jogador,uvria_TTeamPlayerLink *vinculo);
UVRIA_JOGO(_ZN20CFESelectShirtNumber4InitEP11CMessageBox) extern void uvria_CFESelectShirtNumber_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN20CFESelectShirtNumber8ShutdownEv) extern void uvria_CFESelectShirtNumber_Shutdown(void);
UVRIA_JOGO(_ZN20CFESelectShirtNumber6RenderEPv) extern void uvria_CFESelectShirtNumber_Render(void *dados);
UVRIA_JOGO(_ZN20CFESelectShirtNumber7ProcessEv) extern int32_t uvria_CFESelectShirtNumber_Process(void);
UVRIA_JOGO(_ZN7CSeason22GetNumPermanentPlayersERi) extern int32_t uvria_CSeason_GetNumPermanentPlayers(int32_t *quantos);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern void *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area,bool horizontal,bool inverter,float tempo,int32_t cor,bool repetir);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN7CSeason17PlayerOfferExistsEi) extern bool uvria_CSeason_PlayerOfferExists(int32_t jogador);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus17ms_bUpdateButtonsE) extern bool uvria_CFESTransfersSquadStatus_atualiza_botoes;
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus12m_pPanelMenuE) extern uvria_CFEPanelMenu_13 *uvria_CFESTransfersSquadStatus_painel_menu;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus22ms_pCurrentPlayerStateE) extern uvria_EstadoElenco_13 *uvria_CFESTransfersSquadStatus_estado;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus17ms_pCurrentPlayerE) extern uvria_TPlayerInfo *uvria_CFESTransfersSquadStatus_jogador;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus13ms_pTeamTableE) extern uvria_CFETeamTable_3 *uvria_CFESTransfersSquadStatus_tabela;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus8ms_pTeamE) extern uvria_CTeam *uvria_CFESTransfersSquadStatus_time;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESTransfersSquadStatus_dialogo;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus20ms_tBuildKitTexturesE) extern uvria_KitTexturas_2 uvria_CFESTransfersSquadStatus_texturas;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus13ProcessTablesEP14CFEPanelScreenb) extern bool uvria_CFESTransfersSquadStatus_ProcessTables(void *tela, bool forcar);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus11SetupTablesEP14CFEPanelScreenb) extern void uvria_CFESTransfersSquadStatus_SetupTables(void *tela, bool reinicia);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus14UnlistPlayerCBEiPv) extern bool uvria_CFESTransfersSquadStatus_UnlistPlayerCB(int32_t escolha, void *jogador);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus20TransferListPlayerCBEiPv) extern bool uvria_CFESTransfersSquadStatus_TransferListPlayerCB(int32_t escolha, void *jogador);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus14EditShirtNumCBEiPv) extern bool uvria_CFESTransfersSquadStatus_EditShirtNumCB(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus15OfferContractCBEiPv) extern bool uvria_CFESTransfersSquadStatus_OfferContractCB(int32_t escolha, void *dados);
UVRIA_JOGO(s_iSquadStatusMenuItems) extern const int32_t uvria_s_iSquadStatusMenuItems[OPCOES];
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_CFEPanelMenu_13 *uvria_CFEPanelMenu_cria(uvria_CFEPanelMenu_13 *este, uvria_PonteiroPainel_13 *paineis, const int32_t *textos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenu9SetTextIDEii) extern void uvria_CFEPanelMenu_SetTextID(uvria_CFEPanelMenu_13 *este, int32_t indice, int32_t id);
UVRIA_JOGO(_ZN12CFEPanelMenu15SetOptionTextIDEii) extern void uvria_CFEPanelMenu_SetOptionTextID(uvria_CFEPanelMenu_13 *este, int32_t opcao, int32_t texto);
UVRIA_JOGO(_ZN12CCompFinance20RenewContractAttemptEP11TPlayerInfoiii) extern bool uvria_CCompFinance_RenewContractAttempt(uvria_TPlayerInfo *jogador, int32_t salario, int32_t anos, int32_t recusas);
UVRIA_JOGO(_ZN12CCompFinance27GetPlayerBuyoutReleasePriceEP21TPlayerContractStatus) extern int32_t uvria_CCompFinance_GetPlayerBuyoutReleasePrice(const uvria_TPlayerContractStatus *contrato);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoElenco_13 *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern const uvria_VinculoElenco_13 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t jogador, void *ligacao, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern int32_t uvria_CDataBase_AddPlayer(const uvria_TPlayerInfo *jogador, int32_t destino, int32_t origem, uvria_VinculoElenco_13 vinculo, bool a, bool b, bool c, int32_t d, bool e);
UVRIA_JOGO(_ZN9CDataBase12RemovePlayerEP11TPlayerInfoi23TTeamSpecificPlayerDatabbb) extern int32_t uvria_CDataBase_RemovePlayer(const uvria_TPlayerInfo *jogador, int32_t time, uvria_VinculoElenco_13 vinculo, bool a, bool b, bool c);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog9SetPlayerEP11TPlayerInfoP18TSeasonPlayerState) extern void uvria_CFEPlayerContractDialog_SetPlayer(uvria_TPlayerInfo *jogador, uvria_EstadoElenco_13 *estado);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern const uvria_Contexto_elenco_13 *uvria_CContext_ms_pThis;
UVRIA_JOGO(GFXSPEC_pSpecification) extern const uvria_Especificacao_elenco_13 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesTextura_elenco_13 uvria_g_tGlobalTexLoadOptions;

static void trava_opcao(int32_t opcao, bool trava)
{
    uvria_CFESTransfersSquadStatus_painel_menu->opcoes[opcao].desconhecido_8[1] = trava;
    uvria_CFESTransfersSquadStatus_painel_menu->paineis[opcao]->desconhecido_155[0] = trava;
}

static bool sem_renovacao(void)
{
    const uvria_EstadoElenco_13 *estado = uvria_CFESTransfersSquadStatus_estado;
    return estado->emprestado || estado->contrato.anos > 4 || estado->na_lista;
}

static void avisa(int32_t titulo, const uvria_letra *texto)
{
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(titulo), texto, 0, NULL, 0, 128, false);
}

static void avisa_id(int32_t titulo, int32_t texto)
{
    const uvria_letra *t = uvria_FTSstring(titulo);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, t, uvria_FTSstring(texto), 0, NULL, 0, 128, false);
}

/* _ZN24CFESTransfersSquadStatus22RenewContractConfirmCBEiPv @00265ad4
 * RenewContractAttempt: retorno bool, somente 0 e 1 são representáveis.

 * ret(uvria_FTSstring)@0xa63=texto:%s~%s~%s ret(uvria_FTSstring)@0x813=texto:Contrato~%s */
bool uvria_CFESTransfersSquadStatus_RenewContractConfirmCB(int32_t escolha, void *dados)
{
    (void)dados;
    if (escolha) return false;
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    int32_t anos = uvria_CFEPlayerContractDialog_GetRenewalYears() + 1;
    int32_t salario = uvria_CFEPlayerContractDialog_GetWageOffer();
    if (uvria_CCompFinance_RenewContractAttempt(uvria_CFESTransfersSquadStatus_jogador, salario, anos, uvria_CFESTransfersSquadStatus_estado->recusas) != 1) return false;
    uvria_CSeasonMonthlyInfo_SetRenewedPlayerContract(uvria_CSeason_GetMonthlyInfo());
    uvria_CFESTransfersSquadStatus_estado->contrato.anos = (uint8_t)anos;
    uvria_CFESTransfersSquadStatus_estado->contrato.salario = salario;
    uvria_letra texto[512], nome[NOME], titulo[NOME];
    const uvria_letra *formato = uvria_FTSstring(0xa63);
    const uvria_letra *quem = uvria_FESU_GetPlayerName(nome, uvria_CFESTransfersSquadStatus_jogador, 300.0f);
    const uvria_letra *dinheiro = uvria_FESU_GetMoneyString(salario, -1, -1, -1, true);
    if (idioma == 5 || idioma == 8) uvria_xsnprintf(texto, 512, formato, quem, dinheiro, uvria_CFESTransfersSquadStatus_estado->contrato.anos);    /* nestes idiomas o salário vem antes */
    else uvria_xsnprintf(texto, 512, formato, quem, uvria_CFESTransfersSquadStatus_estado->contrato.anos, dinheiro);
    uvria_xsnprintf(titulo, NOME, uvria_FTSstring(0x813), nome);

    uvria_AvisoRenovacao_13 aviso;
    if (!uvria_CDataBase_GetPlayerInfo(&aviso.ficha, uvria_CFESTransfersSquadStatus_jogador->id, -2, true, NULL, -1)) return false;
    aviso.anos = uvria_CFESTransfersSquadStatus_estado->contrato.anos;
    aviso.na_lista = false;
    uvria_CSeason_NewEmail(11, 16, 0, titulo, &aviso);
    uvria_CSeason_Save(false, NULL);
    uvria_CFESTransfersSquadStatus_atualiza_tabelas = true;
    trava_opcao(UVRIA_SITUACAO_RENOVAR, sem_renovacao());
    avisa(0x23d, texto);
    if (uvria_CSeason_GetNumWeeksRemaining() <= 26) ++uvria_CFESTransfersSquadStatus_estado->contrato.anos;     /* na segunda metade a temporada atual não conta */
    return false;
}

static const uvria_letra *faixa_da_multa(int32_t multa)
{
    static const struct { int32_t ate; const uvria_letra *nome; } faixas[TOTAL_FAIXAS - 1] = {
        {100000, u"< 0.1M"}, {200000, u"0.1M - 0.2M"}, {400000, u"0.2M - 0.4M"}, {800000, u"0.4M - 0.8M"}, {1500000, u"0.8M - 1.5M"},
        {2500000, u"1.5M - 2.5M"}, {5000000, u"2.5M - 5M"}, {10000000, u"5M - 10M"}, {20000000, u"10M - 20M"}
    };
    for (int32_t i = 0; i < TOTAL_FAIXAS - 1; ++i) if (multa < faixas[i].ate) return faixas[i].nome;
    return u"20M +";
}

/* _ZN24CFESTransfersSquadStatus15ReleasePlayerCBEiPv @0026556c
*/
bool uvria_CFESTransfersSquadStatus_ReleasePlayerCB(int32_t escolha, void *tela)
{
    const uvria_TPlayerInfo *jogador = uvria_CFESTransfersSquadStatus_jogador;
    int32_t id = jogador->id;
    uvria_EstadoElenco_13 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeam_GetTeamMan(uvria_CFESTransfersSquadStatus_time), id);
    int32_t multa = uvria_CCompFinance_GetPlayerBuyoutReleasePrice(&estado->contrato);
    uvria_letra nome[NOME], titulo[NOME];
    uvria_xsnprintf(nome, NOME, u"%s", jogador->nomes[1]);
    uvria_xsnprintf(titulo, NOME, uvria_FTSstring(0x98f), nome);
    if (escolha) return false;
    if (estado->emprestado) {                                           /* volta para o dono */
        uvria_TPlayerInfo ficha;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1)) {
            const uvria_VinculoElenco_13 *vinculo = uvria_CDataBase_GetTeamSpecificData(uvria_CSeason_GetUserTeamID(), id, NULL, 0);
            uvria_VinculoElenco_13 copia = *vinculo;
            uvria_CDataBase_AddPlayer(&ficha, estado->dono, uvria_CSeason_GetUserTeamID(), copia, true, true, false, -1, true);
        }
    } else {
        int32_t time = uvria_CSeason_GetUserTeamID();
        uvria_CDataBase_GetTeamLink(time, NULL, 0);
        int32_t resultado = uvria_CDataBase_RemovePlayer(jogador, time, *uvria_CDataBase_GetTeamSpecificData(time, jogador->id, NULL, 0), false, true, false);
        if (resultado == 0 || resultado == 1) {                         /* elenco pequeno demais */
            avisa_id(0x93b, resultado == 1 ? 0xa8a : 0xa89);
            return false;
        }
    }
    uvria_CDataBase_Save(NULL);
    uvria_CSeason_SubtractMoney(2, multa);
    uvria_CTeam *time = uvria_CFESTransfersSquadStatus_time;
    uvria_CDataBase_ExpandTeam(time, time->jogadores, NULL, time->id, uvria_CTeam_GetTeamMan(time), -1, false, 0);
    uvria_AvisoDispensa_13 aviso;
    aviso.time = -1;
    aviso.jogador = id;
    aviso.valor = multa;
    aviso.a = aviso.b = false;
    aviso.dispensa = true;
    uvria_CSeason_NewEmail(12, 16, 0, titulo, &aviso);
    uvria_CFESTransfersSquadStatus_SetupTables(tela, true);
    uvria_CFESTransfersSquadStatus_ProcessTables(tela, true);
    if (estado->emprestado) return false;
    const uvria_letra *faixa = faixa_da_multa(uvria_CCompFinance_GetConvertedMoneyValue(multa, true, -1));
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_MULTA, false, faixa, uvria_aEvents[UVRIA_EVENTO_MULTA]);
    uvria_letra numero[32];
    uvria_xsnprintf(numero, 32, u"%i", jogador->id);
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_DISPENSADO, false, numero, uvria_aEvents[UVRIA_EVENTO_DISPENSADO]);
    return false;
}

static void mostra_jogador(void)
{
    uvria_CFEComponent *dialogo = uvria_CFESTransfersSquadStatus_dialogo;
    int32_t time = uvria_CSeason_GetUserTeamID();
    uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo, time, uvria_CFESTransfersSquadStatus_jogador, 0, &uvria_CFESTransfersSquadStatus_texturas, NULL, -1, 0);
}

static void mostra_ajuda(void)
{
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    avisa_id(0x907, 0x72c);
}

/* _ZN24CFESTransfersSquadStatus4InitEPvS0_ @00263860
*/
void uvria_CFESTransfersSquadStatus_Init(uvria_CFESTransfersSquadStatus *este, uvria_CTeam *clube, void *extra)
{
    (void)extra;
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFEPanelScreen *tela = &este->tela;
    uvria_CFESTransfersSquadStatus_time = clube;
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxKits_BeginBuildKit(0);
    uvria_CFETitle_Setup_id(tela->tela.titulo, 0x907, -1);
    uvria_CFEPanelScreen_AddPanel(tela, 1, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 6, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 6, 4, 0.2f);
    uvria_CFEPanelScreen_AddPanel(tela, 8, 1, 1.0f);
    uvria_CFESTransfersSquadStatus_SetupTables(este, true);
    uvria_CGfxKits_LoadKitTeamTextures(uvria_CFESTransfersSquadStatus_time, &uvria_CFESTransfersSquadStatus_texturas, uvria_g_tGlobalTexLoadOptions.opcoes, uvria_GFXSPEC_pSpecification->tamanho_uniforme / 2, 3, false);
    if (uvria_CFESTransfersSquadStatus_dialogo) {
        uvria_CFESTransfersSquadStatus_dialogo->vt->destroi_e_apaga(uvria_CFESTransfersSquadStatus_dialogo);
        uvria_CFESTransfersSquadStatus_dialogo = NULL;
    }
    uvria_CFEComponent *dialogo = uvria_novo(sizeof *dialogo, 0, 0);
    uvria_CFESTransfersSquadStatus_dialogo = uvria_CFEPlayerInfoDialog_cria(dialogo);
    uvria_CFEComponent_GetDrawX(&uvria_CFESTransfersSquadStatus_tabela->principal->peca);
    uvria_CFEComponent_GetDrawW(&uvria_CFESTransfersSquadStatus_tabela->principal->peca);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
    uvria_CFEPlayerInfoDialog_Init(uvria_CFESTransfersSquadStatus_dialogo, 1, 0, area);
    uvria_CFESTransfersSquadStatus_jogador = uvria_CFESTransfersSquadStatus_time->jogadores;
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESTransfersSquadStatus_time);
    uvria_CFESTransfersSquadStatus_estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, uvria_CFESTransfersSquadStatus_jogador->id);
    mostra_jogador();
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 1, 0);
    uvria_CFEPanel_AddComponent(painel, uvria_CFESTransfersSquadStatus_dialogo, 0.0f, 0.0f, 0, false, false);

    uvria_PonteiroPainel_13 *paineis = uvria_novo_vetor(OPCOES * sizeof *paineis, 0, 0);
    memset(paineis, 0, OPCOES * sizeof *paineis);
    for (int32_t i = 0; i < OPCOES; ++i) paineis[i].painel = uvria_CFEPanelScreen_GetPanel(tela, 1, i + 1);
    uvria_CFEPanelMenu_13 *menu = uvria_novo(sizeof *menu, 0, 0);
    uvria_CFESTransfersSquadStatus_painel_menu = uvria_CFEPanelMenu_cria(menu, paineis, uvria_s_iSquadStatusMenuItems, OPCOES, 90, false, -1);
    trava_opcao(UVRIA_SITUACAO_RENOVAR, sem_renovacao());
    uvria_CFEPanelMenu_SetTextID(uvria_CFESTransfersSquadStatus_painel_menu, UVRIA_SITUACAO_VENDER, uvria_CFESTransfersSquadStatus_estado->na_lista ? 0x7d7 : 0x7d3);
    if (uvria_CDataBase_IsTeamInternational(uvria_CFESTransfersSquadStatus_time->id)) trava_opcao(UVRIA_SITUACAO_DISPENSAR, true);
    uvria_CFEPanel_SetTitle(uvria_CFEPanelScreen_GetPanel(tela, 1, 0), uvria_CFESTransfersSquadStatus_jogador->nomes[1]);
    if (!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile, 1)) {
        mostra_ajuda();
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile, 1);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}

static void oferece_contrato(void)
{
    uvria_CFEPlayerContractDialog_SetPlayer(uvria_CFESTransfersSquadStatus_jogador, uvria_CFESTransfersSquadStatus_estado);
    int32_t id = uvria_CFESTransfersSquadStatus_jogador->id;
    uvria_CFEPlayerContractDialog_SetDefaultWageOffer(uvria_CCompFinance_GetDefaultPlayerWage(id, uvria_CSeason_GetUserTeamID()));
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSquadStatus_OfferContractCB, NULL, uvria_CFEPlayerContractDialog_Init, uvria_CFEPlayerContractDialog_Shutdown,
        uvria_CFEPlayerContractDialog_Render, uvria_CFEPlayerContractDialog_Process, NULL, 0, true);
}

static void troca_numero(void)
{
    uvria_TPlayerInfo *jogador = uvria_CFESTransfersSquadStatus_jogador;
    uvria_CFESelectShirtNumber_SetPlayer(jogador, uvria_CDataBase_GetTeamLink(uvria_CFESTransfersSquadStatus_time->id, NULL, 0));
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSquadStatus_EditShirtNumCB, NULL, uvria_CFESelectShirtNumber_Init, uvria_CFESelectShirtNumber_Shutdown,
        uvria_CFESelectShirtNumber_Render, uvria_CFESelectShirtNumber_Process, NULL, 0, true);
}

static void muda_lista(void)
{
    enum { ELENCO_MINIMO = 16 };
    uvria_letra nome[512], texto[512];
    uvria_TPlayerInfo *jogador = uvria_CFESTransfersSquadStatus_jogador;
    bool tira = uvria_CFESTransfersSquadStatus_estado->na_lista;
    int32_t fixos;
    if (!tira && uvria_CSeason_GetNumPermanentPlayers(&fixos) == ELENCO_MINIMO) {
        const uvria_letra *formato = uvria_FTSstring(0xa83);
        uvria_xsnprintf(texto, 512, formato, ELENCO_MINIMO, uvria_FESU_GetPlayerName(nome, jogador, 512.0f));
    } else {
        const uvria_letra *formato = uvria_FTSstring(tira ? 0x7d8 : 0x7d9);
        uvria_xsnprintf(texto, 512, formato, uvria_FESU_GetPlayerName(nome, jogador, 512.0f));
    }
    const uvria_letra *titulo = uvria_FTSstring(tira ? 0x7d7 : 0x7d3);
    uvria_CMessageBoxHandler_NewMessageBox(tira ? uvria_CFESTransfersSquadStatus_UnlistPlayerCB : uvria_CFESTransfersSquadStatus_TransferListPlayerCB, uvria_CFESTransfersSquadStatus_jogador, 1, titulo, texto, 0, NULL, 0, 128, false);
}

static void pergunta_dispensa(uvria_CFESTransfersSquadStatus *este)
{
    uvria_letra titulo[512], saldo[NOME], nome[NOME / 2], multa[NOME], texto[512];
    uvria_xstrlcpy(titulo, uvria_FTSstring(0x6d8), 512);
    const uvria_letra *rotulo = uvria_FTSstring(0x8b3);
    uvria_xsnprintf(saldo, NOME, u"%s: %s", rotulo, uvria_FESU_GetMoneyString(uvria_CSeason_GetBalance(), -1, -1, -1, true));
    int32_t valor = uvria_CCompFinance_GetPlayerBuyoutReleasePrice(&uvria_CFESTransfersSquadStatus_estado->contrato);
    const uvria_letra *formato = uvria_FTSstring(0x7e1);
    const uvria_letra *quem = uvria_FESU_GetPlayerName(nome, uvria_CFESTransfersSquadStatus_jogador, 512.0f);
    uvria_xsnprintf(multa, NOME, formato, quem, uvria_FESU_GetMoneyString(valor, 3, 2, -1, true));
    uvria_xsnprintf(texto, 512, u"%s\n%s", saldo, multa);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESTransfersSquadStatus_ReleasePlayerCB, este, 1, uvria_FTSstring(0x6d8), texto, 0, NULL, 0, 128, false);
}

static void atualiza_jogador(uvria_CFESTransfersSquadStatus *este)
{
    mostra_jogador();
    uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0));
    if (!este->animacao_destaque || !*este->animacao_destaque) este->animacao_destaque = uvria_CFEEffects_InitRectTracerAnim(&area, true, false, 8.0f, 96, false);
    uvria_CFEPanelMenu_SetOptionTextID(uvria_CFESTransfersSquadStatus_painel_menu, UVRIA_SITUACAO_VENDER, uvria_CFESTransfersSquadStatus_estado->na_lista ? 0x7d7 : 0x7d3);
}

/* _ZN24CFESTransfersSquadStatus7ProcessEv @0026494c
*/
void uvria_CFESTransfersSquadStatus_Process(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEPlayerInfoDialog_Show3DPlayer();
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESTransfersSquadStatus_atualiza_tabelas) {
        uvria_CFESTransfersSquadStatus_SetupTables(este, false);
        uvria_CFESTransfersSquadStatus_atualiza_tabelas = false;
    }
    uvria_CFESTransfersSquadStatus_dialogo->vt->Process(uvria_CFESTransfersSquadStatus_dialogo);
    bool mudou = uvria_CFESTransfersSquadStatus_ProcessTables(este, false);
    if (uvria_CFESTransfersSquadStatus_painel_menu->peca.vt->Process(&uvria_CFESTransfersSquadStatus_painel_menu->peca)) {
        bool com_oferta = uvria_CSeason_PlayerOfferExists(uvria_CFESTransfersSquadStatus_jogador->id);
        int32_t opcao = uvria_CFESTransfersSquadStatus_painel_menu->selecao;
        if (opcao == UVRIA_SITUACAO_NUMERO) troca_numero();
        else if (opcao >= UVRIA_SITUACAO_RENOVAR && opcao <= UVRIA_SITUACAO_DISPENSAR) {
            if (com_oferta) avisa_id(0x93b, 0x98b);
            else if (opcao == UVRIA_SITUACAO_RENOVAR) oferece_contrato();
            else if (opcao == UVRIA_SITUACAO_VENDER) muda_lista();
            else pergunta_dispensa(este);
        }
    }
    if ((mudou || uvria_CFESTransfersSquadStatus_atualiza_botoes) && uvria_CFESTransfersSquadStatus_jogador) {
        uvria_CFETable *extra = uvria_CFESTransfersSquadStatus_tabela->suplementar;
        if (!extra || !uvria_CFEComponent_IsScrolling(&extra->peca)) atualiza_jogador(este);
        uvria_CFESTransfersSquadStatus_atualiza_botoes = false;
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) {
        uvria_FE_BackToScreen(true, false, true);
        return;
    }
    if (botao == 6) mostra_ajuda();
    if (uvria_CMessageBoxHandler_GetActive()) uvria_CFEEffects_StopRectTracerAnimation(este->animacao_destaque);
}
