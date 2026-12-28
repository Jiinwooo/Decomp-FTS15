/* Abre e grava o arquivo PNG; o arquivo é destruído mesmo que não tenha aberto. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSFile.h"
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_Z13SavePngToFileP11CXGSTextureP8CXGSFile22EXGSTextureSaveQuality) extern bool uvria_SavePngToFile(uvria_CXGSTexture *,uvria_CXGSFile *,int qualidade);
/* _Z7SavePngP11CXGSTexturePKc22EXGSTextureSaveQuality @003f02e8 : a original não preserva r2 antes da gravação. SavePngToFile não lê sua qualidade, conforme a implementação ARM.
*/
int uvria_SavePng(uvria_CXGSTexture *t,const char *nome,int qualidade)
{
    if(!t->dados)return 0;
    uvria_CXGSFile *f=uvria_CXGSFileSystem_fopen(nome,"wb",0);if(!f)return 0;
    int resultado=f->vt->aberto(f)?uvria_SavePngToFile(t,f,qualidade):0;
    f->vt->destroi_e_apaga(f);return resultado;
}
