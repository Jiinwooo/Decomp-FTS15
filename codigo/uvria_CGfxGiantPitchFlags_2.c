/* Bandeiras gigantes da apresentação do estádio. */
#include "uvria_CXGSVertexList.h"
typedef struct {
    void *ato;int total_sequencias;int16_t inicio,duracao;uint8_t desconhecido_c[4];
    void *sequencias,*objetos[33],*atores;
    uint8_t desconhecido_9c[0x20 + UVRIA_PONTEIROS(2)];uint8_t flags;
} uvria_CenaBandeira_2;
typedef void (*uvria_MaterialBandeira_2)(const void *,int,void **,void *);
UVRIA_LAYOUT32(uvria_CenaBandeira_2,flags,0xbc);
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags15ms_bInitialisedE) extern bool uvria_CGfxGiantPitchFlags_ms_bInitialised;
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags18ms_pHomeVertexListE) extern uvria_CXGSVertexList *uvria_CGfxGiantPitchFlags_ms_pHomeVertexList;
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags18ms_pAwayVertexListE) extern uvria_CXGSVertexList *uvria_CGfxGiantPitchFlags_ms_pAwayVertexList;
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CenaBandeira_2 *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEj) extern void uvria_CXGSLighting_Disable_luz(unsigned);
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_Z23MakeTranslationMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32(float,float,float);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags24GiantPitchFlagMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxGiantPitchFlags_GiantPitchFlagMaterialCB(const void *,int,void **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_MaterialBandeira_2,void *,void *,void *);
/* _ZN19CGfxGiantPitchFlags6RenderEv @0016bde8
 * Prova Clang com callbacks e listas sintéticas observa contexto true
 * para casa e false para fora; mutante casa=false reprova.
*/
void uvria_CGfxGiantPitchFlags_Render(void){
    if(!uvria_CGfxGiantPitchFlags_ms_bInitialised)return;
    uvria_CenaBandeira_2 *c=uvria_NIS_GetCurrentScene();
    if(!c||!(c->flags&4))return;
    uvria_CXGSLighting_Disable_luz(0);uvria_CXGSLighting_Disable_luz(1);uvria_CXGSLighting_Disable_luz(2);uvria_CXGSLighting_Flush();
    bool casa=true;
    uvria_CXGSVertexList *v=uvria_CGfxGiantPitchFlags_ms_pHomeVertexList;
    uvria_CXGSMatrix32 m=uvria_matriz_identidade;
    m=uvria_MakeTranslationMatrix32(0,0.059f,10.0f);
    uvria_CXGSMatrix32 rot=uvria_MakeYRotationMatrix32(-1.5707963705062866f);
    uvria_MatrixMultiply32(&m,&m,&rot);
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxGiantPitchFlags_GiantPitchFlagMaterialCB,NULL,NULL,&casa);
    v->vt->InsertIntoDisplayList(v,NULL,0,&m);
    v=uvria_CGfxGiantPitchFlags_ms_pAwayVertexList;
    casa=false;
    m=uvria_matriz_identidade;
    m=uvria_MakeTranslationMatrix32(0,0.059f,-10.0f);
    rot=uvria_MakeYRotationMatrix32(-1.5707963705062866f);
    uvria_MatrixMultiply32(&m,&m,&rot);
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxGiantPitchFlags_GiantPitchFlagMaterialCB,NULL,NULL,&casa);
    v->vt->InsertIntoDisplayList(v,NULL,0,&m);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}
