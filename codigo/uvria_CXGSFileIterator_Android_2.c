/* Próxima entrada do AssetManager e encerramento do iterador. */
#include "uvria_CXGSFileIterator_Android.h"
UVRIA_JOGO(_ZTV24CXGSFileIterator_Android) extern const void *const uvria_vt_CXGSFileIterator_Android[];
UVRIA_JOGO(AAssetDir_getNextFileName) extern const char *uvria_AAssetDir_getNextFileName(void *);
UVRIA_JOGO(AAssetDir_close) extern void uvria_AAssetDir_close(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN24CXGSFileIterator_Android4NextEv @003c288c
*/
int uvria_CXGSFileIterator_Android_Next(uvria_IteradorAndroid *este)
{
    *este->fim=0;
    este->nome=uvria_AAssetDir_getNextFileName(este->diretorio);
    if(!este->nome){uvria_AAssetDir_close(este->diretorio);este->diretorio=NULL;return 18;}
    return 0;
}
static void encerrar_iterador(uvria_IteradorAndroid *este)
{
    este->base.vt=(const uvria_IteradorAndroidVT *)(uvria_vt_CXGSFileIterator_Android+2);
    if(este->diretorio){uvria_AAssetDir_close(este->diretorio);este->diretorio=NULL;}
    if(este->raiz)uvria_apaga_vetor(este->raiz);
}

/* _ZN24CXGSFileIterator_AndroidD0Ev @003c27ec */
void uvria_CXGSFileIterator_Android_destroi_e_apaga(uvria_IteradorAndroid *este)
{
    encerrar_iterador(este);uvria_apaga(este);
}

/* _ZN24CXGSFileIterator_AndroidD1Ev @003c278c */
uvria_IteradorAndroid *uvria_CXGSFileIterator_Android_destroi(uvria_IteradorAndroid *este)
{
    encerrar_iterador(este);este->raiz=NULL;return este;
}
