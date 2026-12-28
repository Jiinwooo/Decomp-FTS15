/* Ação base da câmera de uma cena. */
#include "uvria_CNISCamAction.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN13CNISCamActionD1Ev @002e7c80 */
uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *este)
{
    return este;
}
/* _ZN13CNISCamActionD0Ev @002e7c84 */
void uvria_CNISCamAction_destroi_e_apaga(uvria_CNISCamAction *este)
{
    uvria_apaga(este);
}
/* _ZN13CNISCamAction4InitEPS_P9CNISScene @002e7c88 */
void uvria_CNISCamAction_Init(uvria_CNISCamAction *este, uvria_CNISCamAction *anterior, uvria_CNISScene *cena)
{
    este->anterior = anterior;
    este->cena = cena;
    este->tempo = 0;
}
/* _ZN13CNISCamAction7ProcessEi @002e7c9c */
int uvria_CNISCamAction_Process(uvria_CNISCamAction *este, int delta)
{
    este->tempo += (uint16_t)delta;
    return 0;
}
/* _ZN13CNISCamAction14GetMinDistanceEv @002e7cb0 */
int uvria_CNISCamAction_GetMinDistance(const uvria_CNISCamAction *este)
{
    (void)este;
    return 160;
}
/* _ZN13CNISCamAction14GetMaxDistanceEv @002e7cb8 */
int uvria_CNISCamAction_GetMaxDistance(const uvria_CNISCamAction *este)
{
    (void)este;
    return 3200;
}
