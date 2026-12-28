/* Modelo gráfico: leiaute nativo dos buffers de malha e da animação. */
#include "uvria_pontos.h"
#include "uvria_CXGSFile.h"
#include "uvria_CXGSMaterialManager.h"
/* O criador da malha grava índice acumulado * 2, deslocamento no IBO. */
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
    void *desconhecido_24,*desconhecido_28,*uv,*tangentes,*desconhecido_34,*cores;
} uvria_MalhaModelo_2;
typedef struct { uint8_t ossos[4]; float pesos[4]; uvria_CXGSVector32 outros[3]; } uvria_PesoVertice_2;
typedef struct { uint8_t desconhecido_00[8]; uvria_PesoVertice_2 *vertices; } uvria_MapaPesos_2;
typedef struct { uint16_t *contagens; uint16_t total,desconhecido_06; } uvria_GrupoMatrizes_2;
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
typedef struct { uint32_t nA,nB; float escala,duracao; uint32_t nC,nD; float aux164; uint32_t aux168,nMarca; } uvria_CabecalhoModel_2;
typedef struct uvria_ArquivoCabecalho_2 uvria_ArquivoCabecalho_2;
typedef struct {
    void *destrutores[2];
    int64_t (*Read)(uvria_ArquivoCabecalho_2 *,uvria_CabecalhoModel_2 *dados,int64_t bytes);
    void *Write,*posicao;
    int64_t (*buscar)(uvria_ArquivoCabecalho_2 *,int64_t,int);
} uvria_ArquivoCabecalhoVT_2;
struct uvria_ArquivoCabecalho_2 { const uvria_ArquivoCabecalhoVT_2 *vt; };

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
UVRIA_JOGO(_Z23XGSGetFVFFromDescriptorPK20TXGSVertexDescriptor) extern unsigned uvria_XGSGetFVFFromDescriptor(const void *);
UVRIA_JOGO(_Z17PlatformMesh_FreeP16CXGSPlatformMesh) extern void uvria_PlatformMesh_Free(uvria_MalhaHW_2 *);
UVRIA_JOGO(_Z25PlatformMesh_FreeInstanceP16CXGSPlatformMesh) extern void uvria_PlatformMesh_FreeInstance(uvria_MalhaHW_2 *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_ZN9CXGSModel30GenerateAnimationData_PhysiqueEiifiPP14TXGSAnimHeader) extern void uvria_CXGSModel_GenerateAnimationData_Physique(uvria_Modelo_2 *,int,int,float,int,uvria_AnimHeaderModel_2 **);
UVRIA_JOGO(_ZN9CXGSModel34GenerateAnimationData_HierarchicalEiifiPP14TXGSAnimHeader) extern void uvria_CXGSModel_GenerateAnimationData_Hierarchical(uvria_Modelo_2 *,int,int,float,int,uvria_AnimHeaderModel_2 **);
UVRIA_JOGO(_ZN13CXGSAnimBlend6UpdateEfP9CXGSModelb) extern bool uvria_CXGSAnimBlend_Update(void *,float,uvria_Modelo_2 *,bool);
void uvria_CXGSModel_SetPhysiqueVerts(uvria_Modelo_2 *,int a,int b);
UVRIA_JOGO(_Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z20NormalMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_NormalMatrixMultiply(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZZN9CXGSModel19ProcessPhysiqueVertEP12CXGSMatrix32S1_PfS2_iiE14fAlignedNormal) extern uvria_CXGSVector32 uvria_normal_alinhada;
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z25PlatformMesh_PerMeshSetupPK16CXGSPlatformMeshj) extern void uvria_PlatformMesh_PerMeshSetup(const uvria_MalhaHW_2 *,unsigned);
UVRIA_JOGO(_Z27PlatformMesh_PerMeshRestorePK16CXGSPlatformMesh) extern void uvria_PlatformMesh_PerMeshRestore(const uvria_MalhaHW_2 *);
UVRIA_JOGO(_ZN9CXGSModel17SetupRenderStatesEitt) extern bool uvria_CXGSModel_SetupRenderStates(uvria_Modelo_2 *,int,uint16_t,uint16_t);
UVRIA_JOGO(_ZN9CXGSModel19RestoreRenderStatesEt) extern void uvria_CXGSModel_RestoreRenderStates(uvria_Modelo_2 *,uint16_t);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(glDrawElements) extern void uvria_glDrawElements(uint32_t,int32_t,uint32_t,const void *);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_ZN9CXGSModel9InitModelEP8CXGSFileRK16CXGSMatSetupData15EModelLoadFlags) extern void uvria_CXGSModel_InitModel(uvria_Modelo_2 *,uvria_CXGSFile *,const uvria_PreparacaoMaterial *,int);

/* _ZN9CXGSModel13SetVertexTypeEv @00389330
*/
void uvria_CXGSModel_SetVertexType(uvria_Modelo_2 *este)
{
    if(este->hw&&este->hw[0]){
        este->formato=uvria_XGSGetFVFFromDescriptor(este->hw[0]->descritor);
        este->passo=este->hw[0]->passo;
        return;
    }
    int bytes=12; uint32_t formato=1;
    este->passo=bytes;este->formato=formato;
    for(unsigned i=0;i<este->total;i++){
        uvria_MalhaModelo_2 *m=este->malhas[i];
        if(m->normais&&!(formato&0x1000)){bytes+=12;formato|=0x1000;}
        if(m->uv){
            if(!(formato&0x100)){bytes+=8;formato|=0x1000100;}
            if(m->total_uv>1&&(formato&0xf000000)==0x1000000){bytes+=8;formato=(formato&0xf0ffffff)|0x2000000;}
        }
        if(m->cores&&!(formato&0x10)){bytes+=4;formato|=0x10;}
        if(m->tangentes&&!(formato&0x100000)){bytes+=12;formato|=0x100000;}
        este->passo=bytes;este->formato=formato;
    }
}

/* _ZN9CXGSModel13FreeHWBuffersEb @00389dac
*/
void uvria_CXGSModel_FreeHWBuffers(uvria_Modelo_2 *este,bool manter_instancias)
{
    if(!este->hw)return;
    for(unsigned i=0;i<este->total;i++){
        uvria_MalhaHW_2 *m=este->hw[i];
        if(m&&(!manter_instancias||!m->instancia)){
            if(este->instancia)uvria_PlatformMesh_FreeInstance(m);
            else uvria_PlatformMesh_Free(m);
            este->hw[i]=NULL;
        }
    }
    if(!manter_instancias){uvria_apaga_vetor(este->hw);este->hw=NULL;}
}

static int32_t trunc_arm(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
/* _ZN9CXGSModel21GenerateAnimationDataEfPP14TXGSAnimHeader @00377894
 * Complemento: duração zero, negativa e positiva, 800 casos/100%.
*/
void uvria_CXGSModel_GenerateAnimationData(uvria_Modelo_2 *este,float quadro,uvria_AnimHeaderModel_2 **cabecalhos)
{
    este->quadro=quadro;
    if(!este->quadros||!este->animacoes||!este->matrizes)return;
    int ciclo=0;float fracao=0;
    if(este->inverso<1.0f||este->repete){
        int d=trunc_arm(este->duracao);
        ciclo=trunc_arm(quadro/(float)d);
        int inicio=(int)((uint32_t)ciclo*(uint32_t)d);
        fracao=(quadro-(float)inicio)/este->duracao;
    }
    for(unsigned i=0;i<este->total;i++){
        uint32_t f;
        if(este->hw&&este->hw[i])f=este->hw[i]->flags;
        else if(este->malhas&&este->malhas[i])f=este->malhas[i]->flags;
        else continue;
        if(f&8)uvria_CXGSModel_GenerateAnimationData_Physique(este,i,ciclo,fracao,trunc_arm(quadro),cabecalhos);
        else if(f&1)uvria_CXGSModel_GenerateAnimationData_Hierarchical(este,i,ciclo,fracao,trunc_arm(quadro),cabecalhos);
    }
}

/* _ZN9CXGSModel12PrebuildSkinEfi @00389e58
 * Complemento: quadro 0,5 e limite 0; mutação do limiar rejeitada.
 * SetPhysiqueVerts ignora os dois ints (r1/r2 nunca lidos antes da
 * sobrescrita no corpo ARM). O caminho blend fornece quadro 0.
*/
void uvria_CXGSModel_PrebuildSkin(uvria_Modelo_2 *este,float tempo,int reserva)
{
    (void)reserva;
    float quadro=0;
    if(este->blend){
        if(!uvria_CXGSAnimBlend_Update(este->blend,tempo,este,false))return;
    }else{
        quadro=(tempo==-1.0f?este->tempo:tempo)*este->escala;
        if(quadro>0){
            float maximo=(float)(int32_t)((uint32_t)este->quadros-1u);
            if(quadro>=maximo)quadro=maximo;
        }
        if(este->quadro==quadro)return;
    }
    uvria_CXGSModel_GenerateAnimationData(este,quadro,NULL);
    if(este->bandeiras&8)uvria_CXGSModel_SetPhysiqueVerts(este,0,0);
}

/* _ZN9CXGSModel19ProcessPhysiqueVertEP12CXGSMatrix32S1_PfS2_ii @003896a4
 * Complemento: normais alojadas em campo de vetor desalinhado (tag de
 * 1 byte + 3 vetores), 800 casos, 100% de instruções do original.
*/
void uvria_CXGSModel_ProcessPhysiqueVert(uvria_Modelo_2 *este,const uvria_CXGSMatrix32 *matriz,const uvria_CXGSMatrix32 *matrizes,uvria_CXGSVector32 *posicao,uvria_CXGSVector32 *normal,int grupo,int indice)
{
    uvria_MalhaModelo_2 *m=este->malhas[grupo];
    if(este->pesos&&este->pesos[grupo].vertices){
        uvria_PesoVertice_2 *v=&este->pesos[grupo].vertices[indice];
        uvria_CXGSVector32 tmp;
        uvria_VectorMatrixMultiply_4x3(&tmp,&m->posicoes[indice],&matrizes[v->ossos[0]]);
        posicao->x=v->pesos[0]*tmp.x;posicao->y=v->pesos[0]*tmp.y;posicao->z=v->pesos[0]*tmp.z;
        for(unsigned i=1;i<4&&v->ossos[i]!=255;i++){
            uvria_VectorMatrixMultiply_4x3(&tmp,&v->outros[i-1],&matrizes[v->ossos[i]]);
            posicao->x+=v->pesos[i]*tmp.x;posicao->y+=v->pesos[i]*tmp.y;posicao->z+=v->pesos[i]*tmp.z;
        }
    }else if(matriz)uvria_VectorMatrixMultiply_4x3(posicao,&m->posicoes[indice],matriz);
    else *posicao=m->posicoes[indice];
    if(normal){
        const uvria_CXGSVector32 *n=&m->normais[indice];
        if((uintptr_t)n&3u){memcpy(&uvria_normal_alinhada,n,sizeof *n);n=&uvria_normal_alinhada;}
        if(matriz)uvria_NormalMatrixMultiply(normal,n,matriz);
        else *normal=*n;
    }
}

/* _ZN9CXGSModel6RenderEP12CXGSMatrix32f @0038a4e0
*/
void uvria_CXGSModel_Render(uvria_Modelo_2 *este,const uvria_CXGSMatrix32 *matriz,float tempo)
{
    if(!este->total)return;
    uvria_CXGSModel_PrebuildSkin(este,tempo,0);
    if(!matriz)matriz=&uvria_XGSInternalIdentity;
    uvria_XGSMatrix_SetWorldMatrix(matriz);
    for(int passe=0;passe<2;passe++){
        uint32_t f=este->flags;
        if(!(f&este->passes&(passe?1u:2u)))continue;
        if(f&4){
            if(!passe){uvria_glDisable(0xbe2);if(!este->modo)uvria_glDepthMask(1);}
            else {uvria_glEnable(0xbe2);uvria_glDisable(0xb44);if(!este->modo)uvria_glDepthMask(0);}
        }
        bool base=true;
        for(unsigned i=0;i<este->total;i++){
            uvria_MalhaHW_2 *m=este->hw[i];
            if(!m->total_grupos)continue;
            uvria_CXGSMatrix32 a,b;
            const uvria_CXGSMatrix32 *atual=NULL;
            bool alterar=false;
            if(!(m->flags&8)&&(m->flags&1)){
                alterar=true;atual=este->matrizes[i];
                if(m->marcas&1){uvria_MatrixMultiply32(&a,atual,&m->matriz);uvria_MatrixMultiply32(&b,matriz,&a);atual=&b;}
            }else if(m->marcas&1){uvria_MatrixMultiply32(&a,matriz,&m->matriz);atual=&a;alterar=true;}
            if(alterar){uvria_XGSMatrix_SetWorldMatrix(atual);base=false;}
            else {if(!base)uvria_XGSMatrix_SetWorldMatrix(matriz);base=true;}
            uvria_PlatformMesh_PerMeshSetup(m,este->formato);
            for(int j=0;j<m->total_grupos;j++){
                uvria_GrupoMaterialModel_2 *g=&m->grupos[j];
                if(!uvria_CXGSModel_SetupRenderStates(este,passe,g->marcas,g->material))continue;
                uvria_XGSApplyShaderConstants(false);
                for(int k=0;k<g->total;k++){
                    const uvria_DesenhoModel_2 *d=&g->desenhos[k];
                    uvria_glDrawElements(d->modo,d->quantidade,0x1403,(const void *)(uintptr_t)d->offset_indices);
                }
                uvria_CXGSModel_RestoreRenderStates(este,g->material);
            }
            uvria_PlatformMesh_PerMeshRestore(m);
        }
    }
}

/* _ZN9CXGSModel18InitModel_FilenameEPKcRK16CXGSMatSetupData15EModelLoadFlags @00380190
*/
void uvria_CXGSModel_InitModel_Filename(uvria_Modelo_2 *este,const char *nome,const uvria_PreparacaoMaterial *op,int flags)
{
    este->passes=0;este->formato=0;este->passo=0;este->hw=NULL;
    este->desconhecido_10[0]=0;
    este->flags=UINT32_MAX;este->modo=2;este->compartilhado=este->instancia=false;
    este->tempo=0;este->estado=0;este->desconhecido_30=-1;este->desconhecido_34=-1;
    este->animacoes=NULL;este->matrizes=NULL;este->duracao=1;este->inverso=0;este->repete=0;
    este->escala=20;este->desconhecido_50=0;este->quadros=0;este->quadro=-1;
    este->grupos=NULL;este->aux60=este->aux64=NULL;este->dono_animacoes=true;
    /* Limpeza do grupo de campos, usando o tamanho nativo. */
    memset(&este->pesos,0,offsetof(uvria_Modelo_2,escalas)-offsetof(uvria_Modelo_2,pesos));
    este->escalas[0]=este->escalas[1]=1;
    memset(este->vetores,0,sizeof este->vetores);
    memset(este->vetorC,0,sizeof este->vetorC);
    memset(este->vetorD,0,sizeof este->vetorD);
    memset(este->vetorE,0,sizeof este->vetorE);
    este->escalaA=este->escalaB=este->escalaC=este->escalaD=1;
    este->aux164=0;este->aux168=0;este->shader=-1;este->aux16c=NULL;
    memset(este->desconhecido_170,0,9);
    uvria_CXGSFile *f=uvria_CXGSFileSystem_fopen(nome,"rb",0);
    if(!f){este->estado=1;return;}
    if(!f->vt->aberto(f))este->estado=1;
    else uvria_CXGSModel_InitModel(este,f,op,flags);
    f->vt->destroi_e_apaga(f);
}

/* _ZN9CXGSModel16SetPhysiqueVertsEii @0038946c
 * Os dois últimos argumentos não são lidos no original.
 * Complemento: 800 casos com formato 0/4096, flags 0/8, 0..2 malhas,
 * contagens 0..3; mais prova direta do caminho rápido de grupo de ossos.
*/
void uvria_CXGSModel_SetPhysiqueVerts(uvria_Modelo_2 *este,int a,int b)
{
    (void)a;(void)b;
    for(unsigned i=0;i<este->total;i++){
        uvria_MalhaModelo_2 *m=este->malhas[i];
        if(!(m->flags&8))continue;
        uvria_MalhaHW_2 *h=este->hw[i];
        size_t passo=h->passo/4;
        float *posicao=h->vertices;
        float *normal=(este->formato&0xf000)?posicao+3:NULL;
        uvria_GrupoMatrizes_2 *g=&este->grupos[i];
        const uvria_CXGSMatrix32 *mat=g->contagens?este->matrizes[i]:NULL;
        if(normal&&!este->pesos&&mat){
            unsigned j=0;
            for(unsigned k=0;k<g->total;k++,mat++){
                uint16_t n=g->contagens[k];
                for(unsigned l=0;l<n;l++,j++){
                    uvria_VectorMatrixMultiply_4x3((uvria_CXGSVector32 *)posicao,&m->posicoes[j],mat);
                    uvria_NormalMatrixMultiply((uvria_CXGSVector32 *)normal,&m->normais[j],mat);
                    posicao+=passo;normal+=passo;
                }
            }
        }else {
            unsigned bloco=0,usados=0;
            for(unsigned j=0;j<m->total_vertices;j++){
                if(mat&&usados==g->contagens[bloco]){
                    do {bloco++;mat++;usados=0;}while(!g->contagens[bloco]);
                }
                uvria_CXGSModel_ProcessPhysiqueVert(este,mat,este->matrizes[i],(uvria_CXGSVector32 *)posicao,(uvria_CXGSVector32 *)normal,i,j);
                usados++;posicao+=passo;
                if(normal)normal+=passo;
            }
        }
    }
}

static void *modelo_vetor_zero(uint32_t n,size_t tamanho)
{
    uint64_t bytes=(uint64_t)n*tamanho;
    void *p=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
    memset(p,0,(uint32_t)bytes);
    return p;
}
/* _ZN9CXGSModel18LoadExtendedHeaderEP8CXGSFilei @0037fcb4
 * Complementos: cabeçalhos com 0, 2 e 3 registros; prefixos de
 * 16,17,24,25,32,33 bytes (somente os bytes de leitura solicitados).
 * Mutantes dos limites rejeitados nos prefixos correspondentes.
*/
bool uvria_CXGSModel_LoadExtendedHeader(uvria_Modelo_2 *este,uvria_ArquivoCabecalho_2 *arquivo,int tamanho)
{
    uvria_CabecalhoModel_2 h={0};
    uint32_t n=(uint32_t)tamanho-8u;
    int extra=0;
    if(n>36){n=36;extra=(int32_t)((uint32_t)tamanho-44u);}
    if(arquivo->vt->Read(arquivo,&h,n)!=n)return false;
    if(extra&&arquivo->vt->buscar(arquivo,extra,1)<0)return false;
    este->escala=h.escala;
    este->duracao=h.duracao;este->inverso=1.0f/h.duracao;
    if(h.nA)este->auxb0=modelo_vetor_zero(h.nA,sizeof *este->auxb0);
    if(h.nB)este->auxb4=modelo_vetor_zero(h.nB,sizeof *este->auxb4);
    if(tamanho>24){
        if(h.nC)este->auxb8=modelo_vetor_zero(h.nC,sizeof *este->auxb8);
        if(h.nD)este->auxbc=modelo_vetor_zero(h.nD,sizeof *este->auxbc);
        if(tamanho>32){
            este->aux164=h.aux164;este->aux168=h.aux168;
            if(tamanho>40){
                este->aux9c=NULL;
                if(h.nMarca)este->aux9c=modelo_vetor_zero(h.nMarca,sizeof *este->aux9c);
            }
        }
    }
    return true;
}

UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN9CXGSModel14GetMaterialIDsEPiii) extern int uvria_CXGSModel_GetMaterialIDs(uvria_Modelo_2 *,int32_t *ids,int maximo,int inicio);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern uvria_MaterialGfx *uvria_CXGSMaterialManager_GetMaterial(uvria_CXGSMaterialManager *,uint16_t);
UVRIA_JOGO(_ZN19CXGSMaterialManager15CreateResourcesEtRK16CXGSMatSetupDatab) extern void uvria_CXGSMaterialManager_CreateResources(uvria_CXGSMaterialManager *,uint16_t,const uvria_PreparacaoMaterial *,bool);
UVRIA_JOGO(_ZN12CXGSMaterial12FixAlphaFlagEv) extern void uvria_CXGSMaterial_FixAlphaFlag(uvria_MaterialGfx *);

/* _ZN9CXGSModel21LoadMaterialResourcesERK16CXGSMatSetupData @00382310
*/
void uvria_CXGSModel_LoadMaterialResources(uvria_Modelo_2 *este,const uvria_PreparacaoMaterial *cfg)
{
    int maximo=0;
    for(unsigned i=0;i<este->total;i++){
        const uvria_MalhaModelo_2 *malha=este->malhas?este->malhas[i]:NULL;
        const uvria_MalhaHW_2 *hw=este->hw?este->hw[i]:NULL;
        if(malha)maximo+=malha->total_submateriais?malha->total_submateriais:malha->total_faces;
        if(hw)maximo+=hw->total_grupos;
    }
    uint64_t bytes=(uint64_t)(uint32_t)maximo*sizeof(int32_t);
    int32_t *ids=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
    int total=uvria_CXGSModel_GetMaterialIDs(este,ids,maximo,0);
    if(ids)for(int i=0;i<total;i++){
        uint16_t id=(uint16_t)ids[i];
        uvria_MaterialGfx *m=uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,id);
        uvria_CXGSMaterialManager_CreateResources(uvria_XGS_pMtlL,id,cfg,false);
        uvria_CXGSMaterial_FixAlphaFlag(m);
    }
    if(ids)uvria_apaga_vetor(ids);
}
