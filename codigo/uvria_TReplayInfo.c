/* Libera as duas equipes em ordem inversa à construção. */
#include "uvria_TReplayInfo.h"
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *time);
/* _ZN11TReplayInfoD2Ev @0031dadc */
uvria_TReplayInfo *uvria_TReplayInfo_destroi(uvria_TReplayInfo *este)
{
    uvria_CTeam_destroi(&este->times[1]);
    uvria_CTeam_destroi(&este->times[0]);
    return este;
}
