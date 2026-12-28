/* Apaga o melhor momento gravado. */
#include "uvria_Partida_12.h"
typedef struct { int64_t palavras[95550]; } uvria_Destaque_12;
UVRIA_TAMANHO32(uvria_Destaque_12, 0xba9f0);
typedef struct { uint8_t desconhecido_0[0x9498 + UVRIA_PONTEIROS(105)]; int32_t reacao, desconhecido_949c, gravando; } uvria_PartidaDestaque_12;
UVRIA_JOGO(tGame) extern uvria_PartidaDestaque_12 uvria_tGame;
UVRIA_JOGO(_ZN10CHighlight12s_pHighlightE) extern uvria_Destaque_12 *uvria_CHighlight_s_pHighlight;

/* _ZN10CHighlight5ClearEv @00301f28
 * Cada caso apaga 764.400 bytes: em 300 s cabem uns 170 casos, todos iguais, e o mínimo normal é 200. Com o limite de passos pedem-se 20.
*/
void uvria_CHighlight_Clear(void)
{
    uvria_tGame.gravando = 0;
    uvria_tGame.reacao = 0;
    if (uvria_CHighlight_s_pHighlight) __builtin_memset(uvria_CHighlight_s_pHighlight, 0, sizeof *uvria_CHighlight_s_pHighlight);
}
