/* Limites e substituição de imagens do cache gráfico. */
#include "uvria_CXGSTextureCache.h"
UVRIA_JOGO(_ZN16CXGSTextureCache14s_bInitialisedE) extern bool uvria_cache_iniciado;
UVRIA_JOGO(_ZN16CXGSTextureCache14s_uMaxTexturesE) extern unsigned uvria_cache_limite;
UVRIA_JOGO(_ZN16CXGSTextureCache20s_uMaxMainHeapMemoryE) extern unsigned uvria_cache_orcamento;
UVRIA_JOGO(_ZN16CXGSTextureCache37m_fpPreCacheTextureProcessingCallbackE) extern uvria_PrepararCache uvria_cache_preparar;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_pCachedImagesE) extern uvria_ImagemCache *uvria_CXGSTextureCache_s_pCachedImages;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_pDummyTextureE) extern uvria_CXGSTexture *uvria_cache_reserva;
UVRIA_JOGO(_ZN16CXGSTextureCache22s_pCurrentAlphaTextureE) extern uvria_CXGSTexture *uvria_CXGSTextureCache_s_pCurrentAlphaTexture;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_uUsedTexturesE) extern unsigned uvria_CXGSTextureCache_s_uUsedTextures;
UVRIA_JOGO(_ZN16CXGSTextureCache21s_uUsedMainHeapMemoryE) extern unsigned uvria_CXGSTextureCache_s_uUsedMainHeapMemory;
UVRIA_JOGO(_ZN16CXGSTextureCache20s_tTextureCacheMutexE) extern int uvria_CXGSTextureCache_s_tTextureCacheMutex;
UVRIA_JOGO(_ZN8CXGSTime14s_uFrameNumberE) extern unsigned uvria_CXGSTime_s_uFrameNumber;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture) extern uvria_CXGSTexture *uvria_CXGSTextureManager_GetDummyTexture(uvria_GestorTexturas *,int);
UVRIA_JOGO(_Z21XGSThread_CreateMutexbPKc) extern int uvria_XGSThread_CreateMutex(bool,const char *);
UVRIA_JOGO(_Z21XGSThread_DeleteMutexi) extern void uvria_XGSThread_DeleteMutex(int);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_ZN16CXGSTextureCache14ReleaseTextureEj) extern void uvria_CXGSTextureCache_ReleaseTexture(unsigned);

/* _ZN16CXGSTextureCache13SetInitParamsEjjjPFvPP11CXGSTextureE @003a5530 */
void uvria_CXGSTextureCache_SetInitParams(unsigned texturas,unsigned bytes,unsigned adicional,uvria_PrepararCache preparar)
{
    (void)adicional; if(!uvria_cache_iniciado){ uvria_cache_limite=texturas; uvria_cache_orcamento=bytes; uvria_cache_preparar=preparar; }
}

/* _ZN16CXGSTextureCache10InitialiseEv @003a5598
*/
void uvria_CXGSTextureCache_Initialise(void)
{
    unsigned n=uvria_cache_limite; uvria_cache_iniciado=true; uvria_CXGSTextureCache_s_uUsedTextures=0; uvria_CXGSTextureCache_s_uUsedMainHeapMemory=0;
    uint64_t bytes=(uint64_t)n*sizeof(uvria_ImagemCache);
    uvria_ImagemCache *itens=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
    for(unsigned i=0;i<n;i++) uvria_CXGSTexLoadOptions_cria(&itens[i].opcoes);
    uvria_CXGSTextureCache_s_pCachedImages=itens; uvria_cache_reserva=uvria_CXGSTextureManager_GetDummyTexture(uvria_XGS_pTex,2);
    uvria_CXGSTextureCache_s_tTextureCacheMutex=uvria_XGSThread_CreateMutex(false,NULL);
}

/* _ZN16CXGSTextureCache8ShutdownEv @003a56a0 */
void uvria_CXGSTextureCache_Shutdown(void)
{
    uvria_CXGSTextureCache_EmptyCache();
    if(uvria_CXGSTextureCache_s_pCachedImages) uvria_apaga_vetor(uvria_CXGSTextureCache_s_pCachedImages);
    uvria_CXGSTextureCache_s_uUsedTextures=0; uvria_cache_iniciado=false; uvria_CXGSTextureCache_s_uUsedMainHeapMemory=0; uvria_CXGSTextureCache_s_pCachedImages=NULL;
    uvria_cache_reserva=NULL; uvria_CXGSTextureCache_s_pCurrentAlphaTexture=NULL; uvria_XGSThread_DeleteMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
}

/* _ZN16CXGSTextureCache20ReleaseOldestTextureEb @003a68c4
*/
bool uvria_CXGSTextureCache_ReleaseOldestTexture(bool forcado)
{
    (void)forcado; unsigned n=uvria_CXGSTextureCache_s_uUsedTextures;
    if(!n) return false;
    unsigned melhor=n,antigo=uvria_CXGSTime_s_uFrameNumber-2u;
    for(unsigned i=0;i<n;i++){const uvria_ImagemCache *p=&uvria_CXGSTextureCache_s_pCachedImages[i];
        if((int32_t)p->marcas>=0 && p->quadro<antigo){ melhor=i; antigo=p->quadro; }}
    if(melhor==n){
        antigo=UINT32_MAX;
        /* Defeito original: consulta as marcas do melhor candidato, inicialmente o slot após os usados. */
        for(unsigned i=0;i<n;i++){const uvria_ImagemCache *p=&uvria_CXGSTextureCache_s_pCachedImages[i];
            if((int32_t)p->marcas<0 && (uvria_CXGSTextureCache_s_pCachedImages[melhor].marcas&0x30000000u) && p->quadro<antigo){melhor=i; antigo=p->quadro;}}
    }
    if(melhor==n) return false;
    uvria_CXGSTextureCache_ReleaseTexture(melhor); return true;
}


