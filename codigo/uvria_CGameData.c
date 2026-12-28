/* Quem faz cada papel no time da partida: capitão, cobradores... */
#include "uvria_CTeam.h"

enum { UVRIA_PAPEIS = 5, UVRIA_TITULARES = 11, UVRIA_EXPULSO = 2 };
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_TGame_papeis;
UVRIA_LAYOUT32(uvria_TGame_papeis, times[0].papeis, 0x2934);
UVRIA_LAYOUT32(uvria_TGame_papeis, times[0].jogadores, 0x392c);

UVRIA_JOGO(tGame) extern uvria_TGame_papeis uvria_tGame;

static bool em_campo(const uvria_TPlayerInfo *jogador)
{
    return jogador->desconhecido_6c[2] < UVRIA_EXPULSO;
}
static uint32_t dono_do_papel(int32_t time, uint32_t papel)
{
    return papel < UVRIA_PAPEIS ? (uint32_t)uvria_tGame.times[time].papeis[papel] : 0;
}

/* _ZN9CGameData15GetRolePlayerIDEi7TTDRole @00316ed4
*/
uint32_t uvria_CGameData_GetRolePlayerID(int32_t time, uint32_t papel)
{
    return dono_do_papel(time, papel);
}

/* _ZN9CGameData18GetRolePlayerIndexEi7TTDRole @00316fc4 : sem o dono em campo, o papel vai para o último titular que não foi expulso
*/
int32_t uvria_CGameData_GetRolePlayerIndex(int32_t time, uint32_t papel)
{
    uint32_t id = dono_do_papel(time, papel);
    const uvria_TPlayerInfo *jogadores = uvria_tGame.times[time].jogadores;
    for (int32_t i = 0; i < UVRIA_TITULARES; i++) if (jogadores[i].id == id && em_campo(&jogadores[i])) return i;
    for (int32_t i = UVRIA_TITULARES - 1; i > 0; i--) if (em_campo(&jogadores[i])) return i;
    return 0;
}
