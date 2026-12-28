/* Busca de jogadores para transferências. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CMyProfile.h"
typedef struct uvria_ControleTransfer_2 uvria_ControleTransfer_2;
typedef struct { void (*destroi)(uvria_ControleTransfer_2 *); void (*destroi_e_apaga)(uvria_ControleTransfer_2 *); bool (*Process)(uvria_ControleTransfer_2 *); } uvria_ControleTransfer_vt_2;
struct uvria_ControleTransfer_2 { const uvria_ControleTransfer_vt_2 *vt; };
typedef struct { uvria_CFEPanelScreen tela; uvria_ControleTransfer_2 *controles[7]; } uvria_BuscaTransfer_2;
UVRIA_LAYOUT32(uvria_BuscaTransfer_2,controles,0xec);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoTransfer_2;
typedef struct { int32_t tipo,posicao,desconhecido_8,idademin,idademax,notamin,notamax,liga,equipe; uvria_letra nome[20]; } uvria_CriterioTransfer_2;
UVRIA_LAYOUT32(uvria_CriterioTransfer_2,nome,0x24);
UVRIA_TAMANHO32(uvria_CriterioTransfer_2,0x4c);
typedef struct { int32_t id,time; uint8_t desconhecido_8[0x34-8]; } uvria_ResultadoTransfer_2;
typedef struct { uvria_ResultadoTransfer_2 *resultados; int32_t estado,total; bool vazio; uint8_t desconhecido_d[3]; int32_t progresso; } uvria_InfoTransfer_2;
UVRIA_LAYOUT32(uvria_InfoTransfer_2,progresso,0x10);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoTransfer_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_CriterioTransfer_2 uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_ZN10CTransfers25ms_tAsyncPlayerSearchInfoE) extern uvria_InfoTransfer_2 uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
UVRIA_JOGO(_ZN19CFESTransfersSearch20ms_pPlayerSearchInfoE) extern uvria_InfoTransfer_2 *uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
UVRIA_JOGO(_ZN19CFESTransfersSearch8ms_pTeamE) extern void *uvria_CFESTransfersSearch_ms_pTeam;
UVRIA_JOGO(_ZN19CFESTransfersSearch12ms_pJobQueueE) extern void *uvria_CFESTransfersSearch_ms_pJobQueue;
UVRIA_JOGO(g_pPlayerSearchSort) extern void *uvria_g_pPlayerSearchSort;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern void *uvria_CXGSJobQueue_destroi(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN19CFESTransfersSearch20InitSearchComponentsEv) extern void uvria_CFESTransfersSearch_InitSearchComponents(uvria_BuscaTransfer_2 *);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN19CFESTransfersSearch4ExitEv @002609ec
*/
void uvria_CFESTransfersSearch_Exit(uvria_BuscaTransfer_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    for(int32_t i=0;i<7;++i) if(este->controles[i]) {
        este->controles[i]->vt->destroi_e_apaga(este->controles[i]);
        este->controles[i]=NULL;
    }
    uvria_InfoTransfer_2 *info=uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
    if(info && info->resultados) {
        uvria_apaga_vetor(info->resultados);
        info->resultados=NULL;
        uvria_g_pPlayerSearchSort=NULL;
    }
    if(uvria_CFESTransfersSearch_ms_pJobQueue) {
        uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CFESTransfersSearch_ms_pJobQueue));
        uvria_CFESTransfersSearch_ms_pJobQueue=NULL;
    }
}
/* _ZN19CFESTransfersSearch4InitEPvS0_ @0026017c
*/
void uvria_CFESTransfersSearch_Init(uvria_BuscaTransfer_2 *este,void *time,void *ignorado)
{
    (void)ignorado;
    if(uvria_CContext_ms_pThis->direcao==2) {
        uvria_CTransfers_ms_tSearchCriteria.equipe=-2;
        uvria_xstrcpy(uvria_CTransfers_ms_tSearchCriteria.nome,u"");
        return;
    }
    uvria_CFESTransfersSearch_ms_pTeam=time;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x684,-1);
    uvria_CFEPanelScreen_AddPanel(&este->tela,3,3,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,12,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,4,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);
    const int32_t colunas[]={0,0,0,2,2,2,3},linhas[]={0,1,2,0,1,2,2},titulos[]={0x19b,0xa77,0x8e7,0x295,0x244,0xbd,0x887};
    for(int32_t i=0;i<7;++i) {
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,colunas[i],linhas[i]);
        uvria_CFEPanel_SetTitle(painel,uvria_FTSstring(titulos[i]));
    }
    uvria_CFESTransfersSearch_InitSearchComponents(este);
    uvria_CFESTransfersSearch_ms_pPlayerSearchInfo=&uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
    if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x400u)) {
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x400u);
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        const uvria_letra *titulo=uvria_FTSstring(0x68d);
        const uvria_letra *msg=uvria_FTSstring(0xa4c);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,msg,0,NULL,0,128,false);
    }
}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *,bool,bool,void (*)(void *),void *);
void uvria_CFESTransfersSearch_RenderPanelBackgrounds(void *);
UVRIA_JOGO(_ZN18CFEHelpTextManager6EnableEb) extern void uvria_CFEHelpTextManager_Enable(uvria_CFEHelpTextManager *,bool);
/* _ZN19CFESTransfersSearch6RenderEv @0026124c
*/
void uvria_CFESTransfersSearch_Render(uvria_CFEPanelScreen *este)
{
    uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,2,2);
    float x=uvria_CFEComponent_GetDrawX(p),y=uvria_CFEComponent_GetDrawY(p),w=uvria_CFEComponent_GetDrawW(p),h=uvria_CFEComponent_GetDrawH(p);
    uvria_FTS2D_DrawRectCol(x,y,w,h,0xff000000u);
    uvria_CFEPanelScreen_Render(este,true,false,uvria_CFESTransfersSearch_RenderPanelBackgrounds,este);
    uvria_CFEHelpTextManager_Enable(este->tela.ajuda,false);
    if((uvria_CFESTransfersSearch_ms_pPlayerSearchInfo->estado|2)==2)
        uvria_CFEHelpTextManager_Enable(este->tela.ajuda,true);
}
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t,bool,void *,void *);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN19CFESTransfersSearch17NoResultsCallbackEiPv) extern bool uvria_CFESTransfersSearch_NoResultsCallback(int32_t,void *);
UVRIA_JOGO(_ZN19CFESTransfersSearch22TooManyResultsCallbackEiPv) extern bool uvria_CFESTransfersSearch_TooManyResultsCallback(int32_t,void *);
/* _ZN19CFESTransfersSearch16SearchFinishedCBEv @00260c0c
*/
void uvria_CFESTransfersSearch_SearchFinishedCB(void)
{
    uvria_InfoTransfer_2 *info=uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
    uvria_letra texto[256];
    const uvria_letra *titulo;
    bool (*cb)(int32_t,void *);
    if(!info->vazio) {
        if(info->total<500) { uvria_FE_ForwardToScreen(0x3a,true,uvria_CFESTransfersSearch_ms_pTeam,NULL); return; }
        uvria_xsprintf(texto,uvria_FTSstring(0x936),500);
        titulo=uvria_FTSstring(0x68d);
        cb=uvria_CFESTransfersSearch_TooManyResultsCallback;
    } else {
        uvria_xsprintf(texto,uvria_FTSstring(uvria_CTransfers_ms_tSearchCriteria.tipo==1?0x745:0x68e));
        titulo=uvria_FTSstring(0x684);
        cb=uvria_CFESTransfersSearch_NoResultsCallback;
    }
    uvria_CMessageBoxHandler_NewMessageBox(cb,NULL,0,titulo,texto,0,NULL,0,128,false);
}

UVRIA_JOGO(_ZN26CFETransferSearchSelection12GetSelectionEv) extern int32_t uvria_CFETransferSearchSelection_GetSelection(uvria_ControleTransfer_2 *);
UVRIA_JOGO(_ZN23CFETransferSearchMinMax6GetMinEv) extern int32_t uvria_CFETransferSearchMinMax_GetMin(uvria_ControleTransfer_2 *);
UVRIA_JOGO(_ZN23CFETransferSearchMinMax6GetMaxEv) extern int32_t uvria_CFETransferSearchMinMax_GetMax(uvria_ControleTransfer_2 *);
UVRIA_JOGO(_ZN19CFESTransfersSearch12PlayerNameCBEiPv) extern bool uvria_CFESTransfersSearch_PlayerNameCB(int32_t,void *);
UVRIA_JOGO(_ZN17CFEKeyboardDialog4InitEP11CMessageBox) extern void uvria_CFEKeyboardDialog_Init(void *);
UVRIA_JOGO(_ZN17CFEKeyboardDialog8ShutdownEv) extern void uvria_CFEKeyboardDialog_Shutdown(void);
UVRIA_JOGO(_ZN17CFEKeyboardDialog6RenderEPv) extern void uvria_CFEKeyboardDialog_Render(void *);
UVRIA_JOGO(_ZN17CFEKeyboardDialog7ProcessEv) extern int32_t uvria_CFEKeyboardDialog_Process(void);
UVRIA_JOGO(_ZN17CFEKeyboardDialog13SetupKeyboardEPKwS1_i13EKeyboardType) extern void uvria_CFEKeyboardDialog_SetupKeyboard(const uvria_letra *,const uvria_letra *,int32_t,int32_t);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*)(int32_t,void *),void *,void (*)(void *),void (*)(void),void (*)(void *),int32_t (*)(void),const uvria_letra *,int32_t,bool);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern uint32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
/* _ZN19CFESTransfersSearch15ProcessCriteriaEv @00261004
*/
void uvria_CFESTransfersSearch_ProcessCriteria(uvria_BuscaTransfer_2 *este)
{
    uvria_ControleTransfer_2 **c=este->controles;
    if(c[0]->vt->Process(c[0])) uvria_CTransfers_ms_tSearchCriteria.posicao=uvria_CFETransferSearchSelection_GetSelection(c[0]);
    if(c[1]->vt->Process(c[1])) uvria_CTransfers_ms_tSearchCriteria.tipo=uvria_CFETransferSearchSelection_GetSelection(c[1]);
    if(c[2]->vt->Process(c[2])) uvria_CTransfers_ms_tSearchCriteria.liga=uvria_CFETransferSearchSelection_GetSelection(c[2]);
    if(c[3]->vt->Process(c[3])) {
        uvria_CTransfers_ms_tSearchCriteria.notamin=uvria_CFETransferSearchMinMax_GetMin(c[3]);
        uvria_CTransfers_ms_tSearchCriteria.notamax=uvria_CFETransferSearchMinMax_GetMax(c[3]);
    }
    if(c[4]->vt->Process(c[4])) {
        uvria_CTransfers_ms_tSearchCriteria.idademin=uvria_CFETransferSearchMinMax_GetMin(c[4]);
        uvria_CTransfers_ms_tSearchCriteria.idademax=uvria_CFETransferSearchMinMax_GetMax(c[4]);
    }
    if(c[5]->vt->Process(c[5])) {
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSearch_PlayerNameCB,NULL,uvria_CFEKeyboardDialog_Init,uvria_CFEKeyboardDialog_Shutdown,uvria_CFEKeyboardDialog_Render,uvria_CFEKeyboardDialog_Process,uvria_FTSstring(0x983),1,true);
        uvria_CFEKeyboardDialog_SetupKeyboard(uvria_FTSstring(0x983),NULL,17,0);
    }
    if(c[6]->vt->Process(c[6])) {
        uvria_CFESSingleTeamSelect_ms_eTSFlags=0x27u;
        uvria_FE_ForwardToScreen(10,true,NULL,NULL);
    }
}
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZN16CFELoadingDialog10SetPercentEf) extern void uvria_CFELoadingDialog_SetPercent(float);
UVRIA_JOGO(_ZN16CFELoadingDialog7ProcessEv) extern void uvria_CFELoadingDialog_Process(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *,int32_t,const uvria_letra *);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool,bool,bool);
UVRIA_JOGO(_ZN19CFESTransfersSearch6SearchEv) extern void uvria_CFESTransfersSearch_Search(void);
/* _ZN19CFESTransfersSearch7ProcessEv @00260ebc
*/
void uvria_CFESTransfersSearch_Process(uvria_BuscaTransfer_2 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    uvria_CFESTransfersSearch_ProcessCriteria(este);
    uvria_InfoTransfer_2 *info=uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
    if(info->estado==2) { info->estado=0; return; }
    if(info->estado==1) { uvria_CFELoadingDialog_SetPercent((float)info->progresso); uvria_CFELoadingDialog_Process(); return; }
    if(info->estado==0) {
        uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_UpdateText(ajuda,1,uvria_FTSstring(0x34));
        ajuda=este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_UpdateText(ajuda,0,uvria_FTSstring(0x66d));
        int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
        if(acao==6) {
            const uvria_letra *titulo=uvria_FTSstring(0x68d);
            const uvria_letra *msg=uvria_FTSstring(0xa4c);
            uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,msg,0,NULL,0,128,false);
        } else if(acao==1) uvria_FE_BackToScreen(true,false,true);
        else if(acao==0) uvria_CFESTransfersSearch_Search();
    }
}

/* _ZN19CFESTransfersSearch22RenderPanelBackgroundsEPv @00261320 */
void uvria_CFESTransfersSearch_RenderPanelBackgrounds(void *dados)
{
    if(!dados) return;
    uvria_CFEPanelScreen *t=dados;
    static const int32_t colunas[7]={0,0,0,2,2,2,3};
    static const int32_t linhas[7]={0,1,2,0,1,2,2};
    for(int32_t i=0;i<7;++i) {
        uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(t,colunas[i],linhas[i]);
        float x=uvria_CFEComponent_GetDrawX(p);
        float y=uvria_CFEComponent_GetDrawY(p);
        float w=uvria_CFEComponent_GetDrawW(p);
        float h=uvria_CFEComponent_GetDrawH(p);
        uvria_FTS2D_DrawRectCol(x+1.0f,y+1.0f,w-2.0f,h-2.0f,0x6e0a0a0au);
    }
}
