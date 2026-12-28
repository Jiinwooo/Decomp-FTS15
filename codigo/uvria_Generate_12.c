/* Normais dos vértices e as tangentes usadas no relevo das texturas. */
#include "uvria_Modelo_12.h"
extern float sqrtf(float);
extern int memcmp(const void *, const void *, size_t);
extern int snprintf(char *, size_t, const char *, ...);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
typedef struct { uint16_t cantos[3]; } uvria_Face_12;
UVRIA_JOGO(_Z11GetFaceDataP9TXGSModelRPtRii) extern void uvria_GetFaceData(uvria_Malha_12 *malha, uvria_Face_12 **faces, int32_t *total, int parte);

typedef uvria_CXGSVector32 vetor;
typedef struct { float u, v; } uvria_TUV_12;
typedef struct { uvria_CXGSVector32 ponto; int32_t indice; } uvria_VerticeOrdenado_12;
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_VerticeOrdenado_12 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_VerticeOrdenado_12 *, const uvria_VerticeOrdenado_12 *));

static vetor soma(vetor a, vetor b) { return (vetor){a.x + b.x, a.y + b.y, a.z + b.z}; }
static vetor menos(vetor a, vetor b) { return (vetor){a.x - b.x, a.y - b.y, a.z - b.z}; }
static vetor vezes(vetor a, float k) { return (vetor){a.x * k, a.y * k, a.z * k}; }
static bool nulo(vetor a) { return a.x == 0.f && a.y == 0.f && a.z == 0.f; }
static bool iguais(vetor a, vetor b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static vetor unitario(vetor a) { return vezes(a, 1.f / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z)); }

/* Soma a tangente e a binormal do triângulo nos três vértices. */
static void soma_tangentes(const vetor *posicoes, const uvria_TUV_12 *uvs, const uint16_t *face, vetor *tangentes, vetor *binormais)
{
    const uint16_t a = face[0], b = face[1], c = face[2];
    if (b == c || a == b || a == c) return;
    const float u1 = uvs[b].u - uvs[a].u, v1 = uvs[b].v - uvs[a].v, u2 = uvs[c].u - uvs[a].u, v2 = uvs[c].v - uvs[a].v;
    const float area = u1 * v2 - u2 * v1;
    if (area == 0.f) return;
    const float inverso = 1.f / area;
    const vetor l1 = menos(posicoes[b], posicoes[a]), l2 = menos(posicoes[c], posicoes[a]);
    const vetor tangente = vezes(menos(vezes(l1, v2), vezes(l2, v1)), inverso);
    const vetor binormal = vezes(menos(vezes(l2, u1), vezes(l1, u2)), inverso);
    for (int i = 0; i < 3; ++i) {
        tangentes[face[i]] = soma(tangente, tangentes[face[i]]);
        binormais[face[i]] = soma(binormal, binormais[face[i]]);
    }
}

/* _Z18GenerateBumpMapUVsPfS_PtttP3TUVS_ @001865ac : guarda: memória que não veio e índice fora da malha
*/
void uvria_GenerateBumpMapUVs(const uvria_CXGSVector32 *posicoes, const uvria_CXGSVector32 *normais, const uint16_t *indices, uint16_t vertices, uint16_t faces, const uvria_TUV_12 *uvs, uvria_CXGSVector32 *saida)
{
    if (!posicoes || !normais || !uvs || !saida) return;
    const uint32_t bytes = vertices * 2u * (uint32_t)sizeof(vetor);
    vetor *tangentes = uvria_novo_vetor(bytes, 0, 0);
    if (!tangentes) return;
    __builtin_memset(tangentes, 0, bytes);
    for (int i = 0; i < faces; ++i) {
        const uint16_t *face = &indices[i * 3];
        if (face[0] < vertices && face[1] < vertices && face[2] < vertices) soma_tangentes(posicoes, uvs, face, tangentes, &tangentes[vertices]);
    }
    for (int i = 0; i < vertices; ++i) {
        const vetor t = tangentes[i], n = normais[i];
        const float d = n.x * t.x + n.y * t.y + n.z * t.z;
        vetor plana = {t.x - n.x * d, t.y - n.y * d, t.z - n.z * d};
        if (nulo(plana)) {
            char aviso[128];
            snprintf(aviso, sizeof aviso, "Warning - Unable to generate correct binormal for vertex %d\n", i);
            plana = (vetor){n.z, n.y, n.x};      /* a original troca x e z aqui */
        }
        saida[i] = unitario(plana);
    }
    uvria_apaga_vetor(tangentes);
}

/* LAB_001964c4 @001864c4 */
int uvria_compara_vertice(const uvria_VerticeOrdenado_12 *a, const uvria_VerticeOrdenado_12 *b)
{
    return memcmp(a, b, sizeof *a);
}

/* Para cada vértice, o primeiro que ocupa o mesmo lugar. */
static void acha_repetidos(const vetor *posicoes, int total, uvria_VerticeOrdenado_12 *ordem, uint32_t *repetido)
{
    for (int i = 0; i < total; ++i) ordem[i] = (uvria_VerticeOrdenado_12){posicoes[i], i};
    uvria_qsort(ordem, (uint32_t)total, sizeof *ordem, uvria_compara_vertice);
    for (int i = 0; i < total; ++i)
        repetido[ordem[i].indice] = i > 0 && iguais(ordem[i - 1].ponto, ordem[i].ponto) ? repetido[ordem[i - 1].indice] : (uint32_t)ordem[i].indice;
}

/* Normal da face; zero quando dois cantos estão no mesmo lugar. */
static vetor normal_da_face(vetor a, vetor b, vetor c)
{
    const vetor ab = menos(b, a), ac = menos(c, a);
    if (nulo(ab) || nulo(ac) || nulo(menos(c, b))) return (vetor){0.f, 0.f, 0.f};
    return unitario((vetor){ab.y * ac.z - ab.z * ac.y, ab.z * ac.x - ab.x * ac.z, ab.x * ac.y - ab.y * ac.x});
}

/* _Z13GenerateNormsP9TXGSModelP12CXGSVector32i @00185fa0 : guarda: memória que não veio e índice fora da malha.
 * Cobertura 99%: 0x1864a8..0x1864b0 é a saída sem lista de triângulos, e GetFaceData sempre devolve uma.
 * Trecho morto 0x186158..0x18615c: segunda conferência de malha sem vértices, dentro do caminho em que ela já tem vértices.
*/
void uvria_GenerateNorms(uvria_Malha_12 *malha, const uvria_CXGSVector32 *posicoes, int parte)
{
    const int total = malha->vertices;
    vetor *normais = malha->normais;
    uint32_t *repetido = uvria_novo_vetor((uint32_t)total * 4, 0, 0);
    uvria_VerticeOrdenado_12 *ordem = uvria_novo_vetor((uint32_t)total * 16, 0, 16);
    if (repetido && ordem) acha_repetidos(posicoes, total, ordem, repetido);
    if (ordem) uvria_apaga_vetor(ordem);
    uvria_Face_12 *faces = 0;
    int32_t quantas = 0;
    uvria_GetFaceData(malha, &faces, &quantas, parte);
    for (int i = 0; i < total; ++i) normais[i] = (vetor){0.f, 0.f, 0.f};
    for (int i = 0; i < quantas && faces && repetido; ++i) {
        const uint16_t *face = faces[i].cantos;
        if (face[0] >= total || face[1] >= total || face[2] >= total) continue;
        const uint32_t cantos[3] = {repetido[face[0]], repetido[face[1]], repetido[face[2]]};
        const vetor normal = normal_da_face(posicoes[cantos[0]], posicoes[cantos[1]], posicoes[cantos[2]]);
        for (int j = 0; j < 3; ++j) normais[cantos[j]] = soma(normal, normais[cantos[j]]);
    }
    for (int i = 0; i < total; ++i)
        if (!nulo(normais[i])) normais[i] = unitario(normais[i]);
    for (int i = 0; i < total && repetido; ++i) normais[i] = normais[repetido[i]];
    if (repetido) uvria_apaga_vetor(repetido);
    if (faces) uvria_apaga_vetor(faces);
}
