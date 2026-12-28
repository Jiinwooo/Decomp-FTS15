#include "uvria_CXGSModel.h"
#include "uvria_CXGSTextureManager.h"
typedef struct {uint8_t desconhecido_00[88 + UVRIA_PONTEIROS(1)]; char textura[64];} uvria_MaterialCeu;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager10SetTextureEii) extern void uvria_CXGSTextureManager_SetTexture(uvria_GestorTexturas *,int,int);
UVRIA_JOGO(_ZN7CGfxSky13ms_iTextureIDE) extern int uvria_ceu_id;
UVRIA_JOGO(_ZN7CGfxSky14ms_eSkyTextureE) extern int uvria_CGfxSky_ms_eSkyTexture;
UVRIA_JOGO(_ZN7CGfxSky15ms_sSkyTexturesE) extern const char *uvria_ceu_nomes[8];
UVRIA_JOGO(_ZN7CGfxSky12ms_pModelSkyE) extern uvria_CXGSModel *uvria_CGfxSky_ms_pModelSky;

/* _ZN7CGfxSky23PreloadMaterialCallbackEtP12CXGSMaterialPv @00178e88
*/
void uvria_CGfxSky_PreloadMaterialCallback(uint16_t id,uvria_MaterialCeu *material,void *contexto)
{
    (void)id; (void)contexto; uvria_CXGSTextureManager_SetTexture(uvria_XGS_pTex,0,uvria_ceu_id);
    strcpy(material->textura,uvria_ceu_nomes[uvria_CGfxSky_ms_eSkyTexture]);
}

/* _ZN7CGfxSky8ShutdownEv @00178f8c */
void uvria_CGfxSky_Shutdown(void)
{
    uvria_CGfxSky_ms_eSkyTexture=-1; if(uvria_CGfxSky_ms_pModelSky){uvria_CGfxSky_ms_pModelSky->vt->apaga(uvria_CGfxSky_ms_pModelSky); uvria_CGfxSky_ms_pModelSky=NULL;}
}


