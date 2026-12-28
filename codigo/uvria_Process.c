/* Transformação de lotes de vértices com e sem tangente para iluminação. */
#include "uvria_Process.h"
UVRIA_JOGO(dado_00843b10) extern uvria_CXGSMatrix32 uvria_matrizTemporariaVetor;
UVRIA_JOGO(dado_0084cb54) extern uvria_CXGSMatrix32 uvria_matrizIluminacao;
static float padrao_neon(float x)
{
    uint32_t v;__builtin_memcpy(&v,&x,sizeof v);
    if(!(v&0x7f800000u)) v&=0x80000000u;
    else if((v&0x7fffffffu)>0x7f800000u) v=0x7fc00000u;
    __builtin_memcpy(&x,&v,sizeof x);return x;
}
static float mul_n(float x,float y){return padrao_neon(padrao_neon(x)*padrao_neon(y));}
static float soma_n(float x,float y){return padrao_neon(padrao_neon(x)+padrao_neon(y));}
static float componente(const uvria_CXGSVector32 *v,unsigned j,bool pos,bool neon)
{
    const uvria_CXGSMatrix32 *m=neon?&uvria_matrizTemporariaVetor:&uvria_matrizIluminacao;
    if(neon){
        float x=mul_n(v->x,m->m[0][j]),y=mul_n(v->y,m->m[1][j]),z=mul_n(v->z,m->m[2][j]);
        if(pos) x=soma_n(m->m[3][j],x);
        return soma_n(z,soma_n(y,x));
    }
    float c=(v->x*m->m[0][j]+v->y*m->m[1][j])+v->z*m->m[2][j];
    return pos?m->m[3][j]+c:c;
}
static uvria_VerticeProcess vertice(const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_UVProcess *uv,bool neon)
{
    uvria_VerticeProcess v;
    for(unsigned i=0;i<3;i++){v.pos[i]=componente(pos,i,true,neon);v.normal[i]=componente(normal,i,false,neon);}
    v.uv=*uv;return v;
}
static void escreve_lote(void *destino,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *tangente,const uvria_UVProcess *uv,int total,int passo,bool relevo,bool neon)
{
    uint8_t *registro=destino;
    for(int i=0;i<total;i++){
        uvria_VerticeRelevo v;v.base=vertice(&pos[i],&normal[i],&uv[i],neon);
        size_t bytes=sizeof v.base;
        if(relevo){
            for(unsigned j=0;j<3;j++) v.tangente[j]=componente(&tangente[i],j,false,neon);
            bytes=offsetof(uvria_VerticeRelevo,tangente_w);
            if(neon){v.tangente_w=componente(&tangente[i],3,false,true);bytes=sizeof v;}
        }
        __builtin_memcpy(registro,&v,bytes);
        if(i+1<total) registro+=passo; /* passo entre registros, em bytes; o formato da saída é fixo. */
    }
}

/* _Z32ProcessRigidVertsPLBumpCountNeonP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUVii @00379c78
*/
void uvria_ProcessRigidVertsPLBumpCountNeon(uvria_VerticeRelevo *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *tangente,const uvria_UVProcess *uv,int total,int passo)
{
    escreve_lote(saida,pos,normal,tangente,uv,total,passo,true,true);
}

/* _Z26ProcessRigidVertPLBumpNeonP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUV @00379da0 */
void uvria_ProcessRigidVertPLBumpNeon(uvria_VerticeRelevo *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *tangente,const uvria_UVProcess *uv)
{
    escreve_lote(saida,pos,normal,tangente,uv,1,0,true,true);
}

/* _Z28ProcessRigidVertsPLCountNeonP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUVii @00379e98
*/
void uvria_ProcessRigidVertsPLCountNeon(uvria_VerticeProcess *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_UVProcess *uv,int total,int passo)
{
    escreve_lote(saida,pos,normal,NULL,uv,total,passo,false,true);
}

/* _Z22ProcessRigidVertPLNeonP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUV @00379f84 */
void uvria_ProcessRigidVertPLNeon(uvria_VerticeProcess *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_UVProcess *uv)
{
    escreve_lote(saida,pos,normal,NULL,uv,1,0,false,true);
}

/* _Z28ProcessRigidVertsPLBumpCountP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUVii @0037a108
*/
void uvria_ProcessRigidVertsPLBumpCount(uvria_VerticeRelevo *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *tangente,const uvria_UVProcess *uv,int total,int passo)
{
    escreve_lote(saida,pos,normal,tangente,uv,total,passo,true,false);
}

/* _Z22ProcessRigidVertPLBumpP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUV @0037a330 */
void uvria_ProcessRigidVertPLBump(uvria_VerticeRelevo *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *tangente,const uvria_UVProcess *uv)
{
    escreve_lote(saida,pos,normal,tangente,uv,1,0,true,false);
}

/* _Z24ProcessRigidVertsPLCountP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUVii @0037a52c
*/
void uvria_ProcessRigidVertsPLCount(uvria_VerticeProcess *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_UVProcess *uv,int total,int passo)
{
    escreve_lote(saida,pos,normal,NULL,uv,total,passo,false,false);
}

/* _Z18ProcessRigidVertPLP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUV @0037a6bc */
void uvria_ProcessRigidVertPL(uvria_VerticeProcess *saida,const uvria_CXGSVector32 *pos,const uvria_CXGSVector32 *normal,const uvria_UVProcess *uv)
{
    escreve_lote(saida,pos,normal,NULL,uv,1,0,false,false);
}
