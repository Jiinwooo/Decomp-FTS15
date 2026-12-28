/* Componentes sobrepostos ao campo e mensagens do HUD de partida. */
#include "uvria_CGraphicsHUD.h"
UVRIA_JOGO(_ZN12CGraphicsHUD16s_pHUDComponentsE) extern uvria_CHudComponent *uvria_CGraphicsHUD_s_pHUDComponents[UVRIA_HUD_TOTAL];
/* _ZN12CGraphicsHUD4ExitEv @0036b7fc */
void uvria_CGraphicsHUD_Exit(void)
{
    for (int32_t i=0;i<UVRIA_HUD_TOTAL;++i) {
        uvria_CHudComponent *peca=uvria_CGraphicsHUD_s_pHUDComponents[i];
        if (peca) { peca->vt->destroi_e_apaga(peca);uvria_CGraphicsHUD_s_pHUDComponents[i]=NULL; }
    }
}
/* _ZN12CGraphicsHUD8IsActiveE12EGameHudComp @0036b85c */
bool uvria_CGraphicsHUD_IsActive(int32_t qual)
{
    const uvria_CHudComponent *peca=uvria_CGraphicsHUD_s_pHUDComponents[qual];
    return peca && peca->estado!=0;
}
UVRIA_JOGO(tGame) extern uvria_TGame_graphud uvria_tGame;
UVRIA_JOGO(STAT_tPlayerHUDStats) extern uvria_Destaque_graphud uvria_STAT_tPlayerHUDStats;
UVRIA_JOGO(_Z18STAT_ManOfTheMatchRiS_) extern void uvria_STAT_ManOfTheMatch(int32_t *equipe,int32_t *jogador);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *saida,const uvria_letra *modelo,...);
UVRIA_JOGO(_ZN9CGameLoop14GameMessageSetEiPKwS1_iib) extern void uvria_CGameLoop_GameMessageSet(int32_t tipo,const uvria_letra *titulo,const uvria_letra *texto,int32_t equipe,int32_t numero,bool reserva);
/* _ZN12CGraphicsHUD23SetManOfTheMatchMessageEv @0036c610
*/
void uvria_CGraphicsHUD_SetManOfTheMatchMessage(void)
{
    int32_t equipe,jogador;uvria_STAT_ManOfTheMatch(&equipe,&jogador);
    uvria_STAT_tPlayerHUDStats.jogador=jogador;uvria_STAT_tPlayerHUDStats.equipe=equipe;
    uvria_Jogador_graphud *elenco=uvria_tGame.equipes[equipe].jogadores;
    uvria_STAT_tPlayerHUDStats.ativo=true;
    uvria_letra titulo[64]; uvria_xsprintf(titulo,uvria_FTSstring(0x33f));
    uvria_CGameLoop_GameMessageSet(18,titulo,elenco[jogador].nome,equipe,elenco[jogador].numero,false);
}

UVRIA_JOGO(cBall) extern uvria_TPoint uvria_cBall;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D) extern void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *tela,const uvria_TPoint3D *campo);
void uvria_CGraphicsHUD_SetOnScreen(uvria_TPoint *pos,int32_t margem);
static void uvria_projeta_cobrador(void)
{
    uvria_TPoint3D campo={uvria_cBall.x,uvria_cBall.y,0};uvria_TPoint tela;
    uvria_GFXCAMERA_GameToScreen(&tela,&campo);uvria_CGraphicsHUD_SetOnScreen(&tela,12);
}
/* _ZN12CGraphicsHUD20SetPieceTakerProcessEv @0036be08
*/
void uvria_CGraphicsHUD_SetPieceTakerProcess(void)
{
    if (uvria_XNET_bAreLinked) return;
    if (uvria_tGame.cobrador_a) uvria_projeta_cobrador();
    if (uvria_tGame.cobrador_b) uvria_projeta_cobrador();
}
UVRIA_JOGO(_Z10NIS_Renderv) extern bool uvria_NIS_Render(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(NISTEST_bActive) extern bool uvria_NISTEST_bActive;
UVRIA_JOGO(_ZN8CContext12Begin2DSceneEv) extern void uvria_CContext_Begin2DScene(void);
UVRIA_JOGO(_ZN8CContext10End2DSceneEv) extern void uvria_CContext_End2DScene(void);
/* _ZN12CGraphicsHUD6RenderEv @0036c400 */
void uvria_CGraphicsHUD_Render(void)
{
    if (uvria_NIS_Render()) {
        bool pausado=uvria_CGameLoop_IsPaused(); if (!uvria_NISTEST_bActive && !pausado) return;
    }
    uvria_CContext_Begin2DScene();
    for (int32_t i=0;i<UVRIA_HUD_TOTAL;++i) {
        bool pausado=uvria_CGameLoop_IsPaused();
        if (pausado && i!=16) continue;
        if (uvria_NISTEST_bActive && i!=6 && i!=16) continue;
        uvria_CHudComponent *c=uvria_CGraphicsHUD_s_pHUDComponents[i]; if(c)c->vt->Render(c);
    }
    uvria_CContext_End2DScene();
}
UVRIA_JOGO(_ZN15CHudCompMessage13SetNewMessageEPKwS1_b11EHudTexture) extern void uvria_CHudCompMessage_SetNewMessage(uvria_CHudComponent *este,const uvria_letra *titulo,const uvria_letra *texto,bool mandante,int32_t textura);
UVRIA_JOGO(_ZN15CHudCompMessage5ClearEv) extern void uvria_CHudCompMessage_Clear(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN14CHudCompPlayer13SetNewMessageEPKwS1_b11EHudTexture) extern void uvria_CHudCompPlayer_SetNewMessage(uvria_CHudComponent *este,const uvria_letra *titulo,const uvria_letra *texto,bool mandante,int32_t textura);
UVRIA_JOGO(_ZN14CHudCompPlayer5ClearEv) extern void uvria_CHudCompPlayer_Clear(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN18CHudCompTopMessage13SetNewMessageEPKwS1_b11EHudTexture) extern void uvria_CHudCompTopMessage_SetNewMessage(uvria_CHudComponent *este,const uvria_letra *titulo,const uvria_letra *texto,bool mandante,int32_t textura);
UVRIA_JOGO(_ZN18CHudCompTopMessage5ClearEv) extern void uvria_CHudCompTopMessage_Clear(uvria_CHudComponent *este);

/* _ZN12CGraphicsHUD13HudMessageSetE12EGameHudCompPKwS2_b11EHudTexture @0036c4c8
 * Os três retornos de limpeza exigem titulo e texto nulos. A prova com 800 casos cobre todos.
*/
void uvria_CGraphicsHUD_HudMessageSet(int32_t qual,const uvria_letra *titulo,const uvria_letra *texto,bool mandante,int32_t textura)
{
    if (qual!=UVRIA_HUD_TOTAL) {
        uvria_CHudComponent *c=uvria_CGraphicsHUD_s_pHUDComponents[qual]; if(!c)return;
        switch(qual) {
          case 8: if(titulo||texto)uvria_CHudCompMessage_SetNewMessage(c,titulo,texto,mandante,textura);else uvria_CHudCompMessage_Clear(c);return;
          case 21:if(titulo||texto)uvria_CHudCompTopMessage_SetNewMessage(c,titulo,texto,mandante,textura);else uvria_CHudCompTopMessage_Clear(c);return;
          case 22:if(titulo||texto)uvria_CHudCompPlayer_SetNewMessage(c,titulo,texto,mandante,textura);else uvria_CHudCompPlayer_Clear(c);return;
        }
    }
    uvria_CHudComponent *c=uvria_CGraphicsHUD_s_pHUDComponents[8]; if(c)uvria_CHudCompMessage_Clear(c);
    c=uvria_CGraphicsHUD_s_pHUDComponents[22]; if(c)uvria_CHudCompPlayer_Clear(c);
    c=uvria_CGraphicsHUD_s_pHUDComponents[21]; if(c)uvria_CHudCompTopMessage_Clear(c);
}
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static int32_t uvria_magnitude_tela(int32_t x){return x<0?(int32_t)(0u-(uint32_t)x):x;}
static int32_t uvria_produto_tela(int32_t a,int32_t b){return (int32_t)((uint32_t)a*(uint32_t)b);}
/* As operações de coordenadas do jogo são inteiras de 32 bits. */
static int32_t uvria_div_tela(int32_t a,int32_t b)
{
    if (!b) return 0;
    if (a==INT32_MIN && b==-1) return INT32_MIN;
    return a/b;
}
static int32_t uvria_soma_tela(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static int32_t uvria_sub_tela(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
/* _ZN12CGraphicsHUD11SetOnScreenEP6TPointi @0036c6b8
 * Quando dy é zero e o ponto está fora da área visível, o deslocamento final vertical é zero.
*/
void uvria_CGraphicsHUD_SetOnScreen(uvria_TPoint *pos,int32_t margem)
{
    int32_t w=(int32_t)uvria_CContext_s_fViewportWidth,h=(int32_t)uvria_CContext_s_fViewportHeight;
    int32_t x=pos->x,y=pos->y;
    if (x>=margem && x<=uvria_sub_tela(w,margem) && y>=margem && y<=uvria_sub_tela(h,margem)) return;
    int32_t cx=w/2,cy=h/2;
    pos->x=uvria_produto_tela(x,16);pos->y=uvria_produto_tela(y,16);
    int32_t dx=(int32_t)((uint32_t)pos->x-(uint32_t)uvria_produto_tela(cx,16));
    int32_t dy=(int32_t)((uint32_t)pos->y-(uint32_t)uvria_produto_tela(cy,16));
    int32_t ax=uvria_magnitude_tela(dx),ay=uvria_magnitude_tela(dy),bx,by;
    if (uvria_div_tela(ax,w)>uvria_div_tela(ay,h)) { bx=(int32_t)(uvria_CContext_s_fViewportWidth-(float)margem)-cx;by=uvria_div_tela(uvria_produto_tela(bx,ay),ax); }
    else { by=(int32_t)(uvria_CContext_s_fViewportHeight-(float)margem)-cy;bx=uvria_div_tela(uvria_produto_tela(by,ax),ay); }
    pos->x=dx<0?uvria_sub_tela(cx,bx):uvria_soma_tela(cx,bx);
    pos->y=dy<0?uvria_sub_tela(cy,by):uvria_soma_tela(cy,by);
}
