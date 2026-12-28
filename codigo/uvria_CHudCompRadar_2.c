/* Visibilidade do radar. */
#include "uvria_CHudComponent.h"
typedef struct { uint8_t desconhecido_0[0x8c0c + UVRIA_PONTEIROS(6)]; int32_t radar; } uvria_PerfilRadar_2;
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; uint8_t desconhecido_10[0x10c8-0x10 + UVRIA_PONTEIROS(4)]; int32_t uniformes[2]; } uvria_MatchSetupRadar_2;
UVRIA_LAYOUT32(uvria_MatchSetupRadar_2,uniformes,0x10c8);
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilRadar_2 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchSetupRadar_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_ZN11CMatchSetup24InTrainingMessageBoxFlowEv) extern bool uvria_CMatchSetup_InTrainingMessageBoxFlow(void);

/* _ZN13CHudCompRadar7ProcessEi @00284364
*/
void uvria_CHudCompRadar_Process(uvria_CHudComponent *este,int32_t jogador)
{
    (void)jogador;
    bool pausado=uvria_CGameLoop_IsPaused();
    bool visivel=false;
    if(!uvria_MR_bReplayViewer && !pausado && !uvria_CReplay_Playing() && !uvria_NIS_Active(true) && uvria_NIS_QueueCount()<=0)
        visivel=uvria_CMatchSetup_InTrainingMessageBoxFlow() || (uvria_MP_cMyProfile.radar!=0 && uvria_CMatchSetup_ms_tInfo.modo!=10);
    este->vt->SetState(este,visivel?2:0,-1);
}

typedef struct { uint32_t cores[10]; } uvria_UniformeRadar_2;
typedef struct { uint8_t inicio_do_item[0x18]; uvria_UniformeRadar_2 uniformes[4]; uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)]; } uvria_TimeRadar_2;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_TimeRadar_2 times[2];
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;
} uvria_TGameRadar_2;
UVRIA_LAYOUT32(uvria_TGameRadar_2,lado,0x8aab);
typedef struct { uvria_CHudComponent peca; uint32_t cor_casa,cor_fora; } uvria_CHudCompRadar_2;
UVRIA_LAYOUT32(uvria_CHudCompRadar_2,cor_casa,0x14);
UVRIA_JOGO(tGame) extern uvria_TGameRadar_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup10KitRGBDiffEjj) extern int32_t uvria_CMatchSetup_KitRGBDiff(uint32_t a,uint32_t b);
static bool contraste(uvria_CHudCompRadar_2 *este,uint32_t cor,int32_t inicial)
{
    int32_t dist=uvria_CMatchSetup_KitRGBDiff(este->cor_casa,cor);
    if(dist>inicial && dist>324) { este->cor_fora=cor; return true; }
    return false;
}
/* _ZN13CHudCompRadar10SetColoursEv @00284ca8
*/
void uvria_CHudCompRadar_SetColours(uvria_CHudCompRadar_2 *este)
{
    uint32_t lado=uvria_tGame.lado;
    const uvria_UniformeRadar_2 *a=&uvria_tGame.times[lado].uniformes[uvria_CMatchSetup_ms_tInfo.uniformes[0]];
    const uvria_UniformeRadar_2 *b=&uvria_tGame.times[lado^1u].uniformes[uvria_CMatchSetup_ms_tInfo.uniformes[1]];
    este->cor_casa=a->cores[0];
    este->cor_fora=b->cores[0];
    int32_t d=uvria_CMatchSetup_KitRGBDiff(este->cor_casa,este->cor_fora);
    if(d<380) {
        if(contraste(este,b->cores[1],d)) return;
        if(contraste(este,b->cores[2],d)) return;
        if(contraste(este,b->cores[3],d)) return;
        if(contraste(este,b->cores[4],d)) return;
        if(contraste(este,b->cores[5],d)) return;
        if(contraste(este,b->cores[6],d)) return;
        if(contraste(este,b->cores[7],d)) return;
        if(contraste(este,b->cores[8],d)) return;
        (void)contraste(este,b->cores[9],d);
    }
}
