/* Casco de colisão: contas prévias (caixa, raio, distâncias), arestas visíveis e vértices no mundo. */
#include "uvria_CXGSHull_3.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern void *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern void *uvria_CXGSMem_Reallocate_Internal(void *memoria, int32_t heap, uint32_t bytes);

/* Tamanhos das áreas que a prova entrega no new[]. O jogo não usa estes tipos. */
typedef struct { uvria_ArestaCasco_3 itens[12]; } uvria_ArestasProva_3;
typedef struct { uint32_t tamanho_item, quantidade; uvria_TrianguloCasco_3 itens[1]; } uvria_LoteTriangulosProva1_3;
typedef struct { uint32_t tamanho_item, quantidade; uvria_TrianguloCasco_3 itens[2]; } uvria_LoteTriangulosProva2_3;
typedef struct { uint32_t tamanho_item, quantidade; uvria_TrianguloCasco_3 itens[3]; } uvria_LoteTriangulosProva3_3;
typedef struct { uvria_CXGSVector32 itens[1]; } uvria_CentrosProva1_3;
typedef struct { uvria_CXGSVector32 itens[2]; } uvria_CentrosProva2_3;
typedef struct { uvria_CXGSVector32 itens[3]; } uvria_CentrosProva3_3;
typedef struct { uvria_Quatro_3 itens[1]; } uvria_QuartetosProva1_3;
typedef struct { uvria_Quatro_3 itens[2]; } uvria_QuartetosProva2_3;
typedef struct { uvria_Quatro_3 itens[3]; } uvria_QuartetosProva3_3;
typedef struct {
    uvria_ArestasProva_3 *arestas;
    uvria_QuatroPontos_3 *pontos;
    uvria_LoteTriangulosProva1_3 *area_0;
    uvria_LoteTriangulosProva2_3 *area_1;
    uvria_LoteTriangulosProva3_3 *area_2;
    uvria_CentrosProva1_3 *area_3;
    uvria_CentrosProva2_3 *area_4;
    uvria_CentrosProva3_3 *area_5;
    uvria_QuartetosProva1_3 *area_6;
    uvria_QuartetosProva2_3 *area_7;
    uvria_QuartetosProva3_3 *area_8;
} uvria_AreasProvaCasco_3;

static inline uvria_CXGSVector32 menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z};
}
static inline float quadrado(uvria_CXGSVector32 v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

/* _ZN8CXGSHull17UpdateMeshPrecalcEv @00436f20
*/
void uvria_CXGSHull_UpdateMeshPrecalc(uvria_CXGSHull_3 *este)
{
    if (este->n_vertices > 0 && !este->malha_pronta) {
        uvria_CXGSVector32 *saida = este->vertices_mundo;
        const uvria_CXGSVector32 p = este->posicao, ex = este->eixo_x, ey = este->eixo_y, ez = este->eixo_z;
        for (int i = 0; i < este->n_quartetos; i++, saida += 4) {
            const uvria_Quatro_3 x = este->local_x[i], y = este->local_y[i], z = este->local_z[i];
            for (int k = 0; k < 4; k++) {
                este->mundo_x[i].v[k] = saida[k].x = p.x + ex.x * x.v[k] + ey.x * y.v[k] + ez.x * z.v[k];
                este->mundo_y[i].v[k] = saida[k].y = p.y + ex.y * x.v[k] + ey.y * y.v[k] + ez.y * z.v[k];
                este->mundo_z[i].v[k] = saida[k].z = p.z + ex.z * x.v[k] + ey.z * y.v[k] + ez.z * z.v[k];
            }
        }
        if (este->n_vertices > 0) {
            const uvria_CXGSVector32 *v = este->vertices_mundo;
            este->minimo = este->maximo = v[0];
            for (int i = 1; i < este->n_vertices; i++) {
                if (v[i].x < este->minimo.x) este->minimo.x = v[i].x;
                if (v[i].y < este->minimo.y) este->minimo.y = v[i].y;
                if (v[i].z < este->minimo.z) este->minimo.z = v[i].z;
                if (v[i].x > este->maximo.x) este->maximo.x = v[i].x;
                if (v[i].y > este->maximo.y) este->maximo.y = v[i].y;
                if (v[i].z > este->maximo.z) este->maximo.z = v[i].z;
            }
        }
    }
    este->malha_pronta = 1;
}

static inline bool face_tem(const uvria_FaceCasco_3 *f, uint16_t v) { return f->v[0] == v || f->v[1] == v || f->v[2] == v; }

/* Normal unitária da face. O comprimento sai antes, porque a original divide 1 por ele e multiplica depois. */
static inline uvria_CXGSVector32 normal_da_face(const uvria_CXGSHull_3 *este, const uvria_FaceCasco_3 *f)
{
    uvria_CXGSVector32 a = este->vertices[f->v[0]].ponto;
    uvria_CXGSVector32 e = menos(este->vertices[f->v[1]].ponto, a), d = menos(este->vertices[f->v[2]].ponto, a);
    uvria_CXGSVector32 n = {e.y * d.z - e.z * d.y, e.z * d.x - e.x * d.z, e.x * d.y - e.y * d.x};
    float inverso = 1.0f / __builtin_sqrtf(quadrado(n));
    return (uvria_CXGSVector32){inverso * n.x, inverso * n.y, inverso * n.z};
}


/* _ZN8CXGSHull10BuildEdgesEv @00436100
 * : guarda uma vez só cada aresta, e larga as que ficam entre duas faces quase no mesmo plano
*/
void uvria_CXGSHull_BuildEdges(uvria_CXGSHull_3 *este)
{
    const uvria_AreasProvaCasco_3 *areas_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)areas_da_prova;
    if (este->arestas) {
        uvria_CXGSMem_Free_Internal(este->arestas, 0);
        este->arestas = NULL;
    }
    este->n_arestas = 0;
    int32_t total = 0;
    este->arestas = uvria_CXGSMem_Allocate_Internal(0, (uint32_t)este->n_faces * 3 * sizeof *este->arestas, 0, 0);
    for (uint32_t i = 0; i < (uint32_t)este->n_faces; i++) {
        for (int lado = 0; lado < 3; lado++) {
            const uvria_FaceCasco_3 *face = &este->faces[i];
            uint16_t a = face->v[lado], b = face->v[lado == 2 ? 0 : lado + 1];
            bool guarda = true;
            for (uint32_t j = 0; j < (uint32_t)este->n_faces; j++) {
                const uvria_FaceCasco_3 *outra = &este->faces[j];
                if (j == i || !face_tem(outra, a) || !face_tem(outra, b)) continue;
                if (j < i) {
                    guarda = false;
                    continue;
                }
                uvria_CXGSVector32 m = normal_da_face(este, outra), n = normal_da_face(este, face);
                if (m.x * n.x + m.y * n.y + m.z * n.z > 0.999000013f) guarda = false;
            }
            if (guarda) {
                este->arestas[total].a = a;
                este->arestas[total].b = b;
                total++;
            }
        }
    }
    este->n_arestas = total;
    este->arestas = uvria_CXGSMem_Reallocate_Internal(este->arestas, 0, (uint32_t)total * sizeof *este->arestas);
}

/* O new[] do C++ guarda o tamanho do item e a quantidade antes do primeiro triângulo. */
typedef struct { uint32_t tamanho_item, quantidade; uvria_TrianguloCasco_3 itens[]; } uvria_LoteTriangulos_3;

static inline float vertice_x(const uvria_VerticeCasco_3 *v) { return v->ponto.x; }
static inline float vertice_y(const uvria_VerticeCasco_3 *v) { return v->ponto.y; }
static inline float vertice_z(const uvria_VerticeCasco_3 *v) { return v->ponto.z; }

/* Acha o vértice mais atrás e o mais à frente num eixo. */
#define UVRIA_EXTREMOS(este, eixo, campo, valor) do { \
    int32_t menor = 0, maior = 0; \
    for (int32_t i = 1; i < (este)->n_vertices; i++) { \
        float x = valor(&(este)->vertices[i]); \
        bool passa = x > valor(&(este)->vertices[maior]); \
        if (x < valor(&(este)->vertices[menor])) menor = i; \
        if (passa) maior = i; \
    } \
    (este)->extremos[eixo].menor = menor; \
    (este)->extremos[eixo].maior = maior; \
    (este)->minimo_local.campo = valor(&(este)->vertices[menor]); \
    (este)->maximo_local.campo = valor(&(este)->vertices[maior]); \
} while (0)

#define UVRIA_LARGA(ponteiro) do { \
    if (ponteiro) { \
        uvria_apaga_vetor(ponteiro); \
        (ponteiro) = NULL; \
    } \
} while (0)

/* _ZN8CXGSHull7PrecalcEv @004364b8
 * : os quartetos juntam os vértices de quatro em quatro. O último é completado com o centro da caixa, e as posições
 * : depois dele ficam com o lixo que estiver na pilha, como na original.
 * : prova complementar com vertices=0 e n_vertices=0: 0x4367fc a 0x436808 também iguais nas duas ABIs.
*/
void uvria_CXGSHull_Precalc(uvria_CXGSHull_3 *este)
{
    const uvria_AreasProvaCasco_3 *areas_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)areas_da_prova;
    const float infinito = __builtin_inff();
    uvria_CXGSVector32 minimo = {infinito, infinito, infinito}, maximo = {-infinito, -infinito, -infinito};
    for (int i = 0; i < este->n_vertices; i++) {
        uvria_CXGSVector32 v = este->vertices[i].ponto;
        if (v.z > maximo.z) maximo.z = v.z;
        if (v.y > maximo.y) maximo.y = v.y;
        if (v.x > maximo.x) maximo.x = v.x;
        if (v.z < minimo.z) minimo.z = v.z;
        if (v.y < minimo.y) minimo.y = v.y;
        if (v.x < minimo.x) minimo.x = v.x;
    }
    este->tamanho = menos(maximo, minimo);
    float maior = 0;
    for (int i = 0; i < este->n_vertices; i++) {
        float q = quadrado(este->vertices[i].ponto);
        if (q > maior) maior = q;
    }
    float raio = __builtin_sqrtf(maior);
    este->raio = raio;
    if (este->raio_maximo > raio) raio = este->raio_maximo;
    este->raio_maximo = raio;
    const uvria_CXGSVector32 centro = {(minimo.x + maximo.x) * 0.5f, (minimo.y + maximo.y) * 0.5f, (minimo.z + maximo.z) * 0.5f};
    if (este->n_vertices >= 2 || este->vertices) {
        UVRIA_EXTREMOS(este, 0, x, vertice_x);
        UVRIA_EXTREMOS(este, 1, y, vertice_y);
        UVRIA_EXTREMOS(este, 2, z, vertice_z);
    } else {
        memset(este->extremos, 0, sizeof este->extremos);
    }
    este->alcance = (uvria_CXGSVector32){0, 0, 0};
    for (int i = 0; i < este->n_vertices; i++) {
        uvria_CXGSVector32 v = este->vertices[i].ponto;
        if (v.x < 0) v.x = -v.x;
        if (v.y < 0) v.y = -v.y;
        if (v.z < 0) v.z = -v.z;
        if (v.x > este->alcance.x) este->alcance.x = v.x;
        if (v.y > este->alcance.y) este->alcance.y = v.y;
        if (v.z > este->alcance.z) este->alcance.z = v.z;
    }
    for (int i = 0; i < este->n_vertices; i++) {
        este->vertices[i].distancia = __builtin_sqrtf(quadrado(menos(este->vertices[i].ponto, centro)));
        este->vertices[i].inverso = 1.0f / este->vertices[i].distancia;
    }
    for (int i = 0; i < este->n_arestas; i++) {
        uvria_ArestaCasco_3 *a = &este->arestas[i];
        a->comprimento = __builtin_sqrtf(quadrado(menos(este->vertices[a->a].ponto, este->vertices[a->b].ponto)));
        a->inverso = 1.0f / a->comprimento;
    }
    UVRIA_LARGA(este->vertices_mundo);
    if (este->triangulos) {
        uvria_apaga_vetor(UVRIA_DONO_DE(este->triangulos, uvria_LoteTriangulos_3, itens));
        este->triangulos = NULL;
    }
    UVRIA_LARGA(este->centros_mundo);
    if (este->n_vertices >= 0) este->vertices_mundo = uvria_novo_vetor((uint32_t)((este->n_vertices + 4) / 4) * 4 * sizeof(uvria_CXGSVector32), 0, 0);
    if (este->n_faces > 0) {
        uvria_LoteTriangulos_3 *lote = uvria_novo_vetor((uint32_t)este->n_faces * sizeof(uvria_TrianguloCasco_3) + sizeof(uvria_LoteTriangulos_3), 0, 0);
        lote->tamanho_item = sizeof(uvria_TrianguloCasco_3);
        lote->quantidade = (uint32_t)este->n_faces;
        este->triangulos = lote->itens;
    }
    if (este->n_esferas > 0) este->centros_mundo = uvria_novo_vetor((uint32_t)este->n_esferas * sizeof(uvria_CXGSVector32), 0, 0);
    UVRIA_LARGA(este->local_x);
    UVRIA_LARGA(este->local_y);
    UVRIA_LARGA(este->local_z);
    UVRIA_LARGA(este->mundo_x);
    UVRIA_LARGA(este->mundo_y);
    UVRIA_LARGA(este->mundo_z);
    if (este->n_vertices > 0) {
        enum { UVRIA_ALINHA_16 = 16 };
        este->n_quartetos = (este->n_vertices + 4) / 4;
        este->local_x = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        este->local_y = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        este->local_z = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        este->mundo_x = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        este->mundo_y = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        este->mundo_z = uvria_novo_vetor((uint32_t)este->n_quartetos * sizeof(uvria_Quatro_3), 0, UVRIA_ALINHA_16);
        int inteiros = este->n_vertices / 4;
        for (int i = 0; i < inteiros; i++) {
            for (int k = 0; k < 4; k++) este->local_x[i].v[k] = este->vertices[4 * i + k].ponto.x;
            for (int k = 0; k < 4; k++) este->local_y[i].v[k] = este->vertices[4 * i + k].ponto.y;
            for (int k = 0; k < 4; k++) este->local_z[i].v[k] = este->vertices[4 * i + k].ponto.z;
        }
        int resto = este->n_vertices - 4 * inteiros;
        uvria_QuatroPontos_3 fim;
        for (int k = 0; k < resto; k++) {
            uvria_CXGSVector32 v = este->vertices[4 * inteiros + k].ponto;
            fim.x.v[k] = v.x;
            fim.y.v[k] = v.y;
            fim.z.v[k] = v.z;
        }
        fim.x.v[resto] = centro.x;
        fim.y.v[resto] = centro.y;
        fim.z.v[resto] = centro.z;
        este->local_x[inteiros] = fim.x;
        este->local_y[inteiros] = fim.y;
        este->local_z[inteiros] = fim.z;
    } else {
        este->n_quartetos = 0;
    }
    este->malha_pronta = 0;
    este->faces_prontas = 0;
    este->esferas_prontas = 0;
}
