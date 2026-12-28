/* Reconhece uma constante vetorial do roteiro. */
#include "uvria_pontos.h"
UVRIA_JOGO(_ZN16CNISConstVectors8GetConstEPKcR8TPoint3D) extern bool uvria_CNISConstVectors_GetConst(const char *texto, uvria_TPoint3D *saida);
/* _ZN16CNISConstVectors7IsConstEPKc @002f2278 */
bool uvria_CNISConstVectors_IsConst(const char *texto)
{
    uvria_TPoint3D ponto;
    return uvria_CNISConstVectors_GetConst(texto, &ponto);
}
