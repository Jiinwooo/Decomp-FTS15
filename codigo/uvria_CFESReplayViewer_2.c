/* Tela de seleção dos replays locais do jogo. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ReplayContexto_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ReplayContexto_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN16CFESReplayViewer15ms_pReplayTableE) extern uvria_CFETable *uvria_CFESReplayViewer_ms_pReplayTable;
UVRIA_JOGO(_ZN16CFESReplayViewer14ms_pViewButtonE) extern uvria_CFEComponent *uvria_CFESReplayViewer_ms_pViewButton;
UVRIA_JOGO(_ZN16CFESReplayViewer16ms_pDeleteButtonE) extern uvria_CFEComponent *uvria_CFESReplayViewer_ms_pDeleteButton;
UVRIA_JOGO(_ZN16CFESReplayViewer9ms_iCountE) extern int32_t uvria_CFESReplayViewer_ms_iCount;
UVRIA_JOGO(_ZN16CFESReplayViewer18ms_bReplaysDeletedE) extern bool uvria_CFESReplayViewer_ms_bReplaysDeleted;
UVRIA_JOGO(_ZN7CReplay16s_bUploadProcessE) extern bool uvria_CReplay_s_bUploadProcess;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *,uint32_t,int32_t,int32_t,uvria_CXGSVector32x2,float);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *,uvria_CFEScroller *,uvria_CFEScreen *);
/* _ZN16CFESReplayViewer12InitScrollerEv @0023df10
*/
void uvria_CFESReplayViewer_InitScroller(uvria_CFEPanelScreen *este)
{
    uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,0,0);
    float altura=uvria_CFEComponent_GetDrawH(p);
    uvria_CFEComponent *t=&uvria_CFESReplayViewer_ms_pReplayTable->peca;
    float h=uvria_CFEComponent_GetDrawH(t);
    float y=uvria_CFEComponent_GetDrawY(t);
    if(!(uvria_CFEComponent_GetDrawH(p)<(h+y)+22.0f)) return;
    float max=uvria_CFEComponent_GetDrawH(t);
    uvria_CFEScreen_Scroller_Init(&este->tela,1);
    float x=uvria_CFEComponent_GetDrawX(t);
    y=uvria_CFEComponent_GetDrawY(t);
    float w=uvria_CFEComponent_GetDrawW(t);
    h=uvria_CFEComponent_GetDrawH(t);
    uvria_CFEScreen_Scroller_SetScrollableArea(&este->tela,0,x,y,w,h);
    altura-=28.0f;
    x=uvria_CFEComponent_GetDrawX(t);
    if(altura>max) altura=max;
    y=uvria_CFEComponent_GetDrawY(t);
    w=uvria_CFEComponent_GetDrawW(t);
    uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela,0,x,y,w,altura);
    uvria_CFEScreen_Scroller_SetStyle(&este->tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
    uvria_CFEScroller *r=uvria_CFEScreen_Scroller_Get(&este->tela,0);
    uvria_CFEComponent_SetScroller(t,r,&este->tela);
}
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *,int32_t,int32_t);
UVRIA_JOGO(_ZN16CFESReplayViewer9FindFilesEv) extern int32_t uvria_CFESReplayViewer_FindFiles(void);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN16CFESReplayViewer9InitTableEv) extern void uvria_CFESReplayViewer_InitTable(uvria_CFEPanelScreen *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
/* _ZN16CFESReplayViewer4InitEPvS0_ @0023d148
*/
void uvria_CFESReplayViewer_Init(uvria_CFEPanelScreen *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    uvria_CFEPanelScreen_AddPanel(este,15,1,7.0f);
    uvria_CFEPanelScreen_AddPanel(este,15,1,1.0f);
    uvria_CFETitle_Setup_id(este->tela.titulo,0x335,-1);
    (void)uvria_CFESReplayViewer_FindFiles();
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,0,0);
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x45d));
    if(uvria_CFESReplayViewer_ms_iCount<1) {
        uvria_CFESReplayViewer_ms_pReplayTable=NULL;
        uvria_CFESReplayViewer_ms_pDeleteButton=NULL;
        uvria_CFESReplayViewer_ms_pViewButton=NULL;
    } else {
        uvria_CFESReplayViewer_InitTable(este);
        uvria_CFESReplayViewer_InitScroller(este);
    }
    uvria_CFESReplayViewer_ms_bReplaysDeleted=false;
    uvria_CReplay_s_bUploadProcess=false;
}

/* Registro local do replay: metadados e os dois times, nome do arquivo ao final. */
#include "uvria_CTeam.h"
typedef struct {
    uint32_t desconhecido_0;
    int32_t data;
    int32_t times[2];
    uvria_CTeam equipe[2];
    uint8_t desconhecido_2200[0x2c58-0x2200];
    int32_t placar[2];
    uint8_t desconhecido_2c60[9],lado;
    uint8_t desconhecido_2c6a[0x3c7c-0x2c6a];
    char nome[256];
} uvria_ReplayInfo_2;
UVRIA_LAYOUT32(uvria_ReplayInfo_2,placar,0x2c58);
UVRIA_LAYOUT32(uvria_ReplayInfo_2,lado,0x2c69);
UVRIA_LAYOUT32(uvria_ReplayInfo_2,nome,0x3c7c);
UVRIA_TAMANHO32(uvria_ReplayInfo_2,0x3d7c);
UVRIA_JOGO(_ZN16CFESReplayViewer13s_pReplayInfoE) extern uvria_ReplayInfo_2 *uvria_CFESReplayViewer_s_pReplayInfo;
UVRIA_JOGO(_ZN16CFESReplayViewer13ms_bInitTableE) extern bool uvria_CFESReplayViewer_ms_bInitTable;
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t);
UVRIA_JOGO(_Z15MR_DeleteReplayPKc) extern void uvria_MR_DeleteReplay(const char *);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool,bool,bool);
extern int sprintf(char *,const char *,...);
/* _ZN16CFESReplayViewer26ReplayViewerDeleteCallbackEiPv @0023ebe8 : 0x23ecd8 é falha de canário de pilha, fora de execução normal.
*/
bool uvria_CFESReplayViewer_ReplayViewerDeleteCallback(int32_t resposta,void *dados)
{
    (void)dados;
    if(resposta==0) {
        int32_t i=uvria_CFESReplayViewer_ms_pReplayTable->selecao.y;
        uvria_SYSCORE_SetGameDirectory(2);
        char arquivo[256];
        sprintf(arquivo,"%s%s","DOCS:",uvria_CFESReplayViewer_s_pReplayInfo[i].nome);
        uvria_MR_DeleteReplay(arquivo);
        uvria_SYSCORE_SetGameDirectory(0);
        if(uvria_CFESReplayViewer_FindFiles()<1) uvria_FE_BackToScreen(true,false,true);
        uvria_CFESReplayViewer_ms_bInitTable=true;
        uvria_SYSCORE_SetGameDirectory(0);
    }
    return false;
}
typedef struct { int32_t segundo,minuto,hora,dia,mes,ano,semana,dia_ano,horario_verao; } uvria_ReplayData_2;
UVRIA_JOGO(localtime) extern uvria_ReplayData_2 *uvria_localtime(const intptr_t *instante);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z30XSYS_GetDateRegionFormatStringPwbiii) extern void uvria_XSYS_GetDateRegionFormatString(uvria_letra *,bool,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN16CFESReplayViewer30ReplayViewerCellDeleteCallbackEii @0023e4e0
*/
bool uvria_CFESReplayViewer_ReplayViewerCellDeleteCallback(int32_t coluna,int32_t linha)
{
    (void)coluna;
    uvria_ReplayInfo_2 *r=&uvria_CFESReplayViewer_s_pReplayInfo[linha];
    uint32_t lado=r->lado&1u;
    intptr_t instante=r->data;
    uvria_ReplayData_2 *data=uvria_localtime(&instante);
    uvria_letra a[16],b[16],dia[16],texto[256];
    uvria_xsprintf(a,uvria_CDataBase_GetTeamName(r->times[lado],0,true,-1));
    uvria_xsprintf(b,uvria_CDataBase_GetTeamName(r->times[lado^1u],0,true,-1));
    uvria_XSYS_GetDateRegionFormatString(dia,false,data->dia,data->mes+1,(data->ano+1900)%100);
    const uvria_letra *prefixo=uvria_FTSstring(0x15c);
    uvria_xsprintf_c(texto,"%s  %s %02i:%02i   %s %i-%i %s?",prefixo,dia,data->hora,data->minuto,a,r->placar[lado],r->placar[lado^1u],b);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESReplayViewer_ReplayViewerDeleteCallback,NULL,1,uvria_FTSstring(0x45d),texto,0,NULL,0,128,false);
    return false;
}

typedef struct { uint32_t tamanho,quantos; uvria_ReplayInfo_2 itens[3]; } uvria_ReplayArray_2;
UVRIA_LAYOUT32(uvria_ReplayArray_2,itens,8);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZTV16CFESReplayViewer) extern const void *const uvria_vt_CFESReplayViewer[];
static void libera_replays(void)
{
    if(uvria_CFESReplayViewer_s_pReplayInfo) {
        uvria_ReplayArray_2 *bloco=UVRIA_DONO_DE(uvria_CFESReplayViewer_s_pReplayInfo,uvria_ReplayArray_2,itens);
        for(uint32_t n=bloco->quantos;n>0;--n) {
            uvria_ReplayInfo_2 *r=&uvria_CFESReplayViewer_s_pReplayInfo[n-1];
            uvria_CTeam_destroi(&r->equipe[1]);
            uvria_CTeam_destroi(&r->equipe[0]);
        }
        uvria_apaga_vetor(bloco);
    }
}
static void apaga_componente_replay(uvria_CFEComponent **p)
{
    if(*p) { (*p)->vt->destroi_e_apaga(*p); *p=NULL; }
}
/* _ZN16CFESReplayViewerC1Ev @0023cfd8
*/
uvria_CFEPanelScreen *uvria_CFESReplayViewer_cria(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_cria(este);
    este->tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESReplayViewer+2);
    if(uvria_CFESReplayViewer_ms_pReplayTable) {
        uvria_CFEComponent *p=&uvria_CFESReplayViewer_ms_pReplayTable->peca;
        p->vt->destroi_e_apaga(p);
        uvria_CFESReplayViewer_ms_pReplayTable=NULL;
    }
    libera_replays();
    uvria_CFESReplayViewer_s_pReplayInfo=NULL;
    apaga_componente_replay(&uvria_CFESReplayViewer_ms_pViewButton);
    apaga_componente_replay(&uvria_CFESReplayViewer_ms_pDeleteButton);
    return este;
}
/* _ZN16CFESReplayViewer4ExitEv @0023ea3c
*/
void uvria_CFESReplayViewer_Exit(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_Exit(este);
    if(uvria_CFESReplayViewer_ms_pReplayTable) {
        uvria_CFEComponent *p=&uvria_CFESReplayViewer_ms_pReplayTable->peca;
        p->vt->destroi_e_apaga(p);
        uvria_CFESReplayViewer_ms_pReplayTable=NULL;
    }
    if(uvria_CFESReplayViewer_s_pReplayInfo) {
        libera_replays();
        uvria_CFESReplayViewer_s_pReplayInfo=NULL;
    }
}
