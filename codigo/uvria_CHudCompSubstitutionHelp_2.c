/* Desenho da dica de substituição. */
#include "uvria_CHudCompTutorialPopup.h"
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_TImageSubs_2;
UVRIA_TAMANHO32(uvria_TImageSubs_2,0x18);
typedef struct { uint8_t desconhecido_0[0x8a6f + UVRIA_PONTEIROS(6)]; bool vista; uint8_t desconhecido_8a70[0x8be4-0x8a70]; int32_t modo; } uvria_ProfileSubs_2;
UVRIA_JOGO(MP_cMyProfile) extern uvria_ProfileSubs_2 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageSubs_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_TImageSubs_2 *,float,float,float,float);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float,float,float,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff) extern void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *,bool,int32_t,int32_t,uvria_letra *,float,uvria_letra *,float,float);
/* _ZN24CHudCompSubstitutionHelp6RenderEv @00288b34
*/
void uvria_CHudCompSubstitutionHelp_Render(uvria_CHudCompTutorialPopup *este)
{
    if(uvria_CGameLoop_s_eDisplayHelp==0) uvria_CGameLoop_s_eDisplayHelp=-1;
    if(este->peca.estado!=UVRIA_HUD_VISIVEL || uvria_XNET_bAreLinked) return;
    if(uvria_CGameLoop_s_eDisplayHelp==-1) {
        uvria_TImageSubs_2 img;
        uvria_FETU_GetImage(&img,"penalty_help_button.png",false,-1,false,false);
        uvria_FEBU_RoundedBox_coordenadas(este->area.x,este->area.y,(float)img.largura,(float)img.altura,0xffffffffu,false,4.0f,15,1.0f,false,0xff000000u);
        uvria_FTS2D_DrawTexScale_imagem(&img,este->area.x,este->area.y-1.0f,(float)img.largura,(float)img.altura);
    } else {
        uvria_XGSColour_AddPercentileAlpha(0xff000000u,0.4f);
        uvria_XGSColour_AddPercentileAlpha(0xffffffffu,0.8f);
        float w=uvria_CContext_s_fViewportWidth-128.0f;
        int32_t modo=uvria_MP_cMyProfile.modo;
        float h=uvria_CContext_s_fViewportHeight-(modo==2?180.0f:modo==3?160.0f:200.0f);
        uvria_TRect r;
        uvria_XMATH_SetupRect(&r,(uvria_CContext_s_fViewportWidth-w)*0.5f,(uvria_CContext_s_fViewportHeight-h)*0.5f,w,h);
        uvria_letra titulo[256],corpo[256];
        uvria_xsprintf(titulo,uvria_FTSstring(0xa3a));
        uvria_xsprintf(corpo,uvria_FTSstring(0xa3b));
        uvria_CHudCompTutorialPopup_DrawTutorialBox(&este->peca,false,(int32_t)r.x,(int32_t)r.y,titulo,1.2f,corpo,1.0f,30.0f);
    }
}

#include "uvria_CTeam.h"
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado;
    uint8_t desconhecido_863d[0x8a00-0x863d + UVRIA_PONTEIROS(19)];
    int32_t fase,pronta;
    uint8_t desconhecido_8a08[0x8a38-0x8a08];
    int32_t espera;
    uint8_t desconhecido_8a3c[0x9204-0x8a3c + UVRIA_PONTEIROS(12)];
    bool ajuda;
} uvria_GameSubs_2;
UVRIA_LAYOUT32(uvria_GameSubs_2,lado,0x863c);
UVRIA_LAYOUT32(uvria_GameSubs_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GameSubs_2,ajuda,0x9204);
UVRIA_JOGO(tGame) extern uvria_GameSubs_2 uvria_tGame;
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfo(uvria_CTeam *,int32_t);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z22XCTRL_GetButtonReleasei7EButton) extern bool uvria_XCTRL_GetButtonRelease(int32_t,int32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_ProfileSubs_2 *);
/* _ZN24CHudCompSubstitutionHelp7ProcessEi @00288728
*/
void uvria_CHudCompSubstitutionHelp_Process(uvria_CHudCompTutorialPopup *este,int32_t jogador)
{
    (void)jogador;
    uvria_CHudComponent *c=&este->peca;
    uvria_CTeam *time=&uvria_tGame.times[uvria_tGame.lado];
    bool baixa=false;
    for(int32_t i=0;i<11;++i) {
        const uvria_TPlayerInfo *p=uvria_CTeam_GetPlayerInfo(time,i);
        baixa|=p->condicao<=0x7f70;
    }
    uint32_t fase=(uint32_t)uvria_tGame.fase-2u;
    int32_t estado=0;
    if(fase<7&&uvria_tGame.ajuda&&baixa&&((0x65u>>fase)&1u)&&uvria_tGame.pronta&&
       !uvria_CGameLoop_IsPaused()&&!uvria_NIS_Active(false)&&!uvria_MP_cMyProfile.vista) {
        if(uvria_tGame.espera<15) {c->vt->SetState(c,0,-1);return;}
        estado=2;
    }
    c->vt->SetState(c,estado,-1);
    if(c->estado==2&&!uvria_XNET_bAreLinked) {
        if(!uvria_MP_cMyProfile.vista) uvria_CGameLoop_s_eDisplayHelp=3;
        else if(uvria_CGameLoop_s_eDisplayHelp==-1) {
            if(uvria_XCTRL_GetButtonRelease(0,6)) uvria_CGameLoop_s_eDisplayHelp=3;
            return;
        }
        if(uvria_XCTRL_GetButtonRelease(0,7)) {
            uvria_CGameLoop_s_eDisplayHelp=0;uvria_MP_cMyProfile.vista=true;
            (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        }
    }
}
