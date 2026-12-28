/* Efeitos visuais e partículas dos menus. */
#include "uvria_CFEEffects.h"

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

typedef struct { uint8_t desconhecido_0[32 + UVRIA_PONTEIROS(1)]; } uvria_CXGSTexLoadOptions_efeitos;
typedef struct {
    uint8_t desconhecido_0[4];
    uvria_CXGSTexLoadOptions_efeitos opcoes;
} uvria_OpcoesGlobais_efeitos;
UVRIA_LAYOUT32(uvria_OpcoesGlobais_efeitos, opcoes, 4);

UVRIA_JOGO(_ZN10CFEEffects22ms_pVertexListAdvancedE) extern uvria_CXGSVertexList_efeitos *uvria_CFEEffects_ms_pVertexListAdvanced;
UVRIA_JOGO(_ZN10CFEEffects14ms_pVertexListE) extern uvria_CXGSVertexList_efeitos *uvria_CFEEffects_ms_pVertexList;
UVRIA_JOGO(_ZN10CFEEffects19ms_tVIPPurchaseAnimE) extern uvria_CompraVIP uvria_CFEEffects_ms_tVIPPurchaseAnim;
UVRIA_JOGO(_ZN10CFEEffects13ms_tParticlesE) extern uvria_Particula_efeitos uvria_CFEEffects_ms_tParticles[256];
UVRIA_JOGO(_ZN10CFEEffects18ms_tRectTraceAnimsE) extern uvria_Tracado_efeitos uvria_CFEEffects_ms_tRectTraceAnims[16];
UVRIA_JOGO(_ZN10CFEEffects14ms_tTicketAnimE) extern uvria_AnimacaoBilhete uvria_CFEEffects_ms_tTicketAnim;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_efeitos uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN16CXGSTextureCache10GetTextureEPKcRK18CXGSTexLoadOptionsj) extern void *uvria_CXGSTextureCache_GetTexture(
    const char *arquivo, const uvria_CXGSTexLoadOptions_efeitos *opcoes, uint32_t modo);
UVRIA_JOGO(_Z12SNDGAME_Initv) extern void uvria_SNDGAME_Init(void);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int32_t reacao);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int32_t uvria_XSYS_RandomNoSync(int32_t limite);
UVRIA_JOGO(_ZN10CFEEffects26ProcessRectangleAnimationsEv) extern void uvria_CFEEffects_ProcessRectangleAnimations(void);
UVRIA_JOGO(_ZN10CFEEffects30ProcessStaticTwinkleAnimationsEv) extern void uvria_CFEEffects_ProcessStaticTwinkleAnimations(void);
UVRIA_JOGO(_ZN10CFEEffects32ProcessHorizontalPulseAnimationsEv) extern void uvria_CFEEffects_ProcessHorizontalPulseAnimations(void);
UVRIA_JOGO(_ZN10CFEEffects22ProcessTicketAnimationEv) extern void uvria_CFEEffects_ProcessTicketAnimation(void);
UVRIA_JOGO(_ZN10CFEEffects31ProcessVIPPassPurchaseAnimationEv) extern void uvria_CFEEffects_ProcessVIPPassPurchaseAnimation(void);
UVRIA_JOGO(_ZN10CFEEffects15ParticleProcessEv) extern void uvria_CFEEffects_ParticleProcess(void);

static void libera_vertices(uvria_CXGSVertexList_efeitos **lista)
{
    if (*lista) {
        (*lista)->vt->destroi_e_apaga(*lista);
        *lista = NULL;
    }
}

/* _ZN10CFEEffects8ShutdownEv @001c47e4
*/
void uvria_CFEEffects_Shutdown(void)
{
    libera_vertices(&uvria_CFEEffects_ms_pVertexListAdvanced);
    libera_vertices(&uvria_CFEEffects_ms_pVertexList);
}

/* _ZN10CFEEffects6UpdateEf @001c487c */
void uvria_CFEEffects_Update(float tempo)
{
    (void)tempo;
    uvria_CFEEffects_ProcessRectangleAnimations();
    uvria_CFEEffects_ProcessStaticTwinkleAnimations();
    uvria_CFEEffects_ProcessHorizontalPulseAnimations();
    uvria_CFEEffects_ProcessTicketAnimation();
    uvria_CFEEffects_ProcessVIPPassPurchaseAnimation();
    uvria_CFEEffects_ParticleProcess();
}

/* _ZN10CFEEffects20FEParticleMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv @001c4ac8
*/
void uvria_CFEEffects_FEParticleMaterialCB(const void *material, int32_t indice, void **textura, void *arquivo)
{
    (void)material;
    (void)indice;
    if (arquivo) *textura = uvria_CXGSTextureCache_GetTexture(arquivo, &uvria_g_tGlobalTexLoadOptions.opcoes, 1);
}

/* _ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib @001c7220 */
uvria_Tracado_efeitos *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *retangulo, bool horizontal, bool inverter, float duracao, int32_t cor, bool repetir)
{
    (void)retangulo;
    (void)horizontal;
    (void)inverter;
    (void)duracao;
    (void)cor;
    (void)repetir;
    return NULL;
}

/* _ZN10CFEEffects23InitHorizontalPulseAnimEffiiii @001c7228 */
void *uvria_CFEEffects_InitHorizontalPulseAnim(float inicio, float fim, int32_t x, int32_t y, int32_t largura, int32_t altura)
{
    (void)inicio;
    (void)fim;
    (void)x;
    (void)y;
    (void)largura;
    (void)altura;
    return NULL;
}

/* _ZN10CFEEffects24InitVIPPurchaseAnimationEv @001c7420
*/
void uvria_CFEEffects_InitVIPPurchaseAnimation(void)
{
    uvria_CompraVIP *animacao = &uvria_CFEEffects_ms_tVIPPurchaseAnim;
    if (!animacao->ativa) {
        animacao->ativa = true;
        animacao->iniciando = true;
        uvria_SNDGAME_Init();
        uvria_SNDGAME_Crowd_PlayReaction(14);
    }
    animacao->quadro = 0;
    animacao->duracao = 120;
    animacao->minimo = 4;
    animacao->maximo = 24;
    animacao->intervalo = uvria_XSYS_RandomNoSync(20) + 4;
}

/* _ZN10CFEEffects24StopVIPPurchaseAnimationEv @001c77b0 */
void uvria_CFEEffects_StopVIPPurchaseAnimation(void)
{
    uvria_CFEEffects_ms_tVIPPurchaseAnim.ativa = false;
}

/* _ZN10CFEEffects16StopAllParticlesEv @001c7a20 */
void uvria_CFEEffects_StopAllParticles(void)
{
    for (int i = 0; i < 256; ++i) uvria_CFEEffects_ms_tParticles[i].ativo = 0;
}

/* _ZN10CFEEffects18StopCreditFountainEv @001c7d2c
*/
void uvria_CFEEffects_StopCreditFountain(void)
{
    for (int i = 0; i < 256; ++i) {
        uvria_Particula_efeitos *p = &uvria_CFEEffects_ms_tParticles[i];
        if (p->tipo == 0 || p->tipo == 3 || p->tipo == 5) p->ativo = 0;
    }
}


void uvria_CFEEffects_StopRectTracerAnimation(void *contorno)
{
    for (int i = 0; i < 16; ++i) {
        uvria_Tracado_efeitos *tracado = &uvria_CFEEffects_ms_tRectTraceAnims[i];
        if (contorno != tracado) continue;
        if (tracado->primeira) {
            tracado->primeira->ativo = 0;
            if (tracado->segunda) {
                tracado->segunda->ativo = 0;
                tracado->segunda = NULL;
            }
            tracado->primeira = NULL;
        }
        tracado->ativo = false;
    }
}

/* _ZN10CFEEffects19StopTicketAnimationEv @001c8198
*/
void uvria_CFEEffects_StopTicketAnimation(void)
{
    for (int i = 0; i < 256; ++i) {
        uvria_Particula_efeitos *p = &uvria_CFEEffects_ms_tParticles[i];
        if (p->tipo == 1 && p->ativo) p->ativo = 0;
    }
    uvria_Particula_efeitos *bilhete = uvria_CFEEffects_ms_tTicketAnim.particula;
    if (bilhete) bilhete->ativo = 0;
}
