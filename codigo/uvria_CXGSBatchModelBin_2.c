/* Construção do lote de modelos e acréscimo de índices das faces. */
#include "uvria_CXGSBatchModelManager.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_fts15_libc.h"
typedef struct { uint16_t *materiais; uint16_t total_materiais,faces; uint32_t desconhecido_08; } uvria_SubmalhaBin_2;
typedef struct {
    uint8_t desconhecido_00[12]; uint16_t total_vertices,total_faces,total_submateriais,total_uv;
    uint32_t desconhecido_14,flags; uvria_CXGSVector32 *posicoes,*normais;
    uint16_t *indices; uvria_SubmalhaBin_2 *sub;
} uvria_MalhaBin_2;
typedef struct {
    void *vt;int passo;uint32_t formato;void **hw;uint8_t desconhecido_10[0x28];
    void **animacoes;uvria_CXGSMatrix32 **matrizes;uint8_t desconhecido_40[0x1c];
    void *grupos,**aux60,**aux64;uint8_t desconhecido_68[4];
    void *pesos,**aux70,*blend;uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)];
    uint16_t total,desconhecido_82,total_aux,desconhecido_86;uvria_MalhaBin_2 **malhas;
} uvria_ModeloBin_2;
typedef struct { uint8_t desconhecido_00[0x11e];char nome[64];uint8_t desconhecido_15e[10]; } uvria_MaterialFonteBin_2;
typedef struct {
    char nome[64 + UVRIA_PONTEIROS(1)];uint32_t hash,tipo,tipos_texturas[4];char nomes_texturas[4][64];
    float brilho,cores[12];uint8_t desconhecido_18c[4];uint32_t formato;uint8_t desconhecido_194[4];void (*callback)(int,uint16_t);bool recursos;uint8_t desconhecido_19d;uint16_t texturas[4];uint8_t desconhecido_1a6[2];int shader_vertice,shader_pixel;uintptr_t estado,desconhecido_1b4;
} uvria_MaterialBin_2;
typedef struct { void *antes,*ctx_antes,*depois,*ctx_depois;uintptr_t desconhecido_10;void *material;uvria_OpcoesTextura opcoes; } uvria_PreparoBin_2;
UVRIA_LAYOUT32(uvria_ModeloBin_2,malhas,0x88);
UVRIA_LAYOUT32(uvria_MalhaBin_2,indices,0x24);
UVRIA_TAMANHO32(uvria_SubmalhaBin_2,12);
UVRIA_TAMANHO_FIXO(uvria_MaterialFonteBin_2,360);
UVRIA_TAMANHO32(uvria_MaterialBin_2,0x1b8);
UVRIA_LAYOUT32(uvria_MaterialBin_2,callback,0x198);
UVRIA_JOGO(_ZN13CXGSIndexList4LockEv) extern void uvria_CXGSIndexList_Lock(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZN13CXGSIndexList6UnlockEv) extern void uvria_CXGSIndexList_Unlock(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZN13CXGSIndexList13GetIndicesRefEv) extern uint16_t *uvria_CXGSIndexList_GetIndicesRef(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZN13CXGSIndexListC1EiPv29EXGSVertexList_DataVolatility) extern uvria_CXGSIndexList *uvria_CXGSIndexList_cria(uvria_CXGSIndexList *,unsigned,void *,int);
UVRIA_JOGO(_ZN13CXGSIndexList14ReserveIndicesEi) extern void *uvria_CXGSIndexList_ReserveIndices(uvria_CXGSIndexList *,unsigned);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern uvria_MaterialBin_2 *uvria_CXGSMaterial_cria_de(uvria_MaterialBin_2 *,const uvria_MaterialFonteBin_2 *);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_MaterialBin_2 *uvria_CXGSMaterial_destroi(uvria_MaterialBin_2 *);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(void *,const uvria_MaterialBin_2 *,bool,const uvria_PreparoBin_2 *);
/* _ZN17CXGSBatchModelBin8AddModelEP9CXGSModeliiP12CXGSMatrix32P3TUVi @0037c43c
*/
bool uvria_CXGSBatchModelBin_AddModel(uvria_LoteModelo *este,uvria_ModeloBin_2 *modelo,int malha,int submalha,uvria_CXGSMatrix32 *matriz,uvria_CXGSVector32x2 *uv,int base){
    (void)matriz;(void)uv;
    uvria_MalhaBin_2 *m=modelo->malhas[malha];
    unsigned total=(unsigned)m->sub[submalha].faces*3;
    if(este->capacidade-este->usados<(int)total)return false;
    const uint16_t *src=m->indices;
    for(int i=0;i<submalha;i++)src+=(unsigned)m->sub[i].faces*3;
    uvria_CXGSIndexList_Lock(este->listas[este->atual]);
    este->destinos[este->atual]=uvria_CXGSIndexList_GetIndicesRef(este->listas[este->atual]);
    uint16_t *dst=este->destinos[este->atual]+este->usados;
    for(unsigned i=0;i<total;i++)dst[i]=(uint16_t)(src[i]+(uint16_t)base);
    este->usados+=(int)total;
    este->pendentes=(int)((uint32_t)este->pendentes+total);
    uvria_CXGSIndexList_Unlock(este->listas[este->atual]);
    return true;
}
/* _ZN17CXGSBatchModelBinC1EP21CXGSBatchModelManagerPS_iPKcS4_b @0037cad0
 * Prova Clang com array-bounds trap rejeita o mutante que escreve
 * cinco componentes no vetor UV de quatro (base=0, mutante=132).
*/
uvria_LoteModelo *uvria_CXGSBatchModelBin_cria(uvria_LoteModelo *este,uvria_GestorLotesModelo *gestor,uvria_LoteModelo *origem,int capacidade,const char *nome,const char *textura,bool opcao){
    este->gestor=gestor;este->origem=origem;este->opcao=opcao;
    strcpy(este->nome,nome);
    este->id=uvria_XGSHash(este->nome);
    uvria_MaterialFonteBin_2 fonte={0};
    strcpy(fonte.nome,textura&&*textura?textura:nome);
    uvria_MaterialBin_2 m;
    uvria_CXGSMaterial_cria_de(&m,&fonte);
    uvria_PreparoBin_2 p={0};
    uvria_CXGSTexLoadOptions_cria(&p.opcoes);
    m.formato|=0x1101101u;
    este->materiais[0]=(int)uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL,&m,true,&p);
    este->capacidade=capacidade;
    for(int i=0;i<3;i++){
        uvria_CXGSIndexList *l=uvria_novo(sizeof(*l),0,0);
        este->listas[i]=uvria_CXGSIndexList_cria(l,capacidade,NULL,1);
        uvria_CXGSIndexList_Lock(este->listas[i]);
        este->destinos[i]=uvria_CXGSIndexList_ReserveIndices(este->listas[i],capacidade);
        uvria_CXGSIndexList_Unlock(este->listas[i]);
    }
    este->pendentes=0;
    este->flags_uv=0;
    for(int i=0;i<5;i++)este->texturas[i]=NULL;
    for(int i=0;i<4;i++)este->uv[i]=0.0f;
    este->atual=este->inicio=este->usados=este->desconhecido_98=0;
    este->etapas=1;este->total_comandos=0;este->modos_profundidade[0]=8;este->gravar_profundidade[0]=true;
    este->total_constantes=0;
    for(int i=0;i<3;i++){
        este->ids[i]=0;
        for(int j=0;j<4;j++)este->constantes[i][j]=0.0f;
    }
    uvria_CXGSMaterial_destroi(&m);
    return este;
}
