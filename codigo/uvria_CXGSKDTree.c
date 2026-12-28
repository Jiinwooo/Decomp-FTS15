/* Contagens recursivas de nós e primitivas nas folhas; 0x8000 indica folha. */
#include "uvria_CXGSKDTree.h"
UVRIA_JOGO(_ZN10CXGSKDTree6CreateEP17CXGSCollisionVertiP13TXGSKDTreeTriiPjj) extern void uvria_CXGSKDTree_Create(uvria_ArvoreKD *,void *,int,void *,int,unsigned *,unsigned);

/* FUN_0044b224 @0043b224
*/
unsigned uvria_CXGSKDTree_ContarNos(const uvria_NoKD *no)
{
    if(!no) return 0;
    if(no->tipo==0x8000) return 1;
    return 1u+uvria_CXGSKDTree_ContarNos(no->esquerda)+uvria_CXGSKDTree_ContarNos(no->direita);
}
/* FUN_0044b268 @0043b268
*/
unsigned uvria_CXGSKDTree_ContarItens(const uvria_NoKD *no)
{
    if(!no) return 0;
    if(no->tipo==0x8000) return no->itens;
    return uvria_CXGSKDTree_ContarItens(no->esquerda)+uvria_CXGSKDTree_ContarItens(no->direita);
}
/* _ZN10CXGSKDTreeC1EP17CXGSCollisionVertiP13TXGSKDTreeTriiPjj @0043bf7c */
uvria_ArvoreKD *uvria_CXGSKDTree_cria(uvria_ArvoreKD *este,void *vertices,int nv,void *triangulos,int nt,unsigned *indices,unsigned flags)
{
    uvria_CXGSKDTree_Create(este,vertices,nv,triangulos,nt,indices,flags); return este;
}

typedef struct {uint32_t passo,quantos; uvria_TrianguloKD itens[4];} uvria_ListaTriangulosKD;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN10CXGSKDTreeD1Ev @0043c644
*/
uvria_ArvoreKD *uvria_CXGSKDTree_destroi(uvria_ArvoreKD *este)
{
    if(este->nos) uvria_apaga_vetor(este->nos);
    if(este->indices) uvria_apaga_vetor(este->indices);
    if(este->triangulos) uvria_apaga_vetor(UVRIA_DONO_DE(este->triangulos,uvria_ListaTriangulosKD,itens));
    if(este->vertices) uvria_apaga_vetor(este->vertices);
    return este;
}
