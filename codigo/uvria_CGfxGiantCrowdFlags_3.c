/* Bandeirões da torcida: desenho durante a entrada dos times. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
typedef struct { uint32_t desconhecido_0; float escala; uint8_t desconhecido_08[0x40]; uvria_CXGSMatrix32 local, estadio; uvria_CXGSVector32 posicao; uint8_t desconhecido_d4[12]; } uvria_Bandeirao_3;
UVRIA_LAYOUT_FIXO(uvria_Bandeirao_3, posicao, 0xc8);
UVRIA_TAMANHO_FIXO(uvria_Bandeirao_3, 0xe0);
typedef struct { uint8_t desconhecido_00[0xbc + UVRIA_PONTEIROS(38)]; uint8_t marcas; } uvria_CenaBandeirao_3;
#define UVRIA_CENA_COM_BANDEIRA 0x40

UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags15ms_bInitialisedE) extern uint8_t uvria_bandeiras_iniciadas;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags11ms_iVLInUseE) extern int32_t uvria_bandeiras_malha_em_uso;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags15ms_pVertexListsE) extern uvria_CXGSVertexList *uvria_vertices_bandeira[2];
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags17ms_pFlagIndexListE) extern void *uvria_indices_bandeira;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags11ms_pHomeTexE) extern uvria_CXGSTexture *uvria_bandeira_da_casa;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags11ms_pAwayTexE) extern uvria_CXGSTexture *uvria_bandeira_de_fora;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags22ms_iHomeGiantFlagCountE) extern int32_t uvria_bandeiras_da_casa;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags18ms_iGiantFlagCountE) extern int32_t uvria_total_bandeiras;
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags13ms_tFlagsInfoE) extern uvria_Bandeirao_3 uvria_bandeiroes[15];
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CenaBandeirao_3 *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *, void *, void *, void *);
UVRIA_JOGO(_ZN14CXGSVertexList7PrepareEv) extern void uvria_CXGSVertexList_Prepare(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList11SetMaterialEi) extern void uvria_CXGSVertexList_SetMaterial(uvria_CXGSVertexList *este, int material);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int, uvria_CXGSTexture *);
UVRIA_JOGO(_Z23MakeTranslationMatrix32RK12CXGSVector32) extern uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32_vetor(const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_Z17MakeScaleMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32(float largura);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN14CXGSVertexList31InsertIntoDisplayListNoSettingsEP13CXGSIndexListP12CXGSMatrix32) extern bool uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_matriz(uvria_CXGSVertexList *este, void *lista, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN14CXGSVertexList6FinishEv) extern void uvria_CXGSVertexList_Finish(uvria_CXGSVertexList *este);

static void desenha_bandeirao(uvria_Bandeirao_3 *bandeira)
{
    uvria_CXGSMatrix32 lugar = uvria_MakeTranslationMatrix32_vetor(&bandeira->posicao), tamanho = uvria_MakeScaleMatrix32(bandeira->escala), matriz;
    uvria_MatrixMultiply32(&bandeira->local, &lugar, &tamanho);
    uvria_MatrixMultiply32(&matriz, &bandeira->local, &bandeira->estadio);
    uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_matriz(uvria_vertices_bandeira[uvria_bandeiras_malha_em_uso], uvria_indices_bandeira, &matriz);
}

/* _ZN19CGfxGiantCrowdFlags6RenderEv @0016b86c
*/
void uvria_CGfxGiantCrowdFlags_Render(void)
{
    if (!uvria_bandeiras_iniciadas) return;
    const uvria_CenaBandeirao_3 *cena = uvria_NIS_GetCurrentScene();
    if (!cena || !(cena->marcas & UVRIA_CENA_COM_BANDEIRA)) return;
    uvria_CXGSMatLib_SetCallbacks(NULL, NULL, NULL, NULL);
    uvria_CXGSVertexList_Prepare(uvria_vertices_bandeira[uvria_bandeiras_malha_em_uso]);
    uvria_CXGSVertexList_SetMaterial(uvria_vertices_bandeira[uvria_bandeiras_malha_em_uso], -1);
    uvria_XGSSetTexture(0, uvria_bandeira_da_casa);
    for (int32_t i = 0; i < uvria_bandeiras_da_casa; i++) desenha_bandeirao(&uvria_bandeiroes[i]);
    uvria_XGSSetTexture(0, uvria_bandeira_de_fora);
    for (int32_t i = uvria_bandeiras_da_casa; i < uvria_total_bandeiras; i++) desenha_bandeirao(&uvria_bandeiroes[i]);
    uvria_CXGSVertexList_Finish(uvria_vertices_bandeira[uvria_bandeiras_malha_em_uso]);
    uvria_CXGSMatLib_SetCallbacks(NULL, NULL, NULL, NULL);
    uvria_bandeiras_malha_em_uso = 1 - uvria_bandeiras_malha_em_uso;
}
