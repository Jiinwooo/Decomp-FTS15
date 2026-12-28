/* Expressão inteira do roteiro de cena. */
#include "uvria_CNISExpInt.h"
UVRIA_JOGO(_ZTV10CNISExpInt) extern const void *const uvria_vt_CNISExpInt[];
UVRIA_JOGO(_ZN14CNISExpressionC1ENS_15EExpressionTypeE) extern uvria_CNISExpression *uvria_CNISExpression_cria(uvria_CNISExpression *este, int tipo);
UVRIA_JOGO(_ZN14CNISExpressionD1Ev) extern uvria_CNISExpression *uvria_CNISExpression_destroi(uvria_CNISExpression *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN10CNISExpIntC2Ev @002eae0c */
uvria_CNISExpInt *uvria_CNISExpInt_cria(uvria_CNISExpInt *este)
{
    este = (uvria_CNISExpInt *)uvria_CNISExpression_cria(&este->base, 1);
    este->base.vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpInt + 2);
    este->opcoes &= 0xf8;
    este->componente = 0;
    este->valor = 0;
    return este;
}

/* _ZN10CNISExpIntD1Ev @002eae54 */
uvria_CNISExpInt *uvria_CNISExpInt_destroi(uvria_CNISExpInt *este)
{
    return (uvria_CNISExpInt *)uvria_CNISExpression_destroi(&este->base);
}

/* _ZN10CNISExpIntD0Ev @002eae58 */
void uvria_CNISExpInt_destroi_e_apaga(uvria_CNISExpInt *este)
{
    uvria_apaga(uvria_CNISExpression_destroi(&este->base));
}
