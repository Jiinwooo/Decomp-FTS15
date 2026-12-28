/* Texto do jogo (16 bits) para ASCII. */
#include "uvria_fts15_tipos.h"

/* _Z14UnicodeToAsciiPcPKwjc @003b77e0
 * A original escolhe a letra de troca e logo em seguida grava por cima o byte baixo: a troca nunca aparece.
*/
void uvria_UnicodeToAscii(char *destino, const uint16_t *texto, uint32_t capacidade, char troca)
{
    (void)troca;
    uint32_t i = 0;
    for (; i + 1 < capacidade && texto[i]; ++i) destino[i] = (char)(texto[i] & 0xff);
    destino[i] = 0;
}
