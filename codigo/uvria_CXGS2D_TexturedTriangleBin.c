/* Montagem de um lote 2D. O buffer informado já contém o deslocamento inicial. */
#include "uvria_CXGS2D_TexturedTriangleBin.h"
UVRIA_JOGO(_ZTV26CXGS2D_TexturedTriangleBin) extern const void *const uvria_vt_CXGS2D_TexturedTriangleBin[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN26CXGS2D_TexturedTriangleBin5ClearEb @003767fc */
void uvria_CXGS2D_TexturedTriangleBin_Clear(uvria_CXGS2D_TexturedTriangleBin *este,bool liberar)
{
    (void)liberar; este->base.enviado=false; este->base.pendente=false; este->base.usados=0; este->base.reservados=0; este->base.mistura=-1; este->textura=NULL;
}

/* _ZN26CXGS2D_TexturedTriangleBinC1EP11CXGSTextureijPcj @00376638
*/
uvria_CXGS2D_TexturedTriangleBin *uvria_CXGS2D_TexturedTriangleBin_cria(uvria_CXGS2D_TexturedTriangleBin *este,uvria_CXGSTexture *textura,int mistura,unsigned capacidade,char *dados,unsigned inicio)
{
    uvria_Caixa2D *b=&este->base; b->vt=(const uvria_Caixa2DVT *)(uvria_vt_CXGS2D_TexturedTriangleBin+2); b->primitiva=3;
    b->enviado=false; b->pendente=false; b->dados=dados+inicio; b->capacidade=capacidade; b->deslocamento=inicio;
    b->usados=0; b->reservados=0; b->passo=20; b->formato=0x1000114; b->mistura=mistura; este->textura=textura; return este;
}
/* _ZN26CXGS2D_TexturedTriangleBinD2Ev @003766b0 */
uvria_CXGS2D_TexturedTriangleBin *uvria_CXGS2D_TexturedTriangleBin_destroi(uvria_CXGS2D_TexturedTriangleBin *este){ este->base.vt=(const uvria_Caixa2DVT *)(uvria_vt_CXGS2D_TexturedTriangleBin+2); este->textura=NULL; return este; }
/* _ZN26CXGS2D_TexturedTriangleBinD0Ev @003766dc */
void uvria_CXGS2D_TexturedTriangleBin_destroi_e_apaga(uvria_CXGS2D_TexturedTriangleBin *este){ uvria_apaga(este); }

