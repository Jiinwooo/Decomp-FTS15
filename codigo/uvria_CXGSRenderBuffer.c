#include "uvria_CXGSRenderBuffer.h"

/* _ZN16CXGSRenderBuffer8GetWidthEv @0039e964 */
int uvria_CXGSRenderBuffer_GetWidth(uvria_BufferRender *este)
{
    return este->largura;
}

/* _ZN16CXGSRenderBuffer9GetHeightEv @0039e96c */
int uvria_CXGSRenderBuffer_GetHeight(uvria_BufferRender *este)
{
    return este->altura;
}

/* _ZN16CXGSRenderBuffer16GetTextureDirectEv @0039e9d0 */
uvria_CXGSTexture * uvria_CXGSRenderBuffer_GetTextureDirect(uvria_BufferRender *este)
{
    return este->textura;
}


