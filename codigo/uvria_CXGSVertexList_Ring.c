#include "uvria_CXGSVertexList_Ring.h"
UVRIA_JOGO(_ZN19CXGSVertexList_RingD2Ev) extern uvria_AnelVertices *uvria_CXGSVertexList_Ring_destroi(uvria_AnelVertices *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN19CXGSVertexList_Ring5EmptyEv @00386c6c
*/
void uvria_CXGSVertexList_Ring_Empty(uvria_AnelVertices *este)
{
    memset(este->ocupado,0,este->base.capacidade);
    este->base.total=0; este->base.cursor=este->base.dados;
    este->base.escritos=0; este->base.bytes_usados=0;
}

/* _ZNK19CXGSVertexList_Ring5AtEndEv @003871a8 */
bool uvria_CXGSVertexList_Ring_AtEnd(const uvria_AnelVertices *este)
{
    (void)este; return false;
}

/* _ZN19CXGSVertexList_RingD0Ev @00386c5c */
void uvria_CXGSVertexList_Ring_destroi_e_apaga(uvria_AnelVertices *este) { uvria_apaga(uvria_CXGSVertexList_Ring_destroi(este)); }

