/* Controle de dicas nas cobranças de bola parada. */
#include "uvria_CHudCompSetPieceHelp.h"
typedef struct { uint8_t desconhecido_0[7]; uint8_t time; uint8_t desconhecido_8[8 + UVRIA_PONTEIROS(1)]; int8_t jogador; } uvria_JogadorCobranca_2;
typedef struct {
    uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)];
    uvria_JogadorCobranca_2 *jogador;
    uint8_t desconhecido_8644[0x8a00-0x8644 + UVRIA_PONTEIROS(18)];
    int32_t fase, pronta;
    uint8_t desconhecido_8a08[0x8a38-0x8a08];
    int32_t espera, indice, time;
} uvria_TGameCobranca_2;
UVRIA_LAYOUT32(uvria_TGameCobranca_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_TGameCobranca_2,espera,0x8a38);
typedef struct { uint8_t desconhecido_0[0x8a6e + UVRIA_PONTEIROS(6)]; bool vista; uint8_t desconhecido_8a6f[0x8be4-0x8a6f]; int32_t modo; } uvria_PerfilCobranca_2;
UVRIA_JOGO(tGame) extern uvria_TGameCobranca_2 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilCobranca_2 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z22XCTRL_GetButtonReleasei7EButton) extern bool uvria_XCTRL_GetButtonRelease(int32_t jogador,int32_t botao);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_PerfilCobranca_2 *este);

/* _ZN20CHudCompSetPieceHelp7ProcessEi @00285e6c
*/
void uvria_CHudCompSetPieceHelp_Process(uvria_CHudCompSetPieceHelp *este,int32_t jogador)
{
    (void)jogador;
    uvria_CHudComponent *p=&este->ajuda.peca;
    uint32_t fase=(uint32_t)uvria_tGame.fase-2u;
    if(fase<7 && ((0x65u>>fase)&1u) && uvria_tGame.pronta && !uvria_CGameLoop_IsPaused() && !uvria_NIS_Active(false)) {
        if(uvria_tGame.jogador->time!=uvria_tGame.time || uvria_tGame.jogador->jogador!=uvria_tGame.indice || uvria_MP_cMyProfile.vista) {
            p->vt->SetState(p,0,-1);
            este->quadros=0;
        } else if(uvria_tGame.espera<15) {
            p->vt->SetState(p,0,-1);
            este->quadros=0;
            return;
        } else p->vt->SetState(p,2,-1);
    } else p->vt->SetState(p,0,-1);
    if(p->estado==2 && !uvria_XNET_bAreLinked) {
        ++este->quadros;
        if(!uvria_MP_cMyProfile.vista) uvria_CGameLoop_s_eDisplayHelp=2;
        if(este->quadros>30) {
            if(uvria_CGameLoop_s_eDisplayHelp!=-1) {
                if(uvria_XCTRL_GetButtonRelease(0,7)) {
                    uvria_CGameLoop_s_eDisplayHelp=0;
                    uvria_MP_cMyProfile.vista=true;
                    (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
                }
            } else if(uvria_XCTRL_GetButtonRelease(0,6)) uvria_CGameLoop_s_eDisplayHelp=2;
        }
    }
}

typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_ImagemCobranca_2;
UVRIA_TAMANHO32(uvria_ImagemCobranca_2,0x18);
UVRIA_LAYOUT32(uvria_ImagemCobranca_2,largura,0x10);
UVRIA_LAYOUT32(uvria_PerfilCobranca_2,modo,0x8be4);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_ImagemCobranca_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_ImagemCobranca_2 *,float,float,float,float);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int32_t uvria_xsnprintf(uvria_letra *,unsigned,const uvria_letra *,...);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff) extern void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *,bool,int32_t,int32_t,uvria_letra *,float,uvria_letra *,float,float);

