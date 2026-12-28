#include "uvria_CXGSVertexList.h"
typedef struct {uint8_t desconhecido_00[48]; uvria_CXGSVertexList *lista;} uvria_Brilho;
UVRIA_JOGO(_ZN16CGfxGlareManager13ms_pInstanaceE) extern uvria_Brilho *uvria_CGfxGlareManager_ms_pInstanace;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN16CGfxGlareManager8ShutdownEv @0016c9e4 */
void uvria_CGfxGlareManager_Shutdown(void)
{
    uvria_Brilho *b=uvria_CGfxGlareManager_ms_pInstanace;
    if(b){ if(b->lista) b->lista->vt->destroi_e_apaga(b->lista); uvria_apaga(b); uvria_CGfxGlareManager_ms_pInstanace=NULL; }
}


