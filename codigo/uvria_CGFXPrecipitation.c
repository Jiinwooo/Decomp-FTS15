#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN17CGFXPrecipitation15s_eTypeForLevelE) extern int uvria_CGFXPrecipitation_s_eTypeForLevel;
UVRIA_JOGO(_ZN17CGFXPrecipitation15Particle_RenderEv) extern void uvria_CGFXPrecipitation_Particle_Render(void);

/* _ZN17CGFXPrecipitation6RenderEv @001767c4 */
void uvria_CGFXPrecipitation_Render(void)
{
    if(uvria_CGFXPrecipitation_s_eTypeForLevel!=0 && uvria_CGFXPrecipitation_s_eTypeForLevel!=3) uvria_CGFXPrecipitation_Particle_Render();
}


