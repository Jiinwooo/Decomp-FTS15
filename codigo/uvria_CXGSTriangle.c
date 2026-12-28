/* Interseção raio-triângulo por projeção em duas coordenadas. */
#include "uvria_CXGSTriangle.h"
static float componente(uvria_CXGSVector32 v, unsigned eixo)
{
    return eixo == 0 ? v.x : eixo == 1 ? v.y : v.z;
}
static float produto(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* _ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_ @0043da90 : 0x43db24–0x43db2c só recebe NaN; a prova complementar com 200 casos incluindo NaN cobriu 100%.
*/
void uvria_CXGSTriangle_Setup(uvria_CXGSTriangle *este, const uvria_CXGSVector32 *a,
                             const uvria_CXGSVector32 *b, const uvria_CXGSVector32 *c)
{
    uvria_CXGSVector32 ab = {b->x - a->x, b->y - a->y, b->z - a->z};
    uvria_CXGSVector32 ac = {c->x - a->x, c->y - a->y, c->z - a->z};
    uvria_CXGSVector32 n = {ac.z * ab.y - ac.y * ab.z, ac.x * ab.z - ac.z * ab.x, ac.y * ab.x - ac.x * ab.y};
    float escala = 1.0f / sqrtf(n.z * n.z + (n.x * n.x + n.y * n.y));
    n.x *= escala; n.y *= escala; n.z *= escala;
    este->normal = n;
    este->distancia = produto(n, *a);
    float x = __builtin_fabsf(n.x), y = __builtin_fabsf(n.y), z = __builtin_fabsf(n.z);
    unsigned k = x > y ? (x > z ? 0u : 2u) : (y > z ? 1u : 2u);
    unsigned u = (k + 1u) % 3u, v = (k + 2u) % 3u;
    este->eixo = (uint8_t)k;
    float inv = 1.0f / componente(n, k);
    este->plano = inv * este->distancia;
    este->razao_u = inv * componente(n, u);
    este->razao_v = inv * componente(n, v);
    float bu = componente(ab, u), bv = componente(ab, v);
    float cu = componente(ac, u), cv = componente(ac, v);
    float det = 1.0f / (cu * bv - cv * bu);
    este->beta_v = cu * det;
    este->beta_u = -(cv * det);
    este->gama_u = bv * det;
    este->gama_v = -(bu * det);
    este->origem_u = componente(*a, u);
    este->origem_v = componente(*a, v);
}
static float intersecao(const uvria_CXGSTriangle *t, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao,
                        float inicio, float fim, bool descarta_verso)
{
    float coseno = produto(t->normal, *direcao);
    if (descarta_verso && !(coseno < 0.0f)) return -1.0f;
    unsigned k = t->eixo, u = (k + 1u) % 3u, v = (k + 2u) % 3u;
    float ou = componente(*origem, u), ov = componente(*origem, v);
    float altura = t->plano - componente(*origem, k) - t->razao_u * ou - t->razao_v * ov;
    float nk = componente(t->normal, k), tempo;
    if (descarta_verso) {
        float numerador = nk * altura;
        if (!(numerador < coseno * inicio && coseno * fim <= numerador)) return -1.0f;
        tempo = numerador / coseno;
    } else {
        tempo = (nk / coseno) * altura;
        if (!(inicio < tempo && tempo <= fim)) return -1.0f;
    }
    float du = (ou + componente(*direcao, u) * tempo) - t->origem_u;
    float dv = (ov + componente(*direcao, v) * tempo) - t->origem_v;
    float beta = t->beta_v * dv + t->beta_u * du;
    float gama = du * t->gama_u + dv * t->gama_v;
    return beta >= -0.00001f && gama >= -0.00001f && beta + gama <= 1.00001f ? tempo : -1.0f;
}

/* _ZN12CXGSTriangle27GetHitPoint_BackfaceCullingEPK12CXGSVector32S2_ff @0043dcc0
*/
float uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(const uvria_CXGSTriangle *este, const uvria_CXGSVector32 *origem,
                                                    const uvria_CXGSVector32 *direcao, float inicio, float fim)
{
    return intersecao(este, origem, direcao, inicio, fim, true);
}

/* _ZN12CXGSTriangle29GetHitPoint_NoBackfaceCullingEPK12CXGSVector32S2_ff @0043df94
*/
float uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(const uvria_CXGSTriangle *este, const uvria_CXGSVector32 *origem,
                                                      const uvria_CXGSVector32 *direcao, float inicio, float fim)
{
    return intersecao(este, origem, direcao, inicio, fim, false);
}
