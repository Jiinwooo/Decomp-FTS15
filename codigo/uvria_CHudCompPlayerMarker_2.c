/* Visibilidade e posição do marcador de jogador. */
#include "uvria_CHudComponent.h"
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)]; int32_t fase,pronta; } uvria_GameMarker_2;
typedef struct { uint8_t desconhecido_0[16]; int32_t modo; } uvria_MatchMarker_2;
typedef struct { uvria_CHudComponent peca; uvria_TPoint *posicao; } uvria_Marker_2;
UVRIA_LAYOUT32(uvria_Marker_2,posicao,0x14);
UVRIA_JOGO(tGame) extern uvria_GameMarker_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchMarker_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z16GFXFADE_IsFadingv) extern bool uvria_GFXFADE_IsFading(void);
/* _ZN20CHudCompPlayerMarker7ProcessEiP6TPoint @0028221c
*/
void uvria_CHudCompPlayerMarker_Process(uvria_Marker_2 *este,int32_t jogador,uvria_TPoint *posicao)
{
    (void)jogador;
    bool visivel=!uvria_CGameLoop_IsPaused() && !uvria_CReplay_Playing() && !uvria_NIS_Active(false) &&
        !uvria_GFXFADE_IsFading() && (uvria_tGame.fase!=6 || (uvria_tGame.pronta && uvria_CMatchSetup_ms_tInfo.modo!=6)) &&
        uvria_CGameLoop_s_eDisplayHelp==-1 && !uvria_MR_bReplayViewer;
    este->peca.vt->SetState(&este->peca,visivel?2:0,-1);
    if(visivel) este->posicao=posicao;
}
