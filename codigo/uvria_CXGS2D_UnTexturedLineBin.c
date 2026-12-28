/* Montagem de um lote 2D. O buffer informado já contém o deslocamento inicial. */
#include "uvria_CXGS2D_UnTexturedLineBin.h"
UVRIA_JOGO(_ZTV24CXGS2D_UnTexturedLineBin) extern const void *const uvria_vt_CXGS2D_UnTexturedLineBin[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN24CXGS2D_UnTexturedLineBin5ClearEb @00376494 */
void uvria_CXGS2D_UnTexturedLineBin_Clear(uvria_CXGS2D_UnTexturedLineBin *este,bool liberar)
{
    (void)liberar; este->base.enviado=false; este->base.pendente=false; este->base.usados=0; este->base.reservados=0; este->base.mistura=-1;
}

/* _ZN24CXGS2D_UnTexturedLineBinC1EijPcj @00376334
*/
uvria_CXGS2D_UnTexturedLineBin *uvria_CXGS2D_UnTexturedLineBin_cria(uvria_CXGS2D_UnTexturedLineBin *este,int mistura,unsigned capacidade,char *dados,unsigned inicio)
{
    uvria_Caixa2D *b=&este->base; b->vt=(const uvria_Caixa2DVT *)(uvria_vt_CXGS2D_UnTexturedLineBin+2); b->primitiva=1;
    b->enviado=false; b->pendente=false; b->dados=dados+inicio; b->capacidade=capacidade; b->deslocamento=inicio;
    b->usados=0; b->reservados=0; b->passo=20; b->formato=0x14; b->mistura=mistura; return este;
}
/* _ZN24CXGS2D_UnTexturedLineBinD1Ev @0037632c */
uvria_CXGS2D_UnTexturedLineBin *uvria_CXGS2D_UnTexturedLineBin_destroi(uvria_CXGS2D_UnTexturedLineBin *este){ return este; }
/* _ZN24CXGS2D_UnTexturedLineBinD0Ev @0037639c */
void uvria_CXGS2D_UnTexturedLineBin_destroi_e_apaga(uvria_CXGS2D_UnTexturedLineBin *este){ uvria_apaga(este); }

