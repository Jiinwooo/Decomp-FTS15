/* Escolha de um agente disponível e consulta das condições de contratação. */
#include "uvria_CFESAgentHire.h"
UVRIA_JOGO(_ZTV13CFESAgentHire) extern const void *const uvria_vt_CFESAgentHire[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t botao,bool ativo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN13CFESAgentHire24ms_pAgentsAvailableTableE) extern uvria_CFETable *uvria_CFESAgentHire_ms_pAgentsAvailableTable;
UVRIA_JOGO(_ZN13CFESAgentHire20ms_iInitialSelectionE) extern int32_t uvria_CFESAgentHire_ms_iInitialSelection;
/* _ZN13CFESAgentHireC1Ev @00248410 */
uvria_CFESAgentHire *uvria_CFESAgentHire_cria(uvria_CFESAgentHire *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESAgentHire + 2);
    uvria_CFESAgentHire_ms_pAgentsAvailableTable=NULL; return este;
}
/* _ZN13CFESAgentHire12InitHelpTextEv @00248cac */
void uvria_CFESAgentHire_InitHelpText(uvria_CFESAgentHire *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
    ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(0x8a8),-1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,false);
}
/* _ZN13CFESAgentHire4ExitEv @00248d1c */
void uvria_CFESAgentHire_Exit(uvria_CFESAgentHire *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESAgentHire_ms_pAgentsAvailableTable) {
        uvria_CFEComponent *tabela=&uvria_CFESAgentHire_ms_pAgentsAvailableTable->peca;
        tabela->vt->destroi_e_apaga(tabela); uvria_CFESAgentHire_ms_pAgentsAvailableTable=NULL;
    }
    if (este->informacoes) {
        uvria_CFEComponent *tabela=&este->informacoes->peca;
        tabela->vt->destroi_e_apaga(tabela); este->informacoes=NULL;
    }
    uvria_CFESAgentHire_ms_iInitialSelection=0;
}
/* _ZN13CFESAgentHire6RenderEv @00249210 */
void uvria_CFESAgentHire_Render(uvria_CFESAgentHire *este)
{
    uvria_XGSFont_SetAlign(2);
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_CFEComponent *titulo=&este->tela.tela.titulo->peca;
    titulo->vt->Render(titulo); uvria_CFEHelpTextManager_Render(este->tela.tela.ajuda);
}
/* _ZN13CFESAgentHireD0Ev @00249260 */
void uvria_CFESAgentHire_destroi_e_apaga(uvria_CFESAgentHire *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN13CFESAgentHire12IsFullscreenEv @00249270 */
bool uvria_CFESAgentHire_IsFullscreen(const uvria_CFESAgentHire *este)
{
    (void)este; return true;
}
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_agentes;
typedef struct {
    uint8_t desconhecido_0[0x10a4 + UVRIA_PONTEIROS(2)], estatisticas[0x11ec-0x10a4 + UVRIA_PONTEIROS(1)], feitos[0x8a82-0x11ec + UVRIA_PONTEIROS(3)]; bool primeiro_agente;
} uvria_Perfil_agentes;
typedef struct {
    uint16_t id; uvria_letra nome[128]; uint8_t desconhecido_102[6]; int32_t classe;
} uvria_Oferta_agente;
UVRIA_LAYOUT32(uvria_Oferta_agente,nome,2);
UVRIA_LAYOUT32(uvria_Oferta_agente,classe,0x108);
UVRIA_LAYOUT32(uvria_Perfil_agentes,estatisticas,0x10a4);
UVRIA_LAYOUT32(uvria_Perfil_agentes,feitos,0x11ec);
UVRIA_LAYOUT32(uvria_Perfil_agentes,primeiro_agente,0x8a82);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_agentes *uvria_CContext_ms_pThis;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_agentes uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN13CFESAgentHire10ms_pAgentsE) extern void *uvria_CFESAgentHire_ms_pAgents;
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_Perfil_agentes *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_Perfil_agentes *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_agentes *perfil);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN13CFESAgentHire15SetupAgentTableEv) extern void uvria_CFESAgentHire_SetupAgentTable(uvria_CFESAgentHire *este);
UVRIA_JOGO(_ZN13CFESAgentHire14SetupInfoTableEv) extern void uvria_CFESAgentHire_SetupInfoTable(uvria_CFESAgentHire *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *painel,uvria_CFEComponent *item,float x,float y,int32_t ancora,bool a,bool b);
static void uvria_aviso_agentes(int32_t titulo_id,int32_t mensagem_id,int32_t tipo,bool (*resposta)(int32_t,void *))
{
    const uvria_letra *titulo=uvria_FTSstring(titulo_id);
    const uvria_letra *mensagem=uvria_FTSstring(mensagem_id);
    uvria_CMessageBoxHandler_NewMessageBox(resposta,NULL,tipo,titulo,mensagem,0,NULL,0,128,false);
}
/* _ZN13CFESAgentHire4InitEPvS0_ @00248450
*/
void uvria_CFESAgentHire_Init(uvria_CFESAgentHire *este,void *origem,void *dados)
{
    (void)origem; (void)dados;
    if (uvria_CContext_ms_pThis->direcao==2) return;
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    uvria_CFETitle_Setup_texto(titulo,uvria_FTSstring(0x8dd),-1);
    uvria_CFESAgentHire_ms_pAgents=uvria_CSeason_GetAgents();
    if (!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,4)) {
        uvria_aviso_agentes(0x8dd,0x8ac,0,NULL);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,4); uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,1.8f); uvria_CFEPanelScreen_AddPanel(&este->tela,15,1,1.0f);
    uvria_CFESAgentHire_SetupAgentTable(este); uvria_CFESAgentHire_SetupInfoTable(este);
    if (uvria_CFESAgentHire_ms_pAgentsAvailableTable) {
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
        uvria_CFEPanel_AddComponent(painel,&uvria_CFESAgentHire_ms_pAgentsAvailableTable->peca,0,0,0,true,true);
    }
}
UVRIA_JOGO(_ZN11CCompAgents20GetAgentPriceCreditsEP10TAgentInfo) extern int32_t uvria_CCompAgents_GetAgentPriceCredits(uvria_Oferta_agente *oferta);
UVRIA_JOGO(_ZN11CCompAgents21GetAvailableAgentInfoEi) extern uvria_Oferta_agente *uvria_CCompAgents_GetAvailableAgentInfo(void *agentes,int32_t selecao);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(uvria_Perfil_agentes *perfil);
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_Z29FESU_GetAgentClassDescription11EAgentClass) extern const uvria_letra *uvria_FESU_GetAgentClassDescription(int32_t classe);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *saida,const uvria_letra *formato,...);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool b,bool c);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim) extern void uvria_CFEEffects_StopHorizontalPulseAnimation(void *pulso);
UVRIA_JOGO(_ZN8CFETable21SetEffectsInitialisedEb) extern void uvria_CFETable_SetEffectsInitialised(uvria_CFETable *este,bool iniciados);
bool uvria_CFESAgentHire_HireAgentCallback(int32_t escolha,void *dados);
/* _ZN13CFESAgentHire7ProcessEv @00248f84
*/
void uvria_CFESAgentHire_Process(uvria_CFESAgentHire *este)
{
    if (uvria_CFESAgentHire_ms_pAgentsAvailableTable) {
        uvria_CFEComponent *tabela=&uvria_CFESAgentHire_ms_pAgentsAvailableTable->peca;
        tabela->vt->Process(tabela);
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,uvria_CFESAgentHire_ms_pAgentsAvailableTable->selecao.y>=0);
    }
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (acao==0 && uvria_CFESAgentHire_ms_pAgentsAvailableTable->selecao.y>=0) {
        uvria_Oferta_agente *oferta=uvria_CCompAgents_GetAvailableAgentInfo(uvria_CFESAgentHire_ms_pAgents,uvria_CFESAgentHire_ms_pAgentsAvailableTable->selecao.y);
        int32_t preco=uvria_CCompAgents_GetAgentPriceCredits(oferta);
        if (uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)<preco) {
            uvria_CREDITS_ePurchaseTrigger=5; uvria_aviso_agentes(0x5d,0x63d,4,uvria_CCredits_NotEnoughCreditsCallback);
        } else {
            (void)uvria_FESU_GetAgentClassDescription(oferta->classe);
            uvria_letra mensagem[256];
            uvria_xsprintf(mensagem,uvria_FTSstring(0x883),oferta->nome,preco);
            const uvria_letra *titulo=uvria_FTSstring(0x8a7);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESAgentHire_HireAgentCallback,oferta,1,titulo,mensagem,0,NULL,0,128,false);
        }
    } else if (acao==6) uvria_aviso_agentes(0x8dd,0x8ac,0,NULL);
    else if (acao==1) uvria_FE_BackToScreen(true,false,true);
    if (uvria_CMessageBoxHandler_GetActive()) {
        uvria_CFEEffects_StopHorizontalPulseAnimation(uvria_CFESAgentHire_ms_pAgentsAvailableTable->pulso);
        uvria_CFEEffects_StopHorizontalPulseAnimation(este->informacoes->pulso);
        uvria_CFETable_SetEffectsInitialised(este->informacoes,false);
        uvria_CFETable_SetEffectsInitialised(uvria_CFESAgentHire_ms_pAgentsAvailableTable,false);
    }
}
typedef struct { uvria_letra nome[36]; int32_t preco; } uvria_Contrato_agente;
UVRIA_LAYOUT32(uvria_Contrato_agente,preco,0x48);
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(sAgentFlurryStrings) extern const uvria_letra *uvria_sAgentFlurryStrings[4];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t tipo,bool final,const uvria_letra *valor,const uvria_letra *evento);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_ZN17CManagerModeStats32CheckForMostExpensiveTransactionEP17THighStatInfoName17EHighStatNameType) extern void uvria_CManagerModeStats_CheckForMostExpensiveTransaction(void *estatisticas,const uvria_Contrato_agente *contrato,int32_t tipo);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(void *feitos,int32_t id,bool feito,bool avisa);
UVRIA_JOGO(_ZN11CCompAgents9HireAgentEP10TAgentInfo) extern void uvria_CCompAgents_HireAgent(void *agentes,uvria_Oferta_agente *oferta);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a,const char *nome);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t indice);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *torneio);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
/* _ZN13CFESAgentHire17HireAgentCallbackEiPv @00248db4
*/
bool uvria_CFESAgentHire_HireAgentCallback(int32_t escolha,void *dados)
{
    uvria_Oferta_agente *oferta=dados;
    if (escolha!=0) return false;
    if ((uint32_t)oferta->classe<4) uvria_FootballAnalytics_LogEvent_valor(0x51,false,uvria_sAgentFlurryStrings[oferta->classe],uvria_aEvents[0x51]);
    uvria_Contrato_agente contrato;
    size_t n=0;
    while (n+1<sizeof contrato.nome/sizeof contrato.nome[0] && oferta->nome[n]) ++n;
    if (oferta->nome[n]==0) uvria_xstrcpy(contrato.nome,oferta->nome);
    else { memcpy(contrato.nome,oferta->nome,n*sizeof contrato.nome[0]); contrato.nome[n]=0; }
    contrato.preco=uvria_CCompAgents_GetAgentPriceCredits(oferta);
    uvria_CManagerModeStats_CheckForMostExpensiveTransaction(uvria_MP_cMyProfile.estatisticas,&contrato,1);
    uvria_CProfileFeats_SetFeatComplete(uvria_MP_cMyProfile.feitos,0x1a,true,true);
    int32_t classe=oferta->classe;
    uvria_CCompAgents_HireAgent(uvria_CFESAgentHire_ms_pAgents,oferta); uvria_CSeason_Save(false,NULL);
    if (!uvria_MP_cMyProfile.primeiro_agente) {
        int32_t ano=uvria_CSeason_GetSeasonCount();
        int32_t rodada=uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(0));
        uvria_letra texto[256];
        uvria_xsprintf_c(texto,"Season %i, Domestic Week %i",ano+1,rodada);
        uvria_FootballAnalytics_LogEvent_valor(0x60,false,texto,uvria_aEvents[0x60]);
        uvria_MP_cMyProfile.primeiro_agente=true;
    }
    if (classe<3) { uvria_MC_bSearchJobs=true; uvria_FE_SetFlowStep(8); uvria_FE_FlowForward(); }
    else { uvria_CFESSingleTeamSelect_ms_eTSFlags=0x40; uvria_FE_ForwardToScreen(10,true,NULL,NULL); }
    return false;
}
