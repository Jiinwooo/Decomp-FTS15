/* Escolha do escritor de textura: direto, ou com descarte dos níveis grandes demais. */
#include "uvria_fts15_tipos.h"
typedef struct { uint16_t largura, largura_original, altura, altura_original; } uvria_DadosEscritor_3;
typedef struct { const void *vt; uvria_DadosEscritor_3 *dados; } uvria_EscritorBase_3;
typedef struct { uvria_EscritorBase_3 base; int32_t bytes_linha, niveis; uint32_t *pixels; } uvria_EscritorMip_3;
typedef struct { uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(1)]; int32_t descartar_niveis; } uvria_OpcoesTextura_3;
typedef struct { const void *vt; } uvria_ComVt_3;                /* só o começo de qualquer escritor */
typedef struct { const void *entradas[7]; } uvria_VtEscritorMip_3;
UVRIA_TAMANHO32(uvria_EscritorBase_3, 8);
UVRIA_TAMANHO32(uvria_EscritorMip_3, 0x14);
UVRIA_JOGO(_ZTV24CXGSTextureWriterDropMip) extern const uvria_VtEscritorMip_3 uvria_vt_CXGSTextureWriterDropMip;
UVRIA_JOGO(_ZN17CXGSTextureWriterC1ERK18CXGSTexLoadOptionsiibb) extern uvria_EscritorBase_3 *uvria_CXGSTextureWriter_cria(uvria_EscritorBase_3 *este, const uvria_OpcoesTextura_3 *opcoes, int32_t largura, int32_t altura, bool a, bool b);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);

static bool divide(int32_t valor, int32_t nivel)      /* ainda dá para partir ao meio nivel vezes, sem sobra */
{
    return valor >> nivel != 0 && (int32_t)((uint32_t)(valor >> nivel) << nivel) == valor;
}

/* _ZN15CXGSTextureData19CreateTextureWriterERK18CXGSTexLoadOptionsiibb @003ce894
*/
uvria_EscritorBase_3 *uvria_CXGSTextureData_CreateTextureWriter(const uvria_OpcoesTextura_3 *opcoes, int32_t largura, int32_t altura, bool a, bool b)
{
    int32_t niveis = 0;
    while (niveis < opcoes->descartar_niveis && divide(largura, niveis + 1) && divide(altura, niveis + 1)) ++niveis;
    if (niveis == 0) {
        uvria_EscritorBase_3 *direto = uvria_novo(sizeof *direto, 0, 0);
        return uvria_CXGSTextureWriter_cria(direto, opcoes, largura, altura, a, b);
    }
    uvria_EscritorMip_3 *mip = uvria_novo(sizeof *mip, 0, 0);
    uvria_CXGSTextureWriter_cria(&mip->base, opcoes, largura >> niveis, altura >> niveis, a, b);
    uvria_ComVt_3 *objeto = (void *)mip;
    objeto->vt = &uvria_vt_CXGSTextureWriterDropMip.entradas[2];
    mip->base.dados->largura_original = (uint16_t)largura;
    mip->base.dados->altura_original = (uint16_t)altura;
    mip->bytes_linha = largura * 4;
    mip->niveis = niveis;
    mip->pixels = uvria_novo_vetor((uint32_t)(mip->bytes_linha * altura), 0, 0);
    return &mip->base;
}
