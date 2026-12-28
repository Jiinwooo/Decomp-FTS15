/* Interpola os quatérnios pelo arco curto e escreve a matriz homogênea. */
#include "uvria_pontos.h"
typedef struct {float x,y,z,w;} uvria_QuatSlerp;
extern float acosf(float);extern float sinf(float);
/* _Z6SlerpMR12CXGSMatrix32R16CXGSQuaternion32S2_f @00377d5c : o único fluxo inválido é a falha do protetor de pilha.
*/
void uvria_SlerpM(uvria_CXGSMatrix32 *m,const uvria_QuatSlerp *a,const uvria_QuatSlerp *b,float t)
{
    float d=a->x*b->x+a->y*b->y+a->z*b->z+a->w*b->w;
    float s=d<0?-1.0f:1.0f,u=1.0f-t,v=s*t;d*=s;
    if(d<0.99f){float angulo=acosf(d),sen=sinf(angulo);u=sinf((1.0f-t)*angulo)/sen;v=(s*sinf(t*angulo))/sen;}
    float x=u*a->x+v*b->x,y=u*a->y+v*b->y,z=u*a->z+v*b->z,w=u*a->w+v*b->w;
    float yz=y*y+z*z,xz=x*x+z*z,xy=x*x+y*y;
    float xym=x*y-z*w,xyp=x*y+z*w,xzm=x*z-y*w,xzp=x*z+y*w,yzm=y*z-x*w,yzp=y*z+x*w;
    *m=(uvria_CXGSMatrix32){.m={{1.0f-2.0f*yz,xym+xym,xzp+xzp,0},
        {xyp+xyp,1.0f-(xz+xz),yzm+yzm,0},{xzm+xzm,yzp+yzp,1.0f-(xy+xy),0},{0,0,0,1}}};
}
