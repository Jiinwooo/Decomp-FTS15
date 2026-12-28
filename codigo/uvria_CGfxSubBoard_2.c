/* Liberação das cinco texturas sintéticas do placar de substituição. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN12CGfxSubBoard10ms_iTexIDsE) extern int uvria_CGfxSubBoard_ms_iTexIDs[5];
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
/* _ZN12CGfxSubBoard12FreeTexturesEv @0018c644
*/
void uvria_CGfxSubBoard_FreeTextures(void)
{
    for(int i=0;i<5;i++)if(uvria_CGfxSubBoard_ms_iTexIDs[i]>=0){
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CGfxSubBoard_ms_iTexIDs[i],false);
        uvria_CGfxSubBoard_ms_iTexIDs[i]=-1;
    }
}
