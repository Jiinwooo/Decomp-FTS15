/* Usa amostras da trajetória da bola e extrapola além do último quadro projetado. */
#include "uvria_CBallProj.h"
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj *este, int tempo);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);
static const uvria_AmostraBola *amostra(int tempo)
{
    return &uvria_cBallProj.amostras[(uvria_cBallProj.primeiro + tempo) % 320];
}
static int extrapola(int p, int v, int a, uint32_t delta)
{
    int32_t segunda_ordem = (int32_t)(delta * delta * (uint32_t)a);
    return (uint32_t)p + delta * (uint32_t)v + segunda_ordem / 2;
}
/* _ZN9CBallProj13GetTimeHeightEi @002b8700
*/
int uvria_CBallProj_GetTimeHeight(uvria_CBallProj *este, int tempo)
{
    uvria_CBallProj_EnsureProj(este, tempo);
    if (tempo <= uvria_cBallProj.total) return amostra(tempo)->posicao.z;
    uint32_t d = (uint32_t)tempo - uvria_cBallProj.total;
    const uvria_CBall *b = &uvria_cBallProj.bola;
    int altura;
    if (b->posicao.z < 0x4000) altura = (d * (uint32_t)-49 + uvria_cBall.velocidade.z) * d + b->posicao.z;
    else altura = extrapola(b->posicao.z, b->velocidade.z, b->aceleracao.z, d);
    return altura < 4096 ? 8192 : altura;
}
/* _ZN9CBallProj10GetTimePosEP6TPointi @002b8ec0
*/
int uvria_CBallProj_GetTimePos(uvria_CBallProj *este, uvria_TPoint *saida, int tempo)
{
    uvria_CBallProj_EnsureProj(este, tempo);
    if (tempo <= uvria_cBallProj.total) {
        const uvria_TPoint3D *p = &amostra(tempo)->posicao;
        *saida = (uvria_TPoint){p->x,p->y};
        return 1;
    }
    uint32_t d = (uint32_t)tempo - uvria_cBallProj.total;
    const uvria_CBall *b = &uvria_cBallProj.bola;
    saida->x = extrapola(b->posicao.x, b->velocidade.x, b->aceleracao.x, d);
    saida->y = extrapola(b->posicao.y, b->velocidade.y, b->aceleracao.y, d);
    return 0;
}
/* _ZN9CBallProj12GetTimePos3DEP8TPoint3Di @002b8fac
*/
void uvria_CBallProj_GetTimePos3D(uvria_CBallProj *este, uvria_TPoint3D *saida, int tempo)
{
    uvria_CBallProj_EnsureProj(este, tempo);
    if (tempo <= uvria_cBallProj.total) { *saida = amostra(tempo)->posicao; return; }
    uint32_t d = (uint32_t)tempo - uvria_cBallProj.total;
    const uvria_CBall *b = &uvria_cBallProj.bola;
    saida->x = extrapola(b->posicao.x, b->velocidade.x, b->aceleracao.x, d);
    saida->y = extrapola(b->posicao.y, b->velocidade.y, b->aceleracao.y, d);
    saida->z = extrapola(b->posicao.z, b->velocidade.z, b->aceleracao.z, d);
}
/* _ZN9CBallProj14GetBallPosTimeE6TPoint @002b910c
*/
int uvria_CBallProj_GetBallPosTime(uvria_CBallProj *este, uvria_TPoint alvo)
{
    (void)este;
    int menor = INT32_MAX, melhor = 0;
    for (int t = 0; t < uvria_cBallProj.total; ++t) {
        const uvria_TPoint3D *p = &amostra(t)->posicao;
        uvria_TPoint xy = {p->x, p->y};
        int distancia = uvria_XMATH_DistanceSq(&xy, &alvo);
        if (distancia < menor) { menor = distancia; melhor = t; }
    }
    return menor < 1024 ? melhor : 600;
}
/* _ZN9CBallProj13CheckBallProjEv @002b93ac
*/
bool uvria_CBallProj_CheckBallProj(void)
{
    return memcmp(&uvria_cBall, &uvria_cBallProj.amostras[uvria_cBallProj.primeiro], sizeof(uvria_AmostraBola)) != 0;
}
