/* Registro local das conquistas observadas na partida. */
#include "uvria_CGameFeats.h"
UVRIA_JOGO(_ZTV10CGameFeats) extern const void *const uvria_vt_CGameFeats[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *dados);
typedef struct { uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)], lado, desconhecido_863d[0x8a40-0x863d + UVRIA_PONTEIROS(19)]; int equipe; uint8_t desconhecido_8a44[0x919c-0x8a44 + UVRIA_PONTEIROS(12)]; int tempo; } uvria_TGame_conquistas;
typedef struct { const void *vt; } uvria_CProfileFeats_conquistas;
typedef struct { uint8_t desconhecido_0[0x11ec + UVRIA_PONTEIROS(3)]; uvria_CProfileFeats_conquistas conquistas; } uvria_Perfil_conquistas;
UVRIA_LAYOUT32(uvria_TGame_conquistas, tempo, 0x919c);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(tGame) extern uvria_TGame_conquistas uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_conquistas uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uvria_CProfileFeats_conquistas *conquistas, int feito, bool completo, bool avisa);
/* _ZN10CGameFeatsC1Ev @00310f7c */
uvria_CGameFeats *uvria_CGameFeats_cria(uvria_CGameFeats *este)
{
    este->vt = (const uvria_CGameFeats_vt *)(uvria_vt_CGameFeats + 2);
    return este;
}
/* _ZN10CGameFeatsD2Ev @00310fa0 */
uvria_CGameFeats *uvria_CGameFeats_destroi(uvria_CGameFeats *este)
{
    return este;
}
/* _ZN10CGameFeatsD0Ev @00310fa4 */
void uvria_CGameFeats_destroi_e_apaga(uvria_CGameFeats *este)
{
    uvria_apaga(este);
}
/* _ZN10CGameFeats20ProcessOpenPlayFeatsEv @003113b4
*/
void uvria_CGameFeats_ProcessOpenPlayFeats(void)
{
    if (!uvria_XNET_bAreLinked && uvria_tGame.tempo == 720 && uvria_tGame.equipe == uvria_tGame.lado)
        uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, 3, true, true);
}
/* _ZN10CGameFeats18ResetFeatsCompleteEv @003121e0 */
void uvria_CGameFeats_ResetFeatsComplete(uvria_CGameFeats *este)
{
    for (int i = 0; i < 30; ++i) este->concluidas[i] = 0;
}
/* _ZN10CGameFeats15GetFeatCompleteEi @00312328
*/
uint8_t uvria_CGameFeats_GetFeatComplete(const uvria_CGameFeats *este, int indice)
{
    return este->concluidas[indice];
}
