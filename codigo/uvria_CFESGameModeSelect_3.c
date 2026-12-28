/* Navegação dos quatro modos de jogo. */
#include "uvria_CFESGameModeSelect.h"
UVRIA_JOGO(_ZN18CFESGameModeSelect6m_eSelE) extern int32_t uvria_CFESGameModeSelect_selecao;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id,float volume);
UVRIA_JOGO(_ZN7CSeason13AnySavesExistEb) extern bool uvria_CSeason_AnySavesExist(bool so_ativo);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN18CFESGameModeSelect18StartNewTournamentEv) extern void uvria_CFESGameModeSelect_StartNewTournament(void);
UVRIA_JOGO(_ZN10CGameSetup21SetFixedPlayerControlEib) extern void uvria_CGameSetup_SetFixedPlayerControl(int32_t lado,bool fixo);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
/* _ZN18CFESGameModeSelect17MenuOptionProcessEv @0022b09c
*/
void uvria_CFESGameModeSelect_MenuOptionProcess(void)
{
    switch (uvria_CFESGameModeSelect_selecao) {
    case 0:
        uvria_FE_eMode = 1;
        uvria_CGameSetup_SetFixedPlayerControl(0,false);
        break;
    case 1:
        uvria_FE_eMode = 5;
        uvria_SNDFE_PlaySFX(1,1.0f);
        if (!uvria_CSeason_AnySavesExist(false))
            uvria_CFESGameModeSelect_StartNewTournament();
        else {
            uvria_FE_eMode = 5;
            uvria_FE_ForwardToScreen(0x32,true,NULL,NULL);
        }
        return;
    case 2:
        uvria_FE_eMode = 8;
        uvria_CGameSetup_SetFixedPlayerControl(0,true);
        break;
    case 3:
        uvria_FE_eMode = 7;
        uvria_FE_FlowForward();
        return;
    default:
        return;
    }
    uvria_FE_ResetFlow();
    uvria_FE_FlowForward();
}
