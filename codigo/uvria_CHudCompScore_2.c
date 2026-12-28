/* Visibilidade e suavização da opacidade do placar. */
#include "uvria_CHudCompScore.h"
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_0[0x8aac + UVRIA_PONTEIROS(93)]; bool penaltis; uint8_t desconhecido_8aad[0x91dc-0x8aad + UVRIA_PONTEIROS(12)]; int32_t estado; } uvria_GameScore_2;
UVRIA_LAYOUT32(uvria_GameScore_2,estado,0x91dc);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_MatchScore_2;
typedef struct { uint8_t desconhecido_0[0x8bfc + UVRIA_PONTEIROS(6)]; int32_t placar; } uvria_ProfileScore_2;
UVRIA_JOGO(tGame) extern uvria_GameScore_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchScore_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_ProfileScore_2 uvria_MP_cMyProfile;
UVRIA_JOGO(cBall) extern uvria_TPoint3D uvria_cBall;
UVRIA_JOGO(_ZN12CGraphicsHUD18s_vPlayerMarkerPosE) extern uvria_TPoint uvria_CGraphicsHUD_s_vPlayerMarkerPos[4];
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D) extern void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *ponto,uvria_TPoint3D *posicao);
/* _ZN13CHudCompScore7ProcessEi @002851fc
*/
void uvria_CHudCompScore_Process(uvria_CHudCompScore *este,int32_t jogador)
{
    (void)jogador;
    bool replay=uvria_CReplay_Playing();
    if(uvria_MR_bReplayViewer || replay || uvria_CGameLoop_IsPaused() ||
       uvria_CMatchSetup_ms_tInfo.modo==7 || uvria_tGame.penaltis ||
       uvria_NIS_Active(true) || uvria_NIS_QueueCount()>0 || !uvria_MP_cMyProfile.placar) {
        este->peca.vt->SetState(&este->peca,UVRIA_HUD_ESCONDIDO,-1);
        return;
    }
    este->peca.vt->SetState(&este->peca,UVRIA_HUD_VISIVEL,-1);
    uvria_TPoint ponto;
    uvria_GFXCAMERA_GameToScreen(&ponto,&uvria_cBall);
    if(uvria_tGame.estado<1) ponto.x-=26;
    float alvo=1.0f;
    if((ponto.x<=169 && ponto.y<30) || (uvria_CGraphicsHUD_s_vPlayerMarkerPos[0].x<220 && uvria_CGraphicsHUD_s_vPlayerMarkerPos[0].y<30)) alvo=0.1f;
    if(este->alfa<alvo) este->alfa+=0.05f;
    else if(este->alfa>alvo) este->alfa-=0.05f;
}
