/* Expressão vetorial do roteiro de cena. */
#include "uvria_CNISExpVector.h"
UVRIA_JOGO(_ZTV13CNISExpVector) extern const void *const uvria_vt_CNISExpVector[];
UVRIA_JOGO(_ZN14CNISExpressionC1ENS_15EExpressionTypeE) extern uvria_CNISExpression *uvria_CNISExpression_cria(uvria_CNISExpression *este, int tipo);
UVRIA_JOGO(_ZN14CNISExpressionD1Ev) extern uvria_CNISExpression *uvria_CNISExpression_destroi(uvria_CNISExpression *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN13CNISExpVectorC2Ev @002ec780 */
uvria_CNISExpVector *uvria_CNISExpVector_cria(uvria_CNISExpVector *este)
{
    este = (uvria_CNISExpVector *)uvria_CNISExpression_cria(&este->base, 0);
    este->base.vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpVector + 2);
    este->tipo_vetor = 7;
    este->eixo = este->relativo = 0;
    este->componentes = NULL;
    for (int i = 0; i < 3; ++i) este->vetor[i] = 0;
    return este;
}

/* _ZN13CNISExpVectorD1Ev @002ec7d0 */
uvria_CNISExpVector *uvria_CNISExpVector_destroi(uvria_CNISExpVector *este)
{
    return (uvria_CNISExpVector *)uvria_CNISExpression_destroi(&este->base);
}

/* _ZN13CNISExpVectorD0Ev @002ec7d4 */
void uvria_CNISExpVector_destroi_e_apaga(uvria_CNISExpVector *este)
{
    uvria_apaga(uvria_CNISExpression_destroi(&este->base));
}
