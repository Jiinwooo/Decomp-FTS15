/* Monta o casco de colisão a partir do modelo: das marcas de colisão que ele traz ou, sem elas, de uma caixa. */
#include "uvria_CXGSHull_3.h"
#include "uvria_CXGSModel_3.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(strcmp) extern int uvria_strcmp(const char *a, const char *b);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern void *uvria_CXGSMem_Allocate_Internal(int32_t heap, uint32_t bytes, uint32_t alinhamento, int32_t modo);
UVRIA_JOGO(_ZN8CXGSHull10BuildEdgesEv) extern void uvria_CXGSHull_BuildEdges(uvria_CXGSHull_3 *este);
UVRIA_JOGO(_ZN8CXGSHull7PrecalcEv) extern void uvria_CXGSHull_Precalc(uvria_CXGSHull_3 *este);

/* As marcas do modelo têm todas o mesmo tamanho e o nome no mesmo lugar. O miolo depende do tipo. */
enum { UVRIA_MARCA_ESFERA = 0x17, UVRIA_MARCA_MALHA = 0x2a, UVRIA_MIOLO_MARCA = 48 + UVRIA_PONTEIROS(2) };
typedef struct { uint16_t tipo; uint8_t reserva[6]; uint8_t miolo[UVRIA_MIOLO_MARCA]; char nome[32]; } uvria_MarcaModelo_3;
typedef struct {
    uint16_t tipo;
    uint8_t reserva[6];
    uvria_CXGSVector32 centro;
    float raio;
    uint8_t resto[UVRIA_MIOLO_MARCA - 16];
    char nome[32];
} uvria_MarcaEsfera_3;
typedef struct {
    uint16_t tipo;
    uint8_t reserva[6];
    uint16_t vertices, faces;
    const uvria_CXGSVector32 *lista_vertices;
    const uvria_FaceCasco_3 *lista_faces;
    uint8_t resto[36];
    char nome[32];
} uvria_MarcaMalha_3;
/* Na memória é uma fila só, de tipos misturados. A divisão em duas partes serve para a prova preencher cada tipo. */
typedef struct { uvria_MarcaEsfera_3 esferas[2]; uvria_MarcaMalha_3 malhas[2]; } uvria_FilaMarcas_3;
typedef struct {
    uint8_t desconhecido_00[0x80 + UVRIA_PONTEIROS(12)];
    uint16_t n_malhas, n_marcas;
    uint8_t desconhecido_84[4];
    uvria_MalhaModelo_3 **malhas;
    uint8_t desconhecido_8c[4];
    const uvria_FilaMarcas_3 *marcas;
    uint8_t desconhecido_94[0x4c + UVRIA_PONTEIROS(10)];
    float raio;
} uvria_ModeloCasco_3;
UVRIA_TAMANHO32(uvria_MarcaModelo_3, 0x58);
UVRIA_LAYOUT32(uvria_MarcaMalha_3, lista_faces, 0x10);
UVRIA_LAYOUT32(uvria_MarcaMalha_3, nome, 0x38);
UVRIA_LAYOUT32(uvria_ModeloCasco_3, marcas, 0x90);
UVRIA_LAYOUT32(uvria_ModeloCasco_3, raio, 0xe0);
_Static_assert(sizeof(uvria_MarcaEsfera_3) == sizeof(uvria_MarcaModelo_3) && sizeof(uvria_MarcaMalha_3) == sizeof(uvria_MarcaModelo_3), "marcas de tamanhos diferentes");
_Static_assert(offsetof(uvria_MarcaEsfera_3, nome) == offsetof(uvria_MarcaModelo_3, nome) && offsetof(uvria_MarcaMalha_3, nome) == offsetof(uvria_MarcaModelo_3, nome), "nome fora do lugar");

/* Áreas que a prova entrega no new[]. O jogo não usa estes tipos. */
#define UVRIA_AREAS(n) \
    typedef struct { uvria_VerticeCasco_3 itens[n]; } uvria_VerticesProva##n##_3; \
    typedef struct { uvria_FaceCasco_3 itens[n]; } uvria_FacesProva##n##_3;
UVRIA_AREAS(1)
UVRIA_AREAS(2)
UVRIA_AREAS(3)
UVRIA_AREAS(4)
UVRIA_AREAS(8)
UVRIA_AREAS(12)
typedef struct {
    uvria_VerticesProva1_3 *v1; uvria_VerticesProva2_3 *v2; uvria_VerticesProva3_3 *v3; uvria_VerticesProva4_3 *v4; uvria_VerticesProva8_3 *v8;
    uvria_FacesProva1_3 *f1; uvria_FacesProva2_3 *f2; uvria_FacesProva3_3 *f3; uvria_FacesProva4_3 *f4; uvria_FacesProva12_3 *f12;
} uvria_AreasProvaModelo_3;

static inline bool marca_serve(const uvria_CXGSHull_3 *este, const uvria_MarcaModelo_3 *m)
{
    return !este->nome[0] || uvria_strcmp(este->nome, m->nome) == 0;
}

/* Caixa em volta das malhas do modelo. Sem malha nenhuma, um cubo que cabe no raio dele. */
static inline void caixa_do_modelo(uvria_CXGSHull_3 *este, const uvria_ModeloCasco_3 *modelo)
{
    static const uvria_ArestaCasco_3 arestas[12] = {
        {0, 1, 0, 0}, {2, 3, 0, 0}, {4, 5, 0, 0}, {6, 7, 0, 0}, {0, 2, 0, 0}, {1, 3, 0, 0},
        {4, 6, 0, 0}, {5, 7, 0, 0}, {2, 6, 0, 0}, {3, 7, 0, 0}, {0, 4, 0, 0}, {1, 5, 0, 0}
    };
    static const uvria_FaceCasco_3 faces[12] = {
        {{2, 0, 1}}, {{3, 2, 1}}, {{6, 7, 5}}, {{5, 4, 6}}, {{6, 2, 3}}, {{7, 6, 3}},
        {{0, 4, 1}}, {{1, 4, 5}}, {{7, 3, 5}}, {{1, 5, 3}}, {{2, 6, 4}}, {{2, 4, 0}}
    };
    const float infinito = __builtin_inff();
    uvria_CXGSVector32 menor = {infinito, infinito, infinito}, maior = {-infinito, -infinito, -infinito};
    bool achou = false;
    for (int i = 0; i < modelo->n_malhas; i++) {
        if (!modelo->malhas) continue;
        const uvria_MalhaModelo_3 *malha = modelo->malhas[i];
        if (!malha) continue;
        for (int j = 0; j < malha->vertices; j++) {
            const uvria_CXGSVector32 v = malha->posicoes[j];
            if (v.z > maior.z) maior.z = v.z;
            if (v.y > maior.y) maior.y = v.y;
            if (v.x > maior.x) maior.x = v.x;
            if (v.z < menor.z) menor.z = v.z;
            if (v.y < menor.y) menor.y = v.y;
            if (v.x < menor.x) menor.x = v.x;
            achou = true;
        }
    }
    if (!achou) {
        float meio = modelo->raio * 0.577350259f;
        menor = (uvria_CXGSVector32){-meio, -meio, -meio};
        maior = (uvria_CXGSVector32){meio, meio, meio};
    }
    este->n_vertices = 8;
    este->n_arestas = 12;
    este->n_faces = 12;
    este->vertices = uvria_novo_vetor(8 * sizeof *este->vertices, 0, 0);
    este->arestas = uvria_CXGSMem_Allocate_Internal(0, (uint32_t)este->n_arestas * sizeof *este->arestas, 0, 0);
    este->faces = uvria_novo_vetor((uint32_t)este->n_faces * sizeof *este->faces, 0, 8);
    for (int i = 0; i < 8; i++)
        este->vertices[i].ponto = (uvria_CXGSVector32){i & 1 ? maior.x : menor.x, i & 2 ? maior.y : menor.y, i & 4 ? maior.z : menor.z};
    for (int i = 0; i < 12; i++) {
        este->arestas[i].a = arestas[i].a;
        este->arestas[i].b = arestas[i].b;
    }
    for (int i = 0; i < 12; i++) este->faces[i] = faces[i];
}

/* _ZN8CXGSHull13ReadFromModelEP9CXGSModelPK12CXGSVector32 @004356c0
 * : defeito copiado: com mais de uma marca de malha, os números de vértice das faces não são somados à base da
 * : malha, e todas as faces apontam para os vértices da primeira.
*/
void uvria_CXGSHull_ReadFromModel(uvria_CXGSHull_3 *este, uvria_ModeloCasco_3 *modelo, const uvria_CXGSVector32 *desloca)
{
    const uvria_AreasProvaModelo_3 *areas_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)areas_da_prova;
    este->n_vertices = 0;
    este->n_faces = 0;
    este->n_esferas = 0;
    este->raio = 0;
    este->raio_maximo = 0;
    if (este->vertices) {
        uvria_apaga_vetor(este->vertices);
        este->vertices = NULL;
    }
    if (este->faces) {
        uvria_apaga_vetor(este->faces);
        este->faces = NULL;
    }
    if (este->esferas) {
        uvria_apaga_vetor(este->esferas);
        este->esferas = NULL;
    }
    if (modelo) {
        const int n_marcas = modelo->n_marcas;
        const uvria_MarcaModelo_3 *marcas = (const uvria_MarcaModelo_3 *)modelo->marcas;
        int32_t esferas = 0, vertices = 0, faces = 0;
        for (int i = 0; i < n_marcas; i++) {
            if (!marca_serve(este, &marcas[i])) continue;
            if (marcas[i].tipo == UVRIA_MARCA_ESFERA) {
                esferas++;
            } else if (marcas[i].tipo == UVRIA_MARCA_MALHA) {
                const uvria_MarcaMalha_3 *m = (const uvria_MarcaMalha_3 *)&marcas[i];
                vertices += m->vertices;
                faces += m->faces;
            }
        }
        if (esferas > 0) {
            este->n_esferas = esferas;
            este->esferas = uvria_novo_vetor((uint32_t)esferas * sizeof *este->esferas, 0, 0);
            int32_t k = 0;
            for (int i = 0; i < n_marcas; i++) {
                if (!marca_serve(este, &marcas[i]) || marcas[i].tipo != UVRIA_MARCA_ESFERA) continue;
                const uvria_MarcaEsfera_3 *m = (const uvria_MarcaEsfera_3 *)&marcas[i];
                uvria_CXGSVector32 c = m->centro;
                if (desloca) c = (uvria_CXGSVector32){c.x + desloca->x, c.y + desloca->y, c.z + desloca->z};
                este->esferas[k++] = (uvria_EsferaCasco_3){c, m->raio, m->raio * m->raio};
                float alcance = __builtin_sqrtf(m->centro.x * m->centro.x + m->centro.y * m->centro.y + m->centro.z * m->centro.z) + m->raio;
                if (este->raio_maximo > alcance) alcance = este->raio_maximo;
                este->raio_maximo = alcance;
            }
        }
        if (vertices > 0) {
            este->n_vertices = vertices;
            este->n_faces = faces;
            este->vertices = uvria_novo_vetor((uint32_t)este->n_vertices * sizeof *este->vertices, 0, 0);
            este->faces = uvria_novo_vetor((uint32_t)este->n_faces * sizeof *este->faces, 0, 8);
            int32_t v = 0, f = 0;
            for (int i = 0; i < n_marcas; i++) {
                if (!marca_serve(este, &marcas[i]) || marcas[i].tipo != UVRIA_MARCA_MALHA) continue;
                const uvria_MarcaMalha_3 *m = (const uvria_MarcaMalha_3 *)&marcas[i];
                for (int j = 0; j < m->vertices; j++, v++) {
                    uvria_CXGSVector32 *p = &este->vertices[v].ponto;
                    *p = m->lista_vertices[j];
                    if (desloca) *p = (uvria_CXGSVector32){p->x + desloca->x, p->y + desloca->y, p->z + desloca->z};
                }
                for (int j = 0; j < m->faces; j++) este->faces[f++] = m->lista_faces[j];
            }
            uvria_CXGSHull_BuildEdges(este);
        } else if (esferas <= 0) {
            caixa_do_modelo(este, modelo);
        }
    }
    uvria_CXGSHull_Precalc(este);
    este->modelo = modelo;
}
