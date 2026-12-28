/* Cache de texturas: atualização de completude e descarte de recursos.
 * Todas as chamadas de arquivo, alocação e mutex são dubladas na prova. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSFile_Buffered.h"
typedef struct {
    void *objeto;uint32_t hash,bytes,tempo,referencias,flags;
    uvria_CXGSFile *arquivo;uvria_OpcoesTextura opcoes;
} uvria_CachedImage_2;
UVRIA_TAMANHO32(uvria_CachedImage_2,0x3c);
UVRIA_LAYOUT32(uvria_CachedImage_2,flags,0x14);
UVRIA_LAYOUT32(uvria_CachedImage_2,opcoes,0x1c);
UVRIA_JOGO(_ZN16CXGSTextureCache20s_tTextureCacheMutexE) extern int uvria_CXGSTextureCache_s_tTextureCacheMutex;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_uUsedTexturesE) extern uint32_t uvria_CXGSTextureCache_s_uUsedTextures;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_pCachedImagesE) extern uvria_CachedImage_2 *uvria_CXGSTextureCache_s_pCachedImages;
UVRIA_JOGO(_ZN16CXGSTextureCache21s_uUsedMainHeapMemoryE) extern uint32_t uvria_CXGSTextureCache_s_uUsedMainHeapMemory;
UVRIA_JOGO(_Z19XGSThread_LockMutexi) extern bool uvria_XGSThread_LockMutex(int);
UVRIA_JOGO(_Z21XGSThread_UnlockMutexi) extern void uvria_XGSThread_UnlockMutex(int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);

/* _ZN16CXGSTextureCache17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv @003a6c54 : contexto não aponta para um objeto; GetTexture codifica nele a chave numérica devolvida por XGSHash. Comparação sem truncar o valor opaco em nenhuma ABI. Prova inicial com arquivo possivelmente nulo (200 casos); prova com arquivo e vtable presentes cobre os três endereços de destruição anteriormente ausentes. Fixture nativa com hashes ordenados 10/20/30/40 e sentinela 50 comprova o contexto numérico não nulo, ambos os resultados/64 bits e rejeita estragos na busca e flags. total>=1 no lugar de >=0 é equivalente no domínio válido: com zero, a original só consulta a sentinela e não acessa nenhuma entrada ativa.
*/
void uvria_CXGSTextureCache_AsyncLoadCallback(void *evento,const uvria_RetornoBuf *retorno,void *contexto)
{
    (void)evento;
    (void)uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    int total=(int32_t)uvria_CXGSTextureCache_s_uUsedTextures;
    if(total>=0){
        uintptr_t chave=(uintptr_t)contexto;
        int menor=0,maior=total;
        while(menor<=maior){
            int meio=(menor+maior)>>1;
            uvria_CachedImage_2 *p=&uvria_CXGSTextureCache_s_pCachedImages[meio];
            if((uintptr_t)p->hash==chave&&meio<total){
                if(p){
                    p->flags|=(retorno->resultado>=0&&(uint64_t)retorno->resultado==(uint64_t)p->bytes)?0x20000000u:0x10000000u;
                    if(p->arquivo)p->arquivo->vt->destroi_e_apaga(p->arquivo);
                    p->arquivo=NULL;
                }break;
            }
            if((uintptr_t)p->hash>chave)maior=meio-1;
            else {menor=meio+1;if(meio>=maior)break;}
        }
    }
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
}
/* _ZN16CXGSTextureCache14ReleaseTextureEj @003a58a8 : complemento nativo verifica subtração real da ocupação, movimentação dos registros seguintes e última posição mantida.
*/
void uvria_CXGSTextureCache_ReleaseTexture(unsigned indice)
{
    uvria_CachedImage_2 *p=&uvria_CXGSTextureCache_s_pCachedImages[indice];
    if(p->flags&0x80000000u){
        if(p->objeto){uvria_apaga_vetor(p->objeto);uvria_CXGSTextureCache_s_pCachedImages[indice].objeto=NULL;}
    }else{
        if(p->objeto)uvria_apaga(uvria_CXGSTexture_destroi(p->objeto));
        p=&uvria_CXGSTextureCache_s_pCachedImages[indice];
        p->objeto=NULL;
        uvria_CXGSTextureCache_s_uUsedMainHeapMemory-=p->bytes;
    }
    unsigned total=--uvria_CXGSTextureCache_s_uUsedTextures;
    for(unsigned i=indice;i<total;i++)uvria_CXGSTextureCache_s_pCachedImages[i]=uvria_CXGSTextureCache_s_pCachedImages[i+1];
}

UVRIA_JOGO(_ZN9XGSThread11SleepThreadEi) extern void uvria_XGSThread_SleepThread(int);
/* _ZN16CXGSTextureCache10EmptyCacheEv @003a5750
*/
void uvria_CXGSTextureCache_EmptyCache(void)
{
    if(!uvria_CXGSTextureCache_s_uUsedTextures)return;
    (void)uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    while(uvria_CXGSTextureCache_s_uUsedTextures){
        while((uvria_CXGSTextureCache_s_pCachedImages[0].flags&0xb0000000u)==0x80000000u){
            uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
            uvria_XGSThread_SleepThread(1);
            (void)uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
        }
        uvria_CXGSTextureCache_ReleaseTexture(0);
    }
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
}
