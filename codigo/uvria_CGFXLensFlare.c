#include "uvria_CXGSVertexList.h"
typedef struct {int reservado,modo;uint8_t desconhecido_08[4220];int iluminacao;} uvria_InfoLensFlare;
UVRIA_LAYOUT32(uvria_InfoLensFlare,iluminacao,4228);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_InfoLensFlare uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(dado_007048e8) extern uvria_CXGSVertexList *uvria_lista_reflexos;
UVRIA_JOGO(_ZN13CGFXLensFlare17s_fLensFlareScaleE) extern float uvria_CGFXLensFlare_s_fLensFlareScale;
UVRIA_JOGO(_ZN13CGFXLensFlare12s_fIntensityE) extern float uvria_CGFXLensFlare_s_fIntensity;
UVRIA_JOGO(_ZN13CGFXLensFlare13s_fVisibilityE) extern float uvria_CGFXLensFlare_s_fVisibility;
UVRIA_JOGO(_ZN17CGFXPrecipitation10s_iWeatherE) extern int uvria_CGFXPrecipitation_s_iWeather;
UVRIA_JOGO(_ZN13CGFXLensFlare12RenderFlaresEv) extern void uvria_CGFXLensFlare_RenderFlares(void);

/* _ZN13CGFXLensFlare8ShutdownEv @0016f204 */
void uvria_CGFXLensFlare_Shutdown(void)
{
    if(uvria_lista_reflexos){uvria_lista_reflexos->vt->destroi_e_apaga(uvria_lista_reflexos);uvria_lista_reflexos=NULL;}
}

/* _ZN13CGFXLensFlare6RenderEv @0016f92c
*/
void uvria_CGFXLensFlare_Render(void)
{
    if(!uvria_lista_reflexos || uvria_CGFXLensFlare_s_fLensFlareScale<=0.0f) return;
    if(uvria_CMatchSetup_ms_tInfo.modo||uvria_CMatchSetup_ms_tInfo.iluminacao||uvria_CGFXPrecipitation_s_iWeather)return;
    if(uvria_CGFXLensFlare_s_fIntensity*uvria_CGFXLensFlare_s_fVisibility>1.0f/255.0f) uvria_CGFXLensFlare_RenderFlares();
}


