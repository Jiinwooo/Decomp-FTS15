#include "uvria_CXGSVertexList.h"
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_lista_flashes;
UVRIA_JOGO(_ZN17CGfxCameraFlashes14ms_pCamFlashesE) extern void *uvria_CGfxCameraFlashes_ms_pCamFlashes;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN17CGfxCameraFlashes8ShutdownEv @0015c16c */
void uvria_CGfxCameraFlashes_Shutdown(void)
{
    if(uvria_lista_flashes){uvria_lista_flashes->vt->destroi_e_apaga(uvria_lista_flashes);uvria_lista_flashes=NULL;}
    if(uvria_CGfxCameraFlashes_ms_pCamFlashes){uvria_apaga_vetor(uvria_CGfxCameraFlashes_ms_pCamFlashes);uvria_CGfxCameraFlashes_ms_pCamFlashes=NULL;}
}


