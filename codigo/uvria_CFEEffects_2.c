/* Segunda frente das partículas e animações da interface. */
#include "uvria_CFEEffects.h"
typedef struct {
    uint32_t tipo;
    uvria_CXGSVector32 posicao,velocidade,aceleracao;
    uvria_CXGSVector32 desvio_tipo8;
    uvria_CXGSVector32 rotacao;
    int32_t ativo,vida;
    float tamanho,tamanho_inicial,variacao,valor_54,valor_58,valor_5c,valor_60;
    uint32_t cor;
} uvria_ParticulaCompleta_2;
UVRIA_LAYOUT32(uvria_ParticulaCompleta_2,ativo,0x40);
UVRIA_LAYOUT32(uvria_ParticulaCompleta_2,cor,0x64);
UVRIA_TAMANHO32(uvria_ParticulaCompleta_2,0x68);

typedef struct {
    bool ativo;
    uint8_t desconhecido_1[3];
    float x,y;
    uvria_ParticulaCompleta_2 *particula;
    float largura,altura;
    int32_t tipo,minimo,maximo,quadro,intervalo;
} uvria_TStaticTwinkleAnim_2;
typedef struct {
    bool ativo;
    uint8_t desconhecido_1[3];
    float x,y;
    int32_t comprimento,velocidade,quadro,intervalo,minimo,maximo;
    uvria_ParticulaCompleta_2 *particula;
} uvria_THorizontalPulseAnim_2;
UVRIA_LAYOUT32(uvria_TStaticTwinkleAnim_2,particula,0xc);
UVRIA_TAMANHO32(uvria_TStaticTwinkleAnim_2,0x2c);
UVRIA_LAYOUT32(uvria_THorizontalPulseAnim_2,particula,0x24);
UVRIA_TAMANHO32(uvria_THorizontalPulseAnim_2,0x28);

UVRIA_JOGO(_ZN10CFEEffects22ms_tStaticTwinkleAnimsE) extern uvria_TStaticTwinkleAnim_2 uvria_CFEEffects_ms_tStaticTwinkleAnims[8];
UVRIA_JOGO(_ZN10CFEEffects24ms_tHorizontalPulseAnimsE) extern uvria_THorizontalPulseAnim_2 uvria_CFEEffects_ms_tHorizontalPulseAnims[8];
UVRIA_JOGO(_ZN10CFEEffects13ms_tParticlesE) extern uvria_ParticulaCompleta_2 uvria_CFEEffects_ms_tParticles[256];

/* _ZN10CFEEffects20StopTwinkleAnimationEP18TStaticTwinkleAnim @001c6018
*/
void uvria_CFEEffects_StopTwinkleAnimation(uvria_TStaticTwinkleAnim_2 *anim)
{
    for(int32_t i=0;i<8;++i) if(anim==&uvria_CFEEffects_ms_tStaticTwinkleAnims[i]) {
        if(anim->particula) {anim->particula->ativo=0;anim->particula=NULL;}
        anim->ativo=false;
        return;
    }
}

/* _ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim @001c6138
*/
void uvria_CFEEffects_StopHorizontalPulseAnimation(uvria_THorizontalPulseAnim_2 *anim)
{
    for(int32_t i=0;i<8;++i) if(anim==&uvria_CFEEffects_ms_tHorizontalPulseAnims[i]) {
        if(anim->particula) {anim->particula->ativo=0;anim->particula=NULL;}
        anim->ativo=false;
        return;
    }
}

uvria_ParticulaCompleta_2 *uvria_CFEEffects_ParticleAdd(uint32_t tipo,const uvria_CXGSVector32 *posicao,const uvria_CXGSVector32 *velocidade,const uvria_CXGSVector32 *aceleracao,int32_t vida,float tamanho,float variacao,uint32_t cor,float v60,float v58,float v54,const uvria_CXGSVector32 *rotacao,float v5c)
{
    for(int32_t i=0;i<256;++i) {
        uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
        if(p->ativo==0) {
            p->tipo=tipo;p->posicao=*posicao;p->velocidade=*velocidade;
            if(aceleracao) p->aceleracao=*aceleracao;
            p->rotacao=rotacao?*rotacao:(uvria_CXGSVector32){0,0,0};
            p->ativo=p->vida=vida;p->cor=cor;
            p->tamanho=p->tamanho_inicial=tamanho;p->variacao=variacao;
            p->valor_54=v54;p->valor_58=v58;p->valor_5c=v5c;p->valor_60=v60;
            return p;
        }
    }
    return NULL;
}

/* _ZN10CFEEffects29StopHorizontalPulseAnimationsEv @001c7df4 */
void uvria_CFEEffects_StopHorizontalPulseAnimations(void)
{
    for(int32_t i=0;i<8;++i) {
        uvria_THorizontalPulseAnim_2 *a=&uvria_CFEEffects_ms_tHorizontalPulseAnims[i];
        if(a->ativo) {
            a->ativo=false;
            if(a->particula) {a->particula->ativo=0;a->particula=NULL;}
        }
    }
}

UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int32_t uvria_XSYS_RandomNoSync(int32_t limite);
UVRIA_JOGO(_Z16SYS_RandomMinMaxii) extern int32_t uvria_SYS_RandomMinMax(int32_t minimo,int32_t maximo);
typedef struct {
    bool ativo,gerar;uint8_t desconhecido_2[2];
    uvria_TRect area;
    bool mover;uint8_t desconhecido_15[3];
    float passo;
    int32_t quadro,intervalo;
    float raio;
    uvria_ParticulaCompleta_2 *primeira,*segunda;
} uvria_TracadoCompleto_2;
UVRIA_LAYOUT32(uvria_TracadoCompleto_2,primeira,0x28);
UVRIA_TAMANHO32(uvria_TracadoCompleto_2,0x30);
UVRIA_JOGO(_ZN10CFEEffects18ms_tRectTraceAnimsE) extern uvria_TracadoCompleto_2 uvria_CFEEffects_ms_tRectTraceAnims[16];

/* _ZN10CFEEffects17InitStaticTwinkleEffffiii @001c7164
*/
uvria_TStaticTwinkleAnim_2 *uvria_CFEEffects_InitStaticTwinkle(float x,float y,float largura,float altura,int32_t tipo,int32_t minimo,int32_t maximo)
{
    int32_t i=0;
    while(i<7 && uvria_CFEEffects_ms_tStaticTwinkleAnims[i].ativo) ++i;
    uvria_TStaticTwinkleAnim_2 *a=&uvria_CFEEffects_ms_tStaticTwinkleAnims[i];
    a->x=x;a->y=y;a->largura=largura;a->altura=altura;
    a->tipo=tipo;a->minimo=minimo;a->maximo=maximo;a->quadro=0;
    a->intervalo=uvria_XSYS_RandomNoSync(maximo-minimo)+minimo;
    a->ativo=true;
    return a;
}

static void particula_waterfall(float x,float y,float altura)
{
    float dy=(float)uvria_XSYS_RandomNoSync((int32_t)altura);
    int32_t sorteio=uvria_SYS_RandomMinMax(0,255);
    uint32_t q=(uint32_t)(((uint64_t)((uint32_t)sorteio*255u)*0x80808081ull)>>32);
    uint32_t cor=((q&0x7fff80u)<<9)|(q<<1)|0xff0000ffu;
    for(int32_t i=0;i<256;++i) {
        uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
        if(!p->ativo) {
            p->tipo=0;
            p->posicao=(uvria_CXGSVector32){x,dy+y,0.0f};
            p->velocidade=(uvria_CXGSVector32){0,0,0};
            p->aceleracao=(uvria_CXGSVector32){0,0,1.0f};
            p->rotacao=(uvria_CXGSVector32){0,0,0};
            p->ativo=p->vida=256;
            p->cor=cor;p->tamanho=p->tamanho_inicial=p->variacao=1.0f;
            p->valor_54=0.05f;p->valor_58=0.4f;p->valor_5c=p->valor_60=0.0f;
            return;
        }
    }
}
/* _ZN10CFEEffects26ProcessVerticalXPWaterfallEfff @001c77d4 : 0x1c7884 e 0x1c797c são saídas de pool de 256 partículas ocupado, não alcançadas pela amostragem de até 250 campos; 99%.
*/
void uvria_CFEEffects_ProcessVerticalXPWaterfall(float x,float y,float altura)
{
    particula_waterfall(x,y,altura);
    particula_waterfall(x,y,altura);
}

/* _ZN10CFEEffects17StopAllAnimationsEv @001c7a58
*/
void uvria_CFEEffects_StopAllAnimations(void)
{
    for(int32_t i=0;i<256;++i) {
        uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
        if(p->tipo<6 && ((1u<<p->tipo)&0x29u)) p->ativo=0;
    }
    for(int32_t i=0;i<8;++i) {
        uvria_TStaticTwinkleAnim_2 *a=&uvria_CFEEffects_ms_tStaticTwinkleAnims[i];
        if(a->particula) {a->particula->ativo=0;a->particula=NULL;}
        a->ativo=false;
    }
    uvria_CFEEffects_StopHorizontalPulseAnimations();
    for(int32_t i=0;i<16;++i) {
        uvria_TracadoCompleto_2 *p=&uvria_CFEEffects_ms_tRectTraceAnims[i];
        if(p->ativo) {
            p->ativo=false;
            if(p->primeira) {p->primeira->ativo=0;p->primeira=NULL;}
            if(p->segunda) {p->segunda->ativo=0;p->segunda=NULL;}
        }
    }
}

UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(void *este,float minimo,float maximo);
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);
UVRIA_JOGO(cosf) extern float uvria_cosf(float x);
UVRIA_JOGO(sqrtf) extern float uvria_sqrtf(float x);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
typedef struct {
    uvria_ParticulaCompleta_2 *particula;
    uvria_CXGSVector32 posicao,velocidade;
} uvria_TicketEffects_2;
UVRIA_TAMANHO32(uvria_TicketEffects_2,0x1c);
UVRIA_JOGO(_ZN10CFEEffects14ms_tTicketAnimE) extern uvria_TicketEffects_2 uvria_CFEEffects_ms_tTicketAnim;

static uint32_t cor_particula_xp(int32_t sorteio)
{
    uint32_t q=(uint32_t)(((uint64_t)((uint32_t)sorteio*255u)*0x80808081ull)>>32);
    return ((q&0x7fff80u)<<9)|(q<<1)|0xff0000ffu;
}

/* _ZN10CFEEffects24ProcessLevelUpCircleAnimEfff @001c7230 : caminho sqrtf 0x1c72f0–0x1c72f8 exige NaN de coordenada inválida; 0x1c7374 pool cheio não coberto pela amostra. 97%.
*/
void uvria_CFEEffects_ProcessLevelUpCircleAnim(float x,float y,float raio)
{
    for(int n=0;n<8;++n) {
        float ang=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,0.0f,0x1.921fb6p+2f);
        float cs=uvria_cosf(ang),sn=uvria_sinf(ang);
        float px=cs*raio+x,py=sn*raio+y;
        float dx=px-x,dy=py-y;
        float soma=(dx*dx+dy*dy)+0.0f;
        float norma=__builtin_sqrtf(soma);
        if(norma!=norma) norma=uvria_sqrtf(soma);
        float inv=1.0f/norma;
        uint32_t cor=cor_particula_xp(uvria_SYS_RandomMinMax(0,255));
        for(int32_t i=0;i<256;++i) {
            uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
            if(!p->ativo) {
                p->tipo=0;p->posicao=(uvria_CXGSVector32){px,py,0.0f};
                p->velocidade=(uvria_CXGSVector32){inv*dx,inv*dy,inv*0.0f};
                p->aceleracao=(uvria_CXGSVector32){0,0,1.0f};p->rotacao=(uvria_CXGSVector32){0,0,0};
                p->ativo=p->vida=256;p->cor=cor;p->tamanho=p->tamanho_inicial=p->variacao=1.5f;
                p->valor_54=0.05f;p->valor_58=0.4f;p->valor_5c=p->valor_60=0.0f;
                break;
            }
        }
    }
}

/* _ZN10CFEEffects22ProcessTicketAnimationEv @001c5af0 : 0x1c5c2c pool de 256 ocupado não exercitado com o limite de amostragem; 99%.
*/
void uvria_CFEEffects_ProcessTicketAnimation(void)
{
    uvria_TicketEffects_2 *a=&uvria_CFEEffects_ms_tTicketAnim;
    if(!a->particula) return;
    if(!a->particula->ativo) {a->particula=NULL;return;}
    a->posicao.x+=a->velocidade.x;a->posicao.y+=a->velocidade.y;a->posicao.z+=a->velocidade.z;
    if(!(uvria_XSYS_RandomNoSync(64)&1)) return;
    float v58=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,-0.1f,0.1f);
    float v54=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,0.05f,0.1f);
    float tamanho=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,0.5f,3.5f);
    uvria_CXGSVector32 *acel=uvria_novo(sizeof *acel,0,0);
    *acel=(uvria_CXGSVector32){0,0,1.0f};
    for(int32_t i=0;i<256;++i) {
        uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
        if(!p->ativo) {
            p->tipo=1;p->posicao=a->posicao;
            p->velocidade=(uvria_CXGSVector32){0,0,0};
            if(acel) p->aceleracao=*acel;
            p->rotacao=(uvria_CXGSVector32){0,0,0};
            p->ativo=p->vida=100;p->tamanho=p->tamanho_inicial=p->variacao=tamanho;
            p->valor_60=0.0f;p->valor_58=v58;p->valor_5c=0.0f;p->cor=UINT32_MAX;p->valor_54=v54;
            break;
        }
    }
    if(acel) uvria_apaga(acel);
}


UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int32_t largura,int32_t altura,float proporcao);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffb) extern void uvria_CXGSCamera_SetOrthographic(float perto,float longe,bool virar);
UVRIA_JOGO(_ZN10CXGSCamera12SetDirectionERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_SetDirection(const uvria_CXGSVector32 *frente,const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t qual);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t funcao);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(bool ligada);
typedef struct uvria_CXGSVertexList_efeitos uvria_CXGSVertexList_efeitos;
typedef struct {
    void (*destroi)(uvria_CXGSVertexList_efeitos *);
    void (*destroi_e_apaga)(uvria_CXGSVertexList_efeitos *);
    void (*Empty)(uvria_CXGSVertexList_efeitos *);
    void (*InsertIntoDisplayList)(uvria_CXGSVertexList_efeitos *, uint16_t *, int32_t, const uvria_CXGSMatrix32 *);
    bool (*AtEnd)(const uvria_CXGSVertexList_efeitos *);
    void (*ReserveVertex)(uvria_CXGSVertexList_efeitos *, int32_t);
    void (*RemoveVertex)(uvria_CXGSVertexList_efeitos *, int32_t);
    void (*AddElementStart)(uvria_CXGSVertexList_efeitos *);
} uvria_CXGSVertexList_efeitos_vt;
struct uvria_CXGSVertexList_efeitos {
    const uvria_CXGSVertexList_efeitos_vt *vt;
};

UVRIA_JOGO(_ZN10CFEEffects14ms_pVertexListE) extern uvria_CXGSVertexList_efeitos *uvria_CFEEffects_ms_pVertexList;
void uvria_CFEEffects_ParticleRender(void);

/* _ZN10CFEEffects6RenderEv @001c4b08 */
void uvria_CFEEffects_Render(void)
{
    uvria_CXGSVector32 cima={0,1,0},frente={0,0,-1};
    uvria_CXGSCamera_SetViewport((int32_t)uvria_CContext_s_fViewportWidth,(int32_t)uvria_CContext_s_fViewportHeight,0.0f);
    uvria_CXGSCamera_SetOrthographic(-100.0f,5000.0f,true);
    uvria_CXGSCamera_SetDirection(&frente,&cima);
    uvria_CXGSCamera_ApplyCameraSettings();
    if(uvria_CFEEffects_ms_pVertexList) {
        uvria_glEnable(0xb71);
        uvria_glDepthFunc(0x203);
        uvria_glDepthMask(false);
        uvria_CFEEffects_ParticleRender();
    }
}

typedef struct {
    bool ativa,iniciando;
    uint8_t desconhecido_2[2];
    int32_t duracao,duracao_extra,quadro,intervalo,minimo,maximo;
} uvria_VIPEffects_2;
UVRIA_TAMANHO_FIXO(uvria_VIPEffects_2,0x1c);
UVRIA_JOGO(_ZN10CFEEffects19ms_tVIPPurchaseAnimE) extern uvria_VIPEffects_2 uvria_CFEEffects_ms_tVIPPurchaseAnim;
void uvria_CFEEffects_ProcessConfettiAnimation(void);
UVRIA_JOGO(_ZN10CFEEffects21InitFireworkAnimationEffj) extern void uvria_CFEEffects_InitFireworkAnimation(float x,float y,uint32_t cor);
UVRIA_JOGO(_Z30SNDGAME_Crowd_SilenceMainCrowdv) extern void uvria_SNDGAME_Crowd_SilenceMainCrowd(void);

/* _ZN10CFEEffects31ProcessVIPPassPurchaseAnimationEv @001c5d3c
*/
void uvria_CFEEffects_ProcessVIPPassPurchaseAnimation(void)
{
    uvria_VIPEffects_2 *a=&uvria_CFEEffects_ms_tVIPPurchaseAnim;
    if(!a->ativa) return;
    ++a->quadro;
    uvria_CFEEffects_ProcessConfettiAnimation();
    if(a->quadro>=a->intervalo) {
        a->intervalo=a->minimo+a->quadro+uvria_XSYS_RandomNoSync(a->maximo-a->minimo);
        float x=(float)(uvria_XSYS_RandomNoSync((int32_t)(uvria_CContext_s_fViewportWidth-64.0f))+32);
        float y=(float)(uvria_XSYS_RandomNoSync((int32_t)(uvria_CContext_s_fViewportHeight-64.0f))+32);
        static const uint32_t cores[]={0xffff0000u,0xff0000ffu,0xff00ff00u,0xffffff00u,0xffff00ffu};
        int32_t cor=uvria_XSYS_RandomNoSync(5);
        uvria_CFEEffects_InitFireworkAnimation(x,y,cores[cor]);
    }
    uvria_SNDGAME_Crowd_SilenceMainCrowd();
    if(a->quadro>=a->duracao+a->duracao_extra) a->ativa=false;
}

UVRIA_JOGO(_ZN10CFEEffects22ms_pVertexListAdvancedE) extern uvria_CXGSVertexList_efeitos *uvria_CFEEffects_ms_pVertexListAdvanced;
void uvria_CFEEffects_ParticleRenderGen(uvria_ParticulaCompleta_2 *);
UVRIA_JOGO(_ZN10CFEEffects20FEParticleMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CFEEffects_FEParticleMaterialCB(const void *,int32_t,void **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int32_t,void **,void *),void *,void *,void *);
UVRIA_JOGO(dado_006a0bb4) extern void *uvria_EfeitosNomesTextura[9];
static void render_lote_particulas(uvria_CXGSVertexList_efeitos *lista, uint32_t tipo)
{
    uvria_CXGSMatLib_SetCallbacks(uvria_CFEEffects_FEParticleMaterialCB,NULL,NULL,uvria_EfeitosNomesTextura[tipo]);
    lista->vt->InsertIntoDisplayList(lista,NULL,0,NULL);
    lista->vt->Empty(lista);
}
/* _ZN10CFEEffects14ParticleRenderEv @001c4be0
*/
void uvria_CFEEffects_ParticleRender(void)
{
    uvria_CFEEffects_ms_pVertexListAdvanced->vt->Empty(uvria_CFEEffects_ms_pVertexListAdvanced);
    uvria_CFEEffects_ms_pVertexList->vt->Empty(uvria_CFEEffects_ms_pVertexList);
    for(uint32_t tipo=0;tipo<9;++tipo) {
        int32_t n=0,adv=0;
        for(int32_t i=0;i<256;++i) {
            uvria_ParticulaCompleta_2 *p=&uvria_CFEEffects_ms_tParticles[i];
            if(p->ativo && p->tipo==tipo) {
                uvria_CFEEffects_ParticleRenderGen(p);
                if(p->tipo<3) ++adv; else ++n;
            }
        }
        if(n) render_lote_particulas(uvria_CFEEffects_ms_pVertexList,tipo);
        if(adv) render_lote_particulas(uvria_CFEEffects_ms_pVertexListAdvanced,tipo);
    }
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}

UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
static uvria_ParticulaCompleta_2 *particula_livre(void)
{
    for(int32_t i=0;i<256;++i)
        if(!uvria_CFEEffects_ms_tParticles[i].ativo) return &uvria_CFEEffects_ms_tParticles[i];
    return NULL;
}
/* _ZN10CFEEffects30ProcessStaticTwinkleAnimationsEv @001c54c8 : 95.3125%: pool de 256 ocupado e parada nessa condição não alcançados pela amostragem.
*/
void uvria_CFEEffects_ProcessStaticTwinkleAnimations(void)
{
    for(int32_t i=0;i<8;++i) {
        uvria_TStaticTwinkleAnim_2 *a=&uvria_CFEEffects_ms_tStaticTwinkleAnims[i];
        if(!a->ativo) continue;
        if(a->quadro>=a->intervalo) {
            if(!a->particula) {
                int32_t verde=uvria_SYS_RandomMinMax(220,255);
                uint32_t azul=(uint32_t)uvria_SYS_RandomMinMax(128,255);
                uvria_ParticulaCompleta_2 *p=particula_livre();
                if(!p) {a->particula=NULL;uvria_CFEEffects_StopTwinkleAnimation(a);return;}
                p->tipo=1;a->particula=p;
                p->posicao=(uvria_CXGSVector32){a->x,a->y,0};
                p->velocidade=(uvria_CXGSVector32){0,0,0};
                p->aceleracao=(uvria_CXGSVector32){0,0,1};
                p->rotacao=(uvria_CXGSVector32){0,0,0};
                p->ativo=p->vida=-1;
                p->tamanho=p->tamanho_inicial=p->variacao=0;
                p->valor_54=p->valor_5c=p->valor_60=0;p->valor_58=a->altura;
                p->cor=((azul|((uint32_t)verde<<8))&0xffffu)|0xffff0000u;
            }
            int32_t decorrido=a->quadro-a->intervalo;
            float ang=uvria_XMATH_InterpolateClampFloat((float)decorrido,0.0f,(float)a->tipo,0.1f,3.141592741f);
            float largura=a->largura;
            a->particula->tamanho_inicial=largura*uvria_sinf(ang);
            a->particula->variacao=a->particula->tamanho_inicial;
            if(decorrido>=a->tipo||!a->particula->ativo) {
                if(a->minimo==-1) uvria_CFEEffects_StopTwinkleAnimation(a);
                else {
                    a->intervalo=uvria_XSYS_RandomNoSync(a->maximo-a->minimo)+a->minimo;
                    a->particula->ativo=0;a->particula=NULL;
                }
                a->quadro=0;
                return;
            }
        }
        ++a->quadro;
    }
}

/* _ZN10CFEEffects32ProcessHorizontalPulseAnimationsEv @001c57f0 : 98.8889%: pool de 256 ocupado não alcançado pela amostragem.
*/
void uvria_CFEEffects_ProcessHorizontalPulseAnimations(void)
{
    for(int32_t i=0;i<8;++i) {
        uvria_THorizontalPulseAnim_2 *a=&uvria_CFEEffects_ms_tHorizontalPulseAnims[i];
        if(!a->ativo) continue;
        if(!a->particula) {
            if(a->quadro>=a->intervalo) {
                int32_t vida=a->comprimento/a->velocidade;
                uvria_ParticulaCompleta_2 *p=particula_livre();
                if(p) {
                    p->tipo=2;p->posicao=(uvria_CXGSVector32){a->x,a->y,0};
                    p->velocidade=(uvria_CXGSVector32){(float)a->velocidade,0,0};
                    p->aceleracao=(uvria_CXGSVector32){0,0,1};
                    p->rotacao=(uvria_CXGSVector32){0,0,0};
                    p->ativo=p->vida=vida;p->cor=0xffffffu;
                    p->tamanho=p->tamanho_inicial=6.0f;p->variacao=1.0f;
                    p->valor_54=p->valor_58=p->valor_5c=p->valor_60=0;
                }
                a->particula=p;
            }
        } else if(!a->particula->ativo) {
            if(a->minimo<a->maximo) {
                a->particula=NULL;
                a->intervalo=uvria_XSYS_RandomNoSync(a->maximo-a->minimo)+a->minimo;
                a->quadro=0;
            } else uvria_CFEEffects_StopHorizontalPulseAnimation(a);
        } else {
            float ang=uvria_XMATH_InterpolateClampFloat((float)a->quadro-(float)a->intervalo,0.0f,(float)(a->comprimento/a->velocidade),0.0f,3.141592741f);
            a->particula->cor=((uint32_t)(int32_t)(uvria_sinf(ang)*255.0f)<<24)|0xffffffu;
        }
        ++a->quadro;
    }
}

UVRIA_JOGO(_Z17SYS_RandomMinMaxfff) extern float uvria_SYS_RandomMinMaxf(float,float);
/* _ZN10CFEEffects24ProcessConfettiAnimationEv @001c74b4 : 96.2162%: caminhos sqrtf para NaN e pool cheio não alcançados.
*/
void uvria_CFEEffects_ProcessConfettiAnimation(void)
{
    static const uint32_t paleta[5]={0xffff0000u,0xff0000ffu,0xff00ff00u,0xffffff00u,0xffff00ffu};
    int32_t cor_indice=uvria_XSYS_RandomNoSync(5);
    int32_t x=uvria_XSYS_RandomNoSync((int32_t)uvria_CContext_s_fViewportWidth);
    int32_t queda=uvria_SYS_RandomMinMax(2,3);
    uint32_t clareza=(uint32_t)uvria_SYS_RandomMinMax(0,255);
    float giro=uvria_SYS_RandomMinMaxf(0.2f,0.7f);
    float a=(float)uvria_SYS_RandomMinMax(-128,128);
    float b=(float)uvria_SYS_RandomMinMax(-128,128);
    float c=(float)uvria_SYS_RandomMinMax(-128,128);
    uint32_t cor=paleta[cor_indice];
    float soma=(a*a+b*b)+c*c;
    float norma=__builtin_sqrtf(soma);
    if(norma!=norma) norma=uvria_sqrtf(soma);
    float d=(float)uvria_SYS_RandomMinMax(-128,128);
    float e=(float)uvria_SYS_RandomMinMax(-128,128);
    float f=(float)uvria_SYS_RandomMinMax(-128,128);
    float inv=1.0f/norma;
    soma=(d*d+e*e)+f*f;
    norma=__builtin_sqrtf(soma);
    if(norma!=norma) norma=uvria_sqrtf(soma);
    float inv2=1.0f/norma;
    float tamanho=uvria_SYS_RandomMinMaxf(0.4f,0.9f);
    float variacao=uvria_SYS_RandomMinMaxf(0.4f,0.9f);
    uvria_ParticulaCompleta_2 *p=particula_livre();
    if(!p) return;
    p->tipo=8;p->posicao=(uvria_CXGSVector32){(float)x,0,0};
    p->velocidade=(uvria_CXGSVector32){0,(float)queda,0};
    p->aceleracao=(uvria_CXGSVector32){a*inv,b*inv,c*inv};
    p->rotacao=(uvria_CXGSVector32){d*inv2,e*inv2,f*inv2};
    p->ativo=p->vida=256;p->tamanho=p->tamanho_inicial=tamanho;p->variacao=variacao;
    p->valor_54=p->valor_5c=p->valor_60=0;p->valor_58=giro;
    uint32_t r=(cor>>16)&255u,g=(cor>>8)&255u,l=cor&255u;
    p->cor=0xff000000u|((r+clareza*(255u-r)/255u)<<16)|((g+clareza*(255u-g)/255u)<<8)|(l+clareza*(255u-l)/255u);
}

void uvria_CFEEffects_ProcessParticleRectangleMovement(uvria_ParticulaCompleta_2 *,uvria_TracadoCompleto_2 *,float,bool);


void uvria_CFEEffects_ProcessRectangleAnimations(void)
{
    for(int32_t i=0;i<16;++i) {
        uvria_TracadoCompleto_2 *a=&uvria_CFEEffects_ms_tRectTraceAnims[i];
        if(!a->ativo) continue;
        uvria_ParticulaCompleta_2 *p=a->primeira,*q=a->segunda;
        uvria_CFEEffects_ProcessParticleRectangleMovement(p,a,a->passo,false);
        if(!q) {
            if(a->gerar&&a->quadro>=a->intervalo) {
                uvria_CXGSVector32 v=p->velocidade;
                uint32_t r=(uint32_t)uvria_SYS_RandomMinMax(235,255);
                uint32_t g=(uint32_t)uvria_SYS_RandomMinMax(235,255);
                uint32_t b=(uint32_t)uvria_SYS_RandomMinMax(128,255);
                uvria_ParticulaCompleta_2 *n=particula_livre();
                if(n) {
                    n->tipo=1;n->posicao=p->posicao;n->velocidade=v;
                    n->aceleracao=(uvria_CXGSVector32){0,0,1};
                    n->rotacao=(uvria_CXGSVector32){0,0,0};
                    n->ativo=n->vida=32;n->cor=0xff000000u|(r<<16)|(g<<8)|b;
                    n->tamanho=n->tamanho_inicial=n->variacao=0;
                    n->valor_54=n->valor_5c=n->valor_60=0;n->valor_58=0.15f;
                }
                a->segunda=n;
            }
        } else {
            uvria_CFEEffects_ProcessParticleRectangleMovement(q,a,1.0f,true);
            float ang=uvria_XMATH_InterpolateClampFloat((float)(a->quadro-a->intervalo),0.0f,32.0f,0.0f,3.141592741f);
            q->tamanho_inicial=uvria_sinf(ang)*5.0f;
            q->variacao=q->tamanho_inicial;
        }
        if(!p->ativo&&(!q||!q->ativo)) {
            a->segunda=NULL;a->primeira=NULL;a->ativo=false;
        }
        ++a->quadro;
    }
}


UVRIA_JOGO(sqrt) extern double uvria_sqrt(double);
UVRIA_JOGO(acosf) extern float uvria_acosf(float);
/* _ZN10CFEEffects32ProcessParticleRectangleMovementEP11TFEParticleP19TRectangleTraceAnimfb @001c4dd0 : 96%: fallback de sqrt para NaN não exercitado.
*/
void uvria_CFEEffects_ProcessParticleRectangleMovement(uvria_ParticulaCompleta_2 *p,uvria_TracadoCompleto_2 *a,float passo,bool repetindo)
{
    if(!p) return;
    float giro=p->valor_58,angulo=p->valor_60;
    if(!a->mover) goto fim;
    float px=p->posicao.x,py=p->posicao.y;
    float x=a->area.x,y=a->area.y,w=a->area.largura,h=a->area.altura,raio=a->raio;
    float cx,cy;
    bool topo;
    if(py<y+raio) {
        topo=true; px+=passo;p->posicao.x=px;p->valor_60=0;
        cy=raio+y;
        if(px<raio) cx=raio+x;
        else {
            float direita=x+w;
            cx=direita-raio;
            if(px<=cx) {p->posicao.y=y;goto fim;}
            if(px>direita) {p->posicao.y=cy;p->posicao.x=direita;p->valor_60=1.57079637f;goto fim;}
        }
    } else if(py>(y+h)-raio) {
        topo=false;px-=passo;p->posicao.x=px;p->valor_60=0;
        cx=(x+w)-raio;cy=(y+h)-raio;
        if(px<=cx) {
            cx=x+raio;
            if(px>=cx) {p->posicao.y=y+h;goto fim;}
            if(px<x) {p->posicao.y=cy;p->posicao.x=x;p->valor_60=1.57079637f;goto fim;}
        }
    } else {
        p->valor_60=1.57079637f;
        if(px<x+w) {
            if(px<=x) {
                p->posicao.x=x;p->posicao.y=py-passo;
                if(!repetindo&&p->posicao.y<=y+raio) p->ativo=0;
            }
            goto fim;
        }
        p->posicao.x=x+w;p->posicao.y=py+passo;
        if(p->posicao.y<=(y+h)-raio) goto fim;
        topo=false;px=(x+w)-1.0f;p->posicao.x=px;
        cy=(y+h)-raio;cx=(x+w)-raio;
    }
    {
        float q=(float)(((double)((cx+cx)*px)-(double)cx*cx)+(double)raio*raio-(double)px*px);
        if(q<=0.0f) p->posicao.y=cy;
        else {
            double v=__builtin_sqrt((double)q),lo=v,hi=v;
            if(v!=v) lo=uvria_sqrt((double)q);
            if(v!=v) hi=uvria_sqrt((double)q);
            float inferior=(float)((double)cy-lo),superior=(float)((double)cy+hi);
            p->posicao.y=topo?(superior<inferior?superior:inferior):(superior<inferior?inferior:superior);
        }
        float dy=p->posicao.y-cy,dx=p->posicao.x-cx;
        float soma=(dx*dx+dy*dy)+0.0f;
        float norma=__builtin_sqrtf(soma);
        if(norma!=norma) norma=uvria_sqrtf(soma);
        float inv=1.0f/norma;
        float r=uvria_acosf(dx*inv+(dy*inv)*0.0f);
        p->valor_60=topo?1.57079637f-r:r+1.57079637f;
    }
fim:
    if(giro!=0.0f) p->valor_60=angulo+p->valor_58;
}

static float norma_efeito(float x,float y,float z)
{
    float soma=(x*x+y*y)+z*z;
    float n=__builtin_sqrtf(soma);
    return n==n?n:uvria_sqrtf(soma);
}
/* _ZN10CFEEffects20InitParticleFountainEff11EFEParticlei @001c6ca8 : 96%: fallback sqrtf NaN não alcançado com números válidos.
*/
void uvria_CFEEffects_InitParticleFountain(float x,float y,uint32_t tipo,int32_t quantidade)
{
    int32_t total=quantidade<16?quantidade*2:32;
    for(int32_t i=0;i<total;++i) {
        float a=(float)uvria_SYS_RandomMinMax(-64,64);
        if(!(i&2)) {
            float b=(float)uvria_SYS_RandomMinMax(-128,32);
            float inv=1.0f/norma_efeito(a,b,0.0f);
            float vel=uvria_SYS_RandomMinMaxf(1.2f,2.5f);
            uint32_t g=(uint32_t)uvria_SYS_RandomMinMax(220,255);
            uint32_t l=(uint32_t)uvria_SYS_RandomMinMax(128,255);
            float giro=uvria_SYS_RandomMinMaxf(-0.2f,0.2f);
            float tamanho=uvria_SYS_RandomMinMaxf(2.0f,3.0f);
            int32_t vida=uvria_SYS_RandomMinMax(64,92);
            uvria_ParticulaCompleta_2 *p=particula_livre();
            if(!p) continue;
            p->tipo=0;p->posicao=(uvria_CXGSVector32){x,y,0};
            p->velocidade=(uvria_CXGSVector32){a*inv*vel,b*inv*vel,(inv*0.0f)*vel};
            p->aceleracao=(uvria_CXGSVector32){0,0,1};p->rotacao=(uvria_CXGSVector32){0,0,0};
            p->ativo=p->vida=vida;p->tamanho=p->tamanho_inicial=p->variacao=tamanho;
            p->valor_54=1.0f/(float)vida;p->valor_58=giro;p->valor_5c=p->valor_60=0;
            p->cor=0xffff0000u|(((g<<8)|l)&0xffffu);
        } else {
            float b=(float)uvria_SYS_RandomMinMax(-256,0);
            float inv=1.0f/norma_efeito(a,b,0.0f);
            float vel=uvria_SYS_RandomMinMaxf(1.2f,2.5f);
            float giro=uvria_SYS_RandomMinMaxf(-0.4f,0.4f);
            float c=(float)uvria_SYS_RandomMinMax(-128,128);
            float d=(float)uvria_SYS_RandomMinMax(-128,128);
            float e=(float)uvria_SYS_RandomMinMax(-128,128);
            float inv2=1.0f/norma_efeito(c,d,e);
            float f=(float)uvria_SYS_RandomMinMax(-128,128);
            float g=(float)uvria_SYS_RandomMinMax(-128,128);
            float h=(float)uvria_SYS_RandomMinMax(-128,128);
            float inv3=1.0f/norma_efeito(f,g,h);
            uvria_ParticulaCompleta_2 *p=particula_livre();
            if(!p) continue;
            p->tipo=tipo;p->posicao=(uvria_CXGSVector32){x,y,0};
            p->velocidade=(uvria_CXGSVector32){a*inv*vel,b*inv*vel,(inv*0.0f)*vel};
            p->aceleracao=(uvria_CXGSVector32){c*inv2,d*inv2,e*inv2};p->rotacao=(uvria_CXGSVector32){f*inv3,g*inv3,h*inv3};
            p->ativo=p->vida=128;p->tamanho=p->tamanho_inicial=p->variacao=1.0f;
            p->valor_54=p->valor_5c=p->valor_60=0;p->valor_58=giro;p->cor=UINT32_MAX;
        }
    }
}

UVRIA_JOGO(_Z26MakeVectorRotationMatrix3212CXGSVector32f) extern uvria_CXGSMatrix32 uvria_MakeVectorRotationMatrix32(uvria_CXGSVector32,float);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN14CXGSVertexList11AddPositionERK12CXGSVector32) extern void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList_efeitos *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN14CXGSVertexList5AddUVEff) extern void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList_efeitos *,float,float);
UVRIA_JOGO(_ZN14CXGSVertexList18AddColourARGB_8888Ej) extern void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList_efeitos *,uint32_t);
/* _ZN10CFEEffects17ParticleRenderGenEP11TFEParticle @001c6258
*/
void uvria_CFEEffects_ParticleRenderGen(uvria_ParticulaCompleta_2 *p)
{
    float x1=p->tamanho_inicial*-4.0f,x2=p->tamanho_inicial*4.0f;
    float y1=p->variacao*-4.0f,y2=p->variacao*4.0f;
    uvria_CXGSVector32 v[4]={{x1,y1,0},{x2,y1,0},{x1,y2,0},{x2,y2,0}};
    p->desvio_tipo8=p->aceleracao;
    if(p->rotacao.x!=0.0f||p->rotacao.y!=0.0f||p->rotacao.z!=0.0f) {
        p->desvio_tipo8.x=uvria_XMATH_InterpolateClampFloat((float)p->ativo,(float)p->vida,0.0f,p->aceleracao.x,p->rotacao.x);
        p->desvio_tipo8.y=uvria_XMATH_InterpolateClampFloat((float)p->ativo,(float)p->vida,0.0f,p->aceleracao.y,p->rotacao.y);
        p->desvio_tipo8.z=uvria_XMATH_InterpolateClampFloat((float)p->ativo,(float)p->vida,0.0f,p->aceleracao.z,p->rotacao.z);
    }
    uvria_CXGSMatrix32 rot=uvria_MakeVectorRotationMatrix32(p->desvio_tipo8,-p->valor_60);
    uvria_CXGSMatrix32 m=uvria_matriz_identidade;
    uvria_MatrixMultiply32(&m,&m,&rot);
    for(int32_t i=0;i<4;++i) uvria_VectorMatrixMultiply(&v[i],&v[i],&m);
    for(int32_t i=0;i<4;++i) {
        v[i].x=-(p->posicao.x+v[i].x);v[i].y=p->posicao.y+v[i].y;v[i].z=-10.0f;
    }
    uvria_CXGSVertexList_efeitos **lista=p->tipo<3?&uvria_CFEEffects_ms_pVertexListAdvanced:&uvria_CFEEffects_ms_pVertexList;
    static const uint8_t ordem[6]={0,1,2,1,3,2};
    for(int32_t i=0;i<6;++i) {
        uint8_t k=ordem[i];
        uvria_CXGSVertexList_AddPosition(*lista,&v[k]);
        uvria_CXGSVertexList_AddUV(*lista,(float)(k&1u),(float)(k>>1));
        uvria_CXGSVertexList_AddColourARGB_8888(*lista,p->cor);
    }
}
