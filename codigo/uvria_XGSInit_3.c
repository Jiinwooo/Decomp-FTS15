/* Prepara o sistema de shaders: zera as tabelas, junta os fragmentos de GLSL e põe as constantes no valor inicial. */
#include "uvria_ShaderUsuario.h"
#include "uvria_CFragmentManager.h"
typedef struct { uint32_t vertice[2], ponto[2]; } uvria_ConstantesUsadas_3;
typedef struct { float x, y, z, w; } uvria_Vetor4_3;
UVRIA_JOGO(g_bShadersInit) extern bool uvria_g_bShadersInit;
UVRIA_JOGO(g_iShaderHash) extern uint32_t uvria_g_iShaderHash[416];
UVRIA_JOGO(g_tShaderConstantFlags) extern uvria_ConstantesUsadas_3 uvria_g_tShaderConstantFlags[416];
UVRIA_JOGO(g_tUserShaders) extern uvria_ShaderUsuario uvria_g_tUserShaders[384];
UVRIA_JOGO(g_vGlobalAmbient) extern uvria_Vetor4_3 uvria_g_vGlobalAmbient;
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_Vetor4_3 uvria_g_vMaterialAmbient;
UVRIA_JOGO(g_pFragmentManager) extern uvria_GestorFragmentos *uvria_g_pFragmentManager;
UVRIA_JOGO(g_pPositionFragment) extern const uvria_FragmentoShader uvria_g_pPositionFragment;
UVRIA_JOGO(g_pPositionNoTransFragment) extern const uvria_FragmentoShader uvria_g_pPositionNoTransFragment;
UVRIA_JOGO(g_pPositionInstancingFragment) extern const uvria_FragmentoShader uvria_g_pPositionInstancingFragment;
UVRIA_JOGO(g_pStandardMaterialFragment) extern const uvria_FragmentoShader uvria_g_pStandardMaterialFragment;
UVRIA_JOGO(g_pStandardMaterialWithVtxColFragment) extern const uvria_FragmentoShader uvria_g_pStandardMaterialWithVtxColFragment;
UVRIA_JOGO(g_pSpecularMapFragment) extern const uvria_FragmentoShader uvria_g_pSpecularMapFragment;
UVRIA_JOGO(g_pPVPreLightHelperFragment) extern const uvria_FragmentoShader uvria_g_pPVPreLightHelperFragment;
UVRIA_JOGO(g_pPPPreLightHelperFragment) extern const uvria_FragmentoShader uvria_g_pPPPreLightHelperFragment;
UVRIA_JOGO(g_pBumpMapFragment) extern const uvria_FragmentoShader uvria_g_pBumpMapFragment;
UVRIA_JOGO(g_pPVOpenGLLightFragment) extern const uvria_FragmentoShader uvria_g_pPVOpenGLLightFragment;
UVRIA_JOGO(g_pPPOpenGLLightFragment) extern const uvria_FragmentoShader uvria_g_pPPOpenGLLightFragment;
UVRIA_JOGO(g_pPVNoLightFragment) extern const uvria_FragmentoShader uvria_g_pPVNoLightFragment;
UVRIA_JOGO(g_pPPNoLightFragment) extern const uvria_FragmentoShader uvria_g_pPPNoLightFragment;
UVRIA_JOGO(g_pAddSpecularFragment) extern const uvria_FragmentoShader uvria_g_pAddSpecularFragment;
UVRIA_JOGO(g_pEnvMap2DFragment) extern const uvria_FragmentoShader uvria_g_pEnvMap2DFragment;
UVRIA_JOGO(g_pEnvMap2DMaskedFragment) extern const uvria_FragmentoShader uvria_g_pEnvMap2DMaskedFragment;
UVRIA_JOGO(g_pEnvMap3DFragment) extern const uvria_FragmentoShader uvria_g_pEnvMap3DFragment;
UVRIA_JOGO(g_pTextureX1Fragment) extern const uvria_FragmentoShader uvria_g_pTextureX1Fragment;
UVRIA_JOGO(g_pTextureX2FragmentCoord0) extern const uvria_FragmentoShader uvria_g_pTextureX2FragmentCoord0;
UVRIA_JOGO(g_pTextureX2FragmentCoord1) extern const uvria_FragmentoShader uvria_g_pTextureX2FragmentCoord1;
UVRIA_JOGO(g_pLightMapFragmentCoord0) extern const uvria_FragmentoShader uvria_g_pLightMapFragmentCoord0;
UVRIA_JOGO(g_pLightMapFragmentCoord1) extern const uvria_FragmentoShader uvria_g_pLightMapFragmentCoord1;
UVRIA_JOGO(g_pEnvBumpMap2DFragment) extern const uvria_FragmentoShader uvria_g_pEnvBumpMap2DFragment;
UVRIA_JOGO(g_pTextureFuncAdditiveFragment) extern const uvria_FragmentoShader uvria_g_pTextureFuncAdditiveFragment;
UVRIA_JOGO(g_pTextureFuncSubtractiveFragment) extern const uvria_FragmentoShader uvria_g_pTextureFuncSubtractiveFragment;
UVRIA_JOGO(g_pTextureFuncReplaceFragment) extern const uvria_FragmentoShader uvria_g_pTextureFuncReplaceFragment;
UVRIA_JOGO(g_pTextureFuncModulateFragment) extern const uvria_FragmentoShader uvria_g_pTextureFuncModulateFragment;
UVRIA_JOGO(g_pColourDoubleFragment) extern const uvria_FragmentoShader uvria_g_pColourDoubleFragment;
UVRIA_JOGO(g_pMaterialBloomFragment) extern const uvria_FragmentoShader uvria_g_pMaterialBloomFragment;
UVRIA_JOGO(g_pFogFragment) extern const uvria_FragmentoShader uvria_g_pFogFragment;
UVRIA_JOGO(_Z22XGSInitShaderConstantsv) extern void uvria_XGSInitShaderConstants(void);
UVRIA_JOGO(_Z23XGSShaders_PlatformInitv) extern void uvria_XGSShaders_PlatformInit(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN16CFragmentManagerC2Ev) extern uvria_GestorFragmentos *uvria_CFragmentManager_cria(uvria_GestorFragmentos *este);
UVRIA_JOGO(_ZN16CFragmentManager11AddFragmentEPK15TShaderFragment) extern void uvria_CFragmentManager_AddFragment(uvria_GestorFragmentos *este, const uvria_FragmentoShader *fragmento);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Vetor4_3 *valor, uint32_t quantos);
enum { UVRIA_CONSTANTE_AMBIENTE_MATERIAL = 24, UVRIA_CONSTANTE_FONTE_MATERIAL = 28, UVRIA_CONSTANTE_AMBIENTE_GLOBAL = 29, UVRIA_CONSTANTE_COR_NEVOA = 30, UVRIA_CONSTANTE_NEVOA = 31 };

/* _Z14XGSInitShadersv @00387b2c
 * : o ambiente global é enviado duas vezes, como na original.
*/
void uvria_XGSInitShaders(void)
{
    static const uvria_FragmentoShader *const FRAGMENTOS[] = {
        &uvria_g_pPositionFragment,
        &uvria_g_pPositionNoTransFragment,
        &uvria_g_pPositionInstancingFragment,
        &uvria_g_pStandardMaterialFragment,
        &uvria_g_pStandardMaterialWithVtxColFragment,
        &uvria_g_pSpecularMapFragment,
        &uvria_g_pPVPreLightHelperFragment,
        &uvria_g_pPPPreLightHelperFragment,
        &uvria_g_pBumpMapFragment,
        &uvria_g_pPVOpenGLLightFragment,
        &uvria_g_pPPOpenGLLightFragment,
        &uvria_g_pPVNoLightFragment,
        &uvria_g_pPPNoLightFragment,
        &uvria_g_pAddSpecularFragment,
        &uvria_g_pEnvMap2DFragment,
        &uvria_g_pEnvMap2DMaskedFragment,
        &uvria_g_pEnvMap3DFragment,
        &uvria_g_pTextureX1Fragment,
        &uvria_g_pTextureX2FragmentCoord0,
        &uvria_g_pTextureX2FragmentCoord1,
        &uvria_g_pLightMapFragmentCoord0,
        &uvria_g_pLightMapFragmentCoord1,
        &uvria_g_pEnvBumpMap2DFragment,
        &uvria_g_pTextureFuncAdditiveFragment,
        &uvria_g_pTextureFuncSubtractiveFragment,
        &uvria_g_pTextureFuncReplaceFragment,
        &uvria_g_pTextureFuncModulateFragment,
        &uvria_g_pColourDoubleFragment,
        &uvria_g_pMaterialBloomFragment,
        &uvria_g_pFogFragment,
    };
    if (uvria_g_bShadersInit) return;
    memset(uvria_g_iShaderHash, 0, sizeof uvria_g_iShaderHash);
    memset(uvria_g_tShaderConstantFlags, 0, sizeof uvria_g_tShaderConstantFlags);
    memset(uvria_g_tUserShaders, 0, sizeof uvria_g_tUserShaders);
    uvria_g_tShaderConstantFlags[1].ponto[1] = 0x18;         /* os três shaders fixos que usam a matriz do olho */
    uvria_g_tShaderConstantFlags[2].ponto[1] = 0x38;
    uvria_g_tShaderConstantFlags[3].ponto[1] = 0x1c;
    uvria_XGSInitShaderConstants();
    uvria_XGSShaders_PlatformInit();
    uvria_g_pFragmentManager = uvria_CFragmentManager_cria(uvria_novo(sizeof(uvria_GestorFragmentos), 0, 0));
    for (uint32_t i = 0; i < sizeof FRAGMENTOS / sizeof *FRAGMENTOS; i++) uvria_CFragmentManager_AddFragment(uvria_g_pFragmentManager, FRAGMENTOS[i]);

    const uvria_Vetor4_3 nevoa = {0, 0.00218f, 100000.0f, 1.0f}, cor_nevoa = {1.0f, 0, 1.0f, 1.0f}, fonte = {0, 0, 0, 0};
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_NEVOA, &nevoa, 1);
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_COR_NEVOA, &cor_nevoa, 1);
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_FONTE_MATERIAL, &fonte, 1);
    uvria_g_vGlobalAmbient.w = 1.0f;
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_AMBIENTE_GLOBAL, &uvria_g_vGlobalAmbient, 1);
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_AMBIENTE_GLOBAL, &uvria_g_vGlobalAmbient, 1);
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_AMBIENTE_MATERIAL, &uvria_g_vMaterialAmbient, 1);
    uvria_g_bShadersInit = true;
}
