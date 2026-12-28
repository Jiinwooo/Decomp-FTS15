/* Registro e exibição das conquistas normais do jogo. */
#include "uvria_CMyProfile.h"
typedef struct {
    const void *vt;
    uint8_t desconhecido_4;
    bool completos[30];
    uint8_t desconhecido_23;
    uvria_letra ids[30][0x100];
} uvria_CGameFeats_2;
UVRIA_LAYOUT32(uvria_CGameFeats_2,completos,5);
UVRIA_LAYOUT32(uvria_CGameFeats_2,ids,0x24);
UVRIA_TAMANHO32(uvria_CGameFeats_2,0x3c24);
typedef struct {int32_t texto,desconhecido_4;uvria_letra id_google[0x80];} uvria_TFeito_2;
UVRIA_TAMANHO_FIXO(uvria_TFeito_2,0x108);
typedef struct {
    uint8_t desconhecido_0[0x1c];
    uvria_CProfileStats estatisticas;
    uvria_CProfileFeats conquistas;
    uvria_CProfileInput teclado;
    uint8_t desconhecido_8a6c[0x8c64-0x8a6c];
    int32_t notifica_conquistas;
} uvria_PerfilConquista_2;
UVRIA_LAYOUT32(uvria_PerfilConquista_2,notifica_conquistas,0x8c64);
UVRIA_JOGO(MP_bLoadingProfile) extern bool uvria_MP_bLoadingProfile;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilConquista_2 uvria_MP_cMyProfile;
UVRIA_JOGO(g_feats) extern uvria_TFeito_2 uvria_g_feats[30];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_ZN23CXGSDisplayAchievements14AddAchievementEPwiPc) extern void uvria_CXGSDisplayAchievements_AddAchievement(uvria_letra *titulo,int tempo,char *icone);
UVRIA_JOGO(_ZN20CXGSSocialNetworking22SetAchievementCompleteEibPKwi) extern void uvria_CXGSSocialNetworking_SetAchievementComplete(int32_t rede,bool completo,const uvria_letra *id,int32_t valor);

void uvria_CGameFeats_SetFeatComplete(uvria_CGameFeats_2 *este,int feito,bool completo)
{
    este->completos[feito]=completo;
    if(uvria_MP_bLoadingProfile||!completo)return;
    uvria_letra titulo[128];
    uvria_xstrcpy(titulo,uvria_FTSstring(uvria_g_feats[feito].texto));
    char icone[]="PKG:/Data/FE/ui/achievement_icon.png";
    uvria_CXGSDisplayAchievements_AddAchievement(titulo,130,icone);
    if(uvria_MP_cMyProfile.notifica_conquistas)
        uvria_CXGSSocialNetworking_SetAchievementComplete(8,true,uvria_g_feats[feito].id_google,-1);
}
