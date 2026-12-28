/* Marcador da luz e ajuste dos canais RGB em passos de uma unidade. */
#include "uvria_pontos.h"
#include "uvria_CXGSColour.h"
UVRIA_JOGO(GFXSCENE_vLightDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vLightDir;
UVRIA_JOGO(_Z16XGS3D_RenderLineRK12CXGSVector32S1_j) extern void uvria_XGS3D_RenderLine(const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,uint32_t);
static int32_t inteiro(float x){if(x!=x)return 0;if(x>=0x1p31f)return INT32_MAX;if(x<=-0x1p31f)return INT32_MIN;return (int32_t)x;}
static float clareia(float valor,int delta){
    int32_t cor=(int32_t)((uint32_t)inteiro(valor*255.0f)+(uint32_t)delta);
    return cor<=0?0.0f:cor>=255?1.0f:(float)cor/255.0f;
}

/* _Z22GFXUTIL_RenderLightDirv @0018eb38 */
void uvria_GFXUTIL_RenderLightDir(void)
{
    uvria_CXGSVector32 base={-0.0f,5.0f,0.0f};
    uvria_CXGSVector32 fim={uvria_GFXSCENE_vLightDir.x,uvria_GFXSCENE_vLightDir.y+5.0f,uvria_GFXSCENE_vLightDir.z+0.0f};
    uvria_XGS3D_RenderLine(&base,&fim,0xffffff00u);
}

/* _Z22GFXUTIL_BrightenColourR10CXGSColouri @0018e698 */
void uvria_GFXUTIL_BrightenColour(uvria_CXGSColour *cor,int delta)
{
    cor->vermelho=clareia(cor->vermelho,delta);cor->verde=clareia(cor->verde,delta);cor->azul=clareia(cor->azul,delta);
}
