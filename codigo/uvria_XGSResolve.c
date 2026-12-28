/* Encadeamento dos ossos e conversão de eixos na matriz de cada nó. */
#include "uvria_SAT.h"
UVRIA_JOGO(_Z20MatrixMultiply32_4x3R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32_4x3(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);

/* _Z24XGSResolveHierarchyChildP12CXGSMatrix32P19TXGSHierarchyHeaderiS_ @003788c0
*/
void uvria_XGSResolveHierarchyChild(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h,int indice,uvria_CXGSMatrix32 pai)
{
    do{
        uvria_CXGSMatrix32 *atual=&matrizes[indice];
        uvria_MatrixMultiply32_4x3(atual,&pai,atual);
        int irmao=h->nos[indice].irmao;
        if(irmao!=255)uvria_XGSResolveHierarchyChild(matrizes,h,irmao,pai);
        indice=h->nos[indice].filho;pai=*atual;
    }while(indice!=255);
}
static void resolve_raiz(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h)
{
    unsigned raiz=h->raiz;
    if(h->nos[raiz].irmao!=255)uvria_XGSResolveHierarchyChild(matrizes,h,h->nos[raiz].irmao,matrizes[raiz]);
    if(h->nos[raiz].filho!=255)uvria_XGSResolveHierarchyChild(matrizes,h,h->nos[raiz].filho,matrizes[raiz]);
}

/* _Z19XGSResolveHierarchyP12CXGSMatrix32P19TXGSHierarchyHeader @00378acc
*/
void uvria_XGSResolveHierarchy(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h)
{
    resolve_raiz(matrizes,h);
    for(unsigned i=0;i<h->total;i++)for(unsigned j=0;j<4;j++){
        float y=matrizes[i].m[j][1];matrizes[i].m[j][1]=matrizes[i].m[j][2];matrizes[i].m[j][2]=y;
    }
}

/* _Z20XGSResolveHierarchy2P12CXGSMatrix32P19TXGSHierarchyHeader @00378cd4
*/
void uvria_XGSResolveHierarchy2(uvria_CXGSMatrix32 *matrizes,uvria_HierarquiaSAT *h)
{
    resolve_raiz(matrizes,h);
    for(unsigned i=0;i<h->total;i++)for(unsigned j=0;j<4;j++)matrizes[i].m[j][0]=-matrizes[i].m[j][0];
}
