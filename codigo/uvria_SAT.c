/* Amostras de animação esquelética e composição das matrizes da hierarquia. */
#include "uvria_SAT.h"

UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int32_t);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z20MatrixMultiply32_4x3R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32_4x3(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);


extern float acosf(float);
extern float sinf(float);
extern double sin(double);
void uvria_SAT_ResolveHierarchyChild(uvria_CXGSMatrix32 *,uvria_HierarquiaSAT *,int,uvria_CXGSMatrix32 *);
static int inteiro(float x){ if(x!=x)return 0;if(x>=0x1p31f)return INT32_MAX;if(x<=-0x1p31f)return INT32_MIN;return (int)x; }
static int quadro(int q,int total){return q<0?0:q>=total?total-1:q;}
static void matriz_amostra(uvria_CXGSMatrix32 *m,const uvria_AmostraSAT *a)
{
    float x=a->q[0],y=a->q[1],z=a->q[2],w=a->q[3];
    float a01=y*x-z*w,a02=z*x+y*w,a10=y*x+z*w,a12=y*z-x*w,a20=z*x-y*w,a21=y*z+x*w;
    float xxzz=z*z+x*x,xxyy=y*y+x*x;
    *m=(uvria_CXGSMatrix32){{{(y*y+z*z)*-2.0f+1.0f,a01+a01,a02+a02,0},
                              {a10+a10,1.0f-(xxzz+xxzz),a12+a12,0},
                              {a20+a20,a21+a21,1.0f-(xxyy+xxyy),0},
                              {a->posicao[0]+0.0f,a->posicao[1]+0.0f,a->posicao[2]+0.0f,1}}};
}

/* _Z17SAT_FreeAnimationP12TSATAnim_TSX @0017920c */
void uvria_SAT_FreeAnimation(uvria_AnimSAT *animacao)
{
    if(animacao) uvria_CXGSMem_Free_Internal(animacao,0);
}

/* _Z20SAT_ResolveHierarchyP12CXGSMatrix32P19TXGSHierarchyHeader @00179a0c
*/
void uvria_SAT_ResolveHierarchy(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h)
{
    unsigned raiz=h->raiz;
    if(h->nos[raiz].irmao!=255) uvria_SAT_ResolveHierarchyChild(matrizes,h,h->nos[raiz].irmao,&matrizes[raiz]);
    if(h->nos[raiz].filho!=255) uvria_SAT_ResolveHierarchyChild(matrizes,h,h->nos[raiz].filho,&matrizes[raiz]);
    for(unsigned i=0;i<h->total;i++) for(unsigned j=0;j<4;j++){
        float y=matrizes[i].m[j][1];matrizes[i].m[j][1]=matrizes[i].m[j][2];matrizes[i].m[j][2]=y;
    }
}

/* _Z25SAT_ResolveHierarchyChildP12CXGSMatrix32P19TXGSHierarchyHeaderiS0_ @00179acc
*/
void uvria_SAT_ResolveHierarchyChild(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h,int indice,uvria_CXGSMatrix32 *pai)
{
    do{
        uvria_CXGSMatrix32 *atual=&matrizes[indice];
        uvria_MatrixMultiply32_4x3(atual,pai,atual);
        int irmao=h->nos[indice].irmao;
        if(irmao!=255) uvria_SAT_ResolveHierarchyChild(matrizes,h,irmao,pai);
        indice=h->nos[indice].filho;pai=atual;
    }while(indice!=255);
}

/* _Z16SAT_BlendSamplesP15TSATFrameSampleiS0_S0_f @0017966c
*/
void uvria_SAT_BlendSamples(uvria_AmostraSAT *saida,int total,const uvria_AmostraSAT *a,const uvria_AmostraSAT *b,float t)
{
    for(int i=0;i<total;i++){
        if(t<0.00001f){saida[i]=a[i];continue;}
        if(t>0.99999f){saida[i]=b[i];continue;}
        float d=a[i].q[0]*b[i].q[0]+a[i].q[1]*b[i].q[1]+a[i].q[2]*b[i].q[2]+a[i].q[3]*b[i].q[3];
        float pa=1.0f-t,pb=t;double sinal=1;
        if(d<0){d=-d;pb=-t;sinal=-1;}
        if(d<0.99f){
            float theta=acosf(d),den=sinf(theta);
            pa=sinf((1.0f-t)*theta)/den;pb=(float)(sinal*sin((double)(t*theta))/(double)den);
        }
        for(int k=0;k<4;k++) saida[i].q[k]=b[i].q[k]*pb+a[i].q[k]*pa;
        for(int k=0;k<3;k++) saida[i].posicao[k]=a[i].posicao[k]+(b[i].posicao[k]-a[i].posicao[k])*t;
    }
}

/* _Z22SAT_GetBonePosExplicitPsP12TSATAnim_TSXif @00179840
*/
void uvria_SAT_GetBonePosExplicit(int16_t *saida,const uvria_AnimSAT *anim,int osso,float tempo)
{
    float passo=anim->dados.passo/30.0f;int bruto=inteiro(tempo/passo),atual=quadro(bruto,anim->dados.quadros);
    int k=anim->dados.mapa[osso],n=anim->dados.pos_por_quadro;
    const uvria_PosSAT *a=&anim->posicoes[atual*n+k],*b=&anim->posicoes[(atual+1)*n+k];
    int32_t f=inteiro(((tempo-passo*(float)bruto)*1024.0f)/passo);
    for(int j=0;j<3;j++){
        uint32_t soma=(uint32_t)(int32_t)a->v[j]*(1024u-(uint32_t)f)+(uint32_t)(int32_t)b->v[j]*(uint32_t)f;
        saida[j]=(int16_t)((int32_t)soma/1024);
    }
}

/* _Z18SAT_CreateMatricesP12TSATAnim_TSXP12CXGSMatrix32P15TSATFrameSampleiP19TXGSHierarchyHeaderS2_ @00179b30
 * O único endereço não visitado é a falha do protetor de pilha.
*/
void uvria_SAT_CreateMatrices(uvria_AnimSAT *anim,uvria_CXGSMatrix32 *matrizes,const uvria_AmostraSAT *amostras,int total,uvria_HierarquiaSAT *h,const uvria_CXGSMatrix32 *base)
{
    for(int i=0;i<total;i++) if(anim->dados.usar[i]>=0) matriz_amostra(&matrizes[i],&amostras[i]);
    if(base){
        const unsigned eixo[4]={0,2,1,3};uvria_CXGSMatrix32 convertida;
        for(unsigned i=0;i<4;i++) for(unsigned j=0;j<4;j++) convertida.m[i][j]=base->m[eixo[i]][eixo[j]];
        uvria_CXGSMatrix32 *raiz=&matrizes[h->raiz];uvria_MatrixMultiply32(raiz,&convertida,raiz);
    }
    uvria_SAT_ResolveHierarchy(matrizes,h);
}

/* _Z23SAT_CreateMatrixPartialiiP12CXGSMatrix32P15TSATFrameSampleP19TXGSHierarchyHeader @00179d90
 * O único endereço não visitado é a falha do protetor de pilha.
*/
void uvria_SAT_CreateMatrixPartial(int indice,int pai,uvria_CXGSMatrix32 *matrizes,const uvria_AmostraSAT *amostras,uvria_HierarquiaSAT *h)
{
    (void)h;uvria_CXGSMatrix32 local;matriz_amostra(&local,&amostras[indice]);
    uvria_MatrixMultiply32_4x3(&matrizes[indice],&matrizes[pai],&local);
}
