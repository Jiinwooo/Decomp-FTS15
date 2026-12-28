/* O buffer genérico delega o desenho à variante virtual sem transformação. */
#include "uvria_pontos.h"
typedef struct uvria_CXGSFontBuffer uvria_CXGSFontBuffer;
typedef struct {
    uvria_CXGSFontBuffer *(*destroi)(uvria_CXGSFontBuffer *);
    void (*destroi_e_apaga)(uvria_CXGSFontBuffer *);
    void (*desenha)(uvria_CXGSFontBuffer *);
    void (*desenha_com_matriz)(uvria_CXGSFontBuffer *,const uvria_CXGSMatrix32 *);
} uvria_VtBufferFonte;
struct uvria_CXGSFontBuffer { const uvria_VtBufferFonte *vt; };
/* _ZN14CXGSFontBuffer11PrintBufferERK12CXGSMatrix32 @00396d24 */
void uvria_CXGSFontBuffer_PrintBuffer(uvria_CXGSFontBuffer *este,const uvria_CXGSMatrix32 *matriz)
{
    (void)matriz;
    este->vt->desenha(este);
}
