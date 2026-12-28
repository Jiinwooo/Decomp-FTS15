/* Constantes de posição relativas a um jogador. */
#include "uvria_CPlayer.h"
typedef struct { uint32_t id; const char *nome; } uvria_ConstanteRelativa;
UVRIA_JOGO(_ZN18CNISRelativeConsts10ms_cConstsE) extern const uvria_ConstanteRelativa uvria_CNISRelativeConsts_ms_cConsts[17];
UVRIA_JOGO(_ZN18CNISRelativeConsts5GetIDEPKcRj) extern bool uvria_CNISRelativeConsts_GetID(const char *texto, uint32_t *id);
UVRIA_JOGO(_ZN18CNISRelativeConsts8GetConstEjP7CPlayer) extern uvria_TPoint3D uvria_CNISRelativeConsts_GetConst(uint32_t id, uvria_CPlayer *jogador);
/* _ZN18CNISRelativeConsts7IsConstEPKc @002f2d8c */
bool uvria_CNISRelativeConsts_IsConst(const char *texto)
{
    uint32_t id;
    return uvria_CNISRelativeConsts_GetID(texto, &id);
}
/* _ZN18CNISRelativeConsts15GetConstByIndexEhP7CPlayer @002f2da4
*/
uvria_TPoint3D uvria_CNISRelativeConsts_GetConstByIndex(uint8_t indice, uvria_CPlayer *jogador)
{
    return uvria_CNISRelativeConsts_GetConst(uvria_CNISRelativeConsts_ms_cConsts[indice].id, jogador);
}
