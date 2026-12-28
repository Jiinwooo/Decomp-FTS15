/* Posicionamento da câmera na cena. */
#include "uvria_CNISCamActionFollowBasic.h"
UVRIA_JOGO(_ZN13CNISCamActionD1Ev) extern uvria_CNISCamAction *uvria_CNISCamAction_destroi(uvria_CNISCamAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN13CNISCamAction4InitEPS_P9CNISScene) extern void uvria_CNISCamAction_Init(uvria_CNISCamAction *acao, uvria_CNISCamAction *anterior, uvria_CNISScene *seq);

UVRIA_JOGO(_ZTV24CNISCamActionFollowBasic) extern const void *const uvria_vt_CNISCamActionFollowBasic[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISCamAction *limpa_componentes(uvria_CNISCamActionFollowBasic *este)
{
    este->acao.vt = (const uvria_CNISCamAction_vt *)(uvria_vt_CNISCamActionFollowBasic + 2);
    uvria_CNISDirection_destroi(&este->direcao);
    uvria_CNISRelVariable_destroi(&este->alvo);
    return uvria_CNISCamAction_destroi(&este->acao);
}

/* _ZN24CNISCamActionFollowBasicD1Ev @002e89a8 */
uvria_CNISCamActionFollowBasic *uvria_CNISCamActionFollowBasic_destroi(uvria_CNISCamActionFollowBasic *este)
{
    return (uvria_CNISCamActionFollowBasic *)limpa_componentes(este);
}

/* _ZN24CNISCamActionFollowBasicD0Ev @002e89f0 */
void uvria_CNISCamActionFollowBasic_destroi_e_apaga(uvria_CNISCamActionFollowBasic *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}
