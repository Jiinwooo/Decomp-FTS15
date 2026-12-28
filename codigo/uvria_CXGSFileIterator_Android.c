/* Consultas do iterador e raiz com zero ou uma barra final acrescentada. */
#include "uvria_CXGSFileIterator_Android.h"
UVRIA_JOGO(_ZTV24CXGSFileIterator_Android) extern const void *const uvria_vt_CXGSFileIterator_Android[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);

/* _ZN24CXGSFileIterator_Android7IsValidEv @003c2848 */
bool uvria_CXGSFileIterator_Android_IsValid(uvria_IteradorAndroid *este)
{
    return este->diretorio!=NULL;
}

/* _ZN24CXGSFileIterator_Android11IsDirectoryEv @003c2858
*/
bool uvria_CXGSFileIterator_Android_IsDirectory(uvria_IteradorAndroid *este)
{
    return strchr(este->nome,'.')==NULL;
}

/* _ZN24CXGSFileIterator_Android13GetAttributesEP18TXGSFileAttributes @003c287c */
bool uvria_CXGSFileIterator_Android_GetAttributes(uvria_IteradorAndroid *este,uvria_AtributosArquivo *saida)
{
    (void)este; (void)saida; return false;
}

/* _ZN24CXGSFileIterator_Android7GetNameEv @003c2884 */
const char * uvria_CXGSFileIterator_Android_GetName(uvria_IteradorAndroid *este)
{
    return este->nome;
}

/* _ZN24CXGSFileIterator_AndroidC1EP22CXGSFileSystem_AndroidP9AAssetDirPc @003c26ec
*/
uvria_IteradorAndroid *uvria_CXGSFileIterator_Android_cria(uvria_IteradorAndroid *este,uvria_FSAndroid *sistema,void *diretorio,const char *raiz)
{
    este->base.vt=(const uvria_IteradorAndroidVT *)(uvria_vt_CXGSFileIterator_Android+2);
    este->sistema=sistema; este->diretorio=diretorio; este->nome=NULL;
    este->raiz=uvria_novo_vetor((uint32_t)strlen(raiz)+2u,0,0); strcpy(este->raiz,raiz);
    size_t n=strlen(este->raiz); este->fim=este->raiz+n;
    if(n && este->fim[-1]!='/'){ *este->fim++='/'; *este->fim=0; }
    return este;
}

