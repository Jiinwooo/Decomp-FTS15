#include "uvria_CXGSRenderToTexture.h"
UVRIA_JOGO(_ZN16CXGSRenderBufferD2Ev) extern uvria_BufferRender *uvria_CXGSRenderBuffer_destroi(uvria_BufferRender *);
UVRIA_JOGO(_ZN16CXGSRenderTargetD1Ev) extern uvria_AlvoTextura *uvria_CXGSRenderTarget_destroi(uvria_AlvoTextura *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN19CXGSRenderToTexture10GetTextureEv @003a8254 */
uvria_CXGSTexture * uvria_CXGSRenderToTexture_GetTexture(uvria_AlvoTextura *este)
{
    return este->textura;
}

/* _ZN19CXGSRenderToTextureD1Ev @003a7f9c */
uvria_AlvoTextura *uvria_CXGSRenderToTexture_destroi(uvria_AlvoTextura *este)
{
    if(este->cor) uvria_apaga(uvria_CXGSRenderBuffer_destroi(este->cor));
    if(este->profundidade) uvria_apaga(uvria_CXGSRenderBuffer_destroi(este->profundidade));
    return uvria_CXGSRenderTarget_destroi(este);
}
