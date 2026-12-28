/* Malha do casco contra uma lista de triângulos soltos do cenário. */
#include "uvria_CXGSHull_3.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(_ZN8CXGSHull19UpdateSpherePrecalcEv) extern void uvria_CXGSHull_UpdateSpherePrecalc(uvria_CXGSHull_3 *este);
UVRIA_JOGO(_ZN8CXGSHull17UpdateMeshPrecalcEv) extern void uvria_CXGSHull_UpdateMeshPrecalc(uvria_CXGSHull_3 *este);
UVRIA_JOGO(_ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_) extern void uvria_CXGSTriangle_Setup(uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b, const uvria_CXGSVector32 *c);
UVRIA_JOGO(_ZN12CXGSTriangle27GetHitPoint_BackfaceCullingEPK12CXGSVector32S2_ff) extern float uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(const uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao, float inicio, float fim);
UVRIA_JOGO(_ZN12CXGSTriangle29GetHitPoint_NoBackfaceCullingEPK12CXGSVector32S2_ff) extern float uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(const uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *origem, const uvria_CXGSVector32 *direcao, float inicio, float fim);
UVRIA_JOGO(_ZN12CXGSTriangle33SphereIntersect_NoBackfaceCullingERK12CXGSVector32fP11TXGSHitInfo) extern bool uvria_CXGSTriangle_SphereIntersect_NoBackfaceCulling(const uvria_TrianguloCasco_3 *este, const uvria_CXGSVector32 *centro, float raio, uvria_Contato_3 *contato);

static inline uvria_CXGSVector32 mais(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z};
}
static inline uvria_CXGSVector32 menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z};
}
static inline uvria_CXGSVector32 vezes(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x * k, a.y * k, a.z * k}; }
static inline uvria_CXGSVector32 folga(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x + k, a.y + k, a.z + k}; }
static inline float produto(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline float menor3(float a, float b, float c)
{
    float m = a > b ? b : a;
    return m > c ? c : m;
}
static inline float maior3(float a, float b, float c)
{
    float m = a > b ? a : b;
    return m > c ? m : c;
}

typedef struct { float menor, maior; } uvria_Faixa_3;
typedef struct { uvria_CXGSVector32 menor, maior; } uvria_Caixa_3;

/* Corte de um segmento por um eixo da caixa: "entra" e "sai" vão de 0 a 1 ao longo dele. */
typedef struct { float entra, sai; } uvria_Trecho_3;
static inline uvria_Trecho_3 trecho_x(float passo, float ate_maior, float ate_menor)
{
    float inverso = 1.0f / passo, a = inverso * ate_maior, b = inverso * ate_menor;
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
static inline uvria_Trecho_3 aperta(uvria_Trecho_3 t, float passo, float ate_maior, float ate_menor)
{
    float inverso = 1.0f / passo, a = inverso * ate_maior, b = inverso * ate_menor;
    if (b > a) {
        if (b < t.sai) t.sai = b;
        if (a > t.entra) t.entra = a;
    } else {
        if (a < t.sai) t.sai = a;
        if (b > t.entra) t.entra = b;
    }
    return t;
}
static inline bool passa_na_caixa(uvria_CXGSVector32 passo, uvria_CXGSVector32 ate_maior, uvria_CXGSVector32 ate_menor)
{
    uvria_Trecho_3 t = trecho_x(passo.x, ate_maior.x, ate_menor.x);
    if (t.entra > t.sai) return false;
    t = aperta(t, passo.y, ate_maior.y, ate_menor.y);
    if (t.entra > t.sai) return false;
    t = aperta(t, passo.z, ate_maior.z, ate_menor.z);
    return !(t.entra > t.sai);
}

/* O triângulo inteiro fica para fora da faixa do casco naquele eixo. */
static inline bool triangulo_fora(uvria_CXGSVector32 eixo, uvria_Faixa_3 f, uvria_CXGSVector32 a, uvria_CXGSVector32 b, uvria_CXGSVector32 c)
{
    float pa = produto(eixo, a), pb = produto(eixo, b), pc = produto(eixo, c);
    if (pa >= f.maior && pb >= f.maior && pc >= f.maior) return true;
    return pc <= f.menor && pa <= f.menor && pb <= f.menor;
}
static inline bool aresta_fora(uvria_CXGSVector32 eixo, uvria_Faixa_3 f, uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    float pa = produto(eixo, a);
    if (pa > f.maior) return produto(eixo, b) > f.maior;
    if (pa < f.menor) return produto(eixo, b) < f.menor;
    return false;
}

static inline uvria_Faixa_3 faixa_do_casco(uvria_CXGSVector32 eixo, uvria_CXGSVector32 ponto, float tamanho, float margem)
{
    float p = produto(eixo, ponto);
    return (uvria_Faixa_3){p - margem, tamanho + p + margem};
}

typedef struct { const uvria_CXGSVector32 *a, *b; const uvria_TrianguloCasco_3 *triangulo; } uvria_ArestaSolta_3;
enum {
    UVRIA_MAX_TRIANGULOS = 2000, UVRIA_MAX_ARESTAS = 255, UVRIA_TABELA = 256,
    UVRIA_VAGA_LIVRE = 0xff, UVRIA_VAGA_APAGADA = 0xfe
};

/* A chave da tabela mistura os endereços dos dois vértices, então a ordem deles não muda a vaga. */
static inline uint32_t chave(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b)
{
    return (uint32_t)((int32_t)(((uint32_t)(uintptr_t)a ^ (uint32_t)(uintptr_t)b) * 21u) >> 8);
}
static inline bool mesma_aresta(const uvria_ArestaSolta_3 *e, const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b)
{
    return (e->a == a && e->b == b) || (e->b == a && e->a == b);
}

/* Aresta que entrou e saiu: o contato fica no meio dos dois pontos, com a normal da face que olha para o centro. */
static inline void junta_volta(const uvria_CXGSHull_3 *este, uvria_Contato_3 *saida, int32_t total, uvria_CXGSVector32 fim,
    const uvria_TrianguloCasco_3 *const *lista, int32_t n, float margem)
{
    saida[total].ponto = fim;
    uvria_Contato_3 *c = &saida[total - 1];
    c->ponto = vezes(mais(fim, c->ponto), 0.5f);
    uvria_CXGSVector32 direcao = menos(c->ponto, este->vertices_mundo[este->n_vertices]);
    float distancia = __builtin_sqrtf(produto(direcao, direcao));
    direcao = vezes(direcao, 1.0f / distancia);
    for (int i = 0; i < n; i++) {
        const uvria_TrianguloCasco_3 *tri = lista[i];
        if (uvria_CXGSTriangle_GetHitPoint_BackfaceCulling(tri, &este->vertices_mundo[este->n_vertices], &direcao, 0, distancia + 0.00999999978f + margem) > 0) {
            c->triangulo = tri;
            c->normal = tri->normal;
            return;
        }
    }
}

/* _ZN8CXGSHull12FindMeshHitsEPP12CXGSTriangleiR12CXGSVector32S4_fbP11TXGSHitInfoi @00437dac
 * : 1) separa os triângulos que tocam a caixa e os três eixos do casco; 2) arestas do casco contra eles;
 * : 3) arestas deles, sem repetir e sem as de faces no mesmo plano, contra as faces do casco.
 * : Copiado da original: as listas locais não têm conferência de limite, e o segundo choque da mesma aresta escreve
 * : na vaga seguinte sem contar como contato. Quando não cabe mais nada, devolve 1.
 * : Prova complementar com 33 triângulos de vértices próprios: 0x4388d0 a 0x4388d8 (tabela de 128 e 256) também iguais.
*/
int32_t uvria_CXGSHull_FindMeshHits(uvria_CXGSHull_3 *este, uvria_TrianguloCasco_3 **lista, int32_t quantidade,
    const uvria_CXGSVector32 *minimo, const uvria_CXGSVector32 *maximo, float margem, bool opcao, uvria_Contato_3 *saida, int32_t limite)
{
    if (quantidade < 1) return 0;
    const float infinito = __builtin_inff();
    uvria_Caixa_3 caixa = {{infinito, infinito, infinito}, {-infinito, -infinito, -infinito}};
    const uvria_CXGSVector32 *v = este->vertices_mundo;
    const uvria_Faixa_3 fx = faixa_do_casco(este->eixo_x, v[este->extremos[0].menor], este->tamanho.x, margem);
    const uvria_Faixa_3 fy = faixa_do_casco(este->eixo_y, v[este->extremos[1].menor], este->tamanho.y, margem);
    const uvria_Faixa_3 fz = faixa_do_casco(este->eixo_z, v[este->extremos[2].menor], este->tamanho.z, margem);
    const uvria_TrianguloCasco_3 *perto[UVRIA_MAX_TRIANGULOS];
    int32_t n = 0;
    for (int i = 0; i < quantidade; i++) {
        const uvria_TrianguloCasco_3 *tri = lista[i];
        const uvria_CXGSVector32 a = *tri->vertices[0], b = *tri->vertices[1], c = *tri->vertices[2];
        const uvria_CXGSVector32 menor = {menor3(a.x, b.x, c.x), menor3(a.y, b.y, c.y), menor3(a.z, b.z, c.z)};
        const uvria_CXGSVector32 maior = {maior3(a.x, b.x, c.x), maior3(a.y, b.y, c.y), maior3(a.z, b.z, c.z)};
        if (!(menor.x < maximo->x) || !(maior.x > minimo->x) || !(menor.y < maximo->y) || !(maior.y > minimo->y) ||
            !(menor.z < maximo->z) || !(maior.z > minimo->z)) continue;
        if (triangulo_fora(este->eixo_x, fx, a, b, c) || triangulo_fora(este->eixo_y, fy, a, b, c) || triangulo_fora(este->eixo_z, fz, a, b, c)) continue;
        perto[n++] = tri;
        if (menor.x < caixa.menor.x) caixa.menor.x = menor.x;
        if (menor.y < caixa.menor.y) caixa.menor.y = menor.y;
        if (menor.z < caixa.menor.z) caixa.menor.z = menor.z;
        if (maior.x > caixa.maior.x) caixa.maior.x = maior.x;
        if (maior.y > caixa.maior.y) caixa.maior.y = maior.y;
        if (maior.z > caixa.maior.z) caixa.maior.z = maior.z;
    }
    if (n < 1) return 0;
    caixa.menor = folga(caixa.menor, -margem);
    caixa.maior = folga(caixa.maior, margem);

    int32_t total = 0;
    float volta = 0;
    for (int i = 0; i < este->n_arestas; i++) {
        const uvria_ArestaCasco_3 *aresta = &este->arestas[i];
        const uvria_CXGSVector32 *inicio = &v[aresta->a];
        uvria_CXGSVector32 direcao = menos(v[aresta->b], *inicio);
        if (!passa_na_caixa(direcao, menos(caixa.maior, *inicio), menos(caixa.menor, *inicio))) continue;
        direcao = vezes(direcao, aresta->inverso);
        const float alcance = aresta->comprimento + margem;
        bool primeiro = true, tem_volta = false;
        for (int j = 0; j < n; j++) {
            const uvria_TrianguloCasco_3 *tri = perto[j];
            float t = uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(tri, inicio, &direcao, 0.0f - margem, alcance);
            if (!(t > -margem)) continue;
            if (limite < 1 || !saida) return 1;
            uvria_Contato_3 *c = &saida[total];
            c->triangulo = tri;
            c->material = tri->material;
            c->normal = tri->normal;
            c->profundidade = 0;
            if (primeiro) {
                total++;
                c->ponto = mais(vezes(direcao, t), *inicio);
            } else {
                volta = t;
                tem_volta = true;
            }
            primeiro = false;
        }
        if (tem_volta) junta_volta(este, saida, total, mais(vezes(direcao, volta), *inicio), perto, n, margem);
    }

    uint32_t mascara = n < 4 ? 0x0f : n < 8 ? 0x1f : n < 16 ? 0x3f : n < 32 ? 0x7f : 0xff;
    uint8_t tabela[UVRIA_TABELA];
    memset(tabela, UVRIA_VAGA_LIVRE, mascara + 1);
    uvria_ArestaSolta_3 arestas[UVRIA_MAX_ARESTAS];
    int32_t n_arestas = 0;
    for (int i = 0; i < n; i++) {
        const uvria_TrianguloCasco_3 *tri = perto[i];
        for (int lado = 0; lado < 3; lado++) {
            const uvria_CXGSVector32 *a = tri->vertices[lado], *b = tri->vertices[lado > 1 ? 0 : lado + 1];
            const uint32_t inteira = chave(a, b), vaga = mascara & inteira;
            int32_t achada = -1;
            if (tabela[vaga] != UVRIA_VAGA_LIVRE) {
                if (tabela[vaga] < UVRIA_VAGA_APAGADA && mesma_aresta(&arestas[tabela[vaga]], a, b)) {
                    achada = tabela[vaga];
                } else {
                    for (int k = 0; k < n_arestas; k++) {
                        if (chave(arestas[k].a, arestas[k].b) == inteira && mesma_aresta(&arestas[k], a, b)) {
                            achada = k;
                            break;
                        }
                    }
                }
            }
            if (achada != -1) {
                /* Aresta entre duas faces quase no mesmo plano não conta: sai da lista e a última toma o lugar dela. */
                uvria_ArestaSolta_3 *e = &arestas[achada];
                if (!(produto(tri->normal, e->triangulo->normal) > 0.999000013f)) continue;
                n_arestas--;
                tabela[vaga] = UVRIA_VAGA_APAGADA;
                if (achada < n_arestas) {
                    *e = arestas[n_arestas];
                    tabela[mascara & chave(e->a, e->b)] = (uint8_t)achada;
                }
                continue;
            }
            if (!passa_na_caixa(menos(*b, *a), folga(menos(*maximo, *a), margem), folga(menos(*minimo, *a), -margem))) continue;
            if (aresta_fora(este->eixo_x, fx, *a, *b) || aresta_fora(este->eixo_y, fy, *a, *b) || aresta_fora(este->eixo_z, fz, *a, *b)) continue;
            arestas[n_arestas] = (uvria_ArestaSolta_3){a, b, tri};
            tabela[vaga] = (uint8_t)n_arestas;
            n_arestas++;
        }
    }
    if (n_arestas < 1) return total;

    if (!este->faces_prontas) {
        for (int i = 0; i < este->n_faces; i++) {
            const uvria_FaceCasco_3 *f = &este->faces[i];
            const uvria_CXGSVector32 *m = este->vertices_mundo;
            uvria_CXGSTriangle_Setup(&este->triangulos[i], &m[f->v[2]], &m[f->v[1]], &m[f->v[0]]);
        }
        este->faces_prontas = 1;
    }
    for (int i = 0; i < n_arestas; i++) {
        const uvria_ArestaSolta_3 *e = &arestas[i];
        uvria_CXGSVector32 inicio = *e->a, direcao = menos(*e->b, inicio);
        const float comprimento = __builtin_sqrtf(produto(direcao, direcao));
        direcao = vezes(direcao, 1.0f / comprimento);
        const uvria_CXGSVector32 ao_centro = menos(este->vertices_mundo[este->n_vertices], inicio);
        if (margem > 0) inicio = mais(vezes(ao_centro, margem / __builtin_sqrtf(produto(ao_centro, ao_centro))), inicio);
        bool inverte = false;
        if (opcao) inverte = produto(ao_centro, e->triangulo->normal) > 0;
        bool primeiro = true, tem_volta = false;
        for (int j = 0; j < este->n_faces; j++) {
            float t = uvria_CXGSTriangle_GetHitPoint_NoBackfaceCulling(&este->triangulos[j], &inicio, &direcao, 0, comprimento);
            if (!(t > 0)) continue;
            if (limite < 1 || !saida) return 1;
            uvria_Contato_3 *c = &saida[total];
            const uvria_TrianguloCasco_3 *tri = e->triangulo;
            c->triangulo = tri;
            c->material = tri->material;
            c->normal = inverte ? (uvria_CXGSVector32){-tri->normal.x, -tri->normal.y, -tri->normal.z} : tri->normal;
            c->profundidade = 0;
            if (primeiro) {
                total++;
                c->ponto = mais(vezes(direcao, t), inicio);
            } else {
                volta = t;
                tem_volta = true;
            }
            primeiro = false;
        }
        if (tem_volta) junta_volta(este, saida, total, mais(vezes(direcao, volta), inicio), perto, n, 0);
    }
    return total;
}

static inline uvria_Faixa_3 faixa_do_quarteto(const uvria_Quatro_3 *q, int n)
{
    uvria_Faixa_3 f = {q->v[0], q->v[0]};
    for (int i = 1; i < n; i++) {
        if (!(f.maior > q->v[i])) f.maior = q->v[i];
        if (f.menor > q->v[i]) f.menor = q->v[i];
    }
    return f;
}
static inline uvria_Faixa_3 faixa_dos_quartetos(const uvria_Quatro_3 *q, int n)
{
    uvria_Faixa_3 f = faixa_do_quarteto(q, 4);
    for (int i = 1; i < n; i++) {
        uvria_Faixa_3 g = faixa_do_quarteto(&q[i], 4);
        if (g.menor < f.menor) f.menor = g.menor;
        if (g.maior > f.maior) f.maior = g.maior;
    }
    return f;
}

/* _ZN8CXGSHull8FindHitsEPP12CXGSTriangleifP11TXGSHitInfoi @0043770c
 * : defeito copiado: quando o número de vértices não é múltiplo de 4, a caixa sai só dos que sobraram no último quarteto.
*/
int32_t uvria_CXGSHull_FindHits_triangulos(uvria_CXGSHull_3 *este, uvria_TrianguloCasco_3 **lista, int32_t quantidade, float margem, uvria_Contato_3 *saida, int32_t limite)
{
    int32_t total = 0;
    if (este->n_esferas > 0) {
        uvria_CXGSHull_UpdateSpherePrecalc(este);
        for (int i = 0; i < este->n_esferas; i++) {
            for (int j = 0; j < quantidade; j++) {
                uvria_Contato_3 *c = &saida[total];
                if (uvria_CXGSTriangle_SphereIntersect_NoBackfaceCulling(lista[j], &este->centros_mundo[i], este->esferas[i].raio + margem, c) != 1) continue;
                if (!saida || limite < 1) return 1;
                total++;
                c->triangulo = lista[j];
            }
        }
    }
    if (este->n_vertices < 1) return total;
    uvria_CXGSHull_UpdateMeshPrecalc(este);
    const int inteiros = este->n_vertices / 4, resto = este->n_vertices - 4 * inteiros;
    uvria_Faixa_3 x = {0, 0}, y = {0, 0}, z = {0, 0};
    if (este->n_vertices >= 4) {
        x = faixa_dos_quartetos(este->mundo_x, inteiros);
        y = faixa_dos_quartetos(este->mundo_y, inteiros);
        z = faixa_dos_quartetos(este->mundo_z, inteiros);
    }
    if (resto > 0) {
        x = faixa_do_quarteto(&este->mundo_x[inteiros], resto);
        y = faixa_do_quarteto(&este->mundo_y[inteiros], resto);
        z = faixa_do_quarteto(&este->mundo_z[inteiros], resto);
    }
    const uvria_CXGSVector32 minimo = {x.menor, y.menor, z.menor}, maximo = {x.maior, y.maior, z.maior};
    return total + uvria_CXGSHull_FindMeshHits(este, lista, quantidade, &minimo, &maximo, margem, true, &saida[total], limite - total);
}
