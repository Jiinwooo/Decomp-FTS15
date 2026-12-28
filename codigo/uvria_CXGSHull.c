/* Malha convexa usada nas consultas de colisão do motor. */
#include "uvria_CXGSHull.h"

static void invalida_transformacao(uvria_CXGSHull *este)
{
    este->malha_pronta = 0;
    este->faces_prontas = 0;
    este->esferas_prontas = 0;
}

/* _ZN8CXGSHull11SetPositionERK12CXGSVector32 @00437364
*/
void uvria_CXGSHull_SetPosition(uvria_CXGSHull *este, const uvria_CXGSVector32 *nova)
{
    if (este->posicao.x == nova->x &&
        este->posicao.y == nova->y &&
        este->posicao.z == nova->z)
        return;
    este->posicao = *nova;
    invalida_transformacao(este);
}

UVRIA_JOGO(_ZN8CXGSHull13ReadFromModelEP9CXGSModelPK12CXGSVector32) extern void uvria_CXGSHull_ReadFromModel(uvria_CXGSHull *este, void *modelo, const uvria_CXGSVector32 *escala);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);

/* _ZN8CXGSHullC1EP9CXGSModelPKcPK12CXGSVector32 @00435588 */
uvria_CXGSHull *uvria_CXGSHull_cria(uvria_CXGSHull *este, void *modelo, const char *nome, const uvria_CXGSVector32 *escala)
{
    invalida_transformacao(este);
    este->centros_mundo = NULL;
    este->triangulos = NULL;
    este->vertices_mundo = NULL;
    este->n_vertices = este->n_arestas = este->n_faces = este->n_esferas = 0;
    este->desconhecido_28 = 0;
    este->raio_maximo = 0;
    este->vertices = NULL;
    este->arestas = NULL;
    este->faces = NULL;
    este->esferas = NULL;
    este->desconhecido_40 = 0;
    este->posicao = (uvria_CXGSVector32){0, 0, 0};
    este->eixo_x = (uvria_CXGSVector32){1, 0, 0};
    este->eixo_y = (uvria_CXGSVector32){0, 1, 0};
    este->eixo_z = (uvria_CXGSVector32){0, 0, 1};
    memset(este->desconhecido_94, 0, sizeof este->desconhecido_94);
    memset(este->auxiliares, 0, sizeof este->auxiliares);
    if (nome) strcpy(este->nome, nome);
    else este->nome[0] = '\0';
    uvria_CXGSHull_ReadFromModel(este, modelo, escala);
    return este;
}

/* Prefixo ARM do vetor de triângulos: os elementos começam depois do cabeçalho. */
typedef struct { uint32_t tamanho_elemento, quantidade; } uvria_PrefixoTriangulos;

/* _ZN8CXGSHullD2Ev @0043727c */
uvria_CXGSHull *uvria_CXGSHull_destroi(uvria_CXGSHull *este)
{
    if (este->vertices_mundo) uvria_apaga_vetor(este->vertices_mundo);
    if (este->triangulos) uvria_apaga_vetor((uvria_PrefixoTriangulos *)este->triangulos - 1);
    if (este->centros_mundo) uvria_apaga_vetor(este->centros_mundo);
    if (este->vertices) uvria_apaga_vetor(este->vertices);
    if (este->arestas) uvria_CXGSMem_Free_Internal(este->arestas, 0);
    if (este->faces) uvria_apaga_vetor(este->faces);
    if (este->esferas) uvria_apaga_vetor(este->esferas);
    for (int i = 0; i < 6; ++i)
        if (este->auxiliares[i]) uvria_apaga_vetor(este->auxiliares[i]);
    return este;
}

static float dobro(float v) { return v + v; }
static bool vetor_igual(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

/* _ZN8CXGSHull14SetOrientationERK16CXGSQuaternion32 @004373c4
*/
void uvria_CXGSHull_SetOrientation(uvria_CXGSHull *este, const uvria_Quaternion_hull *q)
{
    float xx = q->x * q->x, yy = q->y * q->y, zz = q->z * q->z;
    float xy = q->y * q->x, xz = q->z * q->x, yz = q->y * q->z;
    float xw = q->x * q->w, yw = q->y * q->w, zw = q->z * q->w;
    uvria_CXGSVector32 x = {(yy + zz) * -2.0f + 1.0f, dobro(xy - zw), dobro(xz + yw)};
    uvria_CXGSVector32 y = {dobro(xy + zw), 1.0f - dobro(zz + xx), dobro(yz - xw)};
    if (vetor_igual(x, este->eixo_x) && vetor_igual(y, este->eixo_y))
        return;
    este->eixo_x = x;
    este->eixo_y = y;
    este->eixo_z = (uvria_CXGSVector32){dobro(xz - yw), dobro(yz + xw), 1.0f - dobro(yy + xx)};
    invalida_transformacao(este);
}

/* _ZN8CXGSHull19UpdateSpherePrecalcEv @004374e8
*/
void uvria_CXGSHull_UpdateSpherePrecalc(uvria_CXGSHull *este)
{
    if (este->esferas_prontas) return;
    for (int i = 0; i < este->n_esferas; ++i) {
        uvria_CXGSVector32 v = este->esferas[i].centro;
        este->centros_mundo[i] = (uvria_CXGSVector32) {
            v.x * este->eixo_x.x + v.y * este->eixo_y.x + v.z * este->eixo_z.x + este->posicao.x,
            v.x * este->eixo_x.y + v.y * este->eixo_y.y + v.z * este->eixo_z.y + este->posicao.y,
            v.x * este->eixo_x.z + v.y * este->eixo_y.z + v.z * este->eixo_z.z + este->posicao.z
        };
    }
    este->esferas_prontas = 1;
}

UVRIA_JOGO(_ZN8CXGSHull17UpdateMeshPrecalcEv) extern void uvria_CXGSHull_UpdateMeshPrecalc(uvria_CXGSHull *este);
UVRIA_JOGO(_ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_) extern void uvria_CXGSTriangle_Setup(uvria_Triangulo_hull *tri, const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b, const uvria_CXGSVector32 *c);
UVRIA_JOGO(_ZN12CXGSTriangle29GetHitPoint_NoBackfaceCullingEPK12CXGSVector32S2_ff) extern float uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(uvria_Triangulo_hull *tri, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao, float inicio, float fim);

/* _ZN8CXGSHull17GetCollisionDepthERK12CXGSVector32S2_ @004375d4
*/
float uvria_CXGSHull_GetCollisionDepth(uvria_CXGSHull *este, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao)
{
    uvria_CXGSVector32 volta = {-direcao->x, -direcao->y, -direcao->z};
    uvria_CXGSHull_UpdateMeshPrecalc(este);
    if (!este->faces_prontas) {
        for (int i = 0; i < este->n_faces; ++i) {
            uvria_Face_hull f = este->faces[i];
            uvria_CXGSTriangle_Setup(&este->triangulos[i], &este->vertices_mundo[f.c],
                                      &este->vertices_mundo[f.b], &este->vertices_mundo[f.a]);
        }
        este->faces_prontas = 1;
    }
    for (int i = 0; i < este->n_faces; ++i) {
        float d = uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(&este->triangulos[i], origem, &volta, 0.0f, __builtin_inff());
        if (d > 0.0f) return d;
    }
    return 0.0f;
}

typedef bool (*uvria_FiltroHull)(uint16_t);
UVRIA_JOGO(_ZN10CXGSKDTree15SphereIntersectERK12CXGSVector32fP11TXGSHitInfoPFbtE) extern bool uvria_CXGSKDTree_SphereIntersect(void *arvore, const uvria_CXGSVector32 *centro, float raio, uvria_Hit_hull *resultado, uvria_FiltroHull filtro);
UVRIA_JOGO(_ZN10CXGSKDTree19FindTrianglesInAABBEP12CXGSVector32S1_PP12CXGSTriangleiiPjPFbtE) extern int32_t uvria_CXGSKDTree_FindTrianglesInAABB(void *arvore, uvria_CXGSVector32 *minimo, uvria_CXGSVector32 *maximo, uvria_Triangulo_hull **lista, int32_t limite, int32_t inicio, uint32_t *ultimo, uvria_FiltroHull filtro);
UVRIA_JOGO(_ZN8CXGSHull12FindMeshHitsEPP12CXGSTriangleiR12CXGSVector32S4_fbP11TXGSHitInfoi) extern int32_t uvria_CXGSHull_FindMeshHits(uvria_CXGSHull *este, uvria_Triangulo_hull **lista, int32_t quantidade, uvria_CXGSVector32 *minimo, uvria_CXGSVector32 *maximo, float margem, bool opcao, uvria_Hit_hull *saida, int32_t limite);

/* _ZN8CXGSHull8FindHitsEP10CXGSKDTreeP11TXGSHitInfoiPFbtE @0043944c
 * CXGSKDTree_SphereIntersect devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
int32_t uvria_CXGSHull_FindHits(uvria_CXGSHull *este, void *arvore, uvria_Hit_hull *saida, int32_t limite, uvria_FiltroHull filtro)
{
    int32_t total = 0;
    if (este->n_esferas > 0) {
        uvria_CXGSHull_UpdateSpherePrecalc(este);
        for (int i = 0; i < este->n_esferas; ++i) {
            if (uvria_CXGSKDTree_SphereIntersect(arvore, &este->centros_mundo[i],
                    este->esferas[i].raio, &saida[total], filtro))
                ++total;
        }
    }
    if (este->n_vertices > 0) {
        uvria_Triangulo_hull *lista[2000];
        uvria_CXGSHull_UpdateMeshPrecalc(este);
        int32_t n = uvria_CXGSKDTree_FindTrianglesInAABB(arvore, &este->minimo, &este->maximo,
                                                        lista, 2000, 0, NULL, filtro);
        total += uvria_CXGSHull_FindMeshHits(este, lista, n, &este->minimo, &este->maximo,
                                             0.0f, false, &saida[total], limite - total);
    }
    return total;
}

static float projecao(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static float componente(uvria_CXGSVector32 v, unsigned eixo)
{
    return eixo == 0 ? v.x : eixo == 1 ? v.y : v.z;
}

/* _ZN8CXGSHull13CalcPointSideEPS_P12CXGSVector32Pai @00439578
*/
int32_t uvria_CXGSHull_CalcPointSide(uvria_CXGSHull *este, uvria_CXGSHull *outro,
        const uvria_CXGSVector32 *pontos, int8_t *lados, int32_t quantidade)
{
    (void)outro;
    if (quantidade <= 0) return quantidade != 0;
    const uvria_CXGSVector32 *eixos[] = {&este->eixo_x, &este->eixo_y, &este->eixo_z};
    for (unsigned eixo = 0; eixo < 3; ++eixo) {
        int saldo = 0;
        float lo = projecao(*eixos[eixo], este->vertices_mundo[este->extremos[eixo][0]]);
        float hi = projecao(*eixos[eixo], este->vertices_mundo[este->extremos[eixo][1]]);
        float minimo = componente(este->minimo, eixo);
        float maximo = componente(este->maximo, eixo);
        for (int i = 0; i < quantidade; ++i) {
            float d = projecao(*eixos[eixo], pontos[i]);
            int8_t marca = 1;
            if (d > hi) { ++saldo; marca = 2; }
            else if (d < lo) { --saldo; marca = 0; }
            float v = componente(pontos[i], eixo);
            if (v > maximo) marca |= 16;
            else if (v >= minimo) marca |= 8;
            lados[3 * i + eixo] = marca;
        }
        if (saldo == quantidade || -saldo == quantidade) return 0;
    }
    return 1;
}

static bool descarta_face(int8_t a, int8_t b, int8_t c)
{
    int x = a & 7, y = b & 7, z = c & 7;
    if (x != 1 && x == y && y == z) return true;
    x = a >> 3; y = b >> 3; z = c >> 3;
    return x != 1 && x == y && y == z;
}

/* _ZN8CXGSHull11CalcTriListEP12CXGSVector32PP12CXGSTrianglePai @00439734
*/
int32_t uvria_CXGSHull_CalcTriList(uvria_CXGSHull *este, uvria_CXGSVector32 *pontos,
                     uvria_Triangulo_hull **saida, const int8_t *lados, int32_t quantidade)
{
    (void)pontos; (void)quantidade;
    int n = 0;
    for (int i = 0; i < este->n_faces; ++i) {
        const uvria_Face_hull f = este->faces[i];
        bool fora = false;
        for (int eixo = 0; eixo < 3; ++eixo)
            if (descarta_face(lados[3 * f.a + eixo], lados[3 * f.b + eixo], lados[3 * f.c + eixo])) {
                fora = true; break;
            }
        if (!fora) saida[n++] = &este->triangulos[i];
    }
    return n;
}

static bool descarta_aresta(int8_t a, int8_t b)
{
    int x = a & 7, y = b & 7;
    if (x != 1 && x == y) return true;
    x = a >> 3; y = b >> 3;
    return x != 1 && x == y;
}

/* _ZN8CXGSHull12CalcEdgeListEPP12TXGSHullEdgePai @004398e4
*/
int32_t uvria_CXGSHull_CalcEdgeList(uvria_CXGSHull *este, uvria_Aresta_hull **saida,
                                     const int8_t *lados, int32_t quantidade)
{
    (void)quantidade;
    int n = 0;
    for (int i = 0; i < este->n_arestas; ++i) {
        const uvria_Aresta_hull *ar = &este->arestas[i];
        bool fora = false;
        for (int eixo = 0; eixo < 3; ++eixo)
            if (descarta_aresta(lados[3 * ar->a + eixo], lados[3 * ar->b + eixo])) {
                fora = true; break;
            }
        if (!fora) saida[n++] = &este->arestas[i];
    }
    return n;
}
