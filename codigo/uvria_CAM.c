/* Câmeras da partida, orientação e deslocamento de tremor. */
#include "uvria_pontos.h"
typedef struct { int modo;uint8_t desc_4[0x2c - 4];uvria_TPoint3D base;uint8_t desc_38[0xc];uvria_TPoint3D alvo;uint8_t desc_50[0x24];uvria_TPoint3D tremor; } uvria_Camera_jogo;
UVRIA_TAMANHO_FIXO(uvria_Camera_jogo,0x80);
typedef struct { uint8_t dados[0x8f24 + UVRIA_PONTEIROS(104)];uvria_Camera_jogo cameras[4]; } uvria_Game_cam;
typedef struct { uint8_t dados[4344 + UVRIA_PONTEIROS(4)];int telas;} uvria_Setup_cam;
UVRIA_JOGO(tGame) extern uvria_Game_cam uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Setup_cam uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z13GFXCAMERA_SetP8TPoint3DS0_S0_ii) extern void uvria_GFXCAMERA_Set(uvria_TPoint3D *origem,uvria_TPoint3D *destino,uvria_TPoint3D *vetor,int zoom,int modo);
UVRIA_JOGO(_Z16CAM_SetViewPointbi) extern void uvria_CAM_SetViewPoint(bool ajusta,int indice);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
/* _Z8CAM_Initv @002b9db8 */
void uvria_CAM_Init(void)
{
    memset(uvria_tGame.cameras,0,sizeof(uvria_tGame.cameras));
}
/* _Z12CAM_GetAnglei @002b9dec
*/
int uvria_CAM_GetAngle(int indice)
{
    uvria_Camera_jogo *c=&uvria_tGame.cameras[indice];if(c->modo==13)return 0;
    return uvria_XMATH_ArcTan((uint32_t)c->alvo.y-c->base.y,(uint32_t)c->base.x-c->alvo.x);
}
/* _Z15CAM_FinishSetupP8TPoint3DS0_S0_i @002ba600 */
void uvria_CAM_FinishSetup(uvria_TPoint3D *a,uvria_TPoint3D *b,uvria_TPoint3D *c,int zoom)
{
    uvria_GFXCAMERA_Set(b,a,c,zoom,0);
}
/* _Z20CAM_SetAllViewPointsb @002baca4
*/
void uvria_CAM_SetAllViewPoints(bool ajusta)
{
    for(int i=0;i<uvria_CMatchSetup_ms_tInfo.telas;++i)uvria_CAM_SetViewPoint(ajusta,i);
}
/* _Z18CAM_CalculateShakeP7TCamera8TPoint3Dj @002bb0e4 */
void uvria_CAM_CalculateShake(uvria_Camera_jogo *c,uvria_TPoint3D pos,unsigned forca)
{
    uint32_t x=uvria_XSYS_RandomNoSync(forca),y=uvria_XSYS_RandomNoSync(forca),z=uvria_XSYS_RandomNoSync(forca);unsigned metade=forca>>1;
    c->tremor.x=(uint32_t)pos.x-metade+x-c->alvo.x;c->tremor.y=(uint32_t)pos.y-metade+y-c->alvo.y;c->tremor.z=(uint32_t)pos.z-metade+z-c->alvo.z;
}
