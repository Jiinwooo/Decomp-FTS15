/* Choques do casco de colisão: contra uma esfera, contra triângulos soltos e contra outro casco. */
#include "uvria_CXGSHull_3.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(_ZN8CXGSHull19UpdateSpherePrecalcEv) extern void uvria_CXGSHull_UpdateSpherePrecalc(uvria_CXGSHull_3 *este);
UVRIA_JOGO(_ZN8CXGSHull17UpdateMeshPrecalcEv) extern void uvria_CXGSHull_UpdateMeshPrecalc(uvria_CXGSHull_3 *este);
UVRIA_JOGO(_ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_) extern void uvria_CXGSTriangle_Setup(uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b, const uvria_CXGSVector32 *c);
UVRIA_JOGO(_ZN12CXGSTriangle27GetHitPoint_BackfaceCullingEPK12CXGSVector32S2_ff) extern float uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(const uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao, float inicio, float fim);
UVRIA_JOGO(_ZN12CXGSTriangle29GetHitPoint_NoBackfaceCullingEPK12CXGSVector32S2_ff) extern float uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(const uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao, float inicio, float fim);

static inline uvria_CXGSVector32 mais(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z};
}
static inline uvria_CXGSVector32 menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z};
}
static inline uvria_CXGSVector32 vezes(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x * k, a.y * k, a.z * k}; }
static inline float quadrado(uvria_CXGSVector32 v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

/* _ZN8CXGSHull7FindHitERK12CXGSVector32fP11TXGSHitInfo @00439f6c
*/
int32_t uvria_CXGSHull_FindHit(uvria_CXGSHull_3 *este, const uvria_CXGSVector32 *ponto, float raio, uvria_Contato_3 *contato)
{
    if (este->n_esferas > 0) {
        uvria_CXGSHull_UpdateSpherePrecalc(este);
        for (int i = 0; i < este->n_esferas; i++) {
            const uvria_CXGSVector32 centro = este->centros_mundo[i];
            const float raio_esfera = este->esferas[i].raio;
            uvria_CXGSVector32 d = menos(*ponto, centro);
            float q = quadrado(d), soma = raio_esfera + raio;
            if (!(q < soma * soma)) continue;
            float distancia = __builtin_sqrtf(q);
            if (contato) {
                float inverso = 1.0f / distancia;
                contato->profundidade = soma - q * inverso;
                float k = inverso * (raio_esfera + contato->profundidade * -0.5f);
                contato->ponto = mais(vezes(d, k), centro);
                contato->normal = vezes(d, inverso);
                contato->material = 1;
            }
            return 1;
        }
    }
    if (este->n_vertices < 1) return 0;
    uvria_CXGSVector32 d = menos(este->posicao, *ponto);
    float q = quadrado(d), limite = este->raio + raio;
    if (!(q < limite * limite)) return 0;
    float distancia = __builtin_sqrtf(q);
    uvria_CXGSHull_UpdateMeshPrecalc(este);
    const uvria_CXGSVector32 direcao = vezes(d, 1.0f / distancia);
    for (int i = 0; i < este->n_faces; i++) {
        uvria_TrianguloCasco_3 triangulo;
        const uvria_FaceCasco_3 *f = &este->faces[i];
        const uvria_CXGSVector32 *v = este->vertices_mundo;
        uvria_CXGSTriangle_Setup(&triangulo, &v[f->v[2]], &v[f->v[1]], &v[f->v[0]]);
        float t = uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(&triangulo, ponto, &direcao, 0, raio);
        if (t > 0) {
            if (contato) {
                contato->material = 1;
                contato->ponto = mais(vezes(direcao, raio), *ponto);
                contato->normal = (uvria_CXGSVector32){-direcao.x, -direcao.y, -direcao.z};
                contato->profundidade = raio - t;
            }
            return 1;
        }
    }
    return 0;
}

typedef struct { float entra, sai; } uvria_Trecho_3;

static inline uvria_Trecho_3 trecho_x(float inicio, float passo, float minimo, float maximo)
{
    float inverso = 1.0f / passo, a = inverso * (maximo - inicio), b = inverso * (minimo - inicio);
    uvria_Trecho_3 t = {0, 1};
    if (b > a) {
        if (a > 0) t.entra = a;
        if (b < 1) t.sai = b;
    } else {
        if (b > 0) t.entra = b;
        if (a < 1) t.sai = a;
    }
    return t;
}
static inline uvria_Trecho_3 aperta(uvria_Trecho_3 t, float inicio, float passo, float minimo, float maximo)
{
    float inverso = 1.0f / passo, a = inverso * (maximo - inicio), b = inverso * (minimo - inicio);
    if (b > a) {
        if (b < t.sai) t.sai = b;
        if (a > t.entra) t.entra = a;
    } else {
        if (a < t.sai) t.sai = a;
        if (b > t.entra) t.entra = b;
    }
    return t;
}
/* Diz se o segmento passa pela caixa, eixo por eixo. */
static inline bool segmento_na_caixa(uvria_CXGSVector32 inicio, uvria_CXGSVector32 passo, uvria_CXGSVector32 minimo, uvria_CXGSVector32 maximo)
{
    uvria_Trecho_3 t = trecho_x(inicio.x, passo.x, minimo.x, maximo.x);
    if (t.entra > t.sai) return false;
    t = aperta(t, inicio.y, passo.y, minimo.y, maximo.y);
    if (t.entra > t.sai) return false;
    t = aperta(t, inicio.z, passo.z, minimo.z, maximo.z);
    return !(t.entra > t.sai);
}

/* FUN_0044a290 @0043a290
 * : arestas de um casco contra os triângulos do outro. O segundo choque da mesma aresta escreve a normal e o material
 * : na vaga seguinte, sem contar como contato, e serve só para achar o meio dos dois pontos (defeito copiado).
 * : trecho_morto: só valeria sem nenhum triângulo, e aí não há segundo choque.
*/
int32_t uvria_CXGSHull_arestas_contra_triangulos(const uvria_CXGSVector32 *minimo, const uvria_CXGSVector32 *maximo, float sinal, uvria_Contato_3 *saida, int32_t limite,
    const uvria_CXGSVector32 *centro, const uvria_ArestaCasco_3 *const *arestas, int32_t n_arestas, const uvria_CXGSVector32 *vertices,
    const uvria_TrianguloCasco_3 *const *triangulos, int32_t n_triangulos)
{
    int32_t total = 0;
    float volta = 0;
    for (int i = 0; i < n_arestas; i++) {
        const uvria_ArestaCasco_3 *aresta = arestas[i];
        const uvria_CXGSVector32 *inicio = &vertices[aresta->a];
        uvria_CXGSVector32 direcao = menos(vertices[aresta->b], *inicio);
        if (!segmento_na_caixa(*inicio, direcao, *minimo, *maximo)) continue;
        direcao = vezes(direcao, aresta->inverso);
        const float comprimento = aresta->comprimento;
        bool primeiro = true, tem_volta = false;
        for (int j = 0; j < n_triangulos; j++) {
            const uvria_TrianguloCasco_3 *tri = triangulos[j];
            float t = uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(tri, inicio, &direcao, 0, comprimento);
            if (!(t > 0)) continue;
            if (limite < 1 || !saida) return 1;
            uvria_Contato_3 *c = &saida[total];
            c->normal = vezes(tri->normal, sinal);
            c->material = 1;
            if (primeiro) {
                c->ponto = mais(vezes(direcao, t), *inicio);
                total++;
            } else {
                volta = t;
                tem_volta = true;
            }
            primeiro = false;
        }
        if (!tem_volta) continue;
        uvria_CXGSVector32 fim = mais(vezes(direcao, volta), *inicio);
        saida[total].ponto = fim;
        uvria_Contato_3 *c = &saida[total - 1];
        c->ponto = vezes(mais(fim, c->ponto), 0.5f);
        direcao = menos(c->ponto, *centro);
        float distancia = __builtin_sqrtf(quadrado(direcao));
        direcao = vezes(direcao, 1.0f / distancia);
        for (int j = 0; j < n_triangulos; j++) {
            const uvria_TrianguloCasco_3 *tri = triangulos[j];
            if (uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(tri, centro, &direcao, 0, distancia + 0.00999999978f) > 0) {
                c->normal = vezes(tri->normal, sinal);
                break;
            }
        }
    }
    return total;
}

UVRIA_JOGO(_ZN8CXGSHull13CalcPointSideEPS_P12CXGSVector32Pai) extern int32_t uvria_CXGSHull_CalcPointSide(uvria_CXGSHull_3 *este, uvria_CXGSHull_3 *outro, const uvria_CXGSVector32 *pontos, int8_t *lados, int32_t quantidade);
UVRIA_JOGO(_ZN8CXGSHull12CalcEdgeListEPP12TXGSHullEdgePai) extern int32_t uvria_CXGSHull_CalcEdgeList(uvria_CXGSHull_3 *este, const uvria_ArestaCasco_3 **saida, const int8_t *lados, int32_t quantidade);
UVRIA_JOGO(_ZN8CXGSHull11CalcTriListEP12CXGSVector32PP12CXGSTrianglePai) extern int32_t uvria_CXGSHull_CalcTriList(uvria_CXGSHull_3 *este, const uvria_CXGSVector32 *pontos, const uvria_TrianguloCasco_3 **saida, const int8_t *lados, int32_t quantidade);

static inline void prepara_faces(uvria_CXGSHull_3 *este)
{
    if (este->faces_prontas) return;
    for (int i = 0; i < este->n_faces; i++) {
        const uvria_FaceCasco_3 *f = &este->faces[i];
        const uvria_CXGSVector32 *v = este->vertices_mundo;
        uvria_CXGSTriangle_Setup(&este->triangulos[i], &v[f->v[2]], &v[f->v[1]], &v[f->v[0]]);
    }
    este->faces_prontas = 1;
}

/* _ZN8CXGSHull8FindHitsEPS_P11TXGSHitInfoi @00439a0c
 * : esferas de um contra o outro casco, nos dois sentidos, e depois arestas de cada um contra as faces do outro.
 * : As listas locais têm 100 vagas e a original não confere (defeito copiado).
 * : ignora: a original não preenche "outro", "pontos" nem "quantidade", que as funções chamadas não usam.
*/
int32_t uvria_CXGSHull_FindHits_casco(uvria_CXGSHull_3 *este, uvria_CXGSHull_3 *outro, uvria_Contato_3 *saida, int32_t limite)
{
    enum { UVRIA_VAGAS = 100 };
    int32_t total = 0;
    if (este->n_esferas > 0) {
        uvria_CXGSHull_UpdateSpherePrecalc(este);
        for (int i = 0; i < este->n_esferas; i++)
            if (uvria_CXGSHull_FindHit(outro, &este->centros_mundo[i], este->esferas[i].raio, &saida[total])) total++;
    }
    if (este->n_vertices < 1) return total;
    if (outro->n_esferas > 0) {
        uvria_CXGSHull_UpdateSpherePrecalc(outro);
        for (int i = 0; i < outro->n_esferas; i++)
            if (uvria_CXGSHull_FindHit(este, &outro->centros_mundo[i], outro->esferas[i].raio, &saida[total])) total++;
    }
    if (outro->n_vertices < 1) return total;
    float soma = este->raio + outro->raio;
    if (!(quadrado(menos(este->posicao, outro->posicao)) < soma * soma)) return total;
    uvria_CXGSHull_UpdateMeshPrecalc(este);
    uvria_CXGSHull_UpdateMeshPrecalc(outro);
    if (outro->minimo.x > este->maximo.x || outro->minimo.y > este->maximo.y || outro->minimo.z > este->maximo.z) return total;
    if (outro->maximo.x < este->minimo.x || outro->maximo.y < este->minimo.y || outro->maximo.z < este->minimo.z) return total;

    int8_t lados_este[UVRIA_VAGAS * 3], lados_outro[UVRIA_VAGAS * 3];
    const uvria_ArestaCasco_3 *arestas_este[UVRIA_VAGAS], *arestas_outro[UVRIA_VAGAS];
    const uvria_TrianguloCasco_3 *triangulos[UVRIA_VAGAS];
    const uvria_CXGSVector32 *v_este = este->vertices_mundo, *v_outro = outro->vertices_mundo;
    if (uvria_CXGSHull_CalcPointSide(outro, este, v_este, lados_este, este->n_vertices) != 1) return total;
    if (uvria_CXGSHull_CalcPointSide(este, outro, v_outro, lados_outro, outro->n_vertices) != 1) return total;
    int32_t n_este = uvria_CXGSHull_CalcEdgeList(este, arestas_este, lados_este, 0);
    int32_t n_outro = uvria_CXGSHull_CalcEdgeList(outro, arestas_outro, lados_outro, 0);
    if (n_este <= 0 && n_outro < 1) return total;
    int32_t n = uvria_CXGSHull_CalcTriList(outro, NULL, triangulos, lados_outro, 0);
    if (n_este > 0 && n > 0) {
        prepara_faces(outro);
        total += uvria_CXGSHull_arestas_contra_triangulos(&outro->minimo, &outro->maximo, 1.0f, &saida[total], limite - total,
            &este->vertices_mundo[este->n_vertices], arestas_este, n_este, este->vertices_mundo, triangulos, n);
        if ((!saida || limite < 1) && total > 0) return 1;
    }
    n = uvria_CXGSHull_CalcTriList(este, NULL, triangulos, lados_este, 0);
    if (n_outro > 0 && n > 0) {
        prepara_faces(este);
        total += uvria_CXGSHull_arestas_contra_triangulos(&este->minimo, &este->maximo, -1.0f, &saida[total], limite - total,
            &outro->vertices_mundo[outro->n_vertices], arestas_outro, n_outro, outro->vertices_mundo, triangulos, n);
    }
    return total;
}
