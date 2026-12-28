/* Barra de força do jogador. */
#include "uvria_CHudComponent.h"
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_0[6]; uint8_t time; uint8_t desconhecido_7[0x31-7 + UVRIA_PONTEIROS(1)]; uint8_t forca; } uvria_JogadorForca_2;
typedef struct {
    uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)];
    uvria_JogadorForca_2 *jogador;
    uint8_t desconhecido_8644[0x8a00-0x8644 + UVRIA_PONTEIROS(18)];
    int32_t fase;
    uint8_t desconhecido_8a04[0x8aac-0x8a04];
    bool penaltis;
} uvria_TGameForca_2;
UVRIA_LAYOUT32(uvria_TGameForca_2,jogador,0x8640);
UVRIA_LAYOUT32(uvria_TGameForca_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_TGameForca_2,penaltis,0x8aac);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_MatchSetupForca_2;
typedef struct { uvria_CHudComponent peca; int32_t forca; uvria_TPoint *posicao; } uvria_CHudCompPowerBar_2;

UVRIA_JOGO(tGame) extern uvria_TGameForca_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchSetupForca_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);
UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);

/* _ZN16CHudCompPowerBar7ProcessEiP6TPoint @002840d4
*/
void uvria_CHudCompPowerBar_Process(uvria_CHudCompPowerBar_2 *este,int32_t jogador,uvria_TPoint *posicao)
{
    (void)jogador;
    bool pausado=uvria_CGameLoop_IsPaused();
    bool visivel=!uvria_MR_bReplayViewer && !pausado && !uvria_CReplay_Playing() &&
        !uvria_NIS_Active(true) && uvria_NIS_QueueCount()<1 && !uvria_CMatchSetup_InTrainingMessageBoxFlow() &&
        uvria_tGame.fase!=5 && !uvria_tGame.penaltis &&
        (uvria_CMatchSetup_ms_tInfo.modo!=7 || uvria_TRAINING_GetMode()!=4);
    este->peca.vt->SetState(&este->peca,visivel?2:0,-1);
    if(visivel) este->posicao=posicao;
}

/* _ZN16CHudCompPowerBar6RenderEv @002841e8
*/
void uvria_CHudCompPowerBar_Render(uvria_CHudCompPowerBar_2 *este)
{
    if(este->peca.estado!=2 || uvria_CReplay_Playing() || !este->posicao) return;
    uvria_JogadorForca_2 *j=uvria_tGame.jogador;
    este->forca=j->forca;
    este->forca=uvria_XMATH_Clamp(este->forca,0,30);
    if(este->forca==0) return;
    float x=(float)(este->posicao->x-10);
    int32_t py=este->posicao->y;
    float y=py< -1 ? 0.0f : (float)(py+1);
    uvria_FTS2D_DrawRectCol(x,y,20.0f,3.0f,0xffffffffu);
    float w=(float)este->forca*19.0f/30.0f;
    if(w!=0.0f)
        uvria_FTS2D_DrawRectCol(x+0.5f,y+0.5f,w,2.0f,j->time==1?0xff0077ffu:0xffe6293bu);
}
