/* Põe um reserva no lugar de um titular só na apresentação. */
#include "uvria_CGfxFakePlayer.h"
typedef struct {
    uint8_t desconhecido_0[0x88 + UVRIA_PONTEIROS(31)];
    int32_t indice_titular;
} uvria_CGfxCharacter_reserva;
typedef struct { uint8_t primeira, segunda, terceira; } uvria_VagasFalsas_3;
typedef struct { uint8_t desconhecido_0[0x56], atualizar_visual, desconhecido_57[0x1d]; } uvria_FichaReserva_3;
typedef struct {
    uint8_t inicio_do_item[0x18];
    uint8_t desconhecido_0[0x10d4];
    uvria_FichaReserva_3 *jogadores;
    uint8_t desconhecido_10d8[0x8 + UVRIA_PONTEIROS(2)];
} uvria_TimeReserva_3;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_TimeReserva_3 times[2];
} uvria_TGameReserva_3;
UVRIA_TAMANHO_FIXO(uvria_FichaReserva_3, 0x74);
UVRIA_LAYOUT32(uvria_CGfxCharacter_reserva, indice_titular, 0x88);
UVRIA_LAYOUT32(uvria_TGameReserva_3, times[0].jogadores, 0x392c);
UVRIA_LAYOUT32(uvria_TGameReserva_3, times[1].jogadores, 0x4a24);
UVRIA_JOGO(tGame) extern uvria_TGameReserva_3 uvria_tGame;
UVRIA_JOGO(_ZN14CGfxFakePlayer7ms_bSetE) extern uvria_VagasFalsas_3 uvria_CGfxFakePlayer_ativos;
UVRIA_JOGO(_ZN14CGfxFakePlayer15ms_tFakePlayersE) extern uvria_TFakePlayers uvria_CGfxFakePlayer_trocas[3];
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_CGfxCharacter_reserva *uvria_placar_jogadores[33];
UVRIA_JOGO(_ZN13CGfxCharacter17SetPlayerIsKeeperEb) extern void uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_CGfxCharacter_reserva *este, bool goleiro);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_CGfxCharacter_reserva *este, uvria_FichaReserva_3 *ficha, bool substituto, int32_t time);

/* _ZN14CGfxFakePlayer10SetPlayersERNS_12TFakePlayersE @001820b0
 * : defeito da original: com as três vagas ocupadas a vaga é -1 e ela grava antes do começo das duas tabelas. A prova deixa a terceira vaga sempre livre, porque ali não há objeto do jogo.
*/
int32_t uvria_CGfxFakePlayer_SetPlayers(const uvria_TFakePlayers *troca)
{
    uint8_t *ativos = &uvria_CGfxFakePlayer_ativos.primeira;
    int32_t vaga = !uvria_CGfxFakePlayer_ativos.primeira ? 0 : !uvria_CGfxFakePlayer_ativos.segunda ? 1 : !uvria_CGfxFakePlayer_ativos.terceira ? 2 : -1;
    uvria_CGfxFakePlayer_trocas[vaga] = *troca;
    int32_t indice = troca->time * 11 + troca->titular;
    uvria_FichaReserva_3 *ficha = &uvria_tGame.times[troca->time].jogadores[troca->substituto];
    bool goleiro = troca->goleiro != 0;
    if (goleiro) {
        uvria_placar_jogadores[indice]->indice_titular = 0;
        ficha->atualizar_visual = 2;
    }
    uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_placar_jogadores[indice], goleiro);
    uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[indice], ficha, true, troca->time);
    if (troca->goleiro) uvria_placar_jogadores[indice]->indice_titular = indice;
    ativos[vaga] = 1;
    return vaga;
}
