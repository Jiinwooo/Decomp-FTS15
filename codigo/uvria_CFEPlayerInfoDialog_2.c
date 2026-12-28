/* Exibição e gerenciamento do jogador no diálogo. */
#include "uvria_CFEComponent.h"
#include "uvria_CFE3DPlayer_2.h"
UVRIA_JOGO(_ZTV19CFEPlayerInfoDialog) extern const void *const uvria_vt_CFEPlayerInfoDialog[];
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12ms_p3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFEPlayerInfoDialog_ms_p3DPlayer;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog20ms_tBuildKitTexturesE) extern uvria_KitTexturas_2 uvria_CFEPlayerInfoDialog_ms_tBuildKitTextures;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12ms_iKitTexIDE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iKitTexID;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog10ms_iTeamIDE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iTeamID;
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_KitTexturas_2 *kit);
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *este,int32_t indice,bool a);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);

/* _ZN19CFEPlayerInfoDialogD1Ev @001fde78
*/
uvria_CFEComponent *uvria_CFEPlayerInfoDialog_destroi(uvria_CFEComponent *este)
{
    este->vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEPlayerInfoDialog+2);
    if(uvria_CFEPlayerInfoDialog_ms_p3DPlayer) {
        uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFEPlayerInfoDialog_ms_p3DPlayer));
        uvria_CFEPlayerInfoDialog_ms_p3DPlayer=NULL;
    }
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFEPlayerInfoDialog_ms_tBuildKitTextures);
    if(uvria_CFEPlayerInfoDialog_ms_iKitTexID!=-1) {
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CFEPlayerInfoDialog_ms_iKitTexID,false);
        uvria_CFEPlayerInfoDialog_ms_iKitTexID=-1;
    }
    uvria_CFEPlayerInfoDialog_ms_iTeamID=-1;
    uvria_CFEComponent_destroi(este);
    return este;
}

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18ms_bRender3DPlayerE) extern bool uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog16ms_bTouchEnabledE) extern bool uvria_CFEPlayerInfoDialog_ms_bTouchEnabled;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN11CFE3DPlayer7ProcessEv) extern void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *p);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);

/* _ZN19CFEPlayerInfoDialog7ProcessEv @001ff6f4
*/
bool uvria_CFEPlayerInfoDialog_Process(uvria_CFEComponent *este)
{
    if(!este->desconhecido_1c[0]) return false;
    if(!uvria_CMessageBoxHandler_GetActive()) uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer=true;
    if(uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer && uvria_CFEPlayerInfoDialog_ms_p3DPlayer)
        uvria_CFE3DPlayer_Process(uvria_CFEPlayerInfoDialog_ms_p3DPlayer);
    if(uvria_CFEPlayerInfoDialog_ms_bTouchEnabled && uvria_CFETouchPointer_PressDown()) {
        uvria_TPoint p;
        uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&p);
        uvria_TRect r=uvria_CFEComponent_GetDrawRect(este);
        if((float)p.x>=r.x && (float)p.x<=r.x+r.largura*0.5f &&
           (float)p.y>=r.y && (float)p.y<=r.y+r.altura) {
            int32_t modo=uvria_CFEPlayerInfoDialog_ms_eMode;
            if(modo!=4 && modo!=2) uvria_CFEPlayerInfoDialog_ms_eMode=modo==0 ? 1 : 0;
        }
    }
    return true;
}

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern uvria_TPlayerInfo *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog22ms_Rendered3DThisFrameE) extern bool uvria_CFEPlayerInfoDialog_ms_Rendered3DThisFrame;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN11CFE3DPlayer8SetScaleEf) extern void uvria_CFE3DPlayer_SetScale(uvria_CFE3DPlayer_2 *este,float escala);
UVRIA_JOGO(_ZN11CFE3DPlayer6SetPosEffff) extern void uvria_CFE3DPlayer_SetPos(uvria_CFE3DPlayer_2 *este,float x,float y,float h,float w);
UVRIA_JOGO(_ZN11CFE3DPlayer6RenderEb) extern void uvria_CFE3DPlayer_Render(uvria_CFE3DPlayer_2 *este,bool retrato);

/* _ZN19CFEPlayerInfoDialog8Render3DEP5TRect @001fe3b8
*/
void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *este,uvria_TRect *r)
{
    uvria_CFEPlayerInfoDialog_ms_Rendered3DThisFrame=false;
    if(!este->desconhecido_1c[0] || !uvria_CFEPlayerInfoDialog_jogador ||
       !uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer || !uvria_CFEPlayerInfoDialog_ms_p3DPlayer) return;
    este->vt->SetW(este,r->largura);
    este->vt->SetH(este,r->altura);
    if(uvria_CFEComponent_s_fTransitionTime==0.0f) {
        uvria_CFE3DPlayer_SetScale(uvria_CFEPlayerInfoDialog_ms_p3DPlayer,r->altura/230.0f);
        uvria_CFE3DPlayer_SetPos(uvria_CFEPlayerInfoDialog_ms_p3DPlayer,r->x+r->largura*3.0f*0.25f,r->y+r->altura-8.0f,r->altura,72.0f);
        uvria_CFE3DPlayer_Render(uvria_CFEPlayerInfoDialog_ms_p3DPlayer,false);
        uvria_CFEPlayerInfoDialog_ms_Rendered3DThisFrame=true;
    }
}

typedef struct { uint8_t desconhecido_0[0x1c]; int32_t resolucao_uniforme; } uvria_GfxSpecDialog_2;
typedef struct { uint32_t desconhecido_0; uint8_t opcoes[32 + UVRIA_PONTEIROS(1)]; } uvria_TexOpcoesDialog_2;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_GfxSpecDialog_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_TexOpcoesDialog_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog15ms_pResultsInfoE) extern void *uvria_CFEPlayerInfoDialog_ms_pResultsInfo;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog16ms_iResultsIndexE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iResultsIndex;
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern void *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(void *time,uvria_KitTexturas_2 *kit,const void *opcoes,int32_t resolucao,int32_t mascara,bool a);
UVRIA_JOGO(_ZN11CFE3DPlayer4InitEiiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesb) extern void uvria_CFE3DPlayer_Init(uvria_CFE3DPlayer_2 *este,int32_t time,int32_t lado,uvria_TPlayerInfo *jogador,int32_t uniforme,uvria_KitTexturas_2 *kit,bool a);

/* _ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode @001fe0f0
*/
void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,uvria_KitTexturas_2 *texturas,void *stats,int32_t indice,int32_t modo)
{
    (void)este;(void)modo;
    void *t=uvria_CDataBase_GetTeamByID(time);
    uvria_CFEPlayerInfoDialog_ms_iTeamID=time;
    uvria_CFEPlayerInfoDialog_jogador=jogador;
    uvria_CFEPlayerInfoDialog_ms_iResultsIndex=indice;
    uvria_CFEPlayerInfoDialog_ms_pResultsInfo=stats;
    if(jogador->posicao==0) {
        if(uniforme==0) uniforme=2;
        else if(uniforme==1) uniforme=3;
    }
    if(!uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer) return;
    bool reserva=(uniforme&~2)==1;
    if(!texturas) {
        int32_t mascara=reserva ? (uniforme==3?12:4) : (uniforme==2?3:1);
        texturas=&uvria_CFEPlayerInfoDialog_ms_tBuildKitTextures;
        uvria_CGfxKits_FreeKitTeamTextures(texturas);
        uvria_CGfxKits_LoadKitTeamTextures(t,texturas,&uvria_g_tGlobalTexLoadOptions.opcoes,uvria_GFXSPEC_pSpecification->resolucao_uniforme/2,mascara,false);
    }
    uvria_CFE3DPlayer_Init(uvria_CFEPlayerInfoDialog_ms_p3DPlayer,time,reserva,jogador,uniforme,texturas,true);
}
