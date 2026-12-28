/* Armazenamento e configuração dos índices usados na renderização. */
#include "uvria_CXGSIndexList.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Z41XGSGraphics_Android_GetMapBufferSupportedv) extern bool uvria_XGSGraphics_Android_GetMapBufferSupported(void);
UVRIA_JOGO(_ZN13CXGSIndexList30InitialisePlatformRenderStatesE29EXGSVertexList_DataVolatility) extern void uvria_CXGSIndexList_InitialisePlatformRenderStates(uvria_CXGSIndexList *,int);
UVRIA_JOGO(_ZN13CXGSIndexList25SetUpPlatformRenderStatesEv) extern void uvria_CXGSIndexList_SetUpPlatformRenderStates(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZN13CXGSIndexList27RestorePlatformRenderStatesEv) extern void uvria_CXGSIndexList_RestorePlatformRenderStates(uvria_CXGSIndexList *);

/* _ZN13CXGSIndexListC1EiPv29EXGSVertexList_DataVolatility @0037f5b4
*/
uvria_CXGSIndexList *uvria_CXGSIndexList_cria(uvria_CXGSIndexList *este,unsigned capacidade,void *dados,int modo)
{
    este->estado=0; este->buffer_plataforma=0; este->capacidade=capacidade; este->usados=0;
    este->passo=2; este->dados=dados; este->cursor=NULL; este->proprio=false;
    bool mapeavel=uvria_XGSGraphics_Android_GetMapBufferSupported();
    if(modo!=3 && !mapeavel){
        este->dados=uvria_novo_vetor(capacidade*2,0,0); este->proprio=true; modo=3;
    }
    este->modo=modo; uvria_CXGSIndexList_InitialisePlatformRenderStates(este,modo);
    return este;
}

/* _ZN13CXGSIndexList14ReserveIndicesEi @0037f650
*/
void *uvria_CXGSIndexList_ReserveIndices(uvria_CXGSIndexList *este,unsigned quantidade)
{
    uint8_t *inicio=este->cursor;
    unsigned usados=(uint32_t)(inicio-este->dados)/este->passo;
    if(usados+quantidade>este->capacidade) return NULL;
    este->cursor+=este->passo*quantidade; return inicio;
}

/* _ZN13CXGSIndexList13GetIndicesRefEv @0037f694 */
uint16_t *uvria_CXGSIndexList_GetIndicesRef(uvria_CXGSIndexList *este)
{
    return (uint16_t *)este->dados;
}

/* _ZN13CXGSIndexList7GetSizeEv @0037f69c
*/
int uvria_CXGSIndexList_GetSize(uvria_CXGSIndexList *este)
{
    unsigned n=este->buffer_plataforma ? este->usados : (uint32_t)(este->cursor-este->dados);
    return (int)(n/este->passo);
}

/* _ZN13CXGSIndexList17SetUpRenderStatesEv @0037f6cc */
void uvria_CXGSIndexList_SetUpRenderStates(uvria_CXGSIndexList *este)
{
    uvria_CXGSIndexList_SetUpPlatformRenderStates(este);
}

/* _ZN13CXGSIndexList19RestoreRenderStatesEv @0037f6d0 */
void uvria_CXGSIndexList_RestoreRenderStates(uvria_CXGSIndexList *este)
{
    uvria_CXGSIndexList_RestorePlatformRenderStates(este);
}

/* _ZN13CXGSIndexListD1Ev @0037f6d4 */
uvria_CXGSIndexList *uvria_CXGSIndexList_destroi(uvria_CXGSIndexList *este)
{
    if(este->proprio){
        if(este->dados) uvria_apaga_vetor(este->dados);
        este->dados=NULL;
    }
    return este;
}

