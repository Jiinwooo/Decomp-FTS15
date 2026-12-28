/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionMove.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);

UVRIA_JOGO(_ZTV17CNISCamActionMove) extern const void *const uvria_vt_CNISCamActionMove[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionMove *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionMove + 2);
    uvria_CNISRelVariable_destroi(&este->alvo);
    uvria_CNISRelVariable_destroi(&este->origem);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN17CNISCamActionMoveD2Ev @002e9288 */
uvria_CNISCamActionMove *uvria_CNISCamActionMove_destroi(uvria_CNISCamActionMove *este)
{
    return (uvria_CNISCamActionMove *)limpa_componentes(este);
}

/* _ZN17CNISCamActionMoveD0Ev @002e92d0 */
void uvria_CNISCamActionMove_destroi_e_apaga(uvria_CNISCamActionMove *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}
