/* Lista de animações de um ato: cada nome do roteiro vira os números das animações do jogo. */
#include "uvria_NISCarga.h"
#include "uvria_CNISScene_carga.h"
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7GetTextEPKc) extern const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode12CountElementEPKc) extern int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern void *uvria_NISMem_Malloc(uint32_t tamanho);
typedef struct { void *p; } uvria_Ponteiro_nis;      /* só para a prova */
typedef struct { int32_t n; } uvria_Numero_nis;
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
extern int uvria_CAnimManager_GetAnimID_nome(const char *nome);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(ANIM_uHashName) extern const uint32_t uvria_ANIM_nomes[0x5fb];
/* _ZN12CAnimManager9GetAnimIDEPKc @002b5698 : -1 se não existe
*/
int uvria_CAnimManager_GetAnimID_nome(const char *nome)
{
    uint32_t chave = uvria_XGSHash(nome);
    for (int i = 0; i < 0x5fb; i++) if (uvria_ANIM_nomes[i] == chave) return i;
    return -1;
}
/* _ZN15CNISAnimManagerC2Ev @002dea90 */
uvria_CNISAnimManager_carga *uvria_CNISAnimManager_cria(uvria_CNISAnimManager_carga *este)
{
    este->lista = NULL;
    este->total = 0;
    return este;
}
/* _ZN15CNISAnimManager7CleanUpEv @002defe4
*/
void uvria_CNISAnimManager_CleanUp(uvria_CNISAnimManager_carga *este)
{
    if (!este->lista) return;
    for (int i = 0; i < este->total; i++) {
        uvria_ListaAnim_carga *l = este->lista[i];
        if (!l) continue;
        if (l->animacoes) uvria_apaga_vetor(l->animacoes);
        uvria_apaga(l);
        este->lista[i] = NULL;
    }
    uvria_apaga_vetor(este->lista);
    este->lista = NULL;
}
static bool repetido(const char *const *nomes, int total, const char *nome)
{
    char aviso[0x200];
    for (int i = 0; i < total; i++) if (!strcmp(nome, nomes[i])) {
        snprintf(aviso, sizeof aviso, "WARNING:%s- AnimList Name duplicated. only adding 1st", nome);
        uvria_NISError_Print(4, aviso);
        return true;
    }
    return false;
}
/* Lê os nomes de uma lista e tira os que o jogo não tem. Devolve nulo se não sobrou nenhum. */
static uvria_ListaAnim_carga *le_lista(const uvria_CXGSXmlReaderNode *no, const char *nome)
{
    char aviso[0x200];
    int total = uvria_CXGSXmlReaderNode_CountElement(no, "Anim"), ruins = 0;
    int32_t *numeros = uvria_NISMem_Malloc((uint32_t)total * 4);
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(no, "Anim");
    for (int i = 0; i < total; i++) {
        const char *anim = uvria_CXGSXmlReaderNode_GetText(&filho, NULL);
        numeros[i] = uvria_CAnimManager_GetAnimID_nome(anim);
        if (numeros[i] == -1) {
            snprintf(aviso, sizeof aviso, "NISAnimList: %s-%s: Invalid AnimName", nome, anim);
            uvria_NISError_Print(4, aviso);
            ruins++;
        }
        filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "Anim");
    }
    if (ruins >= total) return NULL;
    /* defeito da original: de dois nomes ruins seguidos, só o primeiro sai */
    for (int i = 0; i < total; i++) if (numeros[i] == -1) for (int j = i; j < total - 1; j++) numeros[j] = numeros[j + 1];
    uvria_ListaAnim_carga *l = uvria_NISMem_Malloc(sizeof *l);
    if (l) {
        l->id = uvria_XGSHash(nome);
        l->animacoes = numeros;
        l->variantes = (uint8_t)(total - ruins);
    }
    return l;
}
/* _ZN15CNISAnimManagerC2EP17CXGSXmlReaderNode @002deaa0 : guarda: a original devolve ao sistema memória do bloco das cenas quando uma lista só tem nomes ruins; aqui a lista só fica vazia. Guarda também o tamanho da lista
*/
uvria_CNISAnimManager_carga *uvria_CNISAnimManager_cria_xml(uvria_CNISAnimManager_carga *este, const uvria_CXGSXmlReaderNode *no)
{
    este->lista = NULL;
    este->total = 0;
    int grupos = uvria_CXGSXmlReaderNode_CountElement(no, "NISAnimLists");
    uvria_CXGSXmlReaderNode grupo = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISAnimLists");
    for (int i = 0; i < grupos; i++) {
        este->total = (uint8_t)(este->total + uvria_CXGSXmlReaderNode_CountElement(&grupo, "AnimList"));
        grupo = uvria_CXGSXmlReaderNode_GetNextSibling(no, "NISAnimLists");      /* defeito da original: procura a partir da raiz, e não do grupo */
    }
    grupo = uvria_CXGSXmlReaderNode_GetFirstChild(no, "NISAnimLists");
    int cabem = este->total;
    este->lista = uvria_NISMem_Malloc((uint32_t)(cabem * sizeof *este->lista));
    const char **nomes = uvria_novo_vetor((uint32_t)(cabem * sizeof *nomes), 0, 0);
    este->total = 0;
    uvria_CXGSXmlReaderNode filho = uvria_CXGSXmlReaderNode_GetFirstChild(&grupo, "AnimList");
    for (int i = 0; i < grupos; i++) {
        int listas = uvria_CXGSXmlReaderNode_CountElement(&grupo, "AnimList");
        for (int j = 0; j < listas; j++) {
            if (uvria_CXGSXmlReaderNode_CountElement(&filho, "Name")) {
                const char *nome = uvria_CXGSXmlReaderNode_GetText(&filho, "Name");
                if (!repetido(nomes, este->total, nome) && este->total < cabem) {
                    nomes[este->total] = nome;
                    uvria_ListaAnim_carga *l = le_lista(&filho, nome);
                    if (!l) {
                        uvria_apaga_vetor(nomes);
                        este->lista = NULL;
                        este->total = 0;
                        return este;
                    }
                    este->lista[este->total++] = l;
                }
            }
            filho = uvria_CXGSXmlReaderNode_GetNextSibling(&filho, "AnimList");
        }
        grupo = uvria_CXGSXmlReaderNode_GetNextSibling(&grupo, "NISAnimLists");
    }
    if (nomes) uvria_apaga_vetor(nomes);
    return este;
}
