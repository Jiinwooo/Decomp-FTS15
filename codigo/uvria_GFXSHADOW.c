/* Amostra o mapa de sombra do estádio nas coordenadas do campo. */
#include "uvria_CXGSTexture.h"
#include "uvria_pontos.h"
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *,int,int);
UVRIA_JOGO(_ZN11CXGSTexture9LoadPixelEPhib) extern uint32_t uvria_CXGSTexture_LoadPixel(uvria_CXGSTexture *,void *,int,bool);
static int texel(float p,float meio,float total,unsigned lado)
{
    float t=((p*32768.0f+meio)/total)*(float)lado;
    if(t<0.0f)return 0;
    float fim=(float)lado-1.0f;return (int)(t>fim?fim:t);
}
/* _Z38GFXSHADOW_LookUpStadiumShadowIntensityP11CXGSTextureP12CXGSVector32fff @0017875c
*/
int uvria_GFXSHADOW_LookUpStadiumShadowIntensity(uvria_CXGSTexture *t,const uvria_CXGSVector32 *pos,float x,float y,float fator)
{
    (void)pos;int ix=texel(x,1867776.0f,3735552.0f,t->largura),iy=texel(y,2457600.0f,4915200.0f,t->altura);
    void *p=uvria_CXGSTexture_GetPixel(t,ix,iy);uint32_t c=uvria_CXGSTexture_LoadPixel(t,p,0,false);
    unsigned a=t->formato==3?c>>24:(c&15u)<<4;return 255-(int)((float)a*fator);
}
