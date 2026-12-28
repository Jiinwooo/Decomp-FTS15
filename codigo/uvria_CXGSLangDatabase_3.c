/* Banco de traduções: nomes dos textos, em ordem alfabética, para achar um texto pelo nome. */
#include "uvria_CXGSFile.h"
typedef struct { uint32_t bytes; int32_t idioma; } uvria_LangEntrada_3;
typedef struct { char *nome; } uvria_LangNome_3;
typedef struct { int32_t indice; } uvria_LangIndice_3;
typedef struct {
    uvria_CXGSFile *arquivo;
    uvria_letra *unicode, **textos;
    char *ascii, **textos_ascii;
    int32_t total_textos, total_idiomas;
    uvria_LangEntrada_3 *idiomas;
    int32_t idioma_atual;
    char *nome_extra;
    uint8_t pronto, desconhecido_29[3];
    int32_t indice_maior;
    uint8_t gerar_ascii, desconhecido_31[3];
    uint32_t desconhecido_34;
    char *dados_nomes;
    uvria_LangNome_3 *nomes;
    uvria_LangIndice_3 *indices;
} uvria_LangDatabase_3;
UVRIA_LAYOUT32(uvria_LangDatabase_3, pronto, 0x28);
UVRIA_LAYOUT32(uvria_LangDatabase_3, nomes, 0x3c);
UVRIA_TAMANHO32(uvria_LangDatabase_3, 0x44);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);

/* Ordena os nomes por inserção, levando junto o número de cada texto. */
static inline void ordena_nomes(uvria_LangDatabase_3 *este)
{
    for (int32_t i = 1; i < este->total_textos; i++) {
        char *nome = este->nomes[i].nome;
        const int32_t indice = este->indices[i].indice;
        int32_t vaga = i;
        while (vaga > 0 && strcmp(este->nomes[vaga - 1].nome, nome) > 0) {
            este->nomes[vaga].nome = este->nomes[vaga - 1].nome;
            este->indices[vaga].indice = este->indices[vaga - 1].indice;
            vaga--;
        }
        este->nomes[vaga].nome = nome;
        este->indices[vaga].indice = indice;
    }
}

/* _ZN16CXGSLangDatabase17LoadStringIdsFromE9ELangType @0044794c
*/
bool uvria_CXGSLangDatabase_LoadStringIdsFrom(uvria_LangDatabase_3 *este, int32_t idioma)
{
    enum { UVRIA_CABECALHO = 24 };
    if (!este->pronto) return false;
    if (este->nomes) {
        uvria_apaga_vetor(este->nomes);
        este->nomes = NULL;
    }
    if (este->dados_nomes) {
        uvria_apaga_vetor(este->dados_nomes);
        este->dados_nomes = NULL;
    }
    if (este->indices) {
        uvria_apaga_vetor(este->indices);
        este->indices = NULL;
    }
    uint32_t desloca = 0;
    for (int32_t i = 0; i < este->total_idiomas; i++) {
        if (este->idiomas[i].idioma != idioma) {
            desloca += este->idiomas[i].bytes;
            continue;
        }
        uvria_CXGSFile *f = este->arquivo;
        f->vt->buscar(f, UVRIA_CABECALHO, 0);
        f = este->arquivo;
        f->vt->buscar(f, (uint32_t)este->total_idiomas * sizeof(uvria_LangEntrada_3), 1);
        f = este->arquivo;
        f->vt->buscar(f, (int32_t)desloca, 1);
        const uint32_t letras = este->idiomas[i].bytes >> 1;
        uvria_letra *largo = uvria_novo_vetor(letras * sizeof *largo, 0, 0);
        este->dados_nomes = uvria_novo_vetor(letras, 0, 0);
        este->nomes = uvria_novo_vetor((uint32_t)este->total_textos * sizeof *este->nomes, 0, 0);
        este->indices = uvria_novo_vetor((uint32_t)este->total_textos * sizeof *este->indices, 0, 0);
        f = este->arquivo;
        f->vt->Read(f, largo, letras * sizeof *largo);
        for (uint32_t j = 0; j < letras; j++) este->dados_nomes[j] = (char)largo[j];
        este->nomes[0].nome = este->dados_nomes;
        const uvria_letra *u = largo;
        char *nome = este->dados_nomes;
        for (int32_t j = 1; j < este->total_textos; j++) {
            for (; *u; u++) nome++;
            u++;
            nome++;
            este->nomes[j].nome = nome;
        }
        if (largo) uvria_apaga_vetor(largo);
        for (int32_t j = 0; j < este->total_textos; j++) este->indices[j].indice = j;
        ordena_nomes(este);
        return true;
    }
    return false;
}
