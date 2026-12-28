/* Gestor de lotes: vértices, chamadas de transformação e alternância das listas. */
#include "uvria_CXGSVertexList.h"
typedef struct { uint32_t modo; int32_t quantidade; uint32_t offset_indices; } uvria_DesenhoModel_2;
typedef struct { uint16_t marcas,material; int32_t total; uvria_DesenhoModel_2 *desenhos; } uvria_GrupoMaterialModel_2;
typedef struct {
    uint16_t instancia;
    uint8_t desconhecido_02[14];
    uint32_t flags;
    uint8_t desconhecido_14[32];
    void *descritor;
    int32_t total_grupos;
    uvria_GrupoMaterialModel_2 *grupos;
    uint16_t passo,marcas;
    uint32_t id_vbo,id_ibo;
    uvria_CXGSMatrix32 matriz;
    float constantes[4];
    float *vertices;
} uvria_MalhaHW_2;
typedef struct {
    uint8_t desconhecido_00[12];
    uint16_t total_vertices, total_faces,total_submateriais,total_uv;
    uint32_t desconhecido_14,flags;
    uvria_CXGSVector32 *posicoes,*normais;
    void *desconhecido_24,*desconhecido_28; uvria_CXGSVector32x2 *uv; uvria_CXGSVector32 *tangentes; void *desconhecido_34,*cores;
} uvria_MalhaModelo_2;
typedef struct { uint8_t ossos[4]; float pesos[4]; uvria_CXGSVector32 outros[3]; } uvria_PesoVertice_2;
typedef struct { uint8_t desconhecido_00[8]; uvria_PesoVertice_2 *vertices; } uvria_MapaPesos_2;
typedef struct { uint16_t n; } uvria_ContagemBatchM_2;
typedef struct { uvria_ContagemBatchM_2 *contagens; uint16_t total,desconhecido_06; } uvria_GrupoMatrizes_2;
typedef struct uvria_AnimHeaderModel_2 uvria_AnimHeaderModel_2;
/* Registros estendidos: ponteiros liberados pelo destrutor original. */
typedef struct { uint8_t desconhecido_00[0x2c]; void *dadosA,*dadosB; uint32_t desconhecido_34; } uvria_ExtA_2;
typedef struct { uint8_t desconhecido_00[0x48]; void *dadosA,*dadosB,*dadosC; uint32_t desconhecido_54; } uvria_ExtB_2;
typedef struct { uint8_t desconhecido_00[0x24]; void *dados; uint32_t desconhecido_28; } uvria_ExtC_2;
typedef struct { uint8_t desconhecido_00[0x28]; void *dadosA,*dadosB; uint32_t desconhecido_30; } uvria_ExtD_2;
/* Markup é o bloco de 8 bytes seguido dos 0x54 bytes lidos do arquivo. */
typedef struct { uint32_t tipo,tamanho; uint8_t conteudo[0x54]; } uvria_MarcacaoModel_2;
UVRIA_TAMANHO32(uvria_ExtA_2,0x38);
UVRIA_TAMANHO32(uvria_ExtB_2,0x58);
UVRIA_TAMANHO32(uvria_ExtC_2,0x2c);
UVRIA_TAMANHO32(uvria_ExtD_2,0x34);
UVRIA_TAMANHO_FIXO(uvria_MarcacaoModel_2,0x5c);
typedef struct {
    void *vt;
    int32_t passo; uint32_t formato;
    uvria_MalhaHW_2 **hw;
    uint8_t desconhecido_10[4];
    uint32_t passes,flags;
    int32_t modo,shader;
    bool compartilhado,instancia;
    uint8_t desconhecido_26[2];
    float tempo;
    uint32_t estado;
    float desconhecido_30;
    int32_t desconhecido_34;
    uvria_AnimHeaderModel_2 **animacoes;
    uvria_CXGSMatrix32 **matrizes;
    float duracao,inverso;
    uint8_t repete,desconhecido_49[3];
    float escala;
    uint32_t desconhecido_50;
    int32_t quadros;
    float quadro;
    uvria_GrupoMatrizes_2 *grupos;
    void **aux60,**aux64;
    bool dono_animacoes;
    uint8_t desconhecido_69[3];
    uvria_MapaPesos_2 *pesos;
    void **aux70;
    void *blend;
    uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)];
    uint16_t total,desconhecido_82,total_aux,desconhecido_86;
    uvria_MalhaModelo_2 **malhas;
    uint8_t desconhecido_8c[4];
    void *aux90,*aux94,*aux98;uvria_MarcacaoModel_2 *aux9c;
    uint8_t desconhecido_a0[12];
    void **auxac;
    uvria_ExtA_2 *auxb0;uvria_ExtB_2 *auxb4;uvria_ExtC_2 *auxb8;uvria_ExtD_2 *auxbc;
    uint32_t contagens[4];
    void *auxd0;
    uint32_t auxd4;
    void *auxd8;
    uint32_t bandeiras;
    float limites[7],escalas[2];
    float vetores[2][4];
    float escalaA, vetorC[4], escalaB, vetorD[4], escalaC, vetorE[4], escalaD;
    float aux164;
    uint32_t aux168;
    void *aux16c;
    uint8_t desconhecido_170[12];
} uvria_Modelo_2;
UVRIA_LAYOUT32(uvria_Modelo_2,hw,0xc);
UVRIA_LAYOUT32(uvria_Modelo_2,matrizes,0x3c);
UVRIA_LAYOUT32(uvria_Modelo_2,grupos,0x5c);
UVRIA_LAYOUT32(uvria_Modelo_2,pesos,0x6c);
UVRIA_LAYOUT32(uvria_Modelo_2,total,0x80);
UVRIA_LAYOUT32(uvria_Modelo_2,malhas,0x88);
UVRIA_LAYOUT32(uvria_Modelo_2,bandeiras,0xdc);
UVRIA_LAYOUT32(uvria_Modelo_2,aux164,0x164);
UVRIA_LAYOUT32(uvria_Modelo_2,aux16c,0x16c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,descritor,0x34);
UVRIA_LAYOUT32(uvria_MalhaHW_2,grupos,0x3c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,matriz,0x4c);
UVRIA_LAYOUT32(uvria_MalhaHW_2,vertices,0x9c);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,normais,0x20);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,uv,0x2c);
UVRIA_LAYOUT32(uvria_MalhaModelo_2,cores,0x38);
UVRIA_TAMANHO_FIXO(uvria_PesoVertice_2,56);
UVRIA_LAYOUT32(uvria_MapaPesos_2,vertices,8);
typedef struct {
    char nome[64];int id;
} uvria_LoteBatchM_2;
typedef struct {
    bool tangentes;uint8_t desconhecido_01[3];uint32_t passo;
    uvria_LoteBatchM_2 **lotes;int total,capacidade;
    uvria_CXGSMatrix32 matriz;int max_vertices;
    int total_vertices,total_indices,vertices_anteriores,indices_anteriores,pico_vertices,pico_indices,atual;
    bool ativo;uint8_t desconhecido_75[3];
    uvria_CXGSVertexList *listas[3];uint8_t *destinos[3];
    void (*matriz_skin)(const uvria_CXGSMatrix32 *);
    void (*adiciona_peso)(void *,const uvria_CXGSVector32 *,const float *,const uvria_CXGSMatrix32 *);
    void (*skin_tan)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *,unsigned,uint32_t);
    void (*copia_tan)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *);
    void (*skin)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *,unsigned,uint32_t);
    void (*copia)(void *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32x2 *);
} uvria_GestorBatchM_2;
typedef struct {
    uvria_CXGSVector32 posicao,normal;
    uvria_CXGSVector32x2 uv;
    uvria_CXGSVector32 tangente;
} uvria_VerticeBatchM_2;
UVRIA_LAYOUT32(uvria_GestorBatchM_2,lotes,8);
UVRIA_LAYOUT32(uvria_GestorBatchM_2,matriz,0x14);
UVRIA_LAYOUT32(uvria_GestorBatchM_2,listas,0x78);
UVRIA_LAYOUT32(uvria_GestorBatchM_2,matriz_skin,0x90);
UVRIA_LAYOUT32(uvria_GestorBatchM_2,skin,0xa0);
UVRIA_TAMANHO_FIXO(uvria_VerticeBatchM_2,44);
UVRIA_JOGO(_ZN17CXGSBatchModelBinD2Ev) extern uvria_LoteBatchM_2 *uvria_CXGSBatchModelBin_destroi(uvria_LoteBatchM_2 *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN14CXGSVertexList7PrepareEv) extern void uvria_CXGSVertexList_Prepare(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList11SetupMatrixEPK12CXGSMatrix32b) extern bool uvria_CXGSVertexList_SetupMatrix(uvria_CXGSVertexList *,const uvria_CXGSMatrix32 *,bool);
UVRIA_JOGO(_ZN14CXGSVertexList6FinishEv) extern void uvria_CXGSVertexList_Finish(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN17CXGSBatchModelBin5FlushEb) extern void uvria_CXGSBatchModelBin_Flush(uvria_LoteBatchM_2 *,bool);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_ZN21CXGSBatchModelManager13AddModelVertsEP9CXGSModeliiP12CXGSMatrix32P3TUV) extern int uvria_CXGSBatchModelManager_AddModelVerts(uvria_GestorBatchM_2 *,uvria_Modelo_2 *,int,int,uvria_CXGSMatrix32 *,uvria_CXGSVector32x2 *);
UVRIA_JOGO(_ZN17CXGSBatchModelBin8AddModelEP9CXGSModeliiP12CXGSMatrix32P3TUVi) extern void uvria_CXGSBatchModelBin_AddModel(uvria_LoteBatchM_2 *,uvria_Modelo_2 *,int,int,uvria_CXGSMatrix32 *,uvria_CXGSVector32x2 *,int);

/* _ZN21CXGSBatchModelManager9SkinVertsEP9CXGSModeliPvP12CXGSMatrix32P3TUV @0037b714
*/
void uvria_CXGSBatchModelManager_SkinVerts(uvria_GestorBatchM_2 *este,uvria_Modelo_2 *modelo,int indice,uint8_t *saida,uvria_CXGSMatrix32 *matriz,uvria_CXGSVector32x2 *uv)
{
    uvria_MalhaModelo_2 *m=modelo->malhas[indice];
    uvria_CXGSVector32 *pos=m->posicoes,*normal=m->normais,*tan=m->tangentes;
    if(!uv)uv=m->uv;
    for(unsigned j=0;j<modelo->grupos[indice].total;j++,matriz++){
        unsigned n=modelo->grupos[indice].contagens[j].n;
        if(n==0)continue;
        este->matriz_skin(matriz);
        if(tan&&este->tangentes){este->skin_tan(saida,pos,normal,tan,uv,n,este->passo);tan+=n;}
        else este->skin(saida,pos,normal,uv,n,este->passo);
        uv+=n;pos+=n;normal+=n;saida+=(size_t)este->passo*n;
    }
}
/* _ZN21CXGSBatchModelManager9CopyVertsEP9CXGSModeliPvP12CXGSMatrix32P3TUV @0037b85c
*/
void uvria_CXGSBatchModelManager_CopyVerts(uvria_GestorBatchM_2 *este,uvria_Modelo_2 *modelo,int indice,uint8_t *saida,uvria_CXGSMatrix32 *matriz,uvria_CXGSVector32x2 *uv)
{
    uvria_MalhaModelo_2 *m=modelo->malhas[indice];
    if(!uv)uv=m->uv;
    uvria_CXGSVector32 *pos=m->posicoes,*normal=m->normais,*tan=m->tangentes;
    if(matriz)este->matriz_skin(matriz);
    bool tangentes=tan&&este->tangentes;
    for(unsigned i=0;i<m->total_vertices;i++,saida+=este->passo){
        if(matriz){
            if(tangentes)este->copia_tan(saida,&pos[i],&normal[i],&tan[i],&uv[i]);
            else este->copia(saida,&pos[i],&normal[i],&uv[i]);
        }else{
            uvria_VerticeBatchM_2 *v=(uvria_VerticeBatchM_2 *)(void *)saida;
            memcpy(&v->posicao,&pos[i],sizeof v->posicao);
            memcpy(&v->normal,&normal[i],sizeof v->normal);
            if(tangentes)memcpy(&v->tangente,&tan[i],sizeof v->tangente);
            memcpy(&v->uv,&uv[i],sizeof v->uv);
        }
    }
}
/* _ZN21CXGSBatchModelManager14SkinVertsBlendEP9CXGSModeliPvP12CXGSMatrix32P3TUV @0037b548
*/
void uvria_CXGSBatchModelManager_SkinVertsBlend(uvria_GestorBatchM_2 *este,uvria_Modelo_2 *modelo,int indice,uint8_t *saida,uvria_CXGSMatrix32 *matriz,uvria_CXGSVector32x2 *uv)
{
    uvria_MalhaModelo_2 *m=modelo->malhas[indice];
    if(!uv)uv=m->uv;
    uvria_CXGSVector32 *pos=m->posicoes,*normal=m->normais,*tan=m->tangentes;
    uvria_PesoVertice_2 *w=modelo->pesos[indice].vertices;
    for(unsigned i=0;i<m->total_vertices;i++,saida+=este->passo){
        este->matriz_skin(&matriz[w[i].ossos[0]]);
        if(tan&&este->tangentes)este->copia_tan(saida,&pos[i],&normal[i],&tan[i],&uv[i]);
        else este->copia(saida,&pos[i],&normal[i],&uv[i]);
        if(w[i].ossos[1]!=255){
            uvria_VerticeBatchM_2 *v=(uvria_VerticeBatchM_2 *)(void *)saida;
            v->posicao.x*=w[i].pesos[0];v->posicao.y*=w[i].pesos[0];v->posicao.z*=w[i].pesos[0];
            for(unsigned j=1;j<4&&w[i].ossos[j]!=255;j++)
                este->adiciona_peso(saida,&w[i].outros[j-1],&w[i].pesos[j],&matriz[w[i].ossos[j]]);
            v->uv=uv[i];
        }
    }
}
/* _ZN21CXGSBatchModelManagerD1Ev @0037ab34
 * Complemento: dublê nativo confirmou as três listas e que destinos[0]
 * não é destruído; o mutante que tenta destruir uma quarta lista falhou.
*/
uvria_GestorBatchM_2 *uvria_CXGSBatchModelManager_destroi(uvria_GestorBatchM_2 *este)
{
    for(int i=0;i<este->total;i++)if(este->lotes[i]){
        uvria_CXGSBatchModelBin_destroi(este->lotes[i]);uvria_apaga(este->lotes[i]);este->lotes[i]=NULL;
    }
    if(este->lotes)uvria_apaga_vetor(este->lotes);
    este->lotes=NULL;
    for(int i=0;i<3;i++)if(este->listas[i])este->listas[i]->vt->destroi_e_apaga(este->listas[i]);
    return este;
}
/* _ZN21CXGSBatchModelManager5FlushEib @0037ad80
*/
void uvria_CXGSBatchModelManager_Flush(uvria_GestorBatchM_2 *este,int indice,bool final)
{
    uvria_CXGSVertexList *v=este->listas[este->atual];
    uvria_CXGSVertexList_Prepare(v);uvria_CXGSVertexList_SetupMatrix(v,&este->matriz,true);
    if(indice==-1){
        for(int i=0;i<este->total;i++)uvria_CXGSBatchModelBin_Flush(este->lotes[i],final);
        if(este->pico_vertices<=este->total_vertices)este->pico_vertices=este->total_vertices;
        if(este->pico_indices<=este->total_indices)este->pico_indices=este->total_indices;
        if(final){
            este->vertices_anteriores=este->total_vertices;este->indices_anteriores=este->total_indices;
            este->total_vertices=este->total_indices=0;
            if(++este->atual==3)este->atual=0;
        }
    }else uvria_CXGSBatchModelBin_Flush(este->lotes[indice],final);
    uvria_CXGSVertexList_Finish(v);
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(1);
}
/* _ZN21CXGSBatchModelManager9AddModelXEP9CXGSModeliP12CXGSMatrix32P3TUV @0037c650
*/
void uvria_CXGSBatchModelManager_AddModelX(uvria_GestorBatchM_2 *este,uvria_Modelo_2 *modelo,int tipo,uvria_CXGSMatrix32 *matriz,uvria_CXGSVector32x2 *uv)
{
    for(unsigned i=0;i<modelo->total;i++){
        for(unsigned j=0;j<modelo->malhas[i]->total_submateriais;j++){
            if(modelo->hw[i]->grupos[j].material==UINT16_MAX)continue;
            for(int k=0;k<este->total;k++)if(este->lotes[k]->id==tipo){
                int v=uvria_CXGSBatchModelManager_AddModelVerts(este,modelo,i,j,matriz,uv);
                if(v!=-1)uvria_CXGSBatchModelBin_AddModel(este->lotes[k],modelo,i,j,matriz,uv,v);
            }
        }
    }
}
