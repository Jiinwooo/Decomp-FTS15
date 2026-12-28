/* Texto do jogo (UTF-16). Base das telas, do banco de dados e do Modo Editar. */
#include "uvria_fts15_tipos.h"

/* _Z7xstrlenPKw @003b73d8 */
int uvria_xstrlen(const uvria_letra *texto)
{
    int n = 0;
    while (texto[n]) n++;
    return n;
}

/* _Z7xstrcpyPwPKw @003b73f4 */
void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem)
{
    while ((*destino++ = *origem++)) {}
}

/* _Z7xstrcatPwPKw @003b7478 */
void uvria_xstrcat(uvria_letra *destino, const uvria_letra *origem)
{
    uvria_xstrcpy(destino + uvria_xstrlen(destino), origem);
}

/* _Z8xstrlcatPwPKwj @003b74b4
 * cabe = tamanho total do destino. Devolve o tamanho que o texto teria se coubesse inteiro. */
int uvria_xstrlcat(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe)
{
    uint32_t ja = 0, i;
    while (ja < cabe && destino[ja]) ja++;
    if (ja == cabe) return (int)ja + uvria_xstrlen(origem);
    for (i = 0; origem[i]; i++)
        if (i < cabe - ja - 1) destino[ja + i] = origem[i];
    destino[ja + (i < cabe - ja - 1 ? i : cabe - ja - 1)] = 0;
    return (int)(ja + i);
}

/* _Z7xstrstrPKwS0_ @003b7654 : devolve onde o trecho começa, ou nulo. Trecho vazio casa no começo. */
const uvria_letra *uvria_xstrstr(const uvria_letra *texto, const uvria_letra *trecho)
{
    int n = uvria_xstrlen(trecho), sobra = uvria_xstrlen(texto) - n;
    for (int i = 0; i <= sobra; i++) {
        int k = 0;
        while (k < n && texto[i + k] == trecho[k]) k++;
        if (k == n) return texto + i;
    }
    return 0;
}
