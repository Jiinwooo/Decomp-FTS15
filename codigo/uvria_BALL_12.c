/* Consulta da trajetória prevista da bola. */
#include "uvria_Partida_12.h"

enum { UVRIA_AMOSTRAS_12 = 320 };

typedef struct { int indice, distancia; } uvria_MaisPerto_12;
UVRIA_JOGO(cBallProj) extern uvria_Trajetoria_12 uvria_cBallProj;
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);

/* Olha uma amostra e guarda se for a mais próxima até agora. */
static void uvria_testa_amostra(uvria_MaisPerto_12 *melhor, int i, const uvria_TPoint *alvo)
{
    const int lugar = (uvria_cBallProj.primeiro + i) % UVRIA_AMOSTRAS_12;
    if (lugar < 0)
        return;
    const uvria_TPoint3D ponto = uvria_cBallProj.amostras[lugar].posicao;
    const int distancia = uvria_XMATH_DistanceSq((const uvria_TPoint *)&ponto, alvo);
    if (distancia < melhor->distancia) {
        melhor->distancia = distancia;
        melhor->indice = i;
    }
}

/* _Z24BALL_PathGetNearestPoint6TPointPS_Pi @0030a440 : guarda: com o anel no começo, a busca fina recua para amostras antes da primeira e a original lê memória fora da lista; aqui elas são puladas.
 * O trecho morto é a saída de um laço de 7 voltas que sempre entra.
 * Ponto da trajetória prevista mais próximo do alvo: varre de 16 em 16, depois de 4 em 4 e por fim de 1 em 1.
*/
void uvria_BALL_PathGetNearestPoint(uvria_TPoint alvo, uvria_TPoint *saida, int *indice)
{
    const int total = uvria_cBallProj.total;
    uvria_MaisPerto_12 melhor = {total, INT32_MAX};
    for (int i = 0; i < total; i += 16)
        uvria_testa_amostra(&melhor, i, &alvo);
    const int grosso = melhor.indice;
    for (int i = grosso - 15; i < grosso + 16; i += 4)
        uvria_testa_amostra(&melhor, i, &alvo);
    const int medio = melhor.indice;
    for (int i = medio - 3; i < medio + 4; i++)
        uvria_testa_amostra(&melhor, i, &alvo);
    *indice = melhor.indice;
    const int lugar = (uvria_cBallProj.primeiro + melhor.indice) % UVRIA_AMOSTRAS_12;
    if (lugar < 0)
        return;
    saida->x = uvria_cBallProj.amostras[lugar].posicao.x;
    saida->y = uvria_cBallProj.amostras[lugar].posicao.y;
}
