/* Construção das matrizes de projeção, rotação e orientação. */
#include "uvria_pontos.h"
#include "uvria_fts15_libc.h"

/* _Z22MakeProjectionMatrix32ffffff @003b32bc
*/
uvria_CXGSMatrix32 uvria_MakeProjectionMatrix32(float angulo,float aspecto,float perto,float longe,float desloc_x,float desloc_y)
{
    float cosseno=cosf(angulo*0.5f);
    float seno=sinf(angulo*0.5f);
    float escala=cosseno/seno;
    float esquerda=desloc_x-0.5f,direita=desloc_x+0.5f;
    float baixo=desloc_y-0.5f,cima=desloc_y+0.5f;
    float dz=1.0f/(perto-longe),dx=1.0f/(direita-esquerda),dy=1.0f/(cima-baixo);
    uvria_CXGSMatrix32 m={0};
    m.m[0][0]=dx*(escala/aspecto);
    m.m[1][1]=dy*escala;
    m.m[2][0]=(direita+esquerda)*dx;
    m.m[2][1]=(cima+baixo)*dy;
    m.m[2][2]=(perto+longe)*dz;
    m.m[2][3]=-1.0f;
    m.m[3][2]=((perto+perto)*longe)*dz;
    return m;
}

/* _Z26MakeVectorRotationMatrix3212CXGSVector32f @003b3028 : desvio sqrtf só para NaN (norma quadrática de vetor geométrico finito).
*/
uvria_CXGSMatrix32 uvria_MakeVectorRotationMatrix32(uvria_CXGSVector32 eixo,float angulo)
{
    float n2=eixo.z*eixo.z+(eixo.x*eixo.x+eixo.y*eixo.y);
    float c=cosf(angulo),t=1.0f-c;
    float s=sinf(angulo);
    float n=__builtin_sqrtf(n2);
    float inv=1.0f/n,x=eixo.x*inv,y=eixo.y*inv,z=eixo.z*inv;
    float xy=t*(x*y),xz=t*(x*z),yz=t*(y*z);
    float sx=s*x,sy=s*y,sz=s*z;
    uvria_CXGSMatrix32 m={0};
    m.m[0][0]=c+t*(x*x);
    m.m[0][1]=xy-sz;
    m.m[0][2]=sy+xz;
    m.m[1][0]=sz+xy;
    m.m[1][1]=c+t*(y*y);
    m.m[1][2]=yz-sx;
    m.m[2][0]=xz-sy;
    m.m[2][1]=sx+yz;
    m.m[2][2]=c+t*(z*z);
    m.m[3][3]=1.0f;
    return m;
}

/* _Z23MakeOrientationMatrix32RK12CXGSVector32PS0_ @003b3150 : desvio sqrtf só para NaN (norma quadrática de vetor geométrico finito).
*/
uvria_CXGSMatrix32 uvria_MakeOrientationMatrix32(const uvria_CXGSVector32 *frente,const uvria_CXGSVector32 *cima)
{
    const uvria_CXGSVector32 vertical={0.0f,1.0f,0.0f};
    if(!cima) cima=&vertical;
    uvria_CXGSVector32 f=*frente;
    float produto=(cima->x*f.x+cima->y*f.y)+cima->z*f.z;
    float x=cima->x-f.x*produto,y=cima->y-f.y*produto,z=cima->z-f.z*produto;
    float n2=z*z+(x*x+y*y);
    if(n2<=1e-5f) { x=0.0f; y=0.0f; z=1.0f; }
    else {
        float inv=1.0f/__builtin_sqrtf(n2);
        x*=inv; y*=inv; z*=inv;
    }
    uvria_CXGSMatrix32 m={0};
    m.m[0][0]=y*f.z-z*f.y;
    m.m[0][1]=x;
    m.m[0][2]=f.x;
    m.m[1][0]=z*f.x-x*f.z;
    m.m[1][1]=y;
    m.m[1][2]=f.y;
    m.m[2][0]=x*f.y-y*f.x;
    m.m[2][1]=z;
    m.m[2][2]=f.z;
    m.m[3][3]=1.0f;
    return m;
}
