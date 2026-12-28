/* Preenche uma amostra de animação por interpolação de posição, rotação e escala. */
#include "uvria_fts15_tipos.h"
typedef struct {uint32_t cabecalho[2];float posicao[3],quaternion[4],escala[3];} uvria_AmostraChave;
typedef struct {uint8_t cabecalho[0x2c + UVRIA_PONTEIROS(7)];uvria_AmostraChave *destino;} uvria_QuadroAnimado;
UVRIA_LAYOUT32(uvria_QuadroAnimado,destino,0x2c);
extern float acosf(float);extern float sinf(float);
static bool mesma_rotacao(const uvria_AmostraChave *a,const uvria_AmostraChave *b)
{
    for(unsigned i=0;i<sizeof a->quaternion/sizeof(float);i++)
        if(a->quaternion[i]!=b->quaternion[i])return false;
    return true;
}
/* _Z31XGSGenerateKeyFrameMatrixSimpleP16TXGSAnimKeyFrameP19TXGSAnimKeySampleTMS2_f @00378528
*/
void uvria_XGSGenerateKeyFrameMatrixSimple(uvria_QuadroAnimado *quadro,const uvria_AmostraChave *a,const uvria_AmostraChave *b,float t)
{
    uvria_AmostraChave *r=quadro->destino;
    for(unsigned j=0;j<sizeof r->posicao/sizeof(float);j++)r->posicao[j]=t==0?a->posicao[j]:a->posicao[j]+(b->posicao[j]-a->posicao[j])*t;
    const float *p=a->quaternion,*q=b->quaternion;
    if(t==0 || mesma_rotacao(a,b))
        __builtin_memcpy(r->quaternion,p,sizeof r->quaternion);
    else{
        float d=p[0]*q[0]+p[1]*q[1]+p[2]*q[2]+p[3]*q[3];
        float sinal=d<0?-1.0f:1.0f,u=1.0f-t,v=t*sinal;d*=sinal;
        if(d<0.99f){float theta=acosf(d),den=sinf(theta);u=sinf(u*theta)/den;v=(sinal*sinf(t*theta))/den;}
        for(unsigned j=0;j<sizeof r->quaternion/sizeof(float);j++)r->quaternion[j]=q[j]*v+p[j]*u;
    }
    for(unsigned j=0;j<sizeof r->escala/sizeof(float);j++)r->escala[j]=t==0?a->escala[j]:a->escala[j]+(b->escala[j]-a->escala[j])*t;
}
