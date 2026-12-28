/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionMoveBasic.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);

UVRIA_JOGO(_ZTV22CNISCamActionMoveBasic) extern const void *const uvria_vt_CNISCamActionMoveBasic[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionMoveBasic *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionMoveBasic + 2);
    uvria_CNISDirection_destroi(&este->direcao);
    uvria_CNISRelVariable_destroi(&este->alvo);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN22CNISCamActionMoveBasicD2Ev @002e9b20 */
uvria_CNISCamActionMoveBasic *uvria_CNISCamActionMoveBasic_destroi(uvria_CNISCamActionMoveBasic *este)
{
    return (uvria_CNISCamActionMoveBasic *)limpa_componentes(este);
}

/* _ZN22CNISCamActionMoveBasicD0Ev @002e9b68 */
void uvria_CNISCamActionMoveBasic_destroi_e_apaga(uvria_CNISCamActionMoveBasic *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}
