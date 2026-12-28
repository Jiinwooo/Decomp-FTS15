/* Libera as duas equipes em ordem inversa à construção. */
#include "uvria_TGame.h"
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *time);
/* _ZN5TGameD2Ev @00157140 */
uvria_TGame *uvria_TGame_destroi(uvria_TGame *este)
{
    uvria_CTeam_destroi(&este->times[1]);
    uvria_CTeam_destroi(&este->times[0]);
    return este;
}
