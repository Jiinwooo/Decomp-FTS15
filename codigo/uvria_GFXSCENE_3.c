/* Luz da cena: noite com refletores, dia de sol e dia nublado. */
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { float x, y, z, w; } uvria_Cor4_3;
typedef struct {
    float desconhecido_00[4]; uvria_Cor4_3 difusa, brilho, direcao;     /* 0x10 */
    float desconhecido_40[8];
} uvria_LuzCena_3;
UVRIA_TAMANHO_FIXO(uvria_LuzCena_3, 0x60);
UVRIA_JOGO(GFXSCENE_cNightAmbient) extern uvria_Cor4_3 uvria_GFXSCENE_cNightAmbient;
UVRIA_JOGO(GFXSCENE_cDayAmbient) extern uvria_Cor4_3 uvria_GFXSCENE_cDayAmbient;
UVRIA_JOGO(GFXSCENE_cDayOvercastAmbient) extern uvria_Cor4_3 uvria_GFXSCENE_cDayOvercastAmbient;
UVRIA_JOGO(GFXSCENE_cNightDiffuse) extern uvria_Cor4_3 uvria_GFXSCENE_cNightDiffuse;
UVRIA_JOGO(GFXSCENE_cNightSpecular) extern uvria_Cor4_3 uvria_GFXSCENE_cNightSpecular;
UVRIA_JOGO(GFXSCENE_cDayDiffuse) extern uvria_Cor4_3 uvria_GFXSCENE_cDayDiffuse[2];
UVRIA_JOGO(GFXSCENE_cDaySpecular) extern uvria_Cor4_3 uvria_GFXSCENE_cDaySpecular[2];
UVRIA_JOGO(GFXSCENE_cDayOvercastDiffuse) extern uvria_Cor4_3 uvria_GFXSCENE_cDayOvercastDiffuse[2];
UVRIA_JOGO(GFXSCENE_cDayOvercastSpecular) extern uvria_Cor4_3 uvria_GFXSCENE_cDayOvercastSpecular[2];
UVRIA_JOGO(GFXSCENE_bDebugLightingEnabled) extern uint8_t uvria_GFXSCENE_bDebugLightingEnabled;
UVRIA_JOGO(GFXSCENE_vLightDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vLightDir;
UVRIA_JOGO(GFXSCENE_vNightPos) extern uvria_CXGSVector32 uvria_GFXSCENE_vNightPos;
UVRIA_JOGO(GFXSCENE_vSimpleLightingDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vSimpleLightingDir;
UVRIA_JOGO(GFXSCENE_vSimpleLightingParams) extern uvria_CXGSVector32 uvria_GFXSCENE_vSimpleLightingParams;
UVRIA_JOGO(g_vGlobalAmbient) extern uvria_Cor4_3 uvria_g_vGlobalAmbient;
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_LuzCena_3 uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern unsigned uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN10CXGSMatLib15SetCurrentSceneEi) extern void uvria_CXGSMatLib_SetCurrentScene(int cena);
UVRIA_JOGO(_ZN10CXGSMatLib18ApplySceneSettingsEv) extern void uvria_CXGSMatLib_ApplySceneSettings(void);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Cor4_3 *valor, uint32_t quantos);
enum { UVRIA_CENA_PADRAO, UVRIA_CENA_SOL, UVRIA_CENA_NOITE, UVRIA_CENA_NUBLADA };

static void cores(const uvria_Cor4_3 *ambiente, uvria_Cor4_3 difusa0, uvria_Cor4_3 brilho0, uvria_Cor4_3 difusa1, uvria_Cor4_3 brilho1)
{                                                   /* só com a luz de teste ligada; a opacidade do ambiente não muda */
    uvria_g_vGlobalAmbient.x = ambiente->x;
    uvria_g_vGlobalAmbient.y = ambiente->y;
    uvria_g_vGlobalAmbient.z = ambiente->z;
    uvria_XGSSetShaderConstant(0x1d, &uvria_g_vGlobalAmbient, 1);
    uvria_CXGSLighting_ms_tLights[0].difusa = difusa0;
    uvria_CXGSLighting_ms_tLights[0].brilho = brilho0;
    uvria_CXGSLighting_ms_tLights[1].difusa = difusa1;
    uvria_CXGSLighting_ms_tLights[1].brilho = brilho1;
}
static void direcoes(float x0, float y0, float z0, float x1, float y1, float z1)
{
    uvria_CXGSLighting_ms_tLights[0].direcao = (uvria_Cor4_3){x0, y0, z0, 1.0f};
    uvria_CXGSLighting_ms_tLights[1].direcao = (uvria_Cor4_3){x1, y1, z1, 1.0f};
    uvria_CXGSLighting_ms_uDirtyLights |= 3;
}
static void noite(bool teste)
{
    uvria_CXGSMatLib_SetCurrentScene(UVRIA_CENA_NOITE);
    if (teste) cores(&uvria_GFXSCENE_cNightAmbient, uvria_GFXSCENE_cNightDiffuse, uvria_GFXSCENE_cNightSpecular, uvria_GFXSCENE_cNightDiffuse, uvria_GFXSCENE_cNightSpecular);
    uvria_GFXSCENE_vLightDir = (uvria_CXGSVector32){-60.0f, 70.0f, -80.0f};
    uvria_CXGSVector32 p = uvria_GFXSCENE_vNightPos;
    direcoes(p.x, p.y, p.z, -p.x, p.y, -p.z);
    uvria_GFXSCENE_vSimpleLightingDir = (uvria_CXGSVector32){0.0f, -1.0f, 0.0f};
    uvria_GFXSCENE_vSimpleLightingParams = (uvria_CXGSVector32){0.5f, -0.2f, 0.65f};
}
static void dia(bool teste)
{
    bool nublado = uvria_CMatchSetup_ms_tInfo.clima != UVRIA_CLIMA_SOL;
    uvria_CXGSMatLib_SetCurrentScene(nublado ? UVRIA_CENA_NUBLADA : UVRIA_CENA_SOL);
    if (teste) {
        const uvria_Cor4_3 *difusa = nublado ? uvria_GFXSCENE_cDayOvercastDiffuse : uvria_GFXSCENE_cDayDiffuse;
        const uvria_Cor4_3 *brilho = nublado ? uvria_GFXSCENE_cDayOvercastSpecular : uvria_GFXSCENE_cDaySpecular;
        cores(nublado ? &uvria_GFXSCENE_cDayOvercastAmbient : &uvria_GFXSCENE_cDayAmbient, difusa[0], brilho[0], difusa[1], brilho[1]);
    }
    const float *sol = uvria_CMatchSetup_ms_tInfo.sol;
    uvria_CXGSVector32 d = {sol[0], sol[1], sol[2]};
    uvria_GFXSCENE_vLightDir = d;
    direcoes(-d.x, -d.y, -d.z, d.x, d.y, d.z);
    float tamanho = d.x * d.x + d.y * d.y + d.z * d.z;
    if (tamanho > 0.001f) {
        float inverso = 1.0f / sqrtf(tamanho);
        uvria_GFXSCENE_vSimpleLightingDir = (uvria_CXGSVector32){inverso * d.x, inverso * d.y, inverso * d.z};
    } else uvria_GFXSCENE_vSimpleLightingDir = (uvria_CXGSVector32){0.0f, -1.0f, 0.0f};
    uvria_GFXSCENE_vSimpleLightingParams = uvria_CMatchSetup_ms_tInfo.clima != UVRIA_CLIMA_SOL ? (uvria_CXGSVector32){0.4f, -0.2f, 0.7f} : (uvria_CXGSVector32){0.5f, -0.25f, 0.8f};
}

/* _Z14GFXSCENE_Applyb @0018a1c8
*/
void uvria_GFXSCENE_Apply(bool atualiza)
{
    bool teste = uvria_GFXSCENE_bDebugLightingEnabled != 0;
    if (!atualiza) uvria_CXGSMatLib_SetCurrentScene(UVRIA_CENA_PADRAO);
    else if (uvria_CMatchSetup_ms_tInfo.refletores) noite(teste);
    else dia(teste);
    uvria_CXGSMatLib_ApplySceneSettings();
}
