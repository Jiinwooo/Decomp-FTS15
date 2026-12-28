/* Esfera contra triângulo, de um lado só ou dos dois. */
#include "uvria_pontos.h"
/* As contas do triângulo já prontas, no plano dos dois eixos que não são o principal. */
typedef struct {
    uvria_CXGSVector32 normal;
    uint8_t eixo, reservado;
    uint16_t material;
    float plano, razao_u, razao_v, origem_u, origem_v, beta_v, beta_u, gama_u, gama_v;
    float distancia;                                                    /* 0x34 */
    const uvria_CXGSVector32 *vertices[3];
    uint32_t id;
} uvria_Triangulo_3;
UVRIA_LAYOUT32(uvria_Triangulo_3, distancia, 0x34);
UVRIA_TAMANHO32(uvria_Triangulo_3, 72);
typedef struct {
    uvria_CXGSVector32 ponto, normal;
    float profundidade;
    const uvria_Triangulo_3 *triangulo;
    uint16_t material, reservado;
} uvria_ToqueTriangulo_3;
UVRIA_LAYOUT32(uvria_ToqueTriangulo_3, material, 0x20);

static inline float soma3(float a, float b, float c) { return (a + b) + c; }
static inline float produto(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return soma3(a.x * b.x, a.y * b.y, a.z * b.z); }
static inline uvria_CXGSVector32 menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline uvria_CXGSVector32 mais(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline uvria_CXGSVector32 vezes(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x * k, a.y * k, a.z * k}; }
static inline float no_eixo(uvria_CXGSVector32 v, uint32_t eixo) { return eixo == 0 ? v.x : eixo == 1 ? v.y : v.z; }

/* Diz se o centro cai dentro do triângulo; se não, qual aresta é a mais próxima (os dois vértices dela). */
static inline bool dentro(const uvria_Triangulo_3 *t, uvria_CXGSVector32 centro, float altura, int32_t *a, int32_t *b)
{
    const uint32_t eixo_u = (t->eixo + 1u) % 3, eixo_v = (t->eixo + 2u) % 3;
    const float u = no_eixo(centro, eixo_u) - no_eixo(t->normal, eixo_u) * altura - t->origem_u;
    const float v = no_eixo(centro, eixo_v) - no_eixo(t->normal, eixo_v) * altura - t->origem_v;
    const float beta = t->beta_v * v + t->beta_u * u, gama = t->gama_u * u + t->gama_v * v;
    *a = 0;
    *b = 1;
    if (!(beta >= -0.00001f)) return false;
    *b = 2;
    if (!(gama >= -0.00001f)) return false;
    *a = 1;
    return beta + gama <= 1.00001f;
}

/* Toque numa aresta. Com "ao_contrario" a normal sai invertida. */
static inline bool toca_aresta(const uvria_Triangulo_3 *t, uvria_CXGSVector32 centro, float raio, int32_t a, int32_t b, uvria_ToqueTriangulo_3 *hit, bool ao_contrario)
{
    const uvria_CXGSVector32 comeco = *t->vertices[a], lado = menos(*t->vertices[b], comeco);
    float onde = produto(lado, menos(centro, comeco)) / produto(lado, lado);
    if (onde < 0.0f) onde = 0.0f;
    else if (onde > 1.0f) onde = 1.0f;
    const uvria_CXGSVector32 perto = mais(vezes(lado, onde), comeco), para_fora = menos(centro, perto);
    const float distancia2 = produto(para_fora, para_fora);
    if (!(distancia2 < raio * raio)) return false;
    if (!hit) return true;
    const float inverso = 1.0f / __builtin_sqrtf(distancia2);
    hit->profundidade = raio - distancia2 * inverso;
    hit->material = t->material;
    hit->normal = vezes(para_fora, inverso);
    if (ao_contrario) hit->normal = (uvria_CXGSVector32){-hit->normal.x, -hit->normal.y, -hit->normal.z};
    hit->ponto = perto;
    return true;
}

/* _ZN12CXGSTriangle31SphereIntersect_BackfaceCullingERK12CXGSVector32fP11TXGSHitInfo @0043e5ac
*/
bool uvria_CXGSTriangle_SphereIntersect_BackfaceCulling(uvria_Triangulo_3 *este, const uvria_CXGSVector32 *centro, float raio, uvria_ToqueTriangulo_3 *hit)
{
    const uvria_CXGSVector32 c = *centro;
    const float altura = produto(este->normal, c) - este->distancia;
    if (!(altura > 0.0f) || !(altura < raio)) return false;
    int32_t a, b;
    if (!dentro(este, c, altura, &a, &b)) return toca_aresta(este, c, raio, a, b, hit, false);
    if (!hit) return true;
    hit->profundidade = raio - altura;
    hit->material = este->material;
    hit->normal = este->normal;
    hit->ponto = menos(*centro, vezes(este->normal, altura));
    return true;
}

/* _ZN12CXGSTriangle33SphereIntersect_NoBackfaceCullingERK12CXGSVector32fP11TXGSHitInfo @0043e2b0
 * : defeitos da original: a normal sai ao contrário, tanto na face quanto na aresta, e com o centro na frente do
 * : triângulo o ponto do toque vai para o lado errado (centro + normal * altura).
*/
bool uvria_CXGSTriangle_SphereIntersect_NoBackfaceCulling(uvria_Triangulo_3 *este, const uvria_CXGSVector32 *centro, float raio, uvria_ToqueTriangulo_3 *hit)
{
    const uvria_CXGSVector32 c = *centro;
    const float altura = produto(este->normal, c) - este->distancia;
    if (!(altura > -raio) || !(altura < raio)) return false;
    int32_t a, b;
    if (!dentro(este, c, altura, &a, &b)) return toca_aresta(este, c, raio, a, b, hit, true);
    if (!hit) return true;
    const bool atras = altura < 0.0f;
    const float longe = atras ? -altura : altura;
    const uvria_CXGSVector32 n = atras ? este->normal : (uvria_CXGSVector32){-este->normal.x, -este->normal.y, -este->normal.z};
    hit->profundidade = raio - longe;
    hit->material = este->material;
    hit->normal = n;
    hit->ponto = menos(*centro, vezes(n, longe));
    return true;
}
