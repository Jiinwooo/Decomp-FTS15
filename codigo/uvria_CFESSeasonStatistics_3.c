/* Encerramento dos quadros e dos textos de estatísticas da temporada. */
#include "uvria_CFESSeasonStatistics.h"
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN20CFESSeasonStatistics7m_pMenuE) extern uvria_CFEComponent *uvria_CFESSeasonStatistics_menu;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
/* _ZN20CFESSeasonStatistics4ExitEv @0025c700
*/
void uvria_CFESSeasonStatistics_Exit(uvria_CFESSeasonStatistics *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESSeasonStatistics_menu) {
        uvria_CFEComponent *menu=uvria_CFESSeasonStatistics_menu;
        menu->vt->destroi_e_apaga(menu);
        uvria_CFESSeasonStatistics_menu=NULL;
    }
    if (este->textos) {
        for (int32_t i=0;i<este->total;i++) {
            if (este->textos[i]) {
                uvria_apaga_vetor(este->textos[i]);
                este->textos[i]=NULL;
            }
        }
        if (este->textos) uvria_apaga_vetor(este->textos);
        este->textos=NULL;
    }
    int32_t id=uvria_CSeason_GetSeasonID();
    int32_t total=(id==7 || id==8)?3:5;
    if (!este->quadros) return;
    for (int32_t i=0;i<total;i++) {
        uvria_CFEComponent *quadro=este->quadros[i];
        if (quadro) {
            quadro->vt->destroi_e_apaga(quadro);
            este->quadros[i]=NULL;
        }
    }
    if (este->quadros) uvria_apaga_vetor(este->quadros);
    este->quadros=NULL;
}
