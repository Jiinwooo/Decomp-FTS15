/* Abre o roteiro de uma cena em NIS: e cola no lugar o conteúdo de cada <Include>. */
#include "uvria_CNISXmlReader_2.h"
#include "uvria_CXGSFile.h"
#include "uvria_fts15_libc.h"
typedef struct { char letra; } uvria_Letra_roteiro;
typedef struct { char texto[40]; } uvria_Roteiro_2;      /* só para a prova: um arquivo pequeno */
UVRIA_JOGO(_ZTV13CNISXmlReader) extern const void *const uvria_vt_CNISXmlReader[];
UVRIA_JOGO(_ZN17CXGSXmlReaderNodeC2Ev) extern uvria_CXGSXmlReaderNode *uvria_CXGSXmlReaderNode_cria(uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN13CXGSXmlReader12CreateXmlDocEv) extern void uvria_CXGSXmlReader_CreateXmlDoc(uvria_CNISXmlReader_2 *este);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
extern uvria_CNISXmlReader_2 *uvria_CNISXmlReader_cria(uvria_CNISXmlReader_2 *este, const char *nome);
static char *nome_no_nis(const char *nome)
{
    bool falta = strncmp("NIS", nome, 3) != 0;
    uint32_t total = (uint32_t)strlen(nome) + (falta ? 4 : 0) + 1;
    char *completo = uvria_novo_vetor(total, 0, 0);
    memset(completo, 0, total);
    strcat(completo, falta ? "NIS:" : "");
    strcat(completo, nome);
    return completo;
}
/* Troca um <Include>arquivo</Include> pelo texto do arquivo. Devolve onde continuar a busca, ou nulo se falhou. */
static char *inclui(uvria_CNISXmlReader_2 *este, char *abre, int *tamanho)
{
    char *nome = abre + 9, *fecha = strstr(nome, "</Include>");
    if (!fecha) { este->erro = 3; return NULL; }
    int letras = (int)(fecha - nome);
    char *arquivo = uvria_novo_vetor((uint32_t)letras + 1, 0, 0);
    strncpy(arquivo, nome, (size_t)letras);
    arquivo[letras] = 0;
    char *completo = nome_no_nis(arquivo);
    uvria_apaga_vetor(arquivo);
    uvria_CNISXmlReader_2 *outro = uvria_novo(sizeof *outro, 0, 0);
    uvria_CNISXmlReader_cria(outro, completo);
    if (outro->erro) { este->erro = outro->erro; return NULL; }
    int antes = (int)(abre - este->bruto), miolo = (int)strlen(outro->texto), total = *tamanho + miolo;
    char *junto = uvria_novo_vetor((uint32_t)(total - 9), 0, 0);
    strncpy(junto, este->bruto, (size_t)antes);
    strncpy(junto + antes, outro->texto, (size_t)miolo);
    char *resto = junto + antes + miolo;
    strncpy(resto, fecha + 10, (size_t)(*tamanho - 10 - antes));
    junto[total - 10] = 0;
    if (este->bruto) uvria_apaga_vetor(este->bruto);
    uvria_apaga_vetor(completo);
    outro->vt->destroi_e_apaga(outro);
    este->bruto = junto;
    *tamanho = total;
    return resto;
}
/* _ZN13CNISXmlReaderC1EPKc @002f18a8 : guarda: tamanho do arquivo sem limite no texto lido
*/
uvria_CNISXmlReader_2 *uvria_CNISXmlReader_cria(uvria_CNISXmlReader_2 *este, const char *nome)
{
    uvria_CXGSXmlReaderNode_cria(&este->raiz);
    este->vt = (const uvria_CNISXmlReader_2_vt *)(uvria_vt_CNISXmlReader + 2);
    este->texto = NULL;
    este->erro = 0;
    char *completo = nome_no_nis(nome);
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(completo, "rb", 0);
    if (!arquivo) { este->erro = 1; return este; }  /* a original também esquece o nome aqui */
    if (!arquivo->vt->aberto(arquivo)) este->erro = 2;
    else {
        const uvria_AtributosArquivo *a = arquivo->vt->atributos(arquivo);
        este->bruto = uvria_novo_vetor((uint32_t)a->tamanho + 1, 0, 0);
        int tamanho = (int)arquivo->vt->Read(arquivo, este->bruto, a->tamanho);
        este->bruto[(uint32_t)a->tamanho] = 0;
        este->texto = uvria_novo_vetor((uint32_t)tamanho + 1, 0, 0);
        strcpy(este->texto, este->bruto);
        char *busca = este->bruto;
        while (busca && (busca = strstr(busca, "<Include>"))) busca = inclui(este, busca, &tamanho);
        if (!este->erro) uvria_CXGSXmlReader_CreateXmlDoc(este);
        else {
            if (este->texto) uvria_apaga_vetor(este->texto);
            este->texto = NULL;
        }
        if (completo) uvria_apaga_vetor(completo);
    }
    arquivo->vt->destroi_e_apaga(arquivo);
    return este;
}
