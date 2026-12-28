/* Estado da ajuda de pênaltis. */
#include "uvria_CHudComponent.h"
typedef struct { uint8_t desconhecido_0[7]; uint8_t time; uint8_t desconhecido_8[8 + UVRIA_PONTEIROS(1)]; int8_t jogador; } uvria_JogadorPenalti_2;
typedef struct {
    uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)];
    uvria_JogadorPenalti_2 *jogador;
    uint8_t desconhecido_8644[0x8a00-0x8644 + UVRIA_PONTEIROS(18)];
    int32_t fase,pronta;
    uint8_t desconhecido_8a08[0x8a38-0x8a08];
    int32_t espera,indice,time;
    uint8_t desconhecido_8a44[0x943c-0x8a44 + UVRIA_PONTEIROS(12)];
    int32_t cobrador;
} uvria_GamePenalti_2;
UVRIA_LAYOUT32(uvria_GamePenalti_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GamePenalti_2,espera,0x8a38);
UVRIA_LAYOUT32(uvria_GamePenalti_2,cobrador,0x943c);
typedef struct { uint8_t desconhecido_0[0x8a6c + UVRIA_PONTEIROS(6)]; bool vista[2]; } uvria_PerfilPenalti_2;
UVRIA_JOGO(tGame) extern uvria_GamePenalti_2 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilPenalti_2 uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z22XCTRL_GetButtonReleasei7EButton) extern bool uvria_XCTRL_GetButtonRelease(int32_t,int32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_PerfilPenalti_2 *);
UVRIA_JOGO(_ZN10CMyProfile24GetPlayedPenaltyTutorialEi) extern bool uvria_CMyProfile_GetPlayedPenaltyTutorial(uvria_PerfilPenalti_2 *,int32_t);
/* _ZN19CHudCompPenaltyHelp7ProcessEi @002808b4
*/
void uvria_CHudCompPenaltyHelp_Process(uvria_CHudComponent *este,int32_t jogador)
{
    (void)jogador;
    bool mostrar=false;
    if(!uvria_CGameLoop_IsPaused() && uvria_tGame.fase==5 && !uvria_NIS_Active(false) && uvria_tGame.pronta) {
        int32_t tipo=0;
        if(uvria_tGame.jogador->time==uvria_tGame.time)
            mostrar=uvria_tGame.jogador->jogador==uvria_tGame.cobrador;
        else
            mostrar=tipo=(uvria_tGame.jogador->jogador==0);
        if(!uvria_CMyProfile_GetPlayedPenaltyTutorial(&uvria_MP_cMyProfile,tipo) &&
            uvria_tGame.fase==5 && uvria_tGame.pronta==1 && uvria_tGame.espera<15) {
            este->vt->SetState(este,0,-1);
            return;
        }
    }
    este->vt->SetState(este,mostrar?2:0,-1);
    if(este->estado==2 && !uvria_XNET_bAreLinked) {
        int32_t tipo=uvria_tGame.jogador->time!=uvria_tGame.time && uvria_tGame.jogador->jogador==0;
        if(!uvria_CMyProfile_GetPlayedPenaltyTutorial(&uvria_MP_cMyProfile,tipo)) {
            uvria_CGameLoop_s_eDisplayHelp=1;
            uvria_MP_cMyProfile.vista[tipo]=true;
            (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        }
        if(uvria_CGameLoop_s_eDisplayHelp==-1) {
            if(uvria_XCTRL_GetButtonRelease(0,6)) uvria_CGameLoop_s_eDisplayHelp=1;
        } else {
            if(uvria_XCTRL_GetButtonRelease(0,7)) uvria_CGameLoop_s_eDisplayHelp=0;
        }
    }
}
