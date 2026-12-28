/* Geometria de colisão, sem alterar o formato ou as regras do motor. */
#include "uvria_pontos.h"
#include "uvria_CXGSKDTree.h"
#include "uvria_CXGSKDTree_nos.h"
typedef struct {uvria_CXGSVector32 posicao;uint32_t desconhecido_c;} uvria_VerticeKD_2;
typedef struct {int32_t indice[3];uint16_t material,desconhecido_e;} uvria_IndiceTriKD_2;
typedef struct {
    uvria_CXGSVector32 normal;
    uint8_t eixo,desconhecido_d;
    uint16_t material;
    float coeficientes[10];
    uvria_VerticeKD_2 *vertices[3];
    uint32_t id;
} uvria_TrianguloKD_2;
typedef struct {
    uvria_CXGSVector32 min,max;
    uvria_NoPronto *nos;
    intptr_t *indices;                  /* número do triângulo aqui, endereço dele depois de CXGSKDTree::Create */
    uvria_TrianguloKD_2 *triangulos;
    uvria_VerticeKD_2 *vertices;
    int32_t total_vertices,total_triangulos,total_indices,total_nos;
} uvria_KDTree_2;
typedef struct {
    uvria_CXGSVector32 ponto,normal;
    float profundidade;
    uintptr_t desconhecido_1c;
    uint16_t material,desconhecido_22;
} uvria_HitKD_2;
UVRIA_TAMANHO32(uvria_IndiceTriKD_2,16);
UVRIA_TAMANHO32(uvria_VerticeKD_2,16);
UVRIA_TAMANHO32(uvria_TrianguloKD_2,72);
UVRIA_LAYOUT32(uvria_TrianguloKD_2,vertices,0x38);
UVRIA_LAYOUT32(uvria_KDTree_2,total_triangulos,0x2c);
UVRIA_TAMANHO32(uvria_HitKD_2,36);
UVRIA_JOGO(dado_00934250) extern uvria_IndiceTriKD_2 *uvria_kd_indice;
UVRIA_JOGO(dado_00934254) extern uvria_VerticeKD_2 *uvria_kd_vertice;
UVRIA_JOGO(dado_00934258) extern uint32_t *uvria_kd_ids;
UVRIA_JOGO(_ZN12CXGSTriangle5SetupEPK12CXGSVector32S2_S2_) extern void uvria_CXGSTriangle_Setup(uvria_TrianguloKD_2 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN10CXGSKDTree19FindTrianglesInAABBEP12CXGSVector32S1_PP12CXGSTriangleiiPjPFbtE) extern int uvria_CXGSKDTree_FindTrianglesInAABB(uvria_KDTree_2 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,uvria_TrianguloKD_2 **,int,int,uint32_t *,bool (*)(uint16_t));
UVRIA_JOGO(_ZN12CXGSTriangle31SphereIntersect_BackfaceCullingERK12CXGSVector32fP11TXGSHitInfo) extern bool uvria_CXGSTriangle_SphereIntersect_BackfaceCulling(uvria_TrianguloKD_2 *,const uvria_CXGSVector32 *,float,uvria_HitKD_2 *);

/* _ZN10CXGSKDTree11AddTriangleEi @0043af78
 * Prova complementar sem a dica de IDs: 800 casos, 100%, incluindo ID automático.
 * O mutante que remove o +1 é rejeitado.
*/
void uvria_CXGSKDTree_AddTriangle(uvria_KDTree_2 *este,int indice)
{
    uvria_TrianguloKD_2 *t=&este->triangulos[este->total_triangulos++];
    uvria_IndiceTriKD_2 *i=&uvria_kd_indice[indice];
    uvria_CXGSVector32 a=uvria_kd_vertice[i->indice[0]].posicao;
    uvria_CXGSVector32 b=uvria_kd_vertice[i->indice[1]].posicao;
    uvria_CXGSVector32 c=uvria_kd_vertice[i->indice[2]].posicao;
    uvria_CXGSTriangle_Setup(t,&a,&b,&c);
    t->vertices[0]=&este->vertices[i->indice[0]];
    t->vertices[1]=&este->vertices[i->indice[1]];
    t->vertices[2]=&este->vertices[i->indice[2]];
    t->id=uvria_kd_ids?uvria_kd_ids[indice]:(uint32_t)indice+1;
    t->material=i->material;
}

/* _ZN10CXGSKDTree15SphereIntersectERK12CXGSVector32fP11TXGSHitInfoPFbtE @0043d058
 * Aumentar apenas a reserva local de 200 para 201 é equivalente: a capacidade
 * passada à consulta permanece 200. Mutantes >/= em profundidade reprovam.
 * CXGSTriangle_SphereIntersect_BackfaceCulling devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
bool uvria_CXGSKDTree_SphereIntersect(uvria_KDTree_2 *este,const uvria_CXGSVector32 *centro,float raio,uvria_HitKD_2 *hit,bool (*filtro)(uint16_t))
{
    uvria_CXGSVector32 min={centro->x-raio,centro->y-raio,centro->z-raio};
    uvria_CXGSVector32 max={centro->x+raio,centro->y+raio,centro->z+raio};
    uvria_TrianguloKD_2 *lista[200];
    int n=uvria_CXGSKDTree_FindTrianglesInAABB(este,&min,&max,lista,200,0,NULL,filtro);
    if(n<1)return false;
    if(!hit){
        for(int i=0;i<n;i++)if(uvria_CXGSTriangle_SphereIntersect_BackfaceCulling(lista[i],centro,raio,NULL))return true;
        return false;
    }
    hit->profundidade=-1.0f;
    for(int i=0;i<n;i++){
        uvria_HitKD_2 atual;
        if(uvria_CXGSTriangle_SphereIntersect_BackfaceCulling(lista[i],centro,raio,&atual)==1&&atual.profundidade>hit->profundidade){
            hit->ponto=atual.ponto;hit->normal=atual.normal;
            hit->profundidade=atual.profundidade;hit->desconhecido_1c=atual.desconhecido_1c;hit->material=atual.material;
        }
    }
    return hit->profundidade>=0.0f;
}

UVRIA_JOGO(dado_0093425c) extern uvria_NoPronto *uvria_kd_proximo_no;
UVRIA_JOGO(dado_00934260) extern intptr_t *uvria_kd_fim;
UVRIA_JOGO(dado_00934264) extern uvria_LugarTri **uvria_kd_lugares;
UVRIA_JOGO(dado_00934268) extern uvria_LugarTri *uvria_kd_registros;
UVRIA_JOGO(dado_0093426c) extern int32_t uvria_kd_total_registros;
UVRIA_JOGO(func_0043b224) extern unsigned uvria_CXGSKDTree_ContarNos(const uvria_NoKD *no);
UVRIA_JOGO(func_0043b268) extern unsigned uvria_CXGSKDTree_ContarItens(const uvria_NoKD *no);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

static intptr_t *procura_lista(const uvria_NoKD *no,int32_t *faltam)
{
    int32_t total=(int32_t)no->itens;
    for(const uvria_LugarTri *l=uvria_kd_lugares[no->triangulos[0]];l;l=l->anterior){
        /* A lista achada pode acabar no meio: o que passa do fim ainda não foi gravado. */
        int32_t falta=(int32_t)(((intptr_t)l->onde+(intptr_t)sizeof *l->onde*total-(intptr_t)uvria_kd_fim)/(intptr_t)sizeof *l->onde);
        if(falta<0)falta=0;
        int32_t i=1;
        while(i<total-falta&&l->onde[i]==no->triangulos[i])i++;
        if(i<total-falta||!l->onde)continue;
        *faltam=falta;
        return l->onde;
    }
    *faltam=total;
    return uvria_kd_fim;
}

typedef struct {intptr_t prontos[2],livre[254];} uvria_ListaKD;      /* só para a prova: o fim no meio da lista */

/* FUN_0044b2a8 @0043b2a8
*/
void uvria_CXGSKDTree_GravaNo(const uvria_NoKD *no,uvria_NoPronto *saida)
{
    if(!no)return;
    if(no->tipo!=0x8000){
        uvria_NoPronto *filhos=uvria_kd_proximo_no+1;
        uvria_kd_proximo_no+=2;
        uvria_CXGSKDTree_GravaNo(no->esquerda,filhos);
        uvria_CXGSKDTree_GravaNo(no->direita,filhos+1);
        saida->rotulo=no->tipo+4u*(uint32_t)(filhos-saida);
        uint32_t plano;
        memcpy(&plano,&no->plano,sizeof plano);
        saida->valor=(intptr_t *)(uintptr_t)plano;
        return;
    }
    int32_t total=(int32_t)no->itens,faltam;
    saida->rotulo=(uint32_t)total<<2|3u;
    if(total<1){saida->valor=NULL;return;}
    saida->valor=procura_lista(no,&faltam);
    for(int32_t i=total-faltam;i<total;i++){
        int32_t t=no->triangulos[i];
        saida->valor[i]=t;
        uvria_LugarTri *l=&uvria_kd_registros[uvria_kd_total_registros++];
        l->anterior=uvria_kd_lugares[t];
        l->onde=&saida->valor[i];
        uvria_kd_lugares[t]=l;
    }
    uvria_kd_fim+=faltam;
}

/* _ZN10CXGSKDTree8CompressEP15TKDTreeTempNode @0043b0b0
*/
void uvria_CXGSKDTree_Compress(uvria_KDTree_2 *este,const uvria_NoKD *raiz)
{
    uint32_t nos=uvria_CXGSKDTree_ContarNos(raiz),itens=uvria_CXGSKDTree_ContarItens(raiz);
    este->total_indices=(int32_t)itens;
    este->total_nos=(int32_t)nos;
    este->nos=uvria_kd_proximo_no=uvria_novo_vetor(nos*(uint32_t)sizeof(uvria_NoPronto),0,0);
    este->indices=uvria_kd_fim=uvria_novo_vetor(itens*(uint32_t)sizeof *este->indices,0,0);
    uint32_t bytes=(uint32_t)este->total_triangulos*(uint32_t)sizeof(uvria_LugarTri *);
    uvria_kd_lugares=uvria_novo_vetor(bytes,0,0);
    memset(uvria_kd_lugares,0,bytes);
    uvria_kd_registros=uvria_novo_vetor(itens*(uint32_t)sizeof(uvria_LugarTri),0,0);
    uvria_kd_total_registros=0;
    uvria_CXGSKDTree_GravaNo(raiz,este->nos);
    if(uvria_kd_lugares)uvria_apaga_vetor(uvria_kd_lugares);
    if(uvria_kd_registros)uvria_apaga_vetor(uvria_kd_registros);
    este->total_indices=(int32_t)(uvria_kd_fim-este->indices);
}
