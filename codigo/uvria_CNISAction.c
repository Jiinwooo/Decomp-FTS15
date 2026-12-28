/* Ação base de um jogador durante as cenas da partida. */
#include "uvria_CNISAction.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN10CNISActionD2Ev @002e3b5c */
uvria_CNISAction *uvria_CNISAction_destroi(uvria_CNISAction *este)
{
    return este;
}
/* _ZN10CNISActionD0Ev @002e3b60 */
void uvria_CNISAction_destroi_e_apaga(uvria_CNISAction *este)
{
    uvria_apaga(este);
}
/* _ZN10CNISAction4InitEPS_P13CNISPlayerSeq @002e3b64 */
void uvria_CNISAction_Init(uvria_CNISAction *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *sequencia)
{
    este->anterior = anterior;
    este->sequencia = sequencia;
    este->tempo = 0;
}
/* _ZN10CNISAction7ProcessEi @002e3b78 */
int uvria_CNISAction_Process(uvria_CNISAction *este, int delta)
{
    este->tempo += (uint16_t)delta;
    return 0;
}
/* _ZN10CNISAction9CacheDataEP7CNISAct @002e4194 */
void uvria_CNISAction_CacheData(uvria_CNISAction *este, uvria_CNISAct *ato)
{
    (void)este;
    (void)ato;
}
