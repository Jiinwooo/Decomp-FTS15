/* Contagem do tamanho XML estimado, seguindo a árvore e os atributos. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_XmlNo_2 uvria_XmlNo_2;
typedef struct uvria_XmlAtributo_2 uvria_XmlAtributo_2;
struct uvria_XmlAtributo_2 {
    char *chave,*valor;
    uintptr_t tamanho_chave,tamanho_valor;
    uvria_XmlNo_2 *pai;
    uvria_XmlAtributo_2 *anterior,*proximo;
};
struct uvria_XmlNo_2 {
    char *chave,*valor;
    uintptr_t tamanho_chave,tamanho_valor;
    uvria_XmlNo_2 *pai;
    uint32_t tipo;
    uvria_XmlNo_2 *primeiro,*ultimo;
    uvria_XmlAtributo_2 *primeiro_atributo,*ultimo_atributo;
    uvria_XmlNo_2 *anterior,*proximo;
};
typedef struct {void *documento;uvria_XmlNo_2 *no;} uvria_XmlEscritor_2;
UVRIA_LAYOUT32(uvria_XmlNo_2,primeiro_atributo,0x20);
UVRIA_LAYOUT32(uvria_XmlNo_2,proximo,0x2c);
UVRIA_TAMANHO32(uvria_XmlNo_2,0x30);
UVRIA_LAYOUT32(uvria_XmlAtributo_2,proximo,0x18);
/* _ZN17CXGSXmlWriterNode12GetPrintSizeEj @00449fb0
*/
int32_t uvria_CXGSXmlWriterNode_GetPrintSize(uvria_XmlEscritor_2 *este,uint32_t indentacao)
{
    uvria_XmlNo_2 *no=este->no;
    uint32_t total=indentacao*2u+5u;
    if(no->chave)total+=no->tamanho_chave*2u;
    if(no->valor)total+=no->tamanho_valor;
    for(uvria_XmlAtributo_2 *a=no->primeiro_atributo;a;a=a->proximo){
        total+=(a->chave?a->tamanho_chave:0)+(a->valor?a->tamanho_valor:0)+5u;
        if(!a->pai)break;
    }
    for(uvria_XmlNo_2 *filho=no->primeiro;filho;filho=filho->proximo){
        uvria_XmlEscritor_2 sub={este->documento,filho};
        total+=(uint32_t)uvria_CXGSXmlWriterNode_GetPrintSize(&sub,indentacao+1u);
    }
    return (int32_t)(total+2u);
}
