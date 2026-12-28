/* Acumula o tempo de espera da câmera até ultrapassar o limite. */
#include "uvria_CNISCamActionWait.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);


/* _ZN17CNISCamActionWaitD2Ev @002eac88 */
uvria_CNISCamActionWait *uvria_CNISCamActionWait_destroi(uvria_CNISCamActionWait *este)
{
    return (uvria_CNISCamActionWait *)uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN17CNISCamActionWaitD0Ev @002eac8c */
void uvria_CNISCamActionWait_destroi_e_apaga(uvria_CNISCamActionWait *este)
{
    uvria_apaga(uvria_CNISCamAction_destroi(&este->acao));
}

/* _ZN17CNISCamActionWait4InitEP13CNISCamActionP9CNISScene @002eac9c */
void uvria_CNISCamActionWait_Init(uvria_CNISCamActionWait *este, uvria_CNISCamAction *anterior, uvria_CNISScene *seq)
{
    uvria_CNISCamAction_Init(&este->acao, anterior, seq);
}

/* _ZN17CNISCamActionWait7ProcessEi @002eaca0
*/
int uvria_CNISCamActionWait_Process(uvria_CNISCamActionWait *este, int delta)
{
    if ((int16_t)este->acao.tempo > este->duracao) return 1;
    este->acao.tempo += (uint16_t)delta;
    return 0;
}
