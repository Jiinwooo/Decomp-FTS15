/* Mantém o conjunto de lotes e consome o espaço livre por primitiva. */
#include "uvria_CXGS2D_BatchController.h"
UVRIA_JOGO(_ZN22CXGS2D_BatchController13AddBatchData2Ejjj) extern void *uvria_CXGS2D_BatchController_AddBatchData2(uvria_Controlador2D *,unsigned,unsigned,unsigned);

/* _ZN22CXGS2D_BatchController12AddBatchDataEjPvjj @00373dfc
*/
void uvria_CXGS2D_BatchController_AddBatchData(uvria_Controlador2D *este,unsigned tipo,const void *dados,unsigned total,unsigned passo)
{
    void *dst=uvria_CXGS2D_BatchController_AddBatchData2(este,tipo,total,passo);
    memcpy(dst,dados,(uint32_t)(total*passo));
}

/* _ZN22CXGS2D_BatchController5FlushEv @00374168
*/
void uvria_CXGS2D_BatchController_Flush(uvria_Controlador2D *este)
{
    for(unsigned i=0;i<este->na_ordem;i++){
        uvria_Caixa2D *caixa=este->caixas[este->ordem[i].indice]; caixa->vt->enviar(caixa);
    }
    memset(este->ordem,0xff,este->total*sizeof(*este->ordem)); este->na_ordem=0; este->envios++;
}

/* _ZN22CXGS2D_BatchController5ClearEb @003741d4
*/
void uvria_CXGS2D_BatchController_Clear(uvria_Controlador2D *este,bool liberar)
{
    for(unsigned i=0;i<este->total;i++){ uvria_Caixa2D *caixa=este->caixas[i]; caixa->vt->limpar(caixa,liberar); }
    este->proxima=2; este->com_textura=false; este->textura=NULL; este->caixa_textura=0;
}

/* _ZN22CXGS2D_BatchController13GetSpaceInBinEj @0037431c
*/
uint32_t uvria_CXGS2D_BatchController_GetSpaceInBin(uvria_Controlador2D *este,unsigned tipo)
{
    int indice=tipo==4?(este->com_textura?este->caixa_textura:este->triangulos):tipo==1?este->linhas:-1;
    uvria_Caixa2D *caixa=este->caixas[indice]; return caixa->capacidade-(caixa->usados+caixa->reservados)*caixa->passo;
}

/* _ZN22CXGS2D_BatchController7PrepareEv @00374368 */
void uvria_CXGS2D_BatchController_Prepare(uvria_Controlador2D *este)
{
    (void)este;
}


