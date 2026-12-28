/* Quem saiu do jogo no meio da partida em rede: marca a hora e diz se demorou demais. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN9CGameLoop14s_bMultiTaskedE) extern bool uvria_CGameLoop_s_bMultiTasked;
UVRIA_JOGO(_ZN9CGameLoop16s_iMultiTaskTimeE) extern uint32_t uvria_CGameLoop_s_iMultiTaskTime;
UVRIA_JOGO(_ZN8CXGSTime13GetSystemTimeEv) extern uint32_t uvria_CXGSTime_GetSystemTime(void);
enum { UVRIA_ESPERA_VOLTAR_MS = 10000 };

/* _ZN9CGameLoop12SetMultiTaskEb @0028df80 */
void uvria_CGameLoop_SetMultiTask(bool saiu)
{
    if (!uvria_XNET_bAreLinked) return;
    uvria_CGameLoop_s_bMultiTasked = saiu;
    if (saiu) uvria_CGameLoop_s_iMultiTaskTime = uvria_CXGSTime_GetSystemTime();
}

/* _ZN9CGameLoop25HasMultiTaskedAndTimedOutEv @0028dff0
*/
bool uvria_CGameLoop_HasMultiTaskedAndTimedOut(void)
{
    return uvria_CGameLoop_s_bMultiTasked && uvria_CXGSTime_GetSystemTime() - uvria_CGameLoop_s_iMultiTaskTime > UVRIA_ESPERA_VOLTAR_MS;
}
