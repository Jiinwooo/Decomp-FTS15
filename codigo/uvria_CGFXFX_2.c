/* Efeitos de partículas, barras cinematográficas e vetores da câmera. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
typedef struct {
    int tipo;uvria_CXGSVector32 posicao,velocidade,normal,eixo;float angulo;
    float tamanho_inicial,tamanho_final;uint32_t cor_inicial,cor_final;
    uint32_t desconhecido_48,desconhecido_4c;int vida,total_vida;
} uvria_ParticulaFX_2;
UVRIA_TAMANHO_FIXO(uvria_ParticulaFX_2,0x58);
UVRIA_LAYOUT_FIXO(uvria_ParticulaFX_2,vida,0x50);
typedef struct {
    void *ato;int total_sequencias;int16_t inicio,duracao;uint8_t desconhecido_c[4];
    void *sequencias,*objetos[33],*atores;
    uint8_t desconhecido_9c[0x20 + UVRIA_PONTEIROS(2)];uint8_t flags;
} uvria_SceneFX_2;
UVRIA_LAYOUT32(uvria_SceneFX_2,flags,0xbc);
typedef struct { int inicio; } uvria_FonteFX_2;
typedef struct {
    uint8_t desconhecido_00[0x11e];char nome[64];uint8_t desconhecido_15e[10];
} uvria_MaterialFonteFX_2;
UVRIA_TAMANHO_FIXO(uvria_MaterialFonteFX_2,0x168);
typedef struct {
    void *antes,*ctx_antes,*depois,*ctx_depois;
    uintptr_t desconhecido_10;void *material;uvria_OpcoesTextura opcoes;
} uvria_PreparoFX_2;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialFX_2;
typedef struct {
    const void *const *vt;
    int shader_vertice,shader_pixel,primitiva;
    uint32_t formato;
    uvria_CXGSTexture *textura;
    int mistura,opcao;
    uint8_t ativo,desconhecido_21[3];
    int modo_buffer;
    bool dono_dados,dono_material;
    uint8_t desconhecido_2a[2];
    int material,total_trocas;
    uvria_TrocaMaterialFX_2 *auxiliar;
    int trocas;
    uint32_t buffer;
    bool travado;
    uint8_t desconhecido_41[3];
    int bytes_usados;
    uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo;
    uint8_t *dados,*cursor;
} uvria_VertexListFX_2;
UVRIA_TAMANHO32(uvria_VertexListFX_2,0x64);
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura;int opcao,capacidade;
    uint8_t *dados;const uvria_MaterialFonteFX_2 *material_fonte;
    uvria_PreparoFX_2 preparo;int material,total_trocas;
} uvria_VertexInitFX_2;
UVRIA_TAMANHO32(uvria_VertexInitFX_2,0x70);
UVRIA_LAYOUT32(uvria_VertexInitFX_2,material,0x68);
UVRIA_JOGO(_ZN6CGFXFX12ms_tParticleE) extern uvria_ParticulaFX_2 uvria_CGFXFX_ms_tParticle[3072];
UVRIA_JOGO(_ZN6CGFXFX22ms_iNumActiveParticlesE) extern int uvria_CGFXFX_ms_iNumActiveParticles;
UVRIA_JOGO(_ZN6CGFXFX8ms_iTickE) extern uint32_t uvria_CGFXFX_ms_iTick;
UVRIA_JOGO(dado_008364ec) extern int32_t uvria_FX_aleatorio[1024];
UVRIA_JOGO(dado_008374ec) extern uint32_t uvria_FX_indice_aleatorio;
UVRIA_JOGO(_ZN6CGFXFX18ms_iCineBorderSizeE) extern int32_t uvria_CGFXFX_ms_iCineBorderSize;
UVRIA_JOGO(_ZN6CGFXFX17ms_tFountainsInfoE) extern uvria_FonteFX_2 uvria_CGFXFX_ms_tFountainsInfo[2];
UVRIA_JOGO(_ZN6CGFXFX18ms_vBillboardVertsE) extern uvria_CXGSVector32 uvria_CGFXFX_ms_vBillboardVerts[4];
UVRIA_JOGO(_ZN6CGFXFX14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexList;
UVRIA_JOGO(_ZN6CGFXFX22ms_pVertexListAdditiveE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexListAdditive;
UVRIA_JOGO(_ZN6CGFXFX10ms_vCamDirE) extern uvria_CXGSVector32 uvria_CGFXFX_ms_vCamDir;
UVRIA_JOGO(_ZN6CGFXFX9ms_vCamUpE) extern uvria_CXGSVector32 uvria_CGFXFX_ms_vCamUp;
UVRIA_JOGO(_ZN6CGFXFX12ms_vCamRightE) extern uvria_CXGSVector32 uvria_CGFXFX_ms_vCamRight;
UVRIA_JOGO(GFXCAMERA_vPos) extern uvria_CXGSVector32 uvria_GFXCAMERA_vPos;
UVRIA_JOGO(GFXCAMERA_vTarget) extern uvria_CXGSVector32 uvria_GFXCAMERA_vTarget;
UVRIA_JOGO(GFXCAMERA_vUp) extern uvria_CXGSVector32 uvria_GFXCAMERA_vUp;
UVRIA_JOGO(tGame) extern uint32_t uvria_tGame;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN7CReplay12IsAutoReplayEv) extern bool uvria_CReplay_IsAutoReplay(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool);
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_SceneFX_2 *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZN9CNISScene15GetFireworksPosEv) extern uvria_TPoint3D uvria_CNISScene_GetFireworksPos(uvria_SceneFX_2 *);
UVRIA_JOGO(_ZN9CNISScene14GetFountainPosEi) extern uvria_TPoint3D uvria_CNISScene_GetFountainPos(uvria_SceneFX_2 *,int);
UVRIA_JOGO(_ZN9CNISScene14GetConfettiPosEv) extern uvria_TPoint3D uvria_CNISScene_GetConfettiPos(uvria_SceneFX_2 *);
UVRIA_JOGO(_ZN6CGFXFX15FountainsUpdateEP14TFountainsInfo8TPoint3DS2_i) extern void uvria_CGFXFX_FountainsUpdate(uvria_FonteFX_2 *,uvria_TPoint3D,uvria_TPoint3D,int);
UVRIA_JOGO(_ZN6CGFXFX14ConfettiUpdateE8TPoint3Df) extern void uvria_CGFXFX_ConfettiUpdate(uvria_TPoint3D,float);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int);
UVRIA_JOGO(_Z23GFXRENDER_EnableScissorbiiii) extern void uvria_GFXRENDER_EnableScissor(bool,int,int,int,int);
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float,float);
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN6CGFXFX17ParticleRenderGenEP11TFXParticle) extern void uvria_CGFXFX_ParticleRenderGen(uvria_ParticulaFX_2 *);
UVRIA_JOGO(_Z18ParticleMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_ParticleMaterialCB(const void *,int,uvria_CXGSTexture **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,uvria_CXGSTexture **,void *),void *,void *,void *);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_VertexListFX_2 *uvria_CXGSVertexList_cria(uvria_VertexListFX_2 *,uvria_VertexInitFX_2 *);

/* _ZN6CGFXFX15ParticleProcessEv @0036969c
*/
void uvria_CGFXFX_ParticleProcess(void)
{
    int i=0;
    while(i<uvria_CGFXFX_ms_iNumActiveParticles){
        uvria_ParticulaFX_2 *p=&uvria_CGFXFX_ms_tParticle[i];
        int vida=p->vida;
        p->vida=(int32_t)((uint32_t)vida-1u);
        if(vida>1){
            p->posicao.x+=p->velocidade.x;p->posicao.y+=p->velocidade.y;p->posicao.z+=p->velocidade.z;
            if(p->tipo==1||p->tipo==2)p->velocidade.y-=0.00299072265625f;
            if(p->posicao.y<0)p->vida=0;
            if(p->tipo==4&&(uvria_CGFXFX_ms_iTick&3)==0){
                int32_t n=(int32_t)((uint32_t)uvria_FX_aleatorio[uvria_FX_indice_aleatorio&1023]*5u);
                float v=(float)n*0x1p-15f;
                p->velocidade.x+=v;p->velocidade.z+=v;
            }
        }
        if(p->vida>0)++i;
        else *p=uvria_CGFXFX_ms_tParticle[--uvria_CGFXFX_ms_iNumActiveParticles];
    }
    if((uvria_CGFXFX_ms_iTick&3)==0)uvria_FX_indice_aleatorio=(uvria_FX_indice_aleatorio+1)&1023;
    ++uvria_CGFXFX_ms_iTick;
}
/* _ZN6CGFXFX17CineBorderProcessEv @00369914
*/
void uvria_CGFXFX_CineBorderProcess(void)
{
    if(uvria_CGameLoop_IsPaused()){uvria_CGFXFX_ms_iCineBorderSize=0;return;}
    if(uvria_NIS_Active(false)||(uvria_CReplay_Playing()&&uvria_CReplay_IsAutoReplay()))
        uvria_CGFXFX_ms_iCineBorderSize=(int32_t)((uint32_t)uvria_CGFXFX_ms_iCineBorderSize+1u);
    else uvria_CGFXFX_ms_iCineBorderSize=(int32_t)((uint32_t)uvria_CGFXFX_ms_iCineBorderSize-1u);
    if(uvria_CGFXFX_ms_iCineBorderSize<0){uvria_CGFXFX_ms_iCineBorderSize=0;return;}
    if(uvria_CGFXFX_ms_iCineBorderSize==0)return;
    if(uvria_CGFXFX_ms_iCineBorderSize>20)uvria_CGFXFX_ms_iCineBorderSize=20;
    uvria_GFXRENDER_EnableScissor(true,0,uvria_CGFXFX_ms_iCineBorderSize,(int)uvria_CContext_s_fViewportWidth,(int)(uvria_CContext_s_fViewportHeight-(float)uvria_CGFXFX_ms_iCineBorderSize));
}
/* _ZN6CGFXFX11LogicUpdateEv @003694b0
*/
void uvria_CGFXFX_LogicUpdate(void)
{
    for(int f=0;f<3;f++){
        bool ativo=uvria_NIS_Active(false);
        uvria_SceneFX_2 *s=uvria_NIS_GetCurrentScene();
        if(f==0){
            if(s&&ativo&&(s->flags&1)){
                s=uvria_NIS_GetCurrentScene();
                uvria_TPoint3D a=uvria_CNISScene_GetFountainPos(s,0);
                uvria_TPoint3D b=uvria_CNISScene_GetFountainPos(s,1);
                uvria_TPoint3D v={0,0,5000};
                uvria_CGFXFX_FountainsUpdate(&uvria_CGFXFX_ms_tFountainsInfo[0],a,v,512);
                uvria_CGFXFX_FountainsUpdate(&uvria_CGFXFX_ms_tFountainsInfo[1],b,v,512);
            }else uvria_CGFXFX_ms_tFountainsInfo[0].inicio=uvria_CGFXFX_ms_tFountainsInfo[1].inicio=0;
        }else if(f==1){
            if(s&&ativo&&(s->flags&2)&&(uvria_tGame&31)==0){
                (void)uvria_CNISScene_GetFireworksPos(uvria_NIS_GetCurrentScene());
                (void)uvria_XSYS_RandomNoSync(7);(void)uvria_XSYS_RandomNoSync(7);(void)uvria_XSYS_RandomNoSync(5);
            }
        }else if(s&&ativo&&(s->flags&16))uvria_CGFXFX_ConfettiUpdate(uvria_CNISScene_GetConfettiPos(uvria_NIS_GetCurrentScene()),262144.0f);
    }
}
/* _ZN6CGFXFX6UpdateEf @003691fc */
void uvria_CGFXFX_Update(float dt)
{
    (void)dt;
    uvria_GFXCAMERA_ApplyIngameSettings(-1,-1);
    uvria_CXGSMatrix32 m=uvria_CXGSCamera_s_tViewMatrix;
    m.m[3][0]=m.m[3][1]=m.m[3][2]=0;
    m=uvria_MakeMatrix32Inverse(&m);
    const float c=0.7071067690849304f;
    uvria_CXGSVector32 v[4]={{-c,-c,0},{c,-c,0},{c,c,0},{-c,c,0}};
    for(int i=0;i<4;i++)uvria_VectorMatrixMultiply_4x3(&uvria_CGFXFX_ms_vBillboardVerts[i],&v[i],&m);
    uvria_CGFXFX_LogicUpdate();uvria_CGFXFX_ParticleProcess();uvria_CGFXFX_CineBorderProcess();
}
static void desenha_fx(uvria_CXGSVertexList *v,const char *tipo)
{
    uvria_CXGSMatLib_SetCallbacks(uvria_ParticleMaterialCB,NULL,NULL,(void *)tipo);
    v->vt->InsertIntoDisplayList(v,NULL,0,NULL);
    v->vt->Empty(v);
}
/* _ZN6CGFXFX14ParticleRenderEv @00369e6c
*/
void uvria_CGFXFX_ParticleRender(void)
{
    static const char *const nomes[]={"data/fx/dot1.png","data/fx/star1.png","Data/models/SpecialFX/glare.bmp","data/fx/star1.png","Data/fx/confetti.png"};
    for(int tipo=0;tipo<5;tipo++){
        unsigned normais=0,aditivas=0;
        for(int i=0;i<uvria_CGFXFX_ms_iNumActiveParticles;i++){
            uvria_ParticulaFX_2 *p=&uvria_CGFXFX_ms_tParticle[i];
            if(p->tipo==tipo){
                uvria_CGFXFX_ParticleRenderGen(p);
                if(p->tipo==4)++normais;else ++aditivas;
            }
        }
        if(normais)desenha_fx(uvria_CGFXFX_ms_pVertexList,nomes[tipo]);
        if(aditivas)desenha_fx(uvria_CGFXFX_ms_pVertexListAdditive,nomes[tipo]);
    }
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}
static uvria_CXGSVector32 cruza_fx(uvria_CXGSVector32 a,uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
static uvria_CXGSVector32 norma_fx(uvria_CXGSVector32 p,bool z_primeiro)
{
    float x=p.x*p.x,y=p.y*p.y,z=p.z*p.z;
    float f=1.0f/sqrtf(z_primeiro?z+(x+y):(x+y)+z);
    return (uvria_CXGSVector32){p.x*f,p.y*f,p.z*f};
}
/* _ZN6CGFXFX6RenderEv @00369bdc : complemento com câmera de comprimento zero cobre normalização degenerada; os seis endereços restantes (0x369c5c..64, 0x369cd0..d8) são fallback sqrtf dos dois primeiros quadrados, cuja soma só pode produzir entrada não ordenada ou negativa fora das coordenadas finitas válidas da câmera. */
void uvria_CGFXFX_Render(void)
{
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(0);
    uvria_CXGSVector32 d={uvria_GFXCAMERA_vPos.x-uvria_GFXCAMERA_vTarget.x,uvria_GFXCAMERA_vPos.y-uvria_GFXCAMERA_vTarget.y,uvria_GFXCAMERA_vPos.z-uvria_GFXCAMERA_vTarget.z};
    uvria_CGFXFX_ms_vCamDir=norma_fx(d,false);
    uvria_CGFXFX_ms_vCamUp=norma_fx(uvria_GFXCAMERA_vUp,false);
    uvria_CGFXFX_ms_vCamRight=norma_fx(cruza_fx(uvria_CGFXFX_ms_vCamUp,uvria_CGFXFX_ms_vCamDir),true);
    uvria_CGFXFX_ms_vCamUp=norma_fx(cruza_fx(uvria_CGFXFX_ms_vCamDir,uvria_CGFXFX_ms_vCamRight),true);
    uvria_CGFXFX_ParticleRender();
}


void uvria_CGFXFX_Init(void)
{
    uvria_VertexInitFX_2 a={0},b={0};
    a.primitiva=5;a.tipo_uv=3;a.tipo_cor=4;a.tipo_normal=0;a.tipo_posicao=2;a.modo_buffer=3;a.opcao=0x3f800000;a.capacidade=0x4800;
    uvria_CXGSTexLoadOptions_cria(&a.preparo.opcoes);a.material=-1;
    b.primitiva=5;b.tipo_uv=3;b.tipo_cor=4;b.tipo_normal=3;b.tipo_posicao=2;b.modo_buffer=3;b.opcao=0x3f800000;b.capacidade=0x4800;
    uvria_CXGSTexLoadOptions_cria(&b.preparo.opcoes);b.material=-1;
    uvria_MaterialFonteFX_2 material={0};
    memcpy(material.nome,"basic_additive_col_cb",22);
    a.material_fonte=&material;
    uvria_CGFXFX_ms_pVertexListAdditive=(uvria_CXGSVertexList *)uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_VertexListFX_2),0,0),&a);
    memcpy(material.nome,"gen_vertexlight_vertexcol_cb",29);
    b.material_fonte=&material;
    uvria_CGFXFX_ms_pVertexList=(uvria_CXGSVertexList *)uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_VertexListFX_2),0,0),&b);
    memset(uvria_CGFXFX_ms_tParticle,0,sizeof uvria_CGFXFX_ms_tParticle);
    uvria_CGFXFX_ms_iNumActiveParticles=0;
    for(int i=0;i<1023;i++)uvria_FX_aleatorio[i]=uvria_XSYS_RandomNoSync(16)-7;
}
