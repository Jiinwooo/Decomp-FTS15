/* Restaura os titulares depois das substituições temporárias da apresentação. */
#include "uvria_CGfxFakePlayer.h"
typedef struct {
    uint8_t desconhecido_0[0x88 + UVRIA_PONTEIROS(31)];
    int32_t indice_titular;
} uvria_CGfxCharacter_reserva;
typedef struct {
    uint8_t inicio_do_item[0x18];
    uint8_t desconhecido_0[0x10d4];
    uvria_TPlayerInfo *jogadores;
    uint8_t desconhecido_10d8[0x8 + UVRIA_PONTEIROS(2)];
} uvria_Time_reserva;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_Time_reserva times[2];
} uvria_TGame_reserva;
UVRIA_LAYOUT32(uvria_CGfxCharacter_reserva, indice_titular, 0x88);
UVRIA_LAYOUT32(uvria_TGame_reserva, times[0].jogadores, 0x392c);
UVRIA_LAYOUT32(uvria_TGame_reserva, times[1].jogadores, 0x4a24);
UVRIA_JOGO(tGame) extern uvria_TGame_reserva uvria_tGame;
UVRIA_JOGO(_ZN14CGfxFakePlayer7ms_bSetE) extern uint8_t uvria_CGfxFakePlayer_ativos[3];
UVRIA_JOGO(_ZN14CGfxFakePlayer15ms_tFakePlayersE) extern uvria_TFakePlayers uvria_CGfxFakePlayer_trocas[3];
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_CGfxCharacter_reserva *uvria_placar_jogadores[33];
UVRIA_JOGO(_ZN13CGfxCharacter17SetPlayerIsKeeperEb) extern void uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_CGfxCharacter_reserva *, bool goleiro);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_CGfxCharacter_reserva *, uvria_TPlayerInfo *ficha, bool substituto, int32_t time);

static void restaura(int32_t vaga)
{
    if (!uvria_CGfxFakePlayer_ativos[vaga]) return;
    uvria_TFakePlayers *troca = &uvria_CGfxFakePlayer_trocas[vaga];
    int32_t titular = troca->titular;
    int32_t indice = troca->time * 11 + titular;
    uvria_TPlayerInfo *ficha = &uvria_tGame.times[troca->time].jogadores[titular];
    uvria_placar_jogadores[indice]->indice_titular = indice;
    uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_placar_jogadores[indice], indice == 0);
    uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[indice], ficha, false, troca->time);
    uvria_CGfxFakePlayer_ativos[vaga] = 0;
}

/* _ZN14CGfxFakePlayer12ResetPlayersEi @0018222c
*/
void uvria_CGfxFakePlayer_ResetPlayers(int32_t vaga)
{
    restaura(vaga);
}

/* _ZN14CGfxFakePlayer15ResetAllPlayersEv @001822f4
*/
void uvria_CGfxFakePlayer_ResetAllPlayers(void)
{
    restaura(0);
    restaura(1);
    restaura(2);
}
