/* Faixa de cascalho em torno do gramado. */
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
#include "uvria_fts15_libc.h"
typedef struct { float x,y,z; uint32_t cor; float u,v; } uvria_VerticeGravel_2;
typedef struct { uvria_VerticeGravel_2 v[16]; } uvria_QuadrosGravel_2;
typedef struct {
    uint8_t desconhecido_00[28]; uint16_t texturas;
    char textura[256],nome[64]; uint8_t desconhecido_15e[10];
} uvria_MaterialGravel_2;
typedef struct {
    void *antes,*ctx_antes,*depois,*ctx_depois;
    uintptr_t desconhecido_10; void *material; uvria_OpcoesTextura opcoes;
} uvria_PreparoGravel_2;
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura; int opcao,capacidade;
    uint8_t *dados;const uvria_MaterialGravel_2 *material_fonte;
    uvria_PreparoGravel_2 preparo;int material,total_trocas;
} uvria_InitGravel_2;
typedef struct uvria_ListaGravel_2 uvria_ListaGravel_2;
typedef struct {
    void (*destroi)(uvria_ListaGravel_2 *);
    void (*destroi_e_apaga)(uvria_ListaGravel_2 *);
    void (*Empty)(uvria_ListaGravel_2 *);
    void (*InsertIntoDisplayList)(uvria_ListaGravel_2 *,uint16_t *,int,const uvria_CXGSMatrix32 *);
    bool (*AtEnd)(const uvria_ListaGravel_2 *);
    uvria_QuadrosGravel_2 *(*ReserveVertex)(uvria_ListaGravel_2 *,int);
} uvria_VTGravel_2;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaGravel_2;
struct uvria_ListaGravel_2 {
    const uvria_VTGravel_2 *vt;
    int shader_vertice,shader_pixel,primitiva;
    uint32_t formato; uvria_CXGSTexture *textura; int mistura,opcao;
    uint8_t ativo,desconhecido_21[3]; int modo_buffer;
    bool dono_dados,dono_material; uint8_t desconhecido_2a[2];
    int material,total_trocas; uvria_TrocaGravel_2 *auxiliar; int trocas;
    uint32_t buffer; bool travado; uint8_t desconhecido_41[3];
    int bytes_usados; uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo; uint8_t *dados,*cursor;
};
typedef struct { uint32_t desconhecido_00[3 + UVRIA_PONTEIROS(1) / 4], detalhe; uint8_t desconhecido_10[8]; int minimo,maximo; } uvria_OpGravel_2;
typedef struct { uint32_t desconhecido_00; uvria_OpGravel_2 opcoes; } uvria_OpGlobGravel_2;
typedef struct { uint8_t desconhecido_00[0x24]; uint8_t detalhe; } uvria_EspecGravel_2;
UVRIA_TAMANHO_FIXO(uvria_QuadrosGravel_2,384);
UVRIA_TAMANHO_FIXO(uvria_MaterialGravel_2,360);
UVRIA_TAMANHO32(uvria_ListaGravel_2,100);
UVRIA_TAMANHO32(uvria_InitGravel_2,112);
UVRIA_LAYOUT32(uvria_InitGravel_2,material,104);
UVRIA_JOGO(_ZN10CGfxGravel14ms_pVertexListE) extern uvria_ListaGravel_2 *uvria_CGfxGravel_ms_pVertexList;
UVRIA_JOGO(_ZN10CGfxGravel18ms_pEdgeVertexListE) extern uvria_ListaGravel_2 *uvria_CGfxGravel_ms_pEdgeVertexList;
UVRIA_JOGO(_ZN10CGfxGravel15ms_iGravelIndexE) extern int uvria_CGfxGravel_ms_iGravelIndex;
UVRIA_JOGO(_ZN10CGfxGravel11ms_uIndicesE) extern uint16_t uvria_CGfxGravel_ms_uIndices[24];
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpGlobGravel_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecGravel_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(dado_005f1778) extern const uvria_QuadrosGravel_2 uvria_gravel_vertices;
UVRIA_JOGO(dado_005f18f8) extern const uvria_QuadrosGravel_2 uvria_gravel_borda_vertices;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int uvria_CXGSTextureManager_LoadTexture(void *,const char *,const uvria_OpGravel_2 *);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_ListaGravel_2 *uvria_CXGSVertexList_cria(uvria_ListaGravel_2 *,uvria_InitGravel_2 *);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_ListaGravel_2 *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_ListaGravel_2 *);
/* _ZN10CGfxGravel8ShutdownEv @0016ee70
*/
void uvria_CGfxGravel_Shutdown(void){
    if(uvria_CGfxGravel_ms_pVertexList){
        uvria_CGfxGravel_ms_pVertexList->vt->destroi_e_apaga(uvria_CGfxGravel_ms_pVertexList);
        uvria_CGfxGravel_ms_pVertexList=NULL;
    }
    if(uvria_CGfxGravel_ms_pEdgeVertexList){
        uvria_CGfxGravel_ms_pEdgeVertexList->vt->destroi_e_apaga(uvria_CGfxGravel_ms_pEdgeVertexList);
        uvria_CGfxGravel_ms_pEdgeVertexList=NULL;
    }
    if(uvria_CGfxGravel_ms_iGravelIndex>=0)
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CGfxGravel_ms_iGravelIndex,false);
}
/* _ZN10CGfxGravel15BuildVertexListEPK23TFVF_PFLOAT_CINT_TFLOATPKcS4_ @0016ea48
 * Complemento Clang inspeciona o descritor passado ao construtor: os
 * mutantes primitiva=5, tipo_posicao=3 e material.texturas=2 reprovam;
 * confirma também UV de canto (-57,75) e último vértice.
*/
uvria_ListaGravel_2 *uvria_CGfxGravel_BuildVertexList(const uvria_QuadrosGravel_2 *entrada,const char *arquivo,const char *nome){
    uvria_InitGravel_2 p={0};
    p.primitiva=4;p.tipo_uv=3;p.tipo_cor=4;p.tipo_posicao=2;
    p.opcao=0x3f800000;p.capacidade=16;p.material=-1;
    uvria_CXGSTexLoadOptions_cria(&p.preparo.opcoes);
    uvria_MaterialGravel_2 m={0};
    strcpy(m.nome,nome);m.texturas=1;strcpy(m.textura,arquivo);
    p.material_fonte=&m;
    uvria_ListaGravel_2 *lista=uvria_novo(sizeof(*lista),0,0);
    uvria_CXGSVertexList_cria(lista,&p);
    uvria_CXGSVertexList_Lock(lista);
    uvria_QuadrosGravel_2 *out=lista->vt->ReserveVertex(lista,16);
    *out=*entrada;
    for(int i=0;i<16;i++){
        out->v[i].u=(float)((int32_t)(-entrada->v[i].x*32768.0f)-1867776)/-3735552.0f;
        out->v[i].v=(float)((int32_t)(entrada->v[i].z*32768.0f)-2457600)/-4915200.0f;
    }
    uvria_CXGSVertexList_Unlock_todos(lista);
    return lista;
}
/* _ZN10CGfxGravel4InitEv @0016ec14
*/
void uvria_CGfxGravel_Init(void){
    uvria_OpGravel_2 op=uvria_g_tGlobalTexLoadOptions.opcoes;
    op.detalhe=uvria_GFXSPEC_pSpecification->detalhe;
    op.minimo=6;
    const char *textura="PKG:/Data/models/Pitch/Pitch_Gravel.png",*nome="pitch_surround";
    uvria_CGfxGravel_ms_iGravelIndex=uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex,textura,&op);
    const uint16_t indices[24]={2,3,0,0,1,2,6,7,4,4,5,6,10,11,8,8,9,10,14,15,12,12,13,14};
    memcpy(uvria_CGfxGravel_ms_uIndices,indices,sizeof indices);
    uvria_CGfxGravel_ms_pVertexList=uvria_CGfxGravel_BuildVertexList(&uvria_gravel_vertices,textura,nome);
    uvria_CGfxGravel_ms_pEdgeVertexList=uvria_CGfxGravel_BuildVertexList(&uvria_gravel_borda_vertices,textura,nome);
}
