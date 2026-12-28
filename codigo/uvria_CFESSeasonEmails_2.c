/* Navegação e prévias das mensagens da temporada. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFE3DPlayer_2.h"
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_pEmailReaderE) extern uvria_CFEComponent *uvria_CFESSeasonEmails_ms_pEmailReader;
UVRIA_JOGO(_ZN16CFESSeasonEmails21ms_pEmailSubjectTableE) extern uvria_CFEComponent *uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
UVRIA_JOGO(_ZN16CFESSeasonEmails12ms_p3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFESSeasonEmails_ms_p3DPlayer;
UVRIA_JOGO(_ZN16CFESSeasonEmails19ms_tTeamKitTexturesE) extern uvria_KitTexturas_2 uvria_CFESSeasonEmails_ms_tTeamKitTextures;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_KitTexturas_2 *kit);
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN16CFESSeasonEmails4ExitEv @0024934c */
void uvria_CFESSeasonEmails_Exit(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_Exit(este);
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESSeasonEmails_ms_tTeamKitTextures);
    if(uvria_CFESSeasonEmails_ms_p3DPlayer) {
        uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFESSeasonEmails_ms_p3DPlayer));
        uvria_CFESSeasonEmails_ms_p3DPlayer=NULL;
    }
    if(uvria_CFESSeasonEmails_ms_pEmailReader) {
        uvria_CFESSeasonEmails_ms_pEmailReader->vt->destroi_e_apaga(uvria_CFESSeasonEmails_ms_pEmailReader);
        uvria_CFESSeasonEmails_ms_pEmailReader=NULL;
    }
    if(uvria_CFESSeasonEmails_ms_pEmailSubjectTable) {
        uvria_CFESSeasonEmails_ms_pEmailSubjectTable->vt->destroi_e_apaga(uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
        uvria_CFESSeasonEmails_ms_pEmailSubjectTable=NULL;
    }
}

UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t indice,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 tamanho,float atrito);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN14CFEEmailReader21GetCurrentEmailHeightEv) extern float uvria_CFEEmailReader_GetCurrentEmailHeight(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);

/* _ZN16CFESSeasonEmails15UpdateScrollersEv @00249800
*/
void uvria_CFESSeasonEmails_UpdateScrollers(uvria_CFEPanelScreen *este)
{
    uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,0,0);
    float x=uvria_CFEComponent_GetDrawX(uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
    float y=uvria_CFEComponent_GetDrawY(p);
    float w=uvria_CFEComponent_GetDrawW(uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
    float h=uvria_CFEComponent_GetDrawRect(p).altura;
    p=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,2,0);
    float x2=uvria_CFEComponent_GetDrawRect(p).x;
    float y2=uvria_CFEComponent_GetDrawRect(p).y;
    float w2=uvria_CFEComponent_GetDrawRect(p).largura;
    float h2=uvria_CFEComponent_GetDrawRect(p).altura;
    float tabela=uvria_CFEComponent_GetDrawH(uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
    uvria_CFEScreen *tela=&este->tela;
    uvria_CFEScreen_Scroller_SetScrollableArea(tela,0,x,y,w,tabela);
    uvria_CFEScreen_Scroller_SetTouchableArea(tela,0,x,y+20.0f,w,(h-20.0f)-2.0f);
    uvria_CFEScreen_Scroller_SetStyle(tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
    float altura=uvria_CFEEmailReader_GetCurrentEmailHeight(uvria_CFESSeasonEmails_ms_pEmailReader);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela,1,x2,y2,w2,h2<altura?altura:h2);
    uvria_CFEScreen_Scroller_SetTouchableArea(tela,1,x2,y2+2.0f,w2,h2-4.0f);
    uvria_CFEScreen_Scroller_SetStyle(tela,1,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
    uvria_CFEComponent *c=uvria_CFESSeasonEmails_ms_pEmailSubjectTable;
    uvria_CFEScroller *r=uvria_CFEScreen_Scroller_Get(tela,0);
    uvria_CFEComponent_SetScroller(c,r,tela);
    uvria_CFEComponent_Scroller_Process_Component(uvria_CFESSeasonEmails_ms_pEmailSubjectTable);
    c=uvria_CFESSeasonEmails_ms_pEmailReader;
    r=uvria_CFEScreen_Scroller_Get(tela,1);
    uvria_CFEComponent_SetScroller(c,r,tela);
    uvria_CFEComponent_Scroller_Process_Component(uvria_CFESSeasonEmails_ms_pEmailReader);
}
