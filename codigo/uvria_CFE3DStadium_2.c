/* Estádio 3D na interface FTS15. */
#include "uvria_CFEPanel.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_TRect area;
    uint8_t desconhecido_b4[12];
    uvria_CXGSVector32 posicao,alvo;
    uvria_CXGSVector32 eixo;
    float angulo;
    uint8_t selecionada[8];
    void (*ao_mudar)(void);
    uvria_CFEPanel *painel;
    int32_t modo,secao;
    uint8_t desconhecido_100[0x14];
    float movimento,transicao;
    uint32_t cor;
} uvria_CFE3DStadium_2;
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,area,0xa4);
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,posicao,0xc0);
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,ao_mudar,0xf0);
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,secao,0xfc);
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,movimento,0x114);
UVRIA_LAYOUT32(uvria_CFE3DStadium_2,cor,0x11c);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV12CFE3DStadium) extern const void *const uvria_vt_CFE3DStadium[];
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);

/* _ZN12CFE3DStadiumC2EP8CFEPanel @001d8c08 */
uvria_CFE3DStadium_2 *uvria_CFE3DStadium_cria(uvria_CFE3DStadium_2 *este,uvria_CFEPanel *painel)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFE3DStadium+2);
    este->painel=painel;
    este->area=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    este->eixo=(uvria_CXGSVector32){0.0f,1.0f,0.0f};
    este->posicao=(uvria_CXGSVector32){20.0f,10.0f,0.0f};
    este->alvo=(uvria_CXGSVector32){0.0f,0.0f,0.0f};
    este->angulo=0x1.921fb6p-1f;
    este->modo=0;
    __builtin_memset(este->selecionada,0,sizeof este->selecionada);
    este->ao_mudar=NULL;
    return este;
}

UVRIA_JOGO(_ZN7CGfxEnv15GetSectionModelE15EStadiumSection) extern void *uvria_CGfxEnv_GetSectionModel(int32_t secao);
UVRIA_JOGO(_ZN9TEnvModel9GetCentreE15EStadiumSectionb) extern uvria_CXGSVector32 uvria_TEnvModel_GetCentre(void *modelo,int32_t secao,bool local);

/* _ZN12CFE3DStadium17SetCurrentSectionE15EStadiumSectionP12CXGSVector32 @001d8e48
*/
void uvria_CFE3DStadium_SetCurrentSection(uvria_CFE3DStadium_2 *este,int32_t secao,uvria_CXGSVector32 *centro)
{
    este->secao=secao;
    if(secao>=0 && secao<8) este->modo=secao+1;
    else if(secao==-1 || secao==8) este->modo=0;
    if(centro) {
        void *modelo=uvria_CGfxEnv_GetSectionModel(secao);
        *centro=uvria_TEnvModel_GetCentre(modelo,este->secao,false);
    }
    este->movimento=0.0f;
    este->transicao=0.0f;
    if(este->ao_mudar) este->ao_mudar();
}

UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool liga);
UVRIA_JOGO(_Z26GFXCAMERA_OverrideViewportbii) extern void uvria_GFXCAMERA_OverrideViewport(bool liga,int32_t largura,int32_t altura);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN10CXGSCamera11SetPositionERK12CXGSVector32) extern void uvria_CXGSCamera_SetPosition(const uvria_CXGSVector32 *onde);
UVRIA_JOGO(_ZN10CXGSCamera6LookAtERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_LookAt(const uvria_CXGSVector32 *alvo,const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera6SetFOVEf) extern void uvria_CXGSCamera_SetFOV(float fov);
UVRIA_JOGO(_ZN10CXGSCamera19SetNearAndFarPlanesEff) extern void uvria_CXGSCamera_SetNearAndFarPlanes(float perto,float longe);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int32_t largura,int32_t altura,float proporcao);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_Z24GFXCAMERA_UpdateMatricesv) extern void uvria_GFXCAMERA_UpdateMatrices(void);
UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float x);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float y);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t x,int32_t y,int32_t fimx,int32_t fimy);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN9CGfxPitch6RenderEv) extern void uvria_CGfxPitch_Render(void);
UVRIA_JOGO(_ZN10CGfxGravel6RenderEv) extern void uvria_CGfxGravel_Render(void);
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float valor,float minimo,float maximo,float inicio,float fim);
UVRIA_JOGO(dado_00730680) extern float uvria_pulso_estadio_2;
UVRIA_JOGO(_ZN7CGfxEnv29SetStadiumSectionCustomColourE15EStadiumSectionj) extern void uvria_CGfxEnv_SetStadiumSectionCustomColour(int32_t secao,uint32_t cor);
UVRIA_JOGO(_ZN7CGfxEnv27ResetSelectedStadiumElementE15EStadiumSection) extern void uvria_CGfxEnv_ResetSelectedStadiumElement(int32_t secao);
UVRIA_JOGO(_ZN7CGfxEnv6RenderEb) extern void uvria_CGfxEnv_Render(bool ligado);
UVRIA_JOGO(_ZN15CGfxFloodLights6RenderEv) extern void uvria_CGfxFloodLights_Render(void);

static uint32_t canal_estadio(float x) { return x>0.0f?(uint32_t)x:0; }

/* _ZN12CFE3DStadium6RenderEv @001da4e8
*/
void uvria_CFE3DStadium_Render(uvria_CFE3DStadium_2 *este)
{
    uvria_GFXSCENE_Apply(true);
    uvria_GFXCAMERA_OverrideViewport(true,(int32_t)uvria_CContext_s_fViewportWidth,(int32_t)uvria_CContext_s_fViewportHeight);
    uvria_CXGSCamera_SetPosition(&este->posicao);
    uvria_CXGSCamera_LookAt(&este->alvo,&este->eixo);
    uvria_CXGSCamera_SetFOV(este->angulo);
    uvria_CXGSCamera_SetNearAndFarPlanes(10.0f,500.0f);
    uvria_CXGSCamera_SetViewport((int32_t)uvria_CContext_s_fViewportWidth,(int32_t)uvria_CContext_s_fViewportHeight,0.0f);
    uvria_CXGSCamera_ApplyCameraSettings();
    uvria_GFXCAMERA_UpdateMatrices();
    float x=uvria_CContext_GetNativeXFromUniformX(este->area.x+1.0f);
    float y=uvria_CContext_GetNativeYFromUniformY((este->area.y+22.0f)-4.0f);
    float fx=uvria_CContext_GetNativeXFromUniformX((este->area.x+este->area.largura)-2.0f);
    float fy=uvria_CContext_GetNativeYFromUniformY(este->area.y+este->area.altura);
    uvria_XGS2D_EnableScissorTesting((int32_t)x,(int32_t)y,(int32_t)fx,(int32_t)fy);
    uvria_CGfxPitch_Render();
    uvria_CGfxGravel_Render();
    float fase=uvria_sinf(uvria_pulso_estadio_2);
    float intensidade=uvria_XMATH_InterpolateClampFloat(fase,-1.0f,1.0f,0.0f,1.0f);
    uint32_t r=canal_estadio((float)(este->cor&255)*intensidade);
    uint32_t g=canal_estadio((float)((este->cor>>8)&255)*intensidade);
    uint32_t b=canal_estadio((float)((este->cor>>16)&255)*intensidade);
    uvria_pulso_estadio_2+=0.1f;
    uint32_t cor=0xff000000u|r|(g<<8)|(b<<16);
    for(int32_t i=0;i<8;++i)
        if(este->selecionada[i]) uvria_CGfxEnv_SetStadiumSectionCustomColour(i,cor);
        else uvria_CGfxEnv_ResetSelectedStadiumElement(i);
    uvria_CGfxEnv_Render(true);
    uvria_CGfxFloodLights_Render();
    uvria_XGS2D_DisableScissorTesting();
}
