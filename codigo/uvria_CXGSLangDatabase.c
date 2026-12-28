/* Abre a base por nome ou retorna uma linha já codificada em UTF-16. */
#include "uvria_CXGSLangDatabase.h"
UVRIA_JOGO(_ZN16CXGSLangDatabase8ShutdownEv) extern void uvria_CXGSLangDatabase_Shutdown(uvria_BaseIdiomas *);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_ZN16CXGSLangDatabase4InitEP8CXGSFilebPKc) extern bool uvria_CXGSLangDatabase_Init_arquivo(uvria_BaseIdiomas *,uvria_CXGSFile *,bool,const char *);

/* _ZN16CXGSLangDatabase4InitEPKcbS1_ @00447e30 */
bool uvria_CXGSLangDatabase_Init(uvria_BaseIdiomas *este,const char *nome,bool opcao,const char *preferido)
{
    uvria_CXGSFile *arq=uvria_CXGSFileSystem_fopen(nome,"rbB",0);
    if(!arq) return false;
    if(!arq->vt->aberto(arq)){ arq->vt->destroi_e_apaga(arq); return false; }
    return uvria_CXGSLangDatabase_Init_arquivo(este,arq,opcao,preferido);
}

/* _ZN16CXGSLangDatabase14GetUnicodeTextEi @0044803c
*/
const uvria_letra * uvria_CXGSLangDatabase_GetUnicodeText(uvria_BaseIdiomas *este,int indice)
{
    return este->unicode[indice];
}

/* _ZN16CXGSLangDatabaseC1Ev @00447524 */
uvria_BaseIdiomas *uvria_CXGSLangDatabase_cria(uvria_BaseIdiomas *este)
{
    este->arquivo=NULL; este->texto=NULL; este->unicode=NULL; este->indices=NULL; este->dados=NULL;
    este->tamanho=0; este->total=0; este->catalogo=NULL; este->idioma=-1; este->nomes=NULL; este->carregada=false;
    este->atual=0; este->troca_bytes=false; este->versao=0; este->extra_a=NULL; este->extra_b=NULL; este->extra_c=NULL; return este;
}
/* _ZN16CXGSLangDatabaseD1Ev @00447568 */
uvria_BaseIdiomas *uvria_CXGSLangDatabase_destroi(uvria_BaseIdiomas *este){ uvria_CXGSLangDatabase_Shutdown(este); return este; }

