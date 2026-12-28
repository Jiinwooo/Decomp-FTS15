/* Escritor direto de texturas. */
#include "uvria_CXGSTextureWriter.h"
UVRIA_JOGO(_ZTV17CXGSTextureWriter) extern const void *const uvria_vt_CXGSTextureWriter[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *,int,int);

/* _ZN17CXGSTextureWriter14GetU32PixelRowEi @003ce770
*/
uint32_t * uvria_CXGSTextureWriter_GetU32PixelRow(uvria_EscritorTextura *este,int linha)
{
    return este->textura->formato==3?uvria_CXGSTexture_GetPixel(este->textura,0,linha):NULL;
}

/* _ZN17CXGSTextureWriter8FinaliseEv @003ce7a0 */
uvria_CXGSTexture * uvria_CXGSTextureWriter_Finalise(uvria_EscritorTextura *este)
{
    uvria_CXGSTexture *resultado=este->textura; este->textura=NULL; return resultado;
}

/* _ZN17CXGSTextureWriterD1Ev @003ce62c */
uvria_EscritorTextura *uvria_CXGSTextureWriter_destroi(uvria_EscritorTextura *este){
    este->vt=(const uvria_EscritorTexturaVT *)(uvria_vt_CXGSTextureWriter+2); return este;
}
/* _ZN17CXGSTextureWriterD0Ev @003ce650 */
void uvria_CXGSTextureWriter_destroi_e_apaga(uvria_EscritorTextura *este){ uvria_apaga(este); }

UVRIA_JOGO(func_003ce65c) extern void uvria_CXGSTextureWriter_pixel(uvria_CXGSTexture *,unsigned,int,int);

/* _ZN17CXGSTextureWriter16SetPlatformPixelEjii @003ce654 */
void uvria_CXGSTextureWriter_SetPlatformPixel(uvria_EscritorTextura *este,unsigned pixel,int x,int y)
{
    uvria_CXGSTextureWriter_pixel(este->textura,pixel,x,y);
}


