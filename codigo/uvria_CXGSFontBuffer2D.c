#include "uvria_CXGSFont2D.h"
UVRIA_JOGO(_ZTV16CXGSFontBuffer2D) extern const void *const uvria_vt_CXGSFontBuffer2D[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
static void encerrar(uvria_BufferFonte2D *este){
    este->vt=uvria_vt_CXGSFontBuffer2D+2;
    if(este->vertices) uvria_apaga_vetor(este->vertices);
    if(este->lotes) uvria_apaga_vetor(este->lotes);
}

/* _ZN16CXGSFontBuffer2DD2Ev @00396b1c */
uvria_BufferFonte2D *uvria_CXGSFontBuffer2D_destroi(uvria_BufferFonte2D *este)
{ encerrar(este); return este; }
/* _ZN16CXGSFontBuffer2DD0Ev @00396b6c */
void uvria_CXGSFontBuffer2D_destroi_e_apaga(uvria_BufferFonte2D *este)
{ encerrar(este); uvria_apaga(este); }

