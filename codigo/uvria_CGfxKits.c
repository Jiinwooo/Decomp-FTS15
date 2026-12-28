/* Início/fim da preparação e liberação das quatro texturas auxiliares. */
#include "uvria_CGfxKits.h"
UVRIA_JOGO(_ZN8CGfxKits12BuildTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions) extern void uvria_CGfxKits_BuildTexture(int *,uvria_TexturasUniforme *,int,int,const uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN8CGfxKits17ms_tBuildKitSetupE) extern bool uvria_CGfxKits_ms_tBuildKitSetup;
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN8CGfxKits10GetTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions @001824f8 */
void uvria_CGfxKits_GetTexture(int *id,uvria_TexturasUniforme *time,int modelo,int tipo,const uvria_OpcoesTextura *opcoes)
{
    uvria_CGfxKits_BuildTexture(id,time,modelo,tipo,opcoes);
}

/* _ZN8CGfxKits13BeginBuildKitEi @001838e0 */
bool uvria_CGfxKits_BeginBuildKit(int tipo)
{
    (void)tipo; if(uvria_CGfxKits_ms_tBuildKitSetup) return true; uvria_CGfxKits_ms_tBuildKitSetup=true; return false;
}

/* _ZN8CGfxKits11EndBuildKitEv @00183928 */
void uvria_CGfxKits_EndBuildKit(void)
{
    if(uvria_CGfxKits_ms_tBuildKitSetup) uvria_CGfxKits_ms_tBuildKitSetup=false;
}

/* _ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures @00183964 */
void uvria_CGfxKits_FreeKitTeamTextures(uvria_TexturasUniforme *time)
{
    for(unsigned i=0;i<4;i++) if(time->texturas[i]){ uvria_apaga(uvria_CXGSTexture_destroi(time->texturas[i])); time->texturas[i]=NULL; }
}


