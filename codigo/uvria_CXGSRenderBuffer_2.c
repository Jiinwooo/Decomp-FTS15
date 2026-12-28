/* Destruição de um buffer de render ou de sua textura. */
#include "uvria_CXGSTexture.h"
typedef struct {
    int largura,altura,formato;uint32_t id_textura,id_buffer;
    bool renderbuffer;uint8_t desconhecido_15[3];uvria_CXGSTexture *textura;
} uvria_RenderBuffer_2;
UVRIA_TAMANHO32(uvria_RenderBuffer_2,0x1c);
UVRIA_LAYOUT32(uvria_RenderBuffer_2,textura,0x18);
UVRIA_JOGO(glDeleteRenderbuffers) extern void uvria_glDeleteRenderbuffers(int,const uint32_t *);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
/* _ZN16CXGSRenderBufferD2Ev @0039e928 */
uvria_RenderBuffer_2 *uvria_CXGSRenderBuffer_destroi(uvria_RenderBuffer_2 *este){
    if(este->renderbuffer)uvria_glDeleteRenderbuffers(1,&este->id_buffer);
    if(este->textura)uvria_apaga(uvria_CXGSTexture_destroi(este->textura));
    return este;
}
