/* Contagem, ciclo e animação das arquibancadas. */
#include "uvria_pontos.h"
#include "uvria_CXGSIndexList.h"
#include "uvria_CXGSTextureManager.h"
typedef struct {
    uint8_t desconhecido_00[0x3c];void *assentos;
    int32_t secoes;void *dados;int32_t capacidade;
    void *malhaA,*malhaB;uint8_t desconhecido_54[8];void *malhaC;
    uint8_t desconhecido_60[16];
} uvria_CrowdStand_2;
UVRIA_TAMANHO32(uvria_CrowdStand_2,0x70);
UVRIA_LAYOUT32(uvria_CrowdStand_2,secoes,0x40);
UVRIA_LAYOUT32(uvria_CrowdStand_2,capacidade,0x48);
typedef struct { int32_t estado;float fase;uint8_t quadro,desconhecido_09[3]; } uvria_CrowdLado_2;
typedef struct { uvria_CrowdLado_2 lado[2]; } uvria_CrowdAnim_2;
UVRIA_TAMANHO_FIXO(uvria_CrowdAnim_2,0x18);
typedef struct {
    uint8_t desconhecido_00[0x8a00 + UVRIA_PONTEIROS(93)];int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x38];int32_t time_reinicio;
    uint8_t desconhecido_8a44[0x49];bool lado_registro;
    uint8_t desconhecido_8a8e[0x1d];bool lados_invertidos;
    uint8_t desconhecido_8aac[0x12];bool narracao;
    uint8_t desconhecido_8abf[0x1a9 + UVRIA_PONTEIROS(8)];int32_t distancia_gol[2];
} uvria_GameCrowd_2;
UVRIA_LAYOUT32(uvria_GameCrowd_2,distancia_gol,0x8c68);
UVRIA_LAYOUT32(uvria_GameCrowd_2,lados_invertidos,0x8aab);
UVRIA_LAYOUT32(uvria_GameCrowd_2,narracao,0x8abe);
typedef struct { uint8_t desconhecido_00[0x23];bool torcida; } uvria_EspecCrowd_2;
typedef struct { float densidade;uint32_t variacao; } uvria_DistribuicaoCrowd_2;
typedef struct { uint32_t tipo;char nome[32];uint8_t restante[48]; } uvria_DescCrowd_2;
UVRIA_TAMANHO_FIXO(uvria_DescCrowd_2,84);
UVRIA_JOGO(_ZN9CGfxCrowd8m_pStandE) extern uvria_CrowdStand_2 *uvria_CGfxCrowd_m_pStand[8];
UVRIA_JOGO(_ZN9CGfxCrowd12ms_tAnimInfoE) extern uvria_CrowdAnim_2 uvria_CGfxCrowd_ms_tAnimInfo;
UVRIA_JOGO(_ZN9CGfxCrowd15ms_bInitialisedE) extern bool uvria_CGfxCrowd_ms_bInitialised;
UVRIA_JOGO(_ZN9CGfxCrowd14ms_iStandCountE) extern int uvria_CGfxCrowd_ms_iStandCount;
UVRIA_JOGO(_ZN9CGfxCrowd18ms_iCrowdTextureIDE) extern int uvria_CGfxCrowd_ms_iCrowdTextureID;
UVRIA_JOGO(_ZN9CGfxCrowd23ms_pSharedQuadIndexListE) extern uvria_CXGSIndexList *uvria_CGfxCrowd_ms_pSharedQuadIndexList;
UVRIA_JOGO(_ZN9CGfxCrowd12ms_iCapacityE) extern int32_t uvria_CGfxCrowd_ms_iCapacity;
UVRIA_JOGO(tGame) extern uvria_GameCrowd_2 uvria_tGame;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecCrowd_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_Z15XMATH_WrapFloatfff) extern float uvria_XMATH_WrapFloat(float,float,float);
UVRIA_JOGO(_ZN14CGfxCrowdStand8ShutdownEv) extern void uvria_CGfxCrowdStand_Shutdown(uvria_CrowdStand_2 *);
UVRIA_JOGO(_ZN14CGfxCrowdStand5SetupEP9CXGSModel12CXGSMatrix32RK27TCrowdStandDistributionDescPK20TEnvModelDescription) extern void uvria_CGfxCrowdStand_Setup(uvria_CrowdStand_2 *,void *,uvria_CXGSMatrix32,const uvria_DistribuicaoCrowd_2 *,const uvria_DescCrowd_2 *);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_ZN13CXGSIndexListD1Ev) extern uvria_CXGSIndexList *uvria_CXGSIndexList_destroi(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);

/* _ZN9CGfxCrowd24GetNumTotalCrowdSectionsEv @0015f910 : Clang/ASan rejeita a leitura mutante além do vetor nativo de oito arquibancadas. */
int uvria_CGfxCrowd_GetNumTotalCrowdSections(void)
{
    uint32_t total=0;
    for(int i=0;i<8;i++)if(uvria_CGfxCrowd_m_pStand[i])total+=(uint32_t)uvria_CGfxCrowd_m_pStand[i]->secoes;
    return (int32_t)total;
}
/* _ZN9CGfxCrowd17ProcessCrowdStateEv @0015f18c : mutante que aumenta apenas o vetor local velhos para três elementos é equivalente, o terceiro nunca é usado.
*/
void uvria_CGfxCrowd_ProcessCrowdState(void)
{
    uvria_CrowdLado_2 *l=uvria_CGfxCrowd_ms_tAnimInfo.lado;
    int velhos[2]={l[0].estado,l[1].estado};
    l[0].estado=l[1].estado=0;
    int fase=uvria_tGame.fase;
    if(fase==6)l[0].estado=l[1].estado=2;
    else if(fase==1&&uvria_tGame.subfase==2)l[uvria_tGame.lados_invertidos^uvria_tGame.lado_registro].estado=2;
    else{
        int time=uvria_tGame.time_reinicio;
        if((fase==1&&uvria_tGame.distancia_gol[1-time]<0xa0000)||
           (fase==4&&uvria_tGame.distancia_gol[1-time]<0x140000)||fase==5||fase==7)
            l[uvria_tGame.lados_invertidos^time].estado=1;
    }
    for(int i=0;i<2;i++)if(l[i].estado!=velhos[i]){
        if(l[i].estado==2)l[i].fase=0.1875f;
        else if(l[i].estado==1)l[i].fase=0.125f;
        else if(l[i].estado==0)l[i].fase=0;
    }
}
/* _ZN9CGfxCrowd7ProcessEP14TCrowdAnimInfo @0015ef88
*/
void uvria_CGfxCrowd_Process(const uvria_CrowdAnim_2 *info)
{
    if(!uvria_CGfxCrowd_ms_bInitialised||!uvria_GFXSPEC_pSpecification->torcida||!uvria_tGame.narracao)return;
    if(info){uvria_CGfxCrowd_ms_tAnimInfo=*info;return;}
    uvria_CGfxCrowd_ProcessCrowdState();
    for(int i=0;i<2;i++){
        uvria_CrowdLado_2 *l=&uvria_CGfxCrowd_ms_tAnimInfo.lado[i];
        float minimo=0,maximo=0.125f;
        if(l->estado==2){minimo=0.1875f;maximo=0.46875f;}
        else if(l->estado==1){minimo=0.125f;maximo=0.1875f;}
        if(l->quadro>=8){l->fase=uvria_XMATH_WrapFloat(l->fase+0.03125f,minimo,maximo);l->quadro=0;}
        ++l->quadro;
    }
}
/* _ZN9CGfxCrowd8ShutdownEv @0015ee44 : defeito da original: não limpa o ponteiro compartilhado dos índices após destruir.
*/
void uvria_CGfxCrowd_Shutdown(void)
{
    if(!uvria_CGfxCrowd_ms_bInitialised)return;
    for(int i=0;i<uvria_CGfxCrowd_ms_iStandCount;i++){
        uvria_CrowdStand_2 *stand=uvria_CGfxCrowd_m_pStand[i];
        if(stand){uvria_CGfxCrowdStand_Shutdown(stand);uvria_apaga(stand);uvria_CGfxCrowd_m_pStand[i]=NULL;}
    }
    if(uvria_CGfxCrowd_ms_iCrowdTextureID!=-1){
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CGfxCrowd_ms_iCrowdTextureID,false);
        uvria_CGfxCrowd_ms_iCrowdTextureID=-1;
    }
    uvria_CGfxCrowd_ms_bInitialised=false;
    if(uvria_CGfxCrowd_ms_pSharedQuadIndexList)
        uvria_apaga(uvria_CXGSIndexList_destroi(uvria_CGfxCrowd_ms_pSharedQuadIndexList));
}
/* _ZN9CGfxCrowd8AddStandEP9CXGSModel12CXGSMatrix32RK27TCrowdStandDistributionDescPK20TEnvModelDescription15EStadiumSection @0015fa48 : prova nativa complementar com Setup que grava capacidade 13 verifica acumulação não nula tanto em novo índice quanto substituição.
*/
void uvria_CGfxCrowd_AddStand(void *modelo,uvria_CXGSMatrix32 matriz,const uvria_DistribuicaoCrowd_2 *dist,const uvria_DescCrowd_2 *desc,int secao)
{
    int i=secao;
    if(secao==-1){
        i=uvria_CGfxCrowd_ms_iStandCount;
        if(i>7)return;
    }else if(uvria_CGfxCrowd_m_pStand[i]){
        uvria_CrowdStand_2 *anterior=uvria_CGfxCrowd_m_pStand[i];
        uvria_CGfxCrowdStand_Shutdown(anterior);uvria_apaga(anterior);uvria_CGfxCrowd_m_pStand[i]=NULL;
    }
    uvria_CrowdStand_2 *s=uvria_novo(sizeof *s,0,0);
    memset(s,0,sizeof *s);uvria_CGfxCrowd_m_pStand[i]=s;
    uvria_CGfxCrowdStand_Setup(s,modelo,matriz,dist,desc);
    uvria_CGfxCrowd_ms_iCapacity=(int32_t)((uint32_t)uvria_CGfxCrowd_ms_iCapacity+(uint32_t)uvria_CGfxCrowd_m_pStand[i]->capacidade);
    if(secao==-1)++uvria_CGfxCrowd_ms_iStandCount;
}

typedef struct { int32_t minimo_a,minimo_b; uintptr_t desconhecido_08; uint32_t detalhe; uint8_t opcoes[8]; int32_t minimo,maximo; } uvria_OpcoesCrowd_2;
typedef struct { uint32_t desconhecido_00; uvria_OpcoesCrowd_2 opcoes; } uvria_OpcoesGlobaisCrowd_2;
UVRIA_TAMANHO32(uvria_OpcoesCrowd_2,32);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisCrowd_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas *,const char *,const uvria_OpcoesCrowd_2 *);
UVRIA_JOGO(_ZN9CGfxCrowd11EditTextureEP11CXGSTexture) extern void uvria_CGfxCrowd_EditTexture(uvria_CXGSTexture *);
UVRIA_JOGO(_ZN13CXGSIndexListC1EiPv29EXGSVertexList_DataVolatility) extern uvria_CXGSIndexList *uvria_CXGSIndexList_cria(uvria_CXGSIndexList *,int,void *,int);
UVRIA_JOGO(_ZN13CXGSIndexList4LockEv) extern void uvria_CXGSIndexList_Lock(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZN13CXGSIndexList14ReserveIndicesEi) extern uint16_t *uvria_CXGSIndexList_ReserveIndices(uvria_CXGSIndexList *,int);
UVRIA_JOGO(_ZN13CXGSIndexList6UnlockEv) extern void uvria_CXGSIndexList_Unlock(uvria_CXGSIndexList *);
enum { UVRIA_LUGARES_CROWD=16383 };      /* o máximo de quadrados que índices de 16 bits alcançam */

/* _ZN9CGfxCrowd4InitEv @0015ce5c : guarda: a original segue com a textura nula e cai
*/
void uvria_CGfxCrowd_Init(void)
{
    static const uint16_t cantos[6]={0,1,2,2,1,3};
    if(uvria_CGfxCrowd_ms_bInitialised)return;
    uvria_OpcoesCrowd_2 op=uvria_g_tGlobalTexLoadOptions.opcoes;
    op.minimo_a=op.minimo_b=2;op.opcoes[0]=0;op.opcoes[2]=1;
    uvria_GestorTexturas *gestor=uvria_XGS_pTex;
    int id=uvria_CXGSTextureManager_LoadTexture(gestor,"PKG:/Data/models/SpecialFX/crowd.png",&op);
    uvria_CGfxCrowd_ms_iCrowdTextureID=id;
    gestor=uvria_XGS_pTex;
    uvria_CXGSTexture *textura=id>=0&&id<gestor->capacidade?gestor->entradas[id].textura:NULL;
    if(textura){
        if(textura->niveis>1)textura->niveis=1;
        uvria_CGfxCrowd_EditTexture(textura);
    }
    uvria_CGfxCrowd_ms_iStandCount=0;uvria_CGfxCrowd_ms_bInitialised=true;uvria_CGfxCrowd_ms_iCapacity=0;
    int total=UVRIA_LUGARES_CROWD*6;
    uvria_CGfxCrowd_ms_pSharedQuadIndexList=uvria_CXGSIndexList_cria(uvria_novo(sizeof(uvria_CXGSIndexList),0,0),total,NULL,0);
    uvria_CXGSIndexList_Lock(uvria_CGfxCrowd_ms_pSharedQuadIndexList);
    uint16_t *indices=uvria_CXGSIndexList_ReserveIndices(uvria_CGfxCrowd_ms_pSharedQuadIndexList,total);
    for(int i=0;i<total;i++)indices[i]=(uint16_t)(i/6*4+cantos[i%6]);
    uvria_CXGSIndexList_Unlock(uvria_CGfxCrowd_ms_pSharedQuadIndexList);
    for(int i=0;i<2;i++){
        uvria_CrowdLado_2 *lado=&uvria_CGfxCrowd_ms_tAnimInfo.lado[i];
        lado->estado=0;lado->fase=0;lado->quadro=0;
    }
}
