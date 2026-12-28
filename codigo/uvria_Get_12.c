/* Triângulos de uma malha, juntando as listas e as tiras. */
#include "uvria_Modelo_12.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);

/* Abre a tira em triângulos soltos, virando um sim e outro não para manter o lado. Triângulo sem área não conta. */
static int abre_tira(const uvria_ParteMalha_12 *parte, uint16_t *faces, int destino, int32_t *total)
{
    for (int i = 2; i < parte->na_tira; ++i) {
        const uint16_t a = parte->tira[i - 2], b = parte->tira[i - 1], c = parte->tira[i];
        uint16_t *face = &faces[destino * 3];
        face[0] = a;
        face[1] = i & 1 ? c : b;
        face[2] = i & 1 ? b : c;
        if (a != b && b != c && a != c) ++destino;
        else --*total;
    }
    return destino;
}

/* _Z11GetFaceDataP9TXGSModelRPtRii @00185d30 : guarda: memória que não veio
*/
void uvria_GetFaceData(uvria_Malha_12 *malha, uint16_t **faces, int32_t *total, int parte)
{
    int soma = 0;
    *total = 0;
    for (int i = 0; i < malha->partes; ++i) {
        if (parte != -1 && parte != i) continue;
        const uvria_ParteMalha_12 *p = &malha->lista_partes[i];
        if (p->na_tira) soma += p->na_tira - 2;
        soma += p->triangulos;
        *total = soma;
    }
    *faces = uvria_novo_vetor((uint32_t)soma * 6, 0, 0);
    if (!*faces) return;
    for (int i = 0, inicio = 0, destino = 0; i < malha->partes; ++i) {
        const uvria_ParteMalha_12 *p = &malha->lista_partes[i];
        if (parte == -1 || parte == i) {
            __builtin_memcpy(&(*faces)[destino * 3], &malha->indices[inicio * 3], p->triangulos * 6u);
            destino = abre_tira(p, *faces, destino + p->triangulos, total);
        }
        inicio += p->triangulos;
    }
}
