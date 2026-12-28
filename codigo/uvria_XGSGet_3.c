/* Traduz o código compacto de formato de vértice (FVF) para a lista de elementos do vértice. */
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t formato, uso, indice, posicao, instancia; } uvria_ElementoVertice_3;
enum { UVRIA_USO_POSICAO = 0, UVRIA_USO_NORMAL = 3, UVRIA_USO_TEXTURA = 5, UVRIA_USO_TANGENTE = 6, UVRIA_USO_COR = 10 };

static uint32_t elemento(uvria_ElementoVertice_3 *e, uint32_t uso, uint32_t posicao, uint32_t formato, uint32_t bytes)
{                                                                   /* formato 0 = tipo desconhecido: fica como estava */
    e->uso = uso;
    e->posicao = posicao;
    if (formato) e->formato = formato;
    return posicao + bytes;
}
static uint32_t textura(uvria_ElementoVertice_3 *e, uint32_t posicao, uint32_t tipo)
{
    return tipo == 0x200 ? elemento(e, UVRIA_USO_TEXTURA, posicao, 0x15, 4) : elemento(e, UVRIA_USO_TEXTURA, posicao, tipo == 0x100 ? 1 : 0, tipo == 0x100 ? 8 : 0);
}

/* _Z23XGSGetDescriptorFromFVFP20TXGSVertexDescriptorjjbb @00388320
*/
void uvria_XGSGetDescriptorFromFVF(uvria_ElementoVertice_3 *lista, uint32_t cabem, uint32_t fvf, bool sem_uso, bool com_instancia)
{
    static const struct { uint32_t formato, bytes; } POSICOES[5] = {{2, 12}, {0x31, 6}, {0x12, 4}, {1, 8}, {0x16, 8}};
    (void)sem_uso;
    memset(lista, 0, cabem * sizeof *lista);
    uint32_t tipo = (fvf & 0xf) - 1, total = 1, posicao;
    posicao = tipo < 5 ? elemento(lista, UVRIA_USO_POSICAO, 0, POSICOES[tipo].formato, POSICOES[tipo].bytes) : elemento(lista, UVRIA_USO_POSICAO, 0, 0, 0);
    if ((tipo = fvf & 0xf000)) {
        uint32_t formato = tipo == 0x3000 ? 0x14 : tipo == 0x2000 ? 0x1a : tipo == 0x1000 ? 2 : 0;
        posicao = elemento(&lista[total++], UVRIA_USO_NORMAL, posicao, formato, tipo == 0x3000 ? 4 : tipo == 0x2000 ? 8 : tipo == 0x1000 ? 12 : 0);
    }
    if ((tipo = fvf & 0xf0)) posicao = elemento(&lista[total++], UVRIA_USO_COR, posicao, tipo == 0x10 ? 0x10 : 0, tipo == 0x10 ? 4 : 0);
    if ((tipo = fvf & 0xf00)) {
        posicao = textura(&lista[total++], posicao, tipo);
        if ((fvf & 0xf000000) == 0x2000000) {
            lista[total].indice = 1;
            posicao = textura(&lista[total++], posicao, tipo);
        }
    }
    if ((tipo = fvf & 0xf00000)) elemento(&lista[total++], UVRIA_USO_TANGENTE, posicao, tipo == 0x300000 ? 0x14 : tipo == 0x200000 ? 0x1a : tipo == 0x100000 ? 2 : 0, 0);
    if (com_instancia)
        for (uint32_t i = 0; i < 4; i++) lista[total++] = (uvria_ElementoVertice_3){3, UVRIA_USO_TEXTURA, 12 + i, i * 16, 1};      /* as 4 linhas da matriz */
    lista[total].formato = UINT32_MAX;
}
