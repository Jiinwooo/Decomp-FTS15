/* Estatísticas do time: abre os painéis, o menu e o campo. */
#include "uvria_CFESTeamStats.h"
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_do_desempenho_15;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_do_desempenho_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN13CFESTeamStats8InitMenuEv) extern void uvria_CFESTeamStats_InitMenu(void *este);
UVRIA_JOGO(_ZN13CFESTeamStats9InitPitchEv) extern void uvria_CFESTeamStats_InitPitch(void *este);

/* _ZN13CFESTeamStats4InitEPvS0_ @00243e38
*/
void uvria_CFESTeamStats_Init(uvria_CFESTeamStats *este, void *a, void *b)
{
    (void)a;
    (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 7, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
    uvria_CFESTeamStats_InitMenu(este);
    este->tela.tela.vt->InitHelpText(&este->tela.tela);
    uvria_CFESTeamStats_InitPitch(este);
}
