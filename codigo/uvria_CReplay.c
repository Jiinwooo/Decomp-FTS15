/* Controla gravação, reprodução e descarte do replay da partida. */
#include "uvria_CReplay.h"
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_DadosReplay *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay12s_pReplayRecE) extern uvria_DadosReplay *uvria_CReplay_s_pReplayRec;
UVRIA_JOGO(_ZN7CReplay14s_eReplayStateE) extern int uvria_CReplay_s_eReplayState;
UVRIA_JOGO(_ZN7CReplay13s_eReplayTypeE) extern int uvria_CReplay_s_eReplayType;
UVRIA_JOGO(_ZN7CReplay10s_iControlE) extern int uvria_CReplay_s_iControl;
UVRIA_JOGO(_ZN7CReplay13s_bReplaySlowE) extern bool uvria_CReplay_s_bReplaySlow;
UVRIA_JOGO(_ZN7CReplay16s_bRecordingXVIDE) extern bool uvria_CReplay_s_bRecordingXVID;
UVRIA_JOGO(_ZN7CReplay7SetTypeE11EReplayType) extern void uvria_CReplay_SetType(int tipo);
UVRIA_JOGO(_Z19MR_InitXVIDEncodingv) extern void uvria_MR_InitXVIDEncoding(void);
UVRIA_JOGO(_ZN10CHighlight5ClearEv) extern void uvria_CHighlight_Clear(void);
UVRIA_JOGO(_ZN10CHighlight4FreeEv) extern void uvria_CHighlight_Free(void);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *dados);
/* _ZN7CReplay7PlayingEv @00302230 */
bool uvria_CReplay_Playing(void)
{
    return uvria_CReplay_s_pReplayPlay && uvria_CReplay_s_eReplayState != 0;
}
/* _ZN7CReplay9AvailableEv @00302a54
*/
bool uvria_CReplay_Available(void)
{
    return uvria_CReplay_s_pReplayPlay->total > 29 || uvria_CReplay_s_pReplayRec->total > 29;
}
/* _ZN7CReplay16SaveReplayToXVIDEv @003032a4 */
void uvria_CReplay_SaveReplayToXVID(void)
{
    uvria_MR_InitXVIDEncoding();
    uvria_CReplay_s_pReplayPlay->quadro_atual = 0;
    uvria_CReplay_s_iControl = 1;
    uvria_CReplay_SetType(6);
    uvria_CReplay_s_bReplaySlow = false;
    uvria_CReplay_s_bRecordingXVID = true;
}
/* _ZN7CReplay10SetControlEi @00303318 */
void uvria_CReplay_SetControl(int controle)
{
    uvria_CReplay_s_iControl = controle;
}
/* _ZN7CReplay8GetStateEv @00303d74 */
int uvria_CReplay_GetState(void)
{
    return uvria_CReplay_s_eReplayState;
}
/* _ZN7CReplay10GetControlEv @00304540 */
int uvria_CReplay_GetControl(void)
{
    return uvria_CReplay_s_iControl;
}
/* _ZN7CReplay12IsAutoReplayEv @00304718
*/
bool uvria_CReplay_IsAutoReplay(void)
{
    return (uint32_t)uvria_CReplay_s_eReplayType - 2u < 4u;
}
/* _ZN7CReplay4StopEv @00304748 */
void uvria_CReplay_Stop(void)
{
    uvria_CReplay_s_eReplayState = 3;
}
/* _ZN7CReplay26RemovePreviousOffsideFlagsEv @003049f8 */
void uvria_CReplay_RemovePreviousOffsideFlags(void)
{
    for (int i = 0; i < 240; ++i) {
        uvria_QuadroReplay *quadro = &uvria_CReplay_s_pReplayRec->quadros[i];
        if (quadro->marcacoes & 2) quadro->marcacoes &= (uint8_t)~2u;
    }
}
/* _ZN7CReplay4FreeEb @0030506c */
void uvria_CReplay_Free(bool destaques)
{
    if (destaques) {
        uvria_CHighlight_Clear();
        uvria_CHighlight_Free();
    }
    if (uvria_CReplay_s_pReplayRec) {
        uvria_apaga(uvria_CReplay_s_pReplayRec);
        uvria_CReplay_s_pReplayRec = NULL;
    }
    if (uvria_CReplay_s_pReplayPlay) {
        uvria_apaga(uvria_CReplay_s_pReplayPlay);
        uvria_CReplay_s_pReplayPlay = NULL;
    }
}
