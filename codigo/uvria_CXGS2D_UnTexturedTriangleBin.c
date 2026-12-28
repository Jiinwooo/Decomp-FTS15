/* Montagem de um lote 2D. O buffer informado já contém o deslocamento inicial. */
#include "uvria_CXGS2D_UnTexturedTriangleBin.h"
UVRIA_JOGO(_ZTV28CXGS2D_UnTexturedTriangleBin) extern const void *const uvria_vt_CXGS2D_UnTexturedTriangleBin[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN28CXGS2D_UnTexturedTriangleBin5ClearEb @00376618 */
void uvria_CXGS2D_UnTexturedTriangleBin_Clear(uvria_CXGS2D_UnTexturedTriangleBin *este,bool liberar)
{
    (void)liberar; este->base.enviado=false; este->base.pendente=false; este->base.usados=0; este->base.reservados=0; este->base.mistura=-1;
}

/* _ZN28CXGS2D_UnTexturedTriangleBinC1EijPcj @003764b4
*/
uvria_CXGS2D_UnTexturedTriangleBin *uvria_CXGS2D_UnTexturedTriangleBin_cria(uvria_CXGS2D_UnTexturedTriangleBin *este,int mistura,unsigned capacidade,char *dados,unsigned inicio)
{
    uvria_Caixa2D *b=&este->base; b->vt=(const uvria_Caixa2DVT *)(uvria_vt_CXGS2D_UnTexturedTriangleBin+2); b->primitiva=2;
    b->enviado=false; b->pendente=false; b->dados=dados+inicio; b->capacidade=capacidade; b->deslocamento=inicio;
    b->usados=0; b->reservados=0; b->passo=20; b->formato=0x1000114; b->mistura=mistura; return este;
}
/* _ZN28CXGS2D_UnTexturedTriangleBinD0Ev @00376524 */
void uvria_CXGS2D_UnTexturedTriangleBin_destroi_e_apaga(uvria_CXGS2D_UnTexturedTriangleBin *este){ uvria_apaga(este); }

