/* Toque de condução: conserva o ângulo indicado e o impulso da bola. */
#include "uvria_CTRL_3.h"

typedef struct {uint8_t d0[0x8aec + UVRIA_PONTEIROS(95)];int16_t drible_rot;int8_t drible_time,drible_numero;uvria_TPoint drible_inicio;uint8_t d8af8[0x8ec8-0x8af8 + UVRIA_PONTEIROS(7)];int peso;} uvria_PartidaGPM_3;
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez_plana,rapidez;} uvria_BolaGPM_3;
UVRIA_LAYOUT32(uvria_PartidaGPM_3,peso,0x8ec8);
UVRIA_JOGO(tGame) extern uvria_PartidaGPM_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGPM_3 uvria_cBall;
UVRIA_JOGO(_Z17XMATH_RotatePointP6TPointi) extern uvria_TPoint uvria_XMATH_RotatePoint(const uvria_TPoint *p,int ang);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer_3 *j,int atributo,int a,int b,int min,int max,int valor);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int x0,int x1,int y0,int y1);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_BolaGPM_3 *b,int x,int y,int z);
UVRIA_JOGO(_ZN5CBall9ApplySpinEP8TPoint3DS1_ii) extern void uvria_CBall_ApplySpin(uvria_BolaGPM_3 *b,uvria_TPoint3D *giro,uvria_TPoint3D *vel,int escala,int aleatorio);
static int uvria_rot_drible_3(int rot,int atual,int16_t eixo){
    if(rot!=-1)return rot;if(eixo==-1)return atual;unsigned d=(0x2000u-atual+eixo)&0x3fff;
    int dif=(int)d-0x2000;if(dif<0)dif=-dif;if(dif<=0x400)return eixo;return (atual+(d<=0x2000?0x3c00:0x400))&0x3fff;
}
static int uvria_prod_drible_3(int x,int y){return (int)((unsigned)x*y);}
/* _Z16GPM_DribbleTouchP7CPlayeriP11TController @002db848
*/
void uvria_GPM_DribbleTouch(uvria_CPlayer_3 *este,int rot,uvria_ControlePartida_3 *controle){
    este->cabeca_presa=1;if(uvria_tGame.drible_time!=este->time||uvria_tGame.drible_numero!=este->numero){
        uvria_tGame.drible_inicio=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};uvria_tGame.drible_time=este->time;uvria_tGame.drible_numero=este->numero;}
    uvria_tGame.drible_rot=rot;if(uvria_cBall.velocidade.z>0)uvria_cBall.velocidade.z/=8;
    if(rot==-1)rot=uvria_rot_drible_3(rot,este->rot,controle->eixo);uvria_TPoint v=uvria_XMATH_RotatePoint((const uvria_TPoint *)&este->velocidade,(int)(0u-rot));
    int a=uvria_CPlayer_AttributeInterpolate_Internal(este,4,0xfa5,0xd8f,-1,-1,-1),b=uvria_CPlayer_AttributeInterpolate_Internal(este,4,0x16f2,0x12c6,-1,-1,-1);
    int forca=uvria_XMATH_InterpolateClamp(este->urgencia,2048,4096,a,b);if(v.y<0)forca=(unsigned)forca-v.y/2;
    int sorte=(unsigned)uvria_XSYS_Random(129)+960;forca=uvria_prod_drible_3(uvria_tGame.peso,uvria_prod_drible_3(sorte,forca)/1024)/1024;
    if(uvria_cBall.posicao.z>8192)forca=uvria_prod_drible_3(forca,3)/4;float ang=(float)(int)((unsigned)rot*2)*3.1415927f/16384.f;
    int x=(int)(sinf(ang)*16384.f),y=(int)(cosf(ang)*16384.f);uvria_CBall_SetVel(&uvria_cBall,uvria_prod_drible_3(x,forca)/16384,-(uvria_prod_drible_3(y,forca)/16384),(unsigned)(uvria_cBall.rapidez/16)+uvria_cBall.velocidade.z/2);
    int primeiro=uvria_XSYS_Random(512),segundo=uvria_XSYS_Random(512);uvria_CBall_ApplySpin(&uvria_cBall,&uvria_cBall.giro,&uvria_cBall.velocidade,(unsigned)primeiro+768,(unsigned)segundo-256);
}
