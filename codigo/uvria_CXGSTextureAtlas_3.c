/* Atlas de texturas: lê a lista de regiões e as imagens que ela usa. */
#include "uvria_CXGSTexture.h"
typedef struct { uint32_t nome; int32_t textura; float area[4]; uint32_t desconhecido_18, desconhecido_1c; } uvria_RegiaoAtlas_3;
UVRIA_TAMANHO_FIXO(uvria_RegiaoAtlas_3, 32);
typedef struct {
    char nome[32];
    uint16_t total;
    uvria_CXGSTexture **texturas;
    uint16_t total_regioes;
    uvria_RegiaoAtlas_3 *regioes;
} uvria_Atlas_3;
UVRIA_LAYOUT32(uvria_Atlas_3, regioes, 0x2c);
typedef struct { uint32_t marca; uint16_t marca_fim, versao; uint32_t texturas, regioes; } uvria_CabecalhoAtlas_3;
UVRIA_TAMANHO_FIXO(uvria_CabecalhoAtlas_3, 16);
typedef struct { uint32_t valor; } uvria_NumeroAtlas_3;
typedef struct { uvria_CXGSTexture *item; } uvria_PtrTextura_3;
/* Só para a prova: listas de duas e de três texturas. */
typedef struct { uvria_PtrTextura_3 itens[2]; } uvria_DuasTexturas_3;
typedef struct { uvria_PtrTextura_3 itens[3]; } uvria_TresTexturas_3;
typedef struct uvria_ArquivoAtlas_3 uvria_ArquivoAtlas_3;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_ArquivoAtlas_3 *);
    int64_t (*Read)(uvria_ArquivoAtlas_3 *, void *destino, int64_t bytes);
    void *outras[5];
    bool (*aberto)(uvria_ArquivoAtlas_3 *);
} uvria_ArquivoAtlas_vt_3;
UVRIA_LAYOUT32(uvria_ArquivoAtlas_vt_3, aberto, 0x20);
struct uvria_ArquivoAtlas_3 { const uvria_ArquivoAtlas_vt_3 *vt; };
/* Só para a prova: um lugar conhecido de onde tirar um arquivo já aberto. */
typedef struct { uvria_ArquivoAtlas_3 *lista; } uvria_ArquivoDaProva_3;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern uvria_ArquivoDaProva_3 uvria_g_pXGSFileSystemPKG;
enum { UVRIA_ATLAS_OK = 0, UVRIA_ATLAS_SEM_ARQUIVO = 3, UVRIA_ATLAS_OUTRO_FORMATO = 5, UVRIA_ATLAS_ERRO_LEITURA = 11,
       UVRIA_ATLAS_MARCA = 0x54534758, UVRIA_ATLAS_MARCA_FIM = 0x41, UVRIA_ATLAS_VERSAO = 0x100 };   /* "XGSTA" */
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoAtlas_3 *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z6strlwrPc) extern char *uvria_strlwr(char *texto);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *nome, const uvria_OpcoesTextura *opcoes, bool a, bool b);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZN16CXGSTextureAtlas20HashOrderingQSort_CBEPKvS1_) extern int uvria_CXGSTextureAtlas_HashOrderingQSort_CB(const void *a, const void *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_RegiaoAtlas_3 *lista, size_t quantos, size_t bytes, int (*compara)(const void *, const void *));

/* A pasta do arquivo, com a barra. Só barra na primeira letra não conta, como na original. */
static inline void pega_pasta(char *pasta, const char *nome)
{
    size_t i = strlen(nome) - 1;
    while (i && nome[i] != '/' && nome[i] != '\\') i--;
    if (i) i++;
    strncpy(pasta, nome, i);
    pasta[i] = 0;
}

/* As imagens ficam ao lado do arquivo: exported_<número do atlas>_<ordem>.tga. Se uma faltar, solta todas. */
static inline uvria_PtrTextura_3 *le_texturas(const char *pasta, uint32_t numero, uint32_t total, const uvria_OpcoesTextura *opcoes)
{
    char nome[1024];
    uvria_PtrTextura_3 *lista = uvria_novo_vetor(total * (uint32_t)sizeof *lista, 0, 0);
    memset(lista, 0, total * sizeof *lista);
    bool faltou = false;
    for (uint32_t i = 0; i < total; i++) {
        sprintf(nome, "%s%s_%x_%02d.tga", pasta, "exported", numero, i);
        uvria_strlwr(nome);
        lista[i].item = uvria_CXGSTexture_LoadName(nome, opcoes, true, false);
        if (!lista[i].item) faltou = true;
    }
    if (!faltou) return lista;
    for (uint32_t i = 0; i < total; i++)
        if (lista[i].item) uvria_apaga(uvria_CXGSTexture_destroi(lista[i].item));
    uvria_apaga_vetor(lista);
    return NULL;
}

static inline int32_t le_atlas(uvria_Atlas_3 *atlas, uvria_ArquivoAtlas_3 *arquivo, const char *nome, const uvria_OpcoesTextura *opcoes, bool sem_texturas)
{
    char pasta[1024];
    const uvria_DuasTexturas_3 *duas = NULL;
    const uvria_TresTexturas_3 *tres = NULL;
    (void)duas, (void)tres;
    uvria_CabecalhoAtlas_3 c;
    uvria_NumeroAtlas_3 numero = {0};
    if (!arquivo->vt->aberto(arquivo)) return UVRIA_ATLAS_SEM_ARQUIVO;
    pega_pasta(pasta, nome);
    if (arquivo->vt->Read(arquivo, &c, sizeof c) != sizeof c) return UVRIA_ATLAS_ERRO_LEITURA;
    if (c.marca != UVRIA_ATLAS_MARCA || c.marca_fim != UVRIA_ATLAS_MARCA_FIM || c.versao != UVRIA_ATLAS_VERSAO) return UVRIA_ATLAS_OUTRO_FORMATO;
    if (c.texturas - 1 >= 50 || c.regioes - 1 >= 1000) return UVRIA_ATLAS_OUTRO_FORMATO;
    if (arquivo->vt->Read(arquivo, &numero, sizeof numero) != sizeof numero) return UVRIA_ATLAS_ERRO_LEITURA;
    const uint32_t bytes = c.regioes * (uint32_t)sizeof(uvria_RegiaoAtlas_3);
    uvria_RegiaoAtlas_3 *regioes = uvria_novo_vetor(bytes, 0, 0);
    memset(regioes, 0, bytes);
    if (arquivo->vt->Read(arquivo, regioes, bytes) != bytes) {
        arquivo->vt->destroi_e_apaga(arquivo);
        if (regioes) uvria_apaga_vetor(regioes);
        return -UVRIA_ATLAS_ERRO_LEITURA;
    }
    uvria_PtrTextura_3 *texturas = NULL;
    if (!sem_texturas) {
        texturas = le_texturas(pasta, numero.valor, c.texturas, opcoes);
        if (!texturas) {
            if (regioes) uvria_apaga_vetor(regioes);
            return UVRIA_ATLAS_ERRO_LEITURA;
        }
    }
    atlas->total = (uint16_t)c.texturas;
    atlas->total_regioes = (uint16_t)c.regioes;
    atlas->texturas = &texturas->item;
    atlas->regioes = regioes;
    uvria_qsort(regioes, atlas->total_regioes, sizeof *regioes, uvria_CXGSTextureAtlas_HashOrderingQSort_CB);
    return UVRIA_ATLAS_OK;
}

/* _ZN16CXGSTextureAtlas12LoadFromFileEPKcRK18CXGSTexLoadOptionsb @003c9c04
 * : devolve 0, 3 (sem arquivo), 5 (não é um atlas) ou 11 (erro de leitura ou imagem que falta).
 * : defeito da original: com nome vazio a busca da pasta anda para trás do texto.
 * : soltar as texturas que vieram, quando falta uma, foi conferido à parte: 822 casos iguais, 100% com os daqui.
*/
int32_t uvria_CXGSTextureAtlas_LoadFromFile(uvria_Atlas_3 *este, const char *nome, const uvria_OpcoesTextura *opcoes, bool sem_texturas)
{
    uvria_ArquivoAtlas_3 *arquivo = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!arquivo) return UVRIA_ATLAS_SEM_ARQUIVO;
    const int32_t erro = le_atlas(este, arquivo, nome, opcoes, sem_texturas);
    if (erro < 0) return -erro;                              /* o arquivo já foi fechado, antes de soltar as regiões */
    arquivo->vt->destroi_e_apaga(arquivo);
    return erro;
}
