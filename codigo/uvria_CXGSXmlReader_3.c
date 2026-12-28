/* Leitor de XML: abre o arquivo, descomprime se for preciso e monta a árvore com o rapidxml. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_ArquivoXML_3 uvria_ArquivoXML_3;
typedef struct { int64_t tamanho, tempo; } uvria_AtributosXML_3;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_ArquivoXML_3 *);
    int64_t (*Read)(uvria_ArquivoXML_3 *, void *destino, int64_t bytes);
    void *outras[3];
    const uvria_AtributosXML_3 *(*atributos)(uvria_ArquivoXML_3 *);
    void *fechar;
    bool (*aberto)(uvria_ArquivoXML_3 *);
} uvria_ArquivoXML_vt_3;
UVRIA_LAYOUT32(uvria_ArquivoXML_vt_3, aberto, 0x20);
struct uvria_ArquivoXML_3 { const uvria_ArquivoXML_vt_3 *vt; };
enum { UVRIA_XML_MEMORIA = 0x10000, UVRIA_XML_FOLGA = 20, UVRIA_Z_FALTA_ESPACO = -5 };
/* rapidxml::xml_document<char>: um nó da árvore e a memória de onde saem os outros. */
typedef struct {
    char *nome, *valor;
    void *letras_nome, *letras_valor;                                   /* são tamanhos, do tamanho de um ponteiro */
    void *pai;
    int32_t tipo;
    void *primeiro_no, *ultimo_no, *primeiro_atributo, *ultimo_atributo, *anterior, *proximo;       /* 0x18 */
    char *comeco, *livre, *fim;                                         /* 0x30 */
    char memoria[UVRIA_XML_MEMORIA];
    void *(*aloca)(unsigned);
    void (*libera)(void *);
} uvria_DocumentoXML_3;
UVRIA_LAYOUT32(uvria_DocumentoXML_3, memoria, 0x3c);
UVRIA_TAMANHO32(uvria_DocumentoXML_3, 0x10044);
typedef struct { const void *vt; uvria_DocumentoXML_3 *raiz, *documento; char *texto; bool falha; } uvria_LeitorXML_3;
UVRIA_LAYOUT32(uvria_LeitorXML_3, falha, 0x10);
/* Só para a prova: o arquivo que ela inventa fica pendurado aqui, para as dicas acharem as leituras dele. */
typedef struct { uvria_ArquivoXML_3 *lista; } uvria_ArquivoDaProva_3;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern uvria_ArquivoDaProva_3 uvria_g_pXGSFileSystemPKG;
UVRIA_JOGO(_ZTV13CXGSXmlReader) extern const void *const uvria_vt_CXGSXmlReader[4];
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoXML_3 *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z9XGSDecodePvij) extern void uvria_XGSDecode(void *dados, int32_t tamanho, uint32_t chave);
UVRIA_JOGO(uncompress) extern int32_t uvria_uncompress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes, int32_t extra);
UVRIA_JOGO(_ZN17CXGSXmlMemWrapper8MemAllocEj) extern void *uvria_CXGSXmlMemWrapper_MemAlloc(unsigned tamanho);
UVRIA_JOGO(_ZN17CXGSXmlMemWrapper7MemFreeEPv) extern void uvria_CXGSXmlMemWrapper_MemFree(void *dados);
UVRIA_JOGO(_ZN8rapidxml12xml_documentIcE5parseILi0EEEvPc) extern void uvria_rapidxml_parse(uvria_DocumentoXML_3 *documento, char *texto);

/* Tenta com 20 vezes o tamanho do arquivo e aumenta pela metade enquanto não couber. */
static inline void le_comprimido(uvria_LeitorXML_3 *este, uvria_ArquivoXML_3 *arquivo, int32_t bytes, uint32_t chave)
{
    uint32_t cabe = (uint32_t)bytes * UVRIA_XML_FOLGA;
    este->texto = uvria_novo_vetor(cabe, 0, 0);
    uint8_t *lido = uvria_novo_vetor((uint32_t)bytes + 1, 0, 0);
    arquivo->vt->Read(arquivo, lido, (uint32_t)bytes);
    if (chave) uvria_XGSDecode(lido, bytes, chave);
    for (;;) {
        const int32_t erro = uvria_uncompress((uint8_t *)este->texto, &cabe, lido, (uint32_t)bytes, 0);
        if (!erro) {
            if (este->texto) este->texto[cabe] = 0;
            break;
        }
        if (erro != UVRIA_Z_FALTA_ESPACO) {
            este->falha = true;
            if (este->texto) uvria_apaga_vetor(este->texto);
            este->texto = NULL;
            break;
        }
        if (este->texto) uvria_apaga_vetor(este->texto);
        cabe = cabe * 3 / 2;
        este->texto = uvria_novo_vetor(cabe, 0, 0);
    }
    if (lido) uvria_apaga_vetor(lido);
}

static inline uvria_DocumentoXML_3 *documento_vazio(void)
{
    uvria_DocumentoXML_3 *d = uvria_novo(sizeof *d, 0, 0);
    d->nome = d->valor = NULL;
    d->pai = NULL;
    d->tipo = 0;
    d->primeiro_no = d->primeiro_atributo = NULL;
    d->comeco = d->memoria;
    d->livre = d->memoria + (-(uintptr_t)d->memoria & 3);      /* cada pedido se alinha sozinho depois */
    d->fim = d->memoria + UVRIA_XML_MEMORIA;
    return d;
}

static inline void monta_arvore(uvria_LeitorXML_3 *este)
{
    este->documento = documento_vazio();
    este->documento->aloca = uvria_CXGSXmlMemWrapper_MemAlloc;
    este->documento->libera = uvria_CXGSXmlMemWrapper_MemFree;
    if (!este->texto) return;
    uvria_rapidxml_parse(este->documento, este->texto);
    este->raiz = este->documento;
}

/* _ZN13CXGSXmlReader12CreateXmlDocEv @00448fdc
*/
void uvria_CXGSXmlReader_CreateXmlDoc(uvria_LeitorXML_3 *este)
{
    monta_arvore(este);
}

/* _ZN13CXGSXmlReaderC2EPKcbj @004493e8
 * : defeito da original: arquivo que não abre derruba o jogo, porque ela só confere o ponteiro depois de usar.
*/
uvria_LeitorXML_3 *uvria_CXGSXmlReader_cria(uvria_LeitorXML_3 *este, const char *nome, bool comprimido, uint32_t chave)
{
    este->vt = &uvria_vt_CXGSXmlReader[2];
    uvria_ArquivoXML_3 *arquivo = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    arquivo->vt->aberto(arquivo);
    este->falha = false;
    const int32_t bytes = (int32_t)arquivo->vt->atributos(arquivo)->tamanho;
    if (comprimido || strstr(nome, ".zl") || strstr(nome, ".dat")) le_comprimido(este, arquivo, bytes, chave);
    else {
        este->texto = uvria_novo_vetor((uint32_t)bytes + 1, 0, 0);
        arquivo->vt->Read(arquivo, este->texto, (uint32_t)bytes);
        este->texto[bytes] = 0;
    }
    monta_arvore(este);
    if (arquivo) arquivo->vt->destroi_e_apaga(arquivo);
    return este;
}
