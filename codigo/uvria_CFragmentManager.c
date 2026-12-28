/* Catálogo de shaders: busca por nome e soma das chaves dos fragmentos para o cache. */
#include "uvria_CFragmentManager.h"

/* _ZN16CFragmentManager11GetFragmentEPKc @0038fcd4
*/
uvria_FragmentoShader * uvria_CFragmentManager_GetFragment(uvria_GestorFragmentos *este,const char *nome)
{
    for(int i=0;i<este->total;i++) if(!strcasecmp(nome,este->fragmentos[i].nome)) return &este->fragmentos[i];
    return NULL;
}

/* _ZN16CFragmentManager15GenerateLibHashEv @0038fd2c
*/
void uvria_CFragmentManager_GenerateLibHash(uvria_GestorFragmentos *este)
{
    uint32_t soma=0;
    for(int i=0;i<este->total;i++) soma+=este->fragmentos[i].chave;
    este->chave=soma; este->alterado=false;
}

/* _ZN16CFragmentManagerC2Ev @0038fb64 */
uvria_GestorFragmentos *uvria_CFragmentManager_cria(uvria_GestorFragmentos *este)
{
    memset(este->fragmentos,0,sizeof(este->fragmentos)); este->total=0; este->alterado=true;
    return este;
}
/* _ZN16CFragmentManagerD1Ev @0038fb8c */
uvria_GestorFragmentos *uvria_CFragmentManager_destroi(uvria_GestorFragmentos *este){ return este; }

