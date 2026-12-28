/* Tela de resultados do treinamento. */
#include "uvria_CFESCoachingResults.h"
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(uvria_CFEScreen *este);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este,int32_t grupo,bool final);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *este,uvria_TRect *area);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV19CFESCoachingResults) extern const void *const uvria_vt_CFESCoachingResults[];
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CPlayerDevelopment15FreeResultsInfoEv) extern void uvria_CPlayerDevelopment_FreeResultsInfo(void);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* _ZN19CFESCoachingResultsC2Ev @002678d8 */
uvria_CFESCoachingResults *uvria_CFESCoachingResults_cria(uvria_CFESCoachingResults *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESCoachingResults+2);
    este->dialogo=NULL; return este;
}
/* _ZN19CFESCoachingResults12InitHelpTextEv @00267f6c */
void uvria_CFESCoachingResults_InitHelpText(uvria_CFESCoachingResults *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(0x36),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
}
/* _ZN19CFESCoachingResults4ExitEv @00267fac */
void uvria_CFESCoachingResults_Exit(uvria_CFESCoachingResults *este)
{
    if (este->dialogo) { este->dialogo->vt->destroi_e_apaga(este->dialogo); este->dialogo=NULL; }
    if (este->resultados) { uvria_apaga_vetor(este->resultados); este->resultados=NULL; }
    if (este->painel) { este->painel->vt->destroi_e_apaga(este->painel); este->painel=NULL; }
    uvria_CFEPanelScreen_Exit(&este->tela); uvria_CPlayerDevelopment_FreeResultsInfo();
}
/* _ZN19CFESCoachingResultsD0Ev @0026858c */
void uvria_CFESCoachingResults_destroi_e_apaga(uvria_CFESCoachingResults *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN19CFESCoachingResults12IsFullscreenEv @0026859c */
bool uvria_CFESCoachingResults_IsFullscreen(const uvria_CFESCoachingResults *este)
{
    (void)este; return true;
}
UVRIA_JOGO(_ZN7CSeason9FireCoachEP10TCoachInfo) extern void uvria_CSeason_FireCoach(void *treinador);
UVRIA_JOGO(_ZN12CCompCoaches27GetCoachRenewalPriceCreditsEP10TCoachInfo) extern int32_t uvria_CCompCoaches_GetCoachRenewalPriceCredits(void *treinador);
UVRIA_JOGO(_ZN7CSeason18RenewCoachContractEP10TCoachInfo) extern void uvria_CSeason_RenewCoachContract(void *treinador);
UVRIA_JOGO(MP_cMyProfile) extern uint8_t uvria_MP_cMyProfile[1];
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
/* _ZN19CFESCoachingResults21RenewContractCallbackEiPv @002682e0
*/
bool uvria_CFESCoachingResults_RenewContractCallback(int32_t opcao,void *treinador)
{
    if (opcao!=0) uvria_CSeason_FireCoach(treinador);
    else {
        int32_t preco=uvria_CCompCoaches_GetCoachRenewalPriceCredits(treinador);
        if (uvria_CMyProfile_GetCredits(uvria_MP_cMyProfile)<preco) {
            uvria_CREDITS_ePurchaseTrigger=3;
            const uvria_letra *titulo=uvria_FTSstring(0x5d);
            const uvria_letra *mensagem=uvria_FTSstring(0x63d);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback,NULL,4,titulo,mensagem,0,NULL,0,128,false);
            return false;
        }
        uvria_CREDITS_eSpendTrigger=3; uvria_CCredits_SubtractCredits(preco); uvria_CSeason_RenewCoachContract(treinador);
    }
    uvria_FE_FlowForward(); return false;
}
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
/* _ZN19CFESCoachingResults8Render3DEv @002683e4 */
void uvria_CFESCoachingResults_Render3D(uvria_CFESCoachingResults *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera(&este->tela.tela);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    uvria_TRect area=uvria_CFEComponent_GetDrawRect(&painel->peca);
    if (este->dialogo && !uvria_CMessageBoxHandler_GetActive()) uvria_CFEPlayerInfoDialog_Render3D(este->dialogo,&area);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch,-1,true);
    if (este->dialogo && !uvria_CMessageBoxHandler_GetActive()) uvria_CFEPlayerInfoDialog_Render3DProps(este->dialogo);
}
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *este);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float x,float y,int32_t modo,float largura,float altura,const uvria_letra *texto);
/* _ZN19CFESCoachingResults6RenderEv @002684a4 */
void uvria_CFESCoachingResults_Render(uvria_CFESCoachingResults *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if (!este->sem_resultados) return;
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_FESU_SetFont(2);
    float x=uvria_CFEComponent_GetDrawX(&painel->peca); float w=uvria_CFEComponent_GetDrawW(&painel->peca);
    float y=uvria_CFEComponent_GetDrawY(&painel->peca); float h=uvria_CFEComponent_GetDrawH(&painel->peca);
    float largura=uvria_CFEComponent_GetDrawW(&painel->peca);
    const uvria_letra *texto=uvria_FTSstring(0xa4e);
    uvria_XGSFont_PrintWrapUnicode(x+w*0.5f,y+h*0.5f,2,largura,32.0f,texto);
}
