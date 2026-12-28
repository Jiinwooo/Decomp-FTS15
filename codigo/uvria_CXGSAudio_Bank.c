/* Nenhuma operação de reprodução: abertura, localização e referência de banco. */
#include "uvria_CXGSAudio_Bank.h"
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcj13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen_flags(const char *,unsigned,int);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN14CXGSAudio_BankC1EP8CXGSFilebb) extern uvria_BancoSom *uvria_CXGSAudio_Bank_cria(uvria_BancoSom *,uvria_CXGSFile *,bool,bool);
extern void uvria_CXGSAudio_Bank_Dereference(uvria_BancoSom *);
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);

/* _ZN14CXGSAudio_Bank6CreateEPKcbb @003a259c
*/
uvria_BancoSom * uvria_CXGSAudio_Bank_Create(const char *nome,bool fluxo,bool assincrono)
{
    uvria_CXGSFile *arq=uvria_CXGSFileSystem_fopen_flags(nome,0x21,0);
    if(!arq) return NULL;
    if(!arq->vt->aberto(arq)){ arq->vt->destroi_e_apaga(arq); return NULL; }
    arq->vt->buscar(arq,0,0);
    uvria_BancoSom *banco=uvria_novo(sizeof(*banco),0,0);
    uvria_CXGSAudio_Bank_cria(banco,arq,fluxo,assincrono); return banco;
}

/* _ZN14CXGSAudio_Bank8GetPatchEj @003a2eb4
*/
uvria_PatchSom * uvria_CXGSAudio_Bank_GetPatch(uvria_BancoSom *este,unsigned indice)
{
    return indice<este->total?&este->patches[indice]:NULL;
}

/* _ZN14CXGSAudio_Bank7ReleaseEv @003a2ed4 */
void uvria_CXGSAudio_Bank_Release(uvria_BancoSom *este)
{
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex); este->estado=4;
    uvria_CXGSAudio_Bank_Dereference(este); uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}


typedef struct {uint32_t passo,quantos; uvria_PatchSom itens[4];} uvria_ListaPatches;
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN14CXGSAudio_Bank11DereferenceEv @003a2dfc
*/
void uvria_CXGSAudio_Bank_Dereference(uvria_BancoSom *este)
{
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    if(--este->referencias==0){
        if(este->patches) uvria_apaga_vetor(UVRIA_DONO_DE(este->patches,uvria_ListaPatches,itens));
        if(este->metadata) uvria_apaga_vetor(este->metadata);
        uvria_CXGSMem_Free_Internal(este->dados,0);
        if(este->arquivo) este->arquivo->vt->destroi_e_apaga(este->arquivo);
        uvria_apaga(este);
    }
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}


