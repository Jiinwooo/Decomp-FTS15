#include "uvria_CXGSXmlWriterNode.h"
UVRIA_JOGO(_ZN8rapidxml11memory_poolIcE15allocate_stringEPKcj) extern char *uvria_rapidxml_allocate_string(void *,const char *,unsigned);
UVRIA_JOGO(_ZN8rapidxml11memory_poolIcE13allocate_nodeENS_9node_typeEPKcS4_jj) extern uvria_NoGravacao *uvria_rapidxml_allocate_node(void *,int,const char *,const char *,unsigned,unsigned);

/* _ZN17CXGSXmlWriterNode8AddChildEPKc @00449ad8
*/
uvria_RefGravacao uvria_CXGSXmlWriterNode_AddChild(uvria_RefGravacao *este,const char *nome)
{
    void *pool=este->documento->pool; char *n=uvria_rapidxml_allocate_string(pool,nome,0);
    uvria_NoGravacao *filho=uvria_rapidxml_allocate_node(pool,1,n,NULL,0,0);
    uvria_NoGravacao *pai=este->no;
    if(pai->primeiro){ filho->anterior=pai->ultimo; pai->ultimo->seguinte=filho; }
    else {filho->anterior=NULL; pai->primeiro=filho;}
    pai->ultimo=filho; filho->pai=pai; filho->seguinte=NULL;
    uvria_RefGravacao ref={este->documento,filho}; return ref;
}

/* _ZN17CXGSXmlWriterNode8SetValueEPKc @00449f74
*/
void uvria_CXGSXmlWriterNode_SetValue(uvria_RefGravacao *este,const char *valor)
{
    char *copia=uvria_rapidxml_allocate_string(este->documento->pool,valor,0);
    este->no->texto=copia; este->no->tamanho_texto=(unsigned)strlen(copia);
}


