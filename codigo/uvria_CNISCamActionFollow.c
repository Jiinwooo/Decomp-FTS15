/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionFollow.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);

UVRIA_JOGO(_ZTV19CNISCamActionFollow) extern const void *const uvria_vt_CNISCamActionFollow[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionFollow *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionFollow + 2);
    uvria_CNISRelVariable_destroi(&este->alvo);
    uvria_CNISRelVariable_destroi(&este->origem);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN19CNISCamActionFollowD2Ev @002e8248 */
uvria_CNISCamActionFollow *uvria_CNISCamActionFollow_destroi(uvria_CNISCamActionFollow *este)
{
    return (uvria_CNISCamActionFollow *)limpa_componentes(este);
}

/* _ZN19CNISCamActionFollowD0Ev @002e8290 */
void uvria_CNISCamActionFollow_destroi_e_apaga(uvria_CNISCamActionFollow *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}
