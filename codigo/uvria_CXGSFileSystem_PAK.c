#include "uvria_CXGSFileSystem_PAK.h"
UVRIA_JOGO(_ZTV18CXGSFileSystem_PAK) extern const void *const uvria_vt_CXGSFileSystem_PAK[];
UVRIA_JOGO(_ZN18CXGSFileSystem_PAKD2Ev) extern uvria_SistemaPAK *uvria_CXGSFileSystem_PAK_destroi(uvria_SistemaPAK *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN14CXGSFileSystem12TidyFilenameEPKcS1_c13EXGSMemHeapIDb) extern char *uvria_CXGSFileSystem_TidyFilename(const char *,const char *,char,int,bool);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAK20GetFileIndexInternalEPc) extern int uvria_CXGSFileSystem_PAK_GetFileIndexInternal(uvria_SistemaPAK *,char *);

/* _ZN18CXGSFileSystem_PAK12FileExistsFSEPKc @003a0294 */
bool uvria_CXGSFileSystem_PAK_FileExistsFS(uvria_SistemaPAK *este,const char *nome)
{
    char *limpo=uvria_CXGSFileSystem_TidyFilename(nome,NULL,'/',0,true);
    char *chave=uvria_CXGSFileSystem_TidyFilename(limpo,NULL,'/',0,true);
    int indice=uvria_CXGSFileSystem_PAK_GetFileIndexInternal(este,chave);
    if(chave) uvria_apaga_vetor(chave);
    if(limpo) uvria_apaga_vetor(limpo);
    return indice>=0;
}

/* _ZN18CXGSFileSystem_PAKC2Ev @0039f6a8 */
uvria_SistemaPAK *uvria_CXGSFileSystem_PAK_constroi(uvria_SistemaPAK *este)
{
    este->base.vt=(const uvria_FSAndroid_vt *)(uvria_vt_CXGSFileSystem_PAK+2);
    este->arquivo=NULL; memset(este->cabecalho,0,sizeof(este->cabecalho));
    este->indice=NULL; este->nomes=NULL; este->dados=NULL; return este;
}
/* _ZN18CXGSFileSystem_PAKD0Ev @0039f79c */
void uvria_CXGSFileSystem_PAK_destroi_e_apaga(uvria_SistemaPAK *este)
{ uvria_apaga(uvria_CXGSFileSystem_PAK_destroi(este)); }

