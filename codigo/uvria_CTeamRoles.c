/* Distribuição de funções de bola parada e liderança entre os jogadores. */
#include "uvria_CTeamRoles.h"
#include "uvria_CTeamLineup.h"
typedef struct { uint8_t dados[2]; uint16_t funcoes; } uvria_DadosPapeis;
typedef struct { int time, total; uvria_DadosPapeis jogadores[32]; int ids[32]; } uvria_TTeamPlayerLink_papeis;
UVRIA_LAYOUT32(uvria_TTeamPlayerLink_papeis, ids, 0x88);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int uvria_CTeamLineup_GetID(const uvria_CTeamLineup *escala, int lugar);

static void limpa_papeis(uvria_CTeamRoles *este)
{
    for (int p = 0; p < 5; ++p) este->responsaveis[p] = -1;
}
/* _ZN10CTeamRolesC1Ev @003167f8 */
uvria_CTeamRoles *uvria_CTeamRoles_cria(uvria_CTeamRoles *este)
{
    limpa_papeis(este);
    return este;
}
/* _ZN10CTeamRolesD1Ev @00316810 */
uvria_CTeamRoles *uvria_CTeamRoles_destroi(uvria_CTeamRoles *este)
{
    return este;
}
/* _ZN10CTeamRoles11SetDefaultsEP15TTeamPlayerLink @00316814
*/
void uvria_CTeamRoles_SetDefaults(uvria_CTeamRoles *este, const uvria_TTeamPlayerLink_papeis *time)
{
    limpa_papeis(este);
    for (int i = 0; i < time->total; ++i) {
        unsigned papeis = time->jogadores[i].funcoes;
        for (int p = 0; p < 5; ++p)
            if (papeis & (2u << p)) este->responsaveis[p] = (int16_t)time->ids[i];
    }
}
/* _ZN10CTeamRoles13SetPlayerRoleE12ETeamManRolei @003168a4
*/
void uvria_CTeamRoles_SetPlayerRole(uvria_CTeamRoles *este, int papel, int jogador)
{
    este->responsaveis[papel] = (int16_t)jogador;
}
/* _ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole @003168b0
*/
int uvria_CTeamRoles_GetPlayerRole(const uvria_CTeamRoles *este, int papel)
{
    return este->responsaveis[papel];
}
/* _ZN10CTeamRoles4SwapEii @00316c48
*/
void uvria_CTeamRoles_Swap(uvria_CTeamRoles *este, int a, int b)
{
    for (int p = 0; p < 5; ++p) {
        if (este->responsaveis[p] == a) este->responsaveis[p] = b;
        else if (este->responsaveis[p] == b) este->responsaveis[p] = a;
    }
}
/* _ZN10CTeamRoles12RemovePlayerEiP11CTeamLineup @00316cdc
*/
void uvria_CTeamRoles_RemovePlayer(uvria_CTeamRoles *este, int jogador, const uvria_CTeamLineup *escala)
{
    for (int p = 0; p < 5; ++p)
        if (este->responsaveis[p] == jogador) este->responsaveis[p] = uvria_CTeamLineup_GetID(escala, 7);
}
