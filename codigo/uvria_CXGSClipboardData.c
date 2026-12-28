/* O destrutor que apaga não zera os campos prestes a serem desalocados. */
#include "uvria_CXGSClipboardData.h"
UVRIA_JOGO(_ZTV17CXGSClipboardData) extern const void *const uvria_vt_CXGSClipboardData[];
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void liberar(uvria_CXGSClipboardData *este){
    este->vt=(const uvria_ClipboardVT *)(uvria_vt_CXGSClipboardData+2);
    if(este->dados&&!este->emprestado) uvria_apaga_vetor(este->dados);
}
static uvria_CXGSClipboardData *iniciar(uvria_CXGSClipboardData *este,void *dados,unsigned n,bool externo){
    este->vt=(const uvria_ClipboardVT *)(uvria_vt_CXGSClipboardData+2);
    este->dados=dados; este->tamanho=n; este->emprestado=externo; return este;
}

/* _ZN17CXGSClipboardData10GetDataPtrEv @003ab5dc */
void * uvria_CXGSClipboardData_GetDataPtr(uvria_CXGSClipboardData *este)
{
    return este->dados;
}

/* _ZN17CXGSClipboardData10GetDataLenEv @003ab5e4 */
unsigned uvria_CXGSClipboardData_GetDataLen(uvria_CXGSClipboardData *este)
{
    return este->tamanho;
}
/* _ZN17CXGSClipboardDataC2Ev @003ab328 */
uvria_CXGSClipboardData *uvria_CXGSClipboardData_cria(uvria_CXGSClipboardData *este){ return iniciar(este,NULL,0,false); }
/* _ZN17CXGSClipboardDataC1EPvj @003ab400 */
uvria_CXGSClipboardData *uvria_CXGSClipboardData_cria_emprestado(uvria_CXGSClipboardData *este,void *dados,unsigned tamanho){ return iniciar(este,dados,tamanho,true); }
/* _ZN17CXGSClipboardDataD2Ev @003ab4f0 */
uvria_CXGSClipboardData *uvria_CXGSClipboardData_destroi(uvria_CXGSClipboardData *este){
    liberar(este); este->dados=NULL; este->tamanho=0; este->emprestado=false; return este;
}
/* _ZN17CXGSClipboardDataD0Ev @003ab58c */
void uvria_CXGSClipboardData_destroi_e_apaga(uvria_CXGSClipboardData *este){ liberar(este); uvria_apaga(este); }

