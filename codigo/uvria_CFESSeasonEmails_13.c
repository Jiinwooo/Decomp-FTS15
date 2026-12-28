/* Tela das mensagens da carreira: lista, leitura, respostas e o jogador em 3D da oferta. */
#include "uvria_CFESSeasonEmails.h"
#include "uvria_CFEEmailReader_13.h"
#include "uvria_CFETable.h"
#include "uvria_CFE3DPlayer_2.h"
#include "uvria_CFEEffects.h"
#include "uvria_CTeam.h"

enum { TEXTO = 256 };
enum { UVRIA_EMAIL_JOGADOR = 2, UVRIA_EMAIL_CONTRATO = 11, UVRIA_EMAIL_SAIDA = 12 };
/* Oferta por um jogador, nova ou aceita, à espera de virar mensagem. */
typedef struct { int32_t time, jogador, valor, salario; bool pronta; uint8_t desconhecido_11[3]; } uvria_Oferta_13;
UVRIA_TAMANHO32(uvria_Oferta_13, 0x14);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t estado; } uvria_Contexto_emails_13;
typedef struct { uint8_t desconhecido_0[0x1c]; int32_t tamanho_uniforme; } uvria_Especificacao_emails_13;
typedef struct { uint32_t desconhecido_0; uint8_t opcoes[32 + UVRIA_PONTEIROS(1)]; } uvria_OpcoesTextura_emails_13;
typedef struct { int32_t desconhecido_0, time; uint8_t desconhecido_8[1016]; } uvria_OfertaEmprego_13;
typedef struct { uint8_t dados[4]; } uvria_VinculoJogador_13;          /* TTeamSpecificPlayerData */
typedef struct {                    /* a tabela devolve o que o toque fez: 2 = escolheu uma linha */
    void (*destroi)(uvria_CFEComponent *), (*destroi_e_apaga)(uvria_CFEComponent *);
    int32_t (*Process)(uvria_CFEComponent *);
} uvria_CFETable_vt_13;

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int32_t uvria_XSYS_RandomNoSync(int32_t limite);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN16CFESSeasonEmails13EmailRejectCBEiPv) extern bool uvria_CFESSeasonEmails_EmailRejectCB(int32_t resposta, void *excluir);
UVRIA_JOGO(_ZN16CFESSeasonEmails16ms_bEmailDeletedE) extern bool uvria_CFESSeasonEmails_ms_bEmailDeleted;
UVRIA_JOGO(_ZN16CFESSeasonEmails12ms_p3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFESSeasonEmails_ms_p3DPlayer;
UVRIA_JOGO(_ZN16CFESSeasonEmails19ms_tTeamKitTexturesE) extern uvria_KitTexturas_2 uvria_CFESSeasonEmails_ms_tTeamKitTextures;
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_KitTexturas_2 *kit);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(void *time,uvria_KitTexturas_2 *kit,const void *opcoes,int32_t resolucao,int32_t mascara,bool a);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFE3DPlayer4InitEiiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesb) extern void uvria_CFE3DPlayer_Init(uvria_CFE3DPlayer_2 *este,int32_t time,int32_t lado,uvria_TPlayerInfo *jogador,int32_t uniforme,uvria_KitTexturas_2 *kit,bool a);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason13GetEmailCountEv) extern int32_t uvria_CSeason_GetEmailCount(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_ZN7CSeason16GenerateJobOfferEv) extern void uvria_CSeason_GenerateJobOffer(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_ZN7CSeason8UseAgentEv) extern void uvria_CSeason_UseAgent(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN7CSeason19GetFirstNewEmailSelEv) extern int32_t uvria_CSeason_GetFirstNewEmailSel(void);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN16CFESSeasonEmails15UpdateScrollersEv) extern void uvria_CFESSeasonEmails_UpdateScrollers(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN11CFE3DPlayer7ProcessEv) extern void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN11CFEScroller12ResetOffsetsEv) extern void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z9FE_SwitchibPvS_) extern void uvria_FE_Switch(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN14CFEEmailReader17HasJobOfferEmailsEv) extern bool uvria_CFEEmailReader_HasJobOfferEmails(void);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN16CFESSeasonEmails23DeleteJobOffersCallbackEiPv) extern bool uvria_CFESSeasonEmails_DeleteJobOffersCallback(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN16CFESSeasonEmails18DeleteEmailConfirmEiPv) extern bool uvria_CFESSeasonEmails_DeleteEmailConfirm(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN16CFESSeasonEmails16NoEmailsCallbackEiPv) extern bool uvria_CFESSeasonEmails_NoEmailsCallback(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN7CSeason8AddMoneyE11EIncomeTypeibbb) extern void uvria_CSeason_AddMoney(int32_t tipo,int32_t quantia,bool a,bool b,bool c);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);
UVRIA_JOGO(_ZN7CSeason11NewTransferEiiiib) extern void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason14GetManagerNameEv) extern uvria_letra * uvria_CSeason_GetManagerName(void);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t total,int32_t *telas);
UVRIA_JOGO(_ZN15CFESCoachingHUB13ms_eCoachModeE) extern int32_t uvria_CFESCoachingHUB_modo;
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN12CCompCoaches7IsEqualEP10TCoachInfoS1_) extern bool uvria_CCompCoaches_IsEqual(void *,void *);
UVRIA_JOGO(_ZN15CFESCoachingHUB20ms_iInitialSelectionE) extern int32_t uvria_CFESCoachingHUB_selecao_inicial;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv) extern bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog4InitEP11CMessageBox) extern void uvria_CFECreditExchangeDialog_Init(void *caixa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ShutdownEv) extern void uvria_CFECreditExchangeDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog6RenderEPv) extern void uvria_CFECreditExchangeDialog_Render(void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog7ProcessEv) extern int32_t uvria_CFECreditExchangeDialog_Process(void);
UVRIA_JOGO(_ZN13CFESAgentHire20ms_iInitialSelectionE) extern int32_t uvria_CFESAgentHire_ms_iInitialSelection;
UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_pEmailReaderE) extern uvria_CFEEmailReader_13 *uvria_CFESSeasonEmails_ms_pEmailReader;
UVRIA_JOGO(_ZN16CFESSeasonEmails21ms_pEmailSubjectTableE) extern uvria_CFETable *uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
UVRIA_JOGO(_ZN16CFESSeasonEmails18ms_tPlayerSoldInfoE) extern uvria_Oferta_13 uvria_CFESSeasonEmails_ms_tPlayerSoldInfo;
UVRIA_JOGO(_ZN16CFESSeasonEmails22ms_tNewPlayerOfferInfoE) extern uvria_Oferta_13 uvria_CFESSeasonEmails_ms_tNewPlayerOfferInfo;
UVRIA_JOGO(_ZN16CFESSeasonEmails20ms_bCheckfor3DPlayerE) extern bool uvria_CFESSeasonEmails_ms_bCheckfor3DPlayer;
UVRIA_JOGO(_ZN16CFESSeasonEmails8ms_pTeamE) extern void *uvria_CFESSeasonEmails_ms_pTeam;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_emails_13 *uvria_CContext_ms_pThis;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_emails_13 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesTextura_emails_13 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(MC_tJobOfferInfo) extern uvria_OfertaEmprego_13 uvria_oferta;
UVRIA_JOGO(_ZN14CFEEmailReader16GetSelectedEmailEv) extern uvria_Email_13 *uvria_CFEEmailReader_GetSelectedEmail(uvria_CFEEmailReader_13 *este);
UVRIA_JOGO(_ZN14CFEEmailReader14InitEmailTableEi) extern uvria_CFETable *uvria_CFEEmailReader_InitEmailTable(uvria_CFEEmailReader_13 *este, int32_t selecao);
UVRIA_JOGO(_ZN14CFEEmailReader16SetSelectedEmailEP8CFETable) extern void uvria_CFEEmailReader_SetSelectedEmail(uvria_CFEEmailReader_13 *este, uvria_CFETable *tabela);
UVRIA_JOGO(_ZN14CFEEmailReader19DeleteSelectedEmailEb) extern int32_t uvria_CFEEmailReader_DeleteSelectedEmail(uvria_CFEEmailReader_13 *este, bool todas);
UVRIA_JOGO(_ZN14CFEEmailReader13ProcessDeleteEv) extern bool uvria_CFEEmailReader_ProcessDelete(uvria_CFEEmailReader_13 *este);
UVRIA_JOGO(_ZN14CFEEmailReader12SetPanelRectEP5TRect) extern void uvria_CFEEmailReader_SetPanelRect(uvria_CFEEmailReader_13 *este, const uvria_TRect *painel);
UVRIA_JOGO(_ZN14CFEEmailReader28Setup3DPlayerHeadshotTextureEP11CFE3DPlayer) extern void uvria_CFEEmailReader_Setup3DPlayerHeadshotTexture(uvria_CFEEmailReader_13 *este, uvria_CFE3DPlayer_2 *modelo);
UVRIA_JOGO(_ZN14CFEEmailReaderC2Eb) extern uvria_CFEEmailReader_13 *uvria_CFEEmailReader_cria(uvria_CFEEmailReader_13 *este, bool permite_excluir);
UVRIA_JOGO(_ZN11CFE3DPlayerC1Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_cria(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer6SetPosEffff) extern void uvria_CFE3DPlayer_SetPos(uvria_CFE3DPlayer_2 *este, float x, float y, float altura, float largura);
UVRIA_JOGO(_ZN11CFE3DPlayer8SetScaleEf) extern void uvria_CFE3DPlayer_SetScale(uvria_CFE3DPlayer_2 *este, float escala);
UVRIA_JOGO(_ZN10CTransfers15CanRemovePlayerEiP11TPlayerInfo) extern int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_ZN7CSeason9ChangeJobEi9ESeasonIDi9CDateInfoi) extern void uvria_CSeason_ChangeJob(int32_t time, int32_t temporada, int32_t desconhecido, uvria_CDateInfo data, int32_t temporadas);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern int32_t uvria_CDataBase_AddPlayer(const uvria_TPlayerInfo *jogador, int32_t destino, int32_t origem, uvria_VinculoJogador_13 vinculo, bool a, bool b, bool c, int32_t d, bool e);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern const uvria_VinculoJogador_13 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t jogador, void *ligacao, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches21GetAvailableCoachInfoEi) extern void *uvria_CCompCoaches_GetAvailableCoachInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches35GetAvailableCoachInfoFromExactIndexEi) extern void *uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(void *este, int32_t indice);
UVRIA_JOGO(_ZN7CSeason8ms_cTeamE) extern uvria_CTeam uvria_CSeason_ms_cTeam;
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern void *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *retangulo, bool horizontal, bool inverter, float duracao, int32_t cor, bool repetir);

static void avisa(bool (*resposta)(int32_t, void *), int32_t tipo, int32_t titulo, const uvria_letra *mensagem, int32_t opcao)
{
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, tipo, uvria_FTSstring(titulo), mensagem, opcao, NULL, 0, 128, false);
}

/* Contraproposta: metade das vezes o clube sobe a oferta, na outra metade desiste. */
/* _ZN16CFESSeasonEmails12EmailExtraCBEiPv @00249d14

 * uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 ret(uvria_FTSstring)@0x9e5=texto:%s~%s */
bool uvria_CFESSeasonEmails_EmailExtraCB(int32_t resposta, void *dados)
{
    (void)dados;
    uvria_Oferta_13 *nova = &uvria_CFESSeasonEmails_ms_tNewPlayerOfferInfo;
    const uvria_Email_13 *email = uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader);
    if (resposta != 0 || email->tipo != UVRIA_EMAIL_OFERTA) return false;
    const uvria_DadosEmail_13 *oferta = email->dados;
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], texto[TEXTO];
    if (uvria_CDataBase_GetPlayerInfo(&ficha, oferta->jogador, -2, true, NULL, -1) != 1) return false;
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    if (uvria_XSYS_RandomNoSync(2) != 0) {
        int32_t decimo = oferta->valor / 10, aumento = uvria_XSYS_RandomNoSync(decimo) + decimo;
        nova->pronta = true;
        nova->time = oferta->time;
        nova->jogador = oferta->jogador;
        nova->valor = aumento + oferta->valor;
        nova->salario = aumento;
    } else {
        const uvria_letra *frase = uvria_FTSstring(0x9e5);
        uvria_xsnprintf(texto, TEXTO, frase, uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1), nome);
        avisa(uvria_CFESSeasonEmails_EmailRejectCB, 0, 0xa3e, texto, 1);
    }
    uvria_CFESSeasonEmails_ms_bEmailDeleted = true;
    return false;
}

/* _ZN16CFESSeasonEmails16CheckFor3DPlayerEv @00249a58

 * novo=uvria_CFE3DPlayer_2 */
void uvria_CFESSeasonEmails_CheckFor3DPlayer(uvria_CFESSeasonEmails *este)
{
    (void)este;
    const uvria_Email_13 *email = uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader);
    if (email->tipo != UVRIA_EMAIL_JOGADOR && email->tipo != UVRIA_EMAIL_OFERTA && email->tipo != UVRIA_EMAIL_CONTRATO && email->tipo != UVRIA_EMAIL_SAIDA) {
        uvria_CFESSeasonEmails_ms_p3DPlayer->visivel = false;
        return;
    }
    uvria_TPlayerInfo ficha = {0};
    uvria_KitTexturas_2 *uniforme = &uvria_CFESSeasonEmails_ms_tTeamKitTextures;
    int32_t time = uvria_CSeason_GetUserTeamID();
    if (email->tipo == UVRIA_EMAIL_OFERTA) {
        int32_t meu = uvria_CSeason_GetUserTeamID();
        uvria_CDataBase_GetPlayerInfo(&ficha, email->dados->jogador, meu, true, NULL, -1);
    } else if (email->tipo == UVRIA_EMAIL_SAIDA) {
        if (uvria_CDataBase_GetPlayerInfo(&ficha, email->dados->jogador, -2, true, NULL, -1) == 1) time = email->dados->time;
    } else ficha = *(const uvria_TPlayerInfo *)(const void *)email->dados;
    uvria_CTeam *clube = uvria_CDataBase_GetTeamByID(time);
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxKits_FreeKitTeamTextures(uniforme);
    uvria_CGfxKits_LoadKitTeamTextures(clube, uniforme, uvria_g_tGlobalTexLoadOptions.opcoes, uvria_GFXSPEC_pSpecification->tamanho_uniforme / 2, 3, false);
    if (uvria_CFESSeasonEmails_ms_p3DPlayer) uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFESSeasonEmails_ms_p3DPlayer));
    uvria_CFE3DPlayer_2 *modelo = uvria_CFE3DPlayer_cria(uvria_novo(sizeof *modelo, 0, 0));
    uvria_CFESSeasonEmails_ms_p3DPlayer = modelo;
    uvria_CFE3DPlayer_Init(modelo, time, 0, &ficha, 0, uniforme, true);
    uvria_CFEEmailReader_Setup3DPlayerHeadshotTexture(uvria_CFESSeasonEmails_ms_pEmailReader, uvria_CFESSeasonEmails_ms_p3DPlayer);
}

static void monta_lista(uvria_CFEPanel *painel, int32_t selecao)
{
    uvria_CFESSeasonEmails_ms_pEmailSubjectTable = uvria_CFEEmailReader_InitEmailTable(uvria_CFESSeasonEmails_ms_pEmailReader, selecao);
    (void)painel;
}
static void poe_lista(uvria_CFEPanel *painel)
{
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESSeasonEmails_ms_pEmailSubjectTable->peca, 0.0f, 20.0f, 0, true, false);
}
static void escolhe(void)
{
    uvria_CFEEmailReader_SetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader, uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
}

/* Voltando de outra tela, só refaz a lista; ao entrar, monta tudo e gera a proposta de emprego que o agente procurava. */
/* _ZN16CFESSeasonEmails4InitEPvS0_ @00249440
 * CheckFor3DPlayer recebe na original o que estiver no r0; ela não usa o parâmetro.

 * ignora=uvria_CFESSeasonEmails_CheckFor3DPlayer.este */
void uvria_CFESSeasonEmails_Init(uvria_CFESSeasonEmails *este, void *time, void *extra)
{
    (void)extra;
    uvria_CFEPanelScreen *tela = &este->tela;
    if (uvria_CContext_ms_pThis->estado == 2) {
        int32_t total = uvria_CSeason_GetEmailCount(), selecao = 0;
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 0, 0);
        uvria_CFETable *velha = uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
        if (velha) {
            selecao = total - velha->linhas + velha->selecao.y;
            uvria_CFEPanel_NullComponent(painel, &velha->peca);
            velha = uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
            if (velha) velha->peca.vt->destroi_e_apaga(&velha->peca);
            uvria_CFESSeasonEmails_ms_pEmailSubjectTable = NULL;
        }
        monta_lista(painel, selecao);
        if (total) escolhe();
        poe_lista(painel);
        return;
    }
    uvria_CFESSeasonEmails_ms_pTeam = time;
    if (uvria_MC_bSearchJobs) {
        uvria_letra texto[TEXTO];
        uvria_CSeason_GenerateJobOffer();
        uvria_xsnprintf(texto, TEXTO, u"%i", uvria_oferta.time);
        uvria_FootballAnalytics_LogEvent_valor(83, false, texto, uvria_aEvents[83]);
        uvria_CSeason_NewEmail(UVRIA_EMAIL_EMPREGO, 20, 1, (uvria_letra *)uvria_FTSstring(0x871), &uvria_oferta);
        uvria_CSeason_UseAgent();
        uvria_CSeason_Save(false, NULL);
    }
    uvria_MC_bSearchJobs = false;
    uvria_CFETitle_Setup_id(tela->tela.titulo, 0x77f, -1);
    uvria_CFEPanelScreen_AddPanel(tela, 3, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 12, 1, 1.0f);
    uvria_CFESSeasonEmails_ms_pEmailReader = uvria_CFEEmailReader_cria(uvria_novo(sizeof(uvria_CFEEmailReader_13), 0, 0), true);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 0, 0);
    int32_t total = uvria_CSeason_GetEmailCount();
    monta_lista(painel, uvria_CSeason_GetFirstNewEmailSel());
    poe_lista(painel);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x916));
    uvria_CFEScreen_Scroller_Init(&tela->tela, 2);
    uvria_CFESSeasonEmails_UpdateScrollers(tela);
    if (total) escolhe();
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(tela, 2, 0), &uvria_CFESSeasonEmails_ms_pEmailReader->peca, 0.0f, 0.0f, 0, false, false);
    if (uvria_CFESSeasonEmails_ms_p3DPlayer) uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFESSeasonEmails_ms_p3DPlayer));
    uvria_CFESSeasonEmails_ms_p3DPlayer = uvria_CFE3DPlayer_cria(uvria_novo(sizeof(uvria_CFE3DPlayer_2), 0, 0));
    uvria_CFESSeasonEmails_CheckFor3DPlayer(este);
}

/* _ZN16CFESSeasonEmails7ProcessEv @0024a694
 * CheckFor3DPlayer recebe na original o que estiver no r0; ela não usa o parâmetro.

 * ret(uvria_CFEEmailReader_GetSelectedEmail)=0,!,!,! tipo=5,9 ret(uvria_CSeason_GetEmailCount)=0,1,2
 * ignora=uvria_CFESSeasonEmails_CheckFor3DPlayer.este */
void uvria_CFESSeasonEmails_Process(uvria_CFESSeasonEmails *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CFE3DPlayer_Process(uvria_CFESSeasonEmails_ms_p3DPlayer);
    uvria_CFEPanelScreen_Process(&este->tela);
    uvria_FE_SetFlowStep(9);
    uvria_CFETable *lista = uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
    uvria_CFEComponent_SetScroller(&lista->peca, uvria_CFEScreen_Scroller_Get(tela, 0), tela);
    lista = uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
    int32_t antes = lista->selecao.y;
    const uvria_CFETable_vt_13 *vt = (const uvria_CFETable_vt_13 *)(const void *)lista->peca.vt;
    if (vt->Process(&lista->peca) == 2 && uvria_CFESSeasonEmails_ms_pEmailSubjectTable->selecao.y != antes) {
        uvria_TRect area = uvria_CFESSeasonEmails_ms_pEmailReader->painel;
        const uvria_Tracado_efeitos *tracado = este->tracado;
        if (!(tracado && tracado->ativo) && !uvria_CMessageBoxHandler_GetActive())
            este->tracado = uvria_CFEEffects_InitRectTracerAnim(&area, true, false, 8.0f, 96, false);
        escolhe();
        uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela, 1));
        uvria_CFESSeasonEmails_ms_bCheckfor3DPlayer = true;
    }
    if (uvria_CFESSeasonEmails_ms_bCheckfor3DPlayer) {
        uvria_CFESSeasonEmails_CheckFor3DPlayer(este);
        uvria_CFESSeasonEmails_ms_bCheckfor3DPlayer = false;
    }
    const uvria_Email_13 *email = uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader);
    uvria_CFEHelpTextManager_SetActive(tela->ajuda, 5, email != NULL);
    int32_t botao = uvria_CFEHelpTextManager_Process(tela->ajuda);
    if (botao == 1) {
        uvria_FE_Switch(42, true, NULL, NULL);
        return;
    }
    if (botao == 0) {
        if (!uvria_CFEEmailReader_HasJobOfferEmails()) {
            uvria_FE_FlowForward();
            return;
        }
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_DeleteJobOffersCallback, NULL, 1, titulo, uvria_FTSstring(0x969), 0, NULL, 0, 128, false);
    }
    uvria_CFEComponent *leitor = &uvria_CFESSeasonEmails_ms_pEmailReader->peca;
    leitor->vt->Process(leitor);
    if (uvria_CSeason_GetEmailCount() != 0 && uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader)) {
        if (uvria_CFEEmailReader_ProcessDelete(uvria_CFESSeasonEmails_ms_pEmailReader)) {
            if (email->tipo == UVRIA_EMAIL_OFERTA) {
                const uvria_letra *titulo = uvria_FTSstring(0x93b);
                uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_DeleteEmailConfirm, NULL, 1, titulo, uvria_FTSstring(0x858), 0, NULL, 0, 128, false);
            } else uvria_CFESSeasonEmails_ms_bEmailDeleted = true;
        }
    } else if (uvria_CSeason_GetEmailCount() == 0) {
        const uvria_letra *titulo = uvria_FTSstring(0x77f);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonEmails_NoEmailsCallback, NULL, 0, titulo, uvria_FTSstring(0x8c3), 0, NULL, 0, 128, false);
    }
    uvria_CFESSeasonEmails_UpdateScrollers(&este->tela);
    if (uvria_CMessageBoxHandler_GetActive()) uvria_CFEEffects_StopRectTracerAnimation(este->tracado);
}

/* A venda fechada vira uma mensagem de saída. */
static void avisa_venda(void)
{
    const uvria_Oferta_13 *venda = &uvria_CFESSeasonEmails_ms_tPlayerSoldInfo;
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], texto[TEXTO];
    if (uvria_CDataBase_GetPlayerInfo(&ficha, venda->jogador, venda->time, true, NULL, -1) != 1) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x80a), nome);
    uvria_AnexoSaida_13 saida = { .time = venda->time, .jogador = venda->jogador, .valor = venda->valor };
    uvria_CSeason_NewEmail(UVRIA_EMAIL_SAIDA, 16, 0, texto, &saida);
}
/* A oferta aumentada avisa na hora e volta como mensagem nova. */
static void avisa_oferta(void)
{
    uvria_Oferta_13 *nova = &uvria_CFESSeasonEmails_ms_tNewPlayerOfferInfo;
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], texto[TEXTO], assunto[TEXTO];
    if (uvria_CDataBase_GetPlayerInfo(&ficha, nova->jogador, -2, true, NULL, -1) != 1) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
    const uvria_letra *frase = uvria_FTSstring(0x9e6);
    uvria_xsnprintf(texto, TEXTO, frase, uvria_CDataBase_GetTeamName(nova->time, 2, true, -1), nome);
    avisa(NULL, 0, 0xa3e, texto, 0);
    uvria_xsnprintf(assunto, TEXTO, uvria_FTSstring(0x7fb), nome);
    uvria_CSeason_NewEmail(UVRIA_EMAIL_OFERTA, 16, 1, assunto, nova);
}

/* _ZN16CFESSeasonEmails6RenderEv @0024aaac

 * uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 ret(uvria_CDataBase_GetPlayerInfo)=0,1,1 uvria_CFESSeasonEmails_ms_bEmailDeleted=0,1,1
 * ret(uvria_FTSstring)@0x9e6=texto:%s~%s ret(uvria_FTSstring)@0x80a,0x7fb=texto:Um~%s */
void uvria_CFESSeasonEmails_Render(uvria_CFESSeasonEmails *este)
{
    if (uvria_CSeason_GetEmailCount() == 0) return;
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CFEComponent *peca = &uvria_CFESSeasonEmails_ms_pEmailSubjectTable->peca;
    uvria_CFEComponent_SetScroller(peca, uvria_CFEScreen_Scroller_Get(tela, 0), tela);
    peca = &uvria_CFESSeasonEmails_ms_pEmailReader->peca;
    uvria_CFEComponent_SetScroller(peca, uvria_CFEScreen_Scroller_Get(tela, 1), tela);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 0)->peca);
    uvria_CFEEmailReader_SetPanelRect(uvria_CFESSeasonEmails_ms_pEmailReader, &area);
    if (uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader)->tipo == UVRIA_EMAIL_OFERTA) {
        uvria_CFE3DPlayer_SetScale(uvria_CFESSeasonEmails_ms_p3DPlayer, 0.4f);
        uvria_CFE3DPlayer_2 *modelo = uvria_CFESSeasonEmails_ms_p3DPlayer;
        float x = area.x + area.largura * 0.5f - 40.0f, y = uvria_CFEComponent_GetDrawY(&uvria_CFESSeasonEmails_ms_pEmailReader->peca);
        uvria_CFE3DPlayer_SetPos(modelo, x, y + area.altura * 0.5f + 30.0f, area.altura, -1.0f);
    }
    if (uvria_CFESSeasonEmails_ms_bEmailDeleted) {
        int32_t selecao = uvria_CFEEmailReader_DeleteSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader, uvria_CFESSeasonEmails_ms_tPlayerSoldInfo.pronta);
        if (uvria_CFESSeasonEmails_ms_tPlayerSoldInfo.pronta) avisa_venda();
        if (uvria_CFESSeasonEmails_ms_tNewPlayerOfferInfo.pronta) avisa_oferta();
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
        uvria_CFEPanel_NullComponent(painel, &uvria_CFESSeasonEmails_ms_pEmailSubjectTable->peca);
        uvria_CFEComponent *velha = &uvria_CFESSeasonEmails_ms_pEmailSubjectTable->peca;
        if (velha) velha->vt->destroi_e_apaga(velha);
        monta_lista(painel, selecao);
        if (uvria_CFESSeasonEmails_ms_pEmailSubjectTable->linhas) {
            poe_lista(painel);
            uvria_CFESSeasonEmails_ms_bCheckfor3DPlayer = true;
        }
        if (uvria_CSeason_GetEmailCount() != 0) escolhe();
        uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela, 1));
        uvria_CFESSeasonEmails_ms_tPlayerSoldInfo.pronta = false;
        uvria_CFESSeasonEmails_ms_tNewPlayerOfferInfo.pronta = false;
        uvria_CFESSeasonEmails_ms_bEmailDeleted = false;
    }
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* Aceita a venda: confere se o elenco aguenta, passa o jogador e recebe o dinheiro. */
static void vende(const uvria_DadosEmail_13 *oferta)
{
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], torneio[TEXTO], texto[TEXTO];
    int32_t meu = uvria_CSeason_GetUserTeamID();
    if (uvria_CDataBase_GetPlayerInfo(&ficha, oferta->jogador, meu, true, NULL, -1) != 1) return;
    int32_t pode = uvria_CTransfers_CanRemovePlayer(uvria_CSeason_GetUserTeamID(), &ficha);
    if (pode == 0 || pode == 1) {       /* o elenco ficaria com gente ou com goleiros de menos */
        const uvria_letra *frase = uvria_FTSstring(0x7b5);
        uvria_xsnprintf(torneio, TEXTO, frase, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(0)), false));
        frase = uvria_FTSstring(pode ? 0x801 : 0x800);
        uvria_xsnprintf(texto, TEXTO, frase, torneio, ficha.nomes[1], uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1), pode ? 1 : 16);
        avisa(NULL, 0, 0x93b, texto, 0);
        return;
    }
    if (pode != 2) return;
    uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
    const uvria_VinculoJogador_13 *vinculo = uvria_CDataBase_GetTeamSpecificData(uvria_CSeason_GetUserTeamID(), ficha.id, NULL, 0);
    int32_t passou = uvria_CDataBase_AddPlayer(&ficha, oferta->time, uvria_CSeason_GetUserTeamID(), *vinculo, true, true, false, -1, true);
    if (passou == 0 || passou == 1) {
        const uvria_letra *frase = uvria_FTSstring(0x80c);
        uvria_xsnprintf(texto, TEXTO, frase, nome, uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1));
        avisa(NULL, 0, 0x93b, texto, 0);
    } else if (passou == 5) {
        uvria_Oferta_13 *venda = &uvria_CFESSeasonEmails_ms_tPlayerSoldInfo;
        venda->pronta = true;
        venda->time = oferta->time;
        venda->jogador = oferta->jogador;
        venda->valor = oferta->valor;
        venda->salario = oferta->salario;
        const uvria_letra *frase = uvria_FTSstring(0x7ff), *clube = uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1);
        uvria_xsnprintf(texto, TEXTO, frase, nome, clube, uvria_FESU_GetMoneyString(oferta->valor, -1, -1, -1, true));
        avisa(NULL, 0, 0x23d, texto, 0);
        uvria_CSeason_AddMoney(5, oferta->valor, true, true, false);
        uvria_SNDFE_PlaySFX(39, 1.0f);
        uvria_CSeason_NewTransfer(oferta->jogador, uvria_CSeason_GetUserTeamID(), oferta->time, oferta->valor, true);
        uvria_xsnprintf(torneio, TEXTO, u"%i", oferta->jogador);
        uvria_FootballAnalytics_LogEvent_valor(79, false, torneio, uvria_aEvents[79]);
    }
}

static void aceita_emprego(const uvria_AnexoEmprego_13 *a)
{
    uvria_letra texto[TEXTO];
    uvria_CSeason_GetUserTeamID();
    uvria_CSeason_ChangeJob(a->desconhecido_0, a->temporada, a->time, a->data, uvria_CSeason_GetSeasonCount());
    uvria_CSeason_Save(false, NULL);
    const uvria_letra *frase = uvria_FTSstring(0x90d);
    uvria_xsnprintf(texto, TEXTO, frase, uvria_CSeason_GetManagerName());
    uvria_CSeason_NewEmail(0, 15, 0, (uvria_letra *)uvria_FTSstring(0x90e), texto);
    uvria_FE_DeleteScreenStack(0, NULL);
    uvria_FE_SetFlowStep(1);
    uvria_FE_FlowForward();
}

/* Vai à contratação de treinadores com o da mensagem já escolhido. */
static void mostra_treinador(int32_t indice)
{
    int32_t posicao = 0;
    uvria_CFESCoachingHUB_modo = 1;
    void *este = uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(uvria_CSeason_GetCoaches(), indice);
    for (int32_t i = uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CSeason_GetCoaches()); i > 0; --i)
        if (uvria_CCompCoaches_IsEqual(este, uvria_CCompCoaches_GetAvailableCoachInfo(uvria_CSeason_GetCoaches(), i - 1))) {
            posicao = i - 1;
            break;
        }
    uvria_CFESCoachingHUB_selecao_inicial = posicao;
    uvria_FE_ForwardToScreen(59, true, &uvria_CSeason_ms_cTeam, NULL);
}

static void aceita_servico(const uvria_AnexoServico_13 *a)
{
    switch (a->servico) {
    case 0: uvria_FE_ForwardToScreen(51, true, NULL, NULL); break;
    case 1: mostra_treinador(a->indice); break;
    case 2:
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFECreditExchangeDialog_InvestConfirmCB, NULL, uvria_CFECreditExchangeDialog_Init, uvria_CFECreditExchangeDialog_Shutdown,
                                                     uvria_CFECreditExchangeDialog_Render, uvria_CFECreditExchangeDialog_Process, uvria_FTSstring(0x89b), 0, true);
        break;
    case 3:
        uvria_CFESAgentHire_ms_iInitialSelection = a->indice;
        uvria_FE_ForwardToScreen(52, true, NULL, NULL);
        break;
    }
}

/* O botão de aceitar: cada tipo de mensagem leva a uma coisa. Menos na troca de emprego e na escalação, a mensagem é apagada. */
/* _ZN16CFESSeasonEmails14EmailConfirmCBEiPv @00249f70

 * ret(uvria_CDataBase_GetPlayerInfo)=0,1,1,1 uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 ret(uvria_CTransfers_CanRemovePlayer)=0,1,2,2,2,3
 * ret(uvria_CDataBase_AddPlayer)=0,1,2,5,5,5 ret(uvria_CDataBase_GetTeamSpecificData)=! ret(uvria_CCompCoaches_GetNumAvailableCoaches)=0..4
 * ret(uvria_FTSstring)@0x7b5,0x90d=texto:Um~%s ret(uvria_FTSstring)@0x800,0x801=texto:%s~%s~%s~%d ret(uvria_FTSstring)@0x80c=texto:%s~%s ret(uvria_FTSstring)@0x7ff=texto:%s~%s~%s */
bool uvria_CFESSeasonEmails_EmailConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    const uvria_Email_13 *email = uvria_CFEEmailReader_GetSelectedEmail(uvria_CFESSeasonEmails_ms_pEmailReader);
    if (resposta != 0) return false;
    const void *anexo = email->dados;
    switch (email->tipo) {
    case UVRIA_EMAIL_OFERTA: vende(anexo); break;
    case UVRIA_EMAIL_EMPREGO: aceita_emprego(anexo); return false;
    case UVRIA_EMAIL_SERVICO: aceita_servico(anexo); break;
    case UVRIA_EMAIL_ESCALACAO:
        uvria_CFESLineup_modo = 0;
        uvria_CFESLineup_modo_tecnico = 1;
        uvria_FE_ForwardToScreen(4, true, uvria_CFESSeasonEmails_ms_pTeam, NULL);
        return false;
    case UVRIA_EMAIL_BUSCA: uvria_FE_ForwardToScreen(51, true, NULL, NULL); break;
    }
    uvria_CFESSeasonEmails_ms_bEmailDeleted = true;
    return false;
}
