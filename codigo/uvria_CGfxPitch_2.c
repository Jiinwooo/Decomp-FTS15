/* Desenho do gramado, linhas e preparação da textura do padrão. */
#include "uvria_CXGSVertexList.h"
typedef struct { char nome[256];int padrao; } uvria_PadraoPitch_2;
typedef struct { _Alignas(void *) uint8_t bytes[sizeof(void *)==4?36:72]; } uvria_MutexPitch_2;
typedef void (*uvria_MaterialPitch_2)(const void *,int,void **,void *);
typedef void (*uvria_ConstantePitch_2)(const void *,const void *,void *,void *);
UVRIA_JOGO(GFXPITCH_pPitchVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchLinesVertexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesOLVertexList) extern uvria_CXGSVertexList *uvria_GFXPITCH_pPitchLinesOLVertexList;
UVRIA_JOGO(GFXPITCH_pPitchIndexList) extern uint16_t *uvria_GFXPITCH_pPitchIndexList;
UVRIA_JOGO(GFXPITCH_pPitchLinesIndexList) extern uint16_t *uvria_GFXPITCH_pPitchLinesIndexList;
UVRIA_JOGO(GFXPITCH_iPitchNumIndices) extern int uvria_GFXPITCH_iPitchNumIndices;
UVRIA_JOGO(GFXPITCH_iPitchLinesNumIndices) extern int uvria_GFXPITCH_iPitchLinesNumIndices;
UVRIA_JOGO(GFXRENDER_bIsDepthPass) extern bool uvria_GFXRENDER_bIsDepthPass;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(dado_006c3350) extern float uvria_pitch_escala;
UVRIA_JOGO(_ZN9CGfxPitch16ms_ePitchPatternE) extern int uvria_CGfxPitch_ms_ePitchPattern;
UVRIA_JOGO(GFXPITCH_pPatternRTT) extern void *uvria_GFXPITCH_pPatternRTT;
UVRIA_JOGO(GFXPITCH_pPatternTex) extern void *uvria_GFXPITCH_pPatternTex;
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uvria_MutexPitch_2 uvria_CContext_s_tRenderMutex;
UVRIA_JOGO(dado_005f1c20) extern const uvria_PadraoPitch_2 uvria_pitch_padroes[10];
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_Z17MakeScaleMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32(float);
UVRIA_JOGO(_Z15PitchMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_PitchMaterialCB(const void *,int,void **,void *);
UVRIA_JOGO(_Z15PitchConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_PitchConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_MaterialPitch_2,uvria_ConstantePitch_2,void *,void *);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **,int,int,int,unsigned,int,int);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern void *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,uint32_t,bool,bool,int);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_ZN9CGfxPitch13RenderPatternEi) extern void uvria_CGfxPitch_RenderPattern(int);
UVRIA_JOGO(_ZN9CGfxPitch10RenderWearEi) extern void uvria_CGfxPitch_RenderWear(int);
UVRIA_JOGO(_ZN10CGfxShadow19StadiumShadowRenderEv) extern void uvria_CGfxShadow_StadiumShadowRender(void);
/* _ZN9CGfxPitch6RenderEv @00174944
*/
void uvria_CGfxPitch_Render(void){
    uvria_glEnable(0xb44);
    uvria_glFrontFace(uvria_XGS_eGraphicsState==5?0x901:0x900);
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x207);uvria_glDepthMask(1);
    uvria_CXGSMatrix32 linhas=uvria_MakeScaleMatrix32(uvria_pitch_escala);
    if(uvria_GFXPITCH_pPitchVertexList){
        uvria_CXGSMatLib_SetCallbacks(uvria_PitchMaterialCB,uvria_PitchConstantCB,NULL,uvria_GFXPITCH_pPitchVertexList);
        uvria_CXGSMatrix32 gramado=uvria_MakeScaleMatrix32(uvria_pitch_escala);
        uvria_CXGSVertexList *v=uvria_GFXPITCH_pPitchVertexList;
        v->vt->InsertIntoDisplayList(v,uvria_GFXPITCH_pPitchIndexList,uvria_GFXPITCH_iPitchNumIndices,&gramado);
        uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
    }
    if(uvria_GFXPITCH_pPitchLinesVertexList&&!uvria_GFXRENDER_bIsDepthPass){
        uvria_glDisable(0xb71);
        uvria_CXGSMatLib_SetCallbacks(uvria_PitchMaterialCB,uvria_PitchConstantCB,NULL,uvria_GFXPITCH_pPitchLinesVertexList);
        uvria_CXGSVertexList *v=uvria_GFXPITCH_pPitchLinesVertexList;
        v->vt->InsertIntoDisplayList(v,uvria_GFXPITCH_pPitchLinesIndexList,uvria_GFXPITCH_iPitchLinesNumIndices,&linhas);
        v=uvria_GFXPITCH_pPitchLinesOLVertexList;
        v->vt->InsertIntoDisplayList(v,NULL,0,NULL);
    }
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(1);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}
/* _ZN9CGfxPitch11InitPatternE13EPitchPatterni @00170e5c
 * Prova Clang com CreateRenderToTexture sintético que preenche o
 * ponteiro de saída: início/fim recebem o mesmo alvo; textura fica
 * no global e ordem de bloqueio, desenho e desbloqueio é preservada.
*/
void uvria_CGfxPitch_InitPattern(int padrao,int desgaste){
    uvria_CGfxPitch_ms_ePitchPattern=padrao;
    if(!uvria_GFXPITCH_pPatternRTT)uvria_CResourceManager_CreateRenderToTexture(&uvria_GFXPITCH_pPatternRTT,0x8363,512,1024,1,-1,1);
    uvria_XGSMutex_Lock(&uvria_CContext_s_tRenderMutex);
    uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_GFXPITCH_pPatternRTT,false);
    uvria_XGSClear(true,0xff6bff80,true,false,0);
    uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();uvria_glDisable(0xb44);
    uvria_CGfxPitch_RenderPattern(uvria_pitch_padroes[padrao].padrao);
    uvria_CGfxShadow_StadiumShadowRender();uvria_CGfxPitch_RenderWear(desgaste);
    uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();
    uvria_GFXPITCH_pPatternTex=uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_GFXPITCH_pPatternRTT,false,false,false);
    uvria_XGSMutex_Unlock(&uvria_CContext_s_tRenderMutex);
}
