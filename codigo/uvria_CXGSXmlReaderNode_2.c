/* Nós do RapidXML, os wrappers do jogo são um único ponteiro por valor. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_XmlNo_2 uvria_XmlNo_2;
struct uvria_XmlNo_2 {
    char *chave,*valor;
    uintptr_t tamanho_chave,tamanho_valor;       /* size_t na rapidxml */
    uvria_XmlNo_2 *pai;
    uint32_t tipo;
    uvria_XmlNo_2 *primeiro,*ultimo;
    void *primeiro_atributo,*ultimo_atributo;
    uvria_XmlNo_2 *anterior,*proximo;
};
typedef struct {uvria_XmlNo_2 *no;} uvria_CXGSXmlReaderNode;
UVRIA_LAYOUT32(uvria_XmlNo_2,primeiro,0x18);
UVRIA_LAYOUT32(uvria_XmlNo_2,proximo,0x2c);
UVRIA_TAMANHO32(uvria_XmlNo_2,0x30);
UVRIA_JOGO(_ZZN8rapidxml8xml_baseIcE7nullstrEvE4zero) extern char uvria_xml_texto_vazio;

static bool coincide(const uvria_XmlNo_2 *no,const char *nome,size_t n)
{
    size_t comprimento=no->chave?no->tamanho_chave:0;
    if(comprimento!=n)return false;
    for(size_t i=0;i<n;i++)if(no->chave[i]!=nome[i])return false;
    return true;
}
static uvria_XmlNo_2 *busca(uvria_XmlNo_2 *no,const char *nome)
{
    if(nome){
        size_t n=strlen(nome);
        while(no&&!coincide(no,nome,n))no=no->proximo;
    }
    return no;
}

/* _ZNK17CXGSXmlReaderNode13GetFirstChildEPKc @00448b94
*/
uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este,const char *nome)
{
    return (uvria_CXGSXmlReaderNode){busca(este->no->primeiro,nome)};
}
/* _ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc @00448c58
*/
uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este,const char *nome)
{
    return (uvria_CXGSXmlReaderNode){busca(este->no->proximo,nome)};
}
/* _ZNK17CXGSXmlReaderNode14GetPrevSiblingEPKc @00448d1c
*/
uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetPrevSibling(const uvria_CXGSXmlReaderNode *este,const char *nome)
{
    uvria_XmlNo_2 *no=este->no->anterior;
    if(nome)for(const size_t n=strlen(nome);no&&!coincide(no,nome,n);no=no->anterior){}
    return (uvria_CXGSXmlReaderNode){no};
}
/* _ZNK17CXGSXmlReaderNode7GetTextEPKc @00448e08
*/
const char *uvria_CXGSXmlReaderNode_GetText(const uvria_CXGSXmlReaderNode *este,const char *nome)
{
    const uvria_XmlNo_2 *no=nome?busca(este->no->primeiro,nome):este->no;
    if(!no)return NULL;
    return no->valor?no->valor:&uvria_xml_texto_vazio;
}
/* _ZNK17CXGSXmlReaderNode12CountElementEPKc @00448a24
*/
int32_t uvria_CXGSXmlReaderNode_CountElement(const uvria_CXGSXmlReaderNode *este,const char *nome)
{
    int32_t n=0;
    for(uvria_XmlNo_2 *no=busca(este->no->primeiro,nome);no;no=busca(no->proximo,nome))++n;
    return n;
}
