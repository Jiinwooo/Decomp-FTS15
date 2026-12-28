/* Um passo da projeção: impacto, atrito, giro, gravidade e vento. */
#include "uvria_CBallProj.h"
typedef struct {
    uvria_TPoint3D posicao,velocidade,giro;int rapidez_plana;uint8_t d28[0x64-0x28];uvria_TPoint3D efeito_giro;uint8_t d70[0xe4-0x70];
} uvria_BolaItera_3;
UVRIA_TAMANHO_FIXO(uvria_BolaItera_3,0xe4);
typedef struct {uvria_BolaItera_3 bola;int total,ultimo,primeiro;uvria_AmostraBola amostras[320];} uvria_ProjItera_3;
typedef struct {uint8_t d0[0x8eb4 + UVRIA_PONTEIROS(102)];int vento_x,vento_y,restituicao,atrito_a,atrito_b;} uvria_PartidaItera_3;
UVRIA_JOGO(cBall) extern uvria_BolaItera_3 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_ProjItera_3 uvria_cBallProj;
UVRIA_JOGO(tGame) extern uvria_PartidaItera_3 uvria_tGame;
UVRIA_JOGO(_ZN5CBall15ApplyGroundSpinEP8TPoint3DS1_) extern void uvria_CBall_ApplyGroundSpin(uvria_BolaItera_3 *este,uvria_TPoint3D *spin,uvria_TPoint3D *passo);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int de,int ate,int minimo,int maximo);
static int mul_itera_3(int a,int b){return (int)((unsigned)a*b);}
static int add_itera_3(int a,int b){return (int)((unsigned)a+b);}
static int sub_itera_3(int a,int b){return (int)((unsigned)a-b);}
static int abs_itera_3(int a){return a<0?sub_itera_3(0,a):a;}
static int giro_itera_3(int a){int p=mul_itera_3(a,2030);return add_itera_3(p,p<0?2047:0);}
static int forca_itera_3(int a){return mul_itera_3(abs_itera_3(a),a)>>17;}
static int efeito_itera_3(int a,int b,int c,int d){return sub_itera_3(mul_itera_3((int16_t)a,(int16_t)b),mul_itera_3(c,d))>>10;}
static void itera_no_ar_3(uvria_BolaItera_3 *b){
    uvria_TPoint3D v=b->velocidade,s=b->giro;
    v.x=mul_itera_3(v.x,2032)/2048;v.y=mul_itera_3(v.y,2032)/2048;v.z=mul_itera_3(v.z,2032)/2048;
    int sx=giro_itera_3(s.x),sy=giro_itera_3(s.y),sz=giro_itera_3(s.z);
    b->giro=(uvria_TPoint3D){sx>>11,sy>>11,sz>>11};
    sx>>=17;sy>>=17;sz>>=17;
    int x=forca_itera_3(v.x),y=forca_itera_3(v.y),z=forca_itera_3(v.z);
    b->efeito_giro.x=efeito_itera_3(z,sy,y,sz);b->efeito_giro.y=efeito_itera_3(x,sz,z,sx);b->efeito_giro.z=efeito_itera_3(y,sx,sy,x);
    b->velocidade=(uvria_TPoint3D){add_itera_3(v.x,b->efeito_giro.x),add_itera_3(v.y,b->efeito_giro.y),add_itera_3(v.z,b->efeito_giro.z)};
}
static void itera_no_chao_3(uvria_BolaItera_3 *b){
    uvria_CBall_ApplyGroundSpin(&uvria_cBall,&b->giro,&b->velocidade);b->posicao.z=4096;
    int a=uvria_XMATH_InterpolateClamp(abs_itera_3(b->velocidade.z),256,1024,uvria_tGame.atrito_b,uvria_tGame.atrito_a);
    b->velocidade.x=mul_itera_3(b->velocidade.x,a)/1024;b->velocidade.y=mul_itera_3(b->velocidade.y,a)/1024;
    if(b->velocidade.z<=0)b->velocidade.z=sub_itera_3(0,mul_itera_3(uvria_tGame.restituicao,b->velocidade.z)/1024);
}
/* _ZN9CBallProj7IterateEP5CBall @002b8a08
*/
void uvria_CBallProj_Iterate(uvria_ProjItera_3 *este,uvria_BolaItera_3 *bola){
    (void)este;
    bola->posicao=(uvria_TPoint3D){add_itera_3(bola->posicao.x,bola->velocidade.x),add_itera_3(bola->posicao.y,bola->velocidade.y),add_itera_3(bola->posicao.z,bola->velocidade.z)};
    if(bola->posicao.z<=4096)itera_no_chao_3(bola);else itera_no_ar_3(bola);
    bola->velocidade.z=sub_itera_3(bola->velocidade.z,98);
    int x=bola->velocidade.x/16,y=bola->velocidade.y/16;
    double d=sqrt((double)(float)(int)((unsigned)x*x+(unsigned)y*y));
    bola->rapidez_plana=mul_itera_3(d==d?(int)d:0,16);
    const volatile int *altura=&uvria_cBallProj.bola.posicao.z;
    int a=*altura;if(a>65536)a=65536;
    if(bola->posicao.z>4096){bola->velocidade.x=add_itera_3(bola->velocidade.x,mul_itera_3(uvria_tGame.vento_x,a)/32768);bola->velocidade.y=add_itera_3(bola->velocidade.y,mul_itera_3(uvria_tGame.vento_y,a)/32768);}
}
