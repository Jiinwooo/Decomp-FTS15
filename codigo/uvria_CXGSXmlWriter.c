/* Escreve a árvore XML para um arquivo, crua ou compactada. */
#include "uvria_CXGSXml_limpa.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN17CXGSXmlMemWrapper8MemAllocEj) extern void *uvria_CXGSXmlMemWrapper_MemAlloc(uint32_t bytes);
UVRIA_JOGO(_ZN17CXGSXmlMemWrapper7MemFreeEPv) extern void uvria_CXGSXmlMemWrapper_MemFree(void *memoria);
UVRIA_JOGO(_ZN8rapidxml11memory_poolIcE15allocate_stringEPKcj) extern char *uvria_rapidxml_allocate_string(uvria_PoolXml_writer *pool, const char *texto, uint32_t tamanho);
UVRIA_JOGO(_ZN8rapidxml11memory_poolIcE13allocate_nodeENS_9node_typeEPKcS4_jj) extern uvria_NoXml_writer *uvria_rapidxml_allocate_node(uvria_PoolXml_writer *pool, int32_t tipo, const char *nome, const char *valor, uint32_t tamanho_nome, uint32_t tamanho_valor);
UVRIA_JOGO(_ZN17CXGSXmlWriterNode12GetPrintSizeEj) extern uint32_t uvria_CXGSXmlWriterNode_GetPrintSize(uvria_CXGSXmlWriter *este, uint32_t nivel);
UVRIA_JOGO(_ZN8rapidxml8internal10print_nodeIPccEET_S3_PKNS_8xml_nodeIT0_EEii) extern char *uvria_rapidxml_print_node(char *saida, const uvria_NoXml_writer *no, int32_t flags, int32_t nivel);
UVRIA_JOGO(compress) extern int32_t uvria_compress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes);
UVRIA_JOGO(_Z9XGSEncodePvij) extern void uvria_XGSEncode(void *dados, int32_t bytes, uint32_t chave);
bool uvria_CXGSXmlWriter_Print_arquivo(uvria_CXGSXmlWriter *, uvria_CXGSFile *, bool, uint32_t);

/* _ZN13CXGSXmlWriter5PrintEPKcbj @0044a9b0 */
bool uvria_CXGSXmlWriter_Print(uvria_CXGSXmlWriter *este, const char *nome, bool compacto, uint32_t chave)
{
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(nome, "w", 0);
    if (!arquivo) return false;
    bool ok = false;
    if (arquivo->vt->aberto(arquivo)) {
        bool comprimir = compacto || strstr(nome, ".zl") || strstr(nome, ".dat");
        ok = uvria_CXGSXmlWriter_Print_arquivo(este, arquivo, comprimir, chave);
    }
    arquivo->vt->destroi_e_apaga(arquivo);
    return ok;
}

/* _ZN13CXGSXmlWriterC1EPKc @0044a718 : 0x44a7fc–0x44a80c requer um filho anterior; o construtor acaba de zerar o primeiro filho e allocate_node não anexa nós.
*/
uvria_CXGSXmlWriter *uvria_CXGSXmlWriter_cria(uvria_CXGSXmlWriter *este, const char *nome)
{
    uvria_DocumentoXml_writer *doc = uvria_novo(sizeof *doc, 0, 0);
    doc->no.base.nome = NULL;
    doc->no.base.valor = NULL;
    doc->no.base.pai = NULL;
    doc->no.tipo = 0;
    doc->no.primeiro_filho = NULL;
    doc->no.primeiro_atributo = NULL;
    doc->pool.bloco = &doc->pool.reserva;
    doc->pool.livre = (uint8_t *)&doc->pool.reserva;
    doc->pool.fim = doc->pool.resto + sizeof doc->pool.resto;
    este->documento = doc;
    doc->pool.alocar = uvria_CXGSXmlMemWrapper_MemAlloc;
    doc->pool.liberar = uvria_CXGSXmlMemWrapper_MemFree;
    char *copia = uvria_rapidxml_allocate_string(&doc->pool, nome, 0);
    uvria_NoXml_writer *raiz = uvria_rapidxml_allocate_node(&este->documento->pool, 1, copia, NULL, 0, 0);
    este->raiz = raiz;
    uvria_NoXml_writer *pai = &este->documento->no;
    if (pai->primeiro_filho) {
        raiz->anterior = pai->ultimo_filho;
        pai->ultimo_filho->proximo = raiz;
    } else {
        raiz->anterior = NULL;
        pai->primeiro_filho = raiz;
    }
    pai->ultimo_filho = raiz;
    raiz->base.pai = pai;
    raiz->proximo = NULL;
    return este;
}

/* _ZN13CXGSXmlWriter5PrintEP8CXGSFilebj @0044aaa0
*/
bool uvria_CXGSXmlWriter_Print_arquivo(uvria_CXGSXmlWriter *este, uvria_CXGSFile *arquivo, bool compacto, uint32_t chave)
{
    uint32_t estimativa = uvria_CXGSXmlWriterNode_GetPrintSize(este, 0);
    char *texto = uvria_novo_vetor(estimativa * 2u, 0, 0);
    char *fim = uvria_rapidxml_print_node(texto, &este->documento->no, 0, 0);
    uint32_t bytes = (uint32_t)(fim - texto);
    *fim = '\0';
    int64_t escritos;
    if (compacto) {
        ++bytes;
        uint32_t cabe = bytes + 1024u;
        uint8_t *destino = uvria_novo_vetor(cabe, 0, 0);
        uvria_compress(destino, &cabe, (const uint8_t *)texto, bytes);
        if (chave) uvria_XGSEncode(destino, (int32_t)cabe, chave);
        escritos = arquivo->vt->Write(arquivo, destino, cabe);
        if (destino) uvria_apaga_vetor(destino);
        bytes = cabe;
    } else {
        escritos = arquivo->vt->Write(arquivo, texto, bytes);
    }
    if (texto) uvria_apaga_vetor(texto);
    return escritos == (int64_t)bytes;
}

/* _ZN13CXGSXmlWriterD2Ev @0044a840
 * O trecho morto é o destrutor do pool repetindo a limpeza que acabou de deixar só a reserva.
*/
uvria_CXGSXmlWriter *uvria_CXGSXmlWriter_destroi(uvria_CXGSXmlWriter *este)
{
    uvria_xml_apaga_documento(&este->documento);
    return este;
}
