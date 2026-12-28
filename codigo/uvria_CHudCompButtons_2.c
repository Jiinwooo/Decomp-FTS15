/* Visibilidade dos botões de comando na partida. */
#include "uvria_CHudComponent.h"
typedef struct { uint8_t desconhecido_0[6]; uint8_t estado; } uvria_EquipeBotao_2;
typedef struct {
    uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)];
    uvria_EquipeBotao_2 *equipe;
    uint8_t desconhecido_8644[0x8aac-0x8644 + UVRIA_PONTEIROS(18)];
    bool penaltis;
    uint8_t desconhecido_8aad[0x9430-0x8aad + UVRIA_PONTEIROS(12)];
    bool bloqueado;
} uvria_GameBotao_2;
UVRIA_LAYOUT32(uvria_GameBotao_2,equipe,0x8640);
UVRIA_LAYOUT32(uvria_GameBotao_2,penaltis,0x8aac);
UVRIA_LAYOUT32(uvria_GameBotao_2,bloqueado,0x9430);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_MatchBotao_2;
UVRIA_JOGO(tGame) extern uvria_GameBotao_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchBotao_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z31TRAINING_StateInPenaltyTrainingv) extern bool uvria_TRAINING_StateInPenaltyTraining(void);
/* _ZN15CHudCompButtons7ProcessEi @0027d724
*/
void uvria_CHudCompButtons_Process(uvria_CHudComponent *este,int32_t jogador)
{
    (void)jogador;
    bool pausado=uvria_CGameLoop_IsPaused();
    bool oculto=uvria_MR_bReplayViewer || pausado || uvria_CReplay_Playing() ||
       uvria_NIS_Active(true) || uvria_NIS_QueueCount()>0 ||
       uvria_tGame.equipe->estado==4 || uvria_tGame.penaltis || uvria_tGame.bloqueado ||
       (uvria_CMatchSetup_ms_tInfo.modo==7 && uvria_TRAINING_StateInPenaltyTraining()==1);
    este->vt->SetState(este,oculto?UVRIA_HUD_ESCONDIDO:UVRIA_HUD_VISIVEL,-1);
}
