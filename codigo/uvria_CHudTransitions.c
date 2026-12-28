/* Transições de posição e tamanho dos elementos do placar. */
#include "uvria_pontos.h"

UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);

static float progresso(float inicio, float fim, float atual)
{
    return uvria_XMATH_ClampFloat((atual - inicio) / (fim - inicio), 0.0f, 1.0f);
}

static float saida_cubica(float t)
{
    float x = t - 1.0f;
    return uvria_XMATH_ClampFloat(x * (x * x) + 1.0f, 0.0f, 1.0f);
}

/* _ZN15CHudTransitions13MoveInFromTopE5TRectfff @0028b1e4 */
uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual)
{
    float t = progresso(inicio, fim, atual);
    float origem = destino.y - destino.altura;
    destino.y = origem + (destino.y - origem) * t;
    return destino;
}

/* _ZN15CHudTransitions18GetProgressPercentEfff @0028b254 */
float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual)
{
    return progresso(inicio, fim, atual);
}

/* _ZN15CHudTransitions13MoveFromPointE5TRectfffff @0028b27c */
uvria_TRect uvria_CHudTransitions_MoveFromPoint(uvria_TRect destino, float inicio, float fim, float atual, float x, float y)
{
    float t = progresso(inicio, fim, atual);
    x -= destino.largura * 0.5f;
    y -= destino.altura * 0.5f;
    destino.x = x + (destino.x - x) * t;
    destino.y = y + (destino.y - y) * t;
    return destino;
}

/* _ZN15CHudTransitions13CubicOutAlphaEf @0028b3d4 */
float uvria_CHudTransitions_CubicOutAlpha(float t)
{
    return saida_cubica(t);
}

/* _ZN15CHudTransitions13ExpandFromTopE5TRectfff @0028b400 */
uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual)
{
    destino.altura *= saida_cubica(progresso(inicio, fim, atual));
    return destino;
}

/* _ZN15CHudTransitions14ExpandFromLeftE5TRectfff @0028b488 */
uvria_TRect uvria_CHudTransitions_ExpandFromLeft(uvria_TRect destino, float inicio, float fim, float atual)
{
    destino.largura *= saida_cubica(progresso(inicio, fim, atual));
    return destino;
}
