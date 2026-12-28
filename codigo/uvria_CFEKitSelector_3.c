/* Liberação do modelo e superfícies do seletor de uniformes. */
#include "uvria_CFEKitSelector.h"
typedef struct { uint8_t recursos[0x1c + UVRIA_PONTEIROS(5)]; } uvria_Texturas_time_3;
UVRIA_JOGO(_ZTV14CFEKitSelector) extern const void *const uvria_vt_CFEKitSelector[];
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(uvria_Modelo_uniforme *modelo);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(uvria_Alvo_uniforme *alvo);
UVRIA_JOGO(_ZN14CFEKitSelector18ReleaseKitTexturesEv) extern void uvria_CFEKitSelector_ReleaseKitTextures(uvria_CFEKitSelector *este);
UVRIA_JOGO(_ZN14CFEKitSelector23ms_tHomeTeamKitTexturesE) extern uvria_Texturas_time_3 uvria_CFEKitSelector_texturas_mandante;
UVRIA_JOGO(_ZN14CFEKitSelector23ms_tAwayTeamKitTexturesE) extern uvria_Texturas_time_3 uvria_CFEKitSelector_texturas_visitante;
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_Texturas_time_3 *texturas);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
/* _ZN14CFEKitSelectorD2Ev @001eece0 */
uvria_CFEKitSelector *uvria_CFEKitSelector_destroi(uvria_CFEKitSelector *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEKitSelector+2);
    este->times[0]=-1;
    este->times[1]=-1;
    if (este->modelo) {
        uvria_CModelManager_FreeModel(este->modelo);
        este->modelo=NULL;
    }
    if (este->alvos[0]) {
        uvria_CResourceManager_DeleteRenderToTexture(este->alvos[0]);
        este->alvos[0]=NULL;
    }
    if (este->alvos[1]) {
        uvria_CResourceManager_DeleteRenderToTexture(este->alvos[1]);
        este->alvos[1]=NULL;
    }
    uvria_CFEKitSelector_ReleaseKitTextures(este);
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFEKitSelector_texturas_mandante);
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFEKitSelector_texturas_visitante);
    uvria_CGfxKits_EndBuildKit();
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}
