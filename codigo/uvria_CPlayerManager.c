/* Lógica por jogador e afastamento de adversários próximos. */
#include "uvria_CPlayer.h"
typedef struct {
 uint8_t desconhecido_0[4]; int total;
 uint8_t desconhecido_8[0x1e80-8 + UVRIA_PONTEIROS(35)]; int distancias[22][26];
 uint8_t desconhecido_2770[0x4a30-0x2770 + UVRIA_PONTEIROS(6)]; uvria_CPlayer jogadores[33];
} uvria_TGame_manager;
UVRIA_LAYOUT32(uvria_TGame_manager, distancias, 0x1e80);
UVRIA_LAYOUT32(uvria_TGame_manager, jogadores, 0x4a30);
UVRIA_JOGO(tGame) extern uvria_TGame_manager uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer11UpdateLogicEv) extern void uvria_CPlayer_UpdateLogic(uvria_CPlayer *este);
UVRIA_JOGO(_ZN7CPlayer10CheckAvoidEP6TPointii) extern void uvria_CPlayer_CheckAvoid(uvria_CPlayer *este, uvria_TPoint *onde, int distancia, int velocidade);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_CPlayer *este);
/* _ZN14CPlayerManager15ResetSprintRateEv @002c7130
*/
void uvria_CPlayerManager_ResetSprintRate(void)
{
 for(int i=0; i<uvria_tGame.total; ++i) uvria_tGame.jogadores[i].desconhecido_f8=540;
}
/* _ZN14CPlayerManager18UpdatePlayersLogicEv @002c7194
*/
void uvria_CPlayerManager_UpdatePlayersLogic(void)
{
 for(int i=0; i<uvria_tGame.total; ++i) uvria_CPlayer_UpdateLogic(&uvria_tGame.jogadores[i]);
}
/* _ZN14CPlayerManager12AvoidPlayersEv @002c7610
*/
void uvria_CPlayerManager_AvoidPlayers(void)
{
 for(int i=0; i<22; ++i) {
    int j = i + 1;
    do {
        if (uvria_tGame.distancias[i][j-i-1] < 2304) {
            uvria_CPlayer *a = &uvria_tGame.jogadores[i];
            uvria_CPlayer *b = &uvria_tGame.jogadores[j];
            uvria_CPlayer_CheckAvoid(a, (uvria_TPoint *)&b->posicao, 0xc000, 0x800);
            uvria_CPlayer_CheckAvoid(b, (uvria_TPoint *)&a->posicao, 0xc000, 0x800);
            break;
        }
        ++j;
    } while (j < 23);
 }
}
/* _ZN14CPlayerManager21PositionPlayersAtDestEv @002c7c78
*/
void uvria_CPlayerManager_PositionPlayersAtDest(void)
{
 for(int i=0; i<uvria_tGame.total; ++i)
    if (uvria_tGame.jogadores[i].desconhecido_2d<11) uvria_CPlayer_SetPosDest(&uvria_tGame.jogadores[i]);
}
