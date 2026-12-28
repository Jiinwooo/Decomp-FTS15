/* A ação de substituição simulada termina imediatamente. */
#include "uvria_CNISActionFakeSub.h"
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"
#include "uvria_CNISAct.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);

UVRIA_JOGO(_ZN10CNISActionD2Ev) extern uvria_CNISAction *uvria_CNISAction_destroi(uvria_CNISAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);


/* _ZN17CNISActionFakeSubD1Ev @002e4224 */
uvria_CNISActionFakeSub *uvria_CNISActionFakeSub_destroi(uvria_CNISActionFakeSub *este)
{
    return (uvria_CNISActionFakeSub *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN17CNISActionFakeSubD0Ev @002e4228 */
void uvria_CNISActionFakeSub_destroi_e_apaga(uvria_CNISActionFakeSub *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN17CNISActionFakeSub7ProcessEi @002e4388 */
int uvria_CNISActionFakeSub_Process(uvria_CNISActionFakeSub *este, int delta)
{
    (void)este;
    (void)delta;
    return 1;
}

typedef struct { int32_t time, entra, sai; bool goleiro; } uvria_TFakePlayers;
UVRIA_JOGO(_ZN17CNISActionFakeSub18ms_iSwapFakePlayerE) extern int8_t uvria_CNISActionFakeSub_ms_iSwapFakePlayer[3];
UVRIA_JOGO(_ZN14CGfxFakePlayer10SetPlayersERNS_12TFakePlayersE) extern int32_t uvria_CGfxFakePlayer_SetPlayers(const uvria_TFakePlayers *troca);
UVRIA_JOGO(_ZN14CGfxFakePlayer12ResetPlayersEi) extern void uvria_CGfxFakePlayer_ResetPlayers(int32_t vaga);
UVRIA_JOGO(_Z14NISTEST_Activev) extern bool uvria_NISTEST_Active(void);
UVRIA_JOGO(_Z24SUB_GetSubPlayersByIndexiiRiS_) extern bool uvria_SUB_GetSubPlayersByIndex(int time, int indice, int *titular, int *reserva);

static void uvria_desfaz_troca(int32_t numero)
{
    int32_t vaga = uvria_CNISActionFakeSub_ms_iSwapFakePlayer[0] == numero ? 0 : -1;
    for (int i = 1; i < 3; i++)
        if (uvria_CNISActionFakeSub_ms_iSwapFakePlayer[i] == numero) vaga = i;
    uvria_CGfxFakePlayer_ResetPlayers(vaga);
    if (vaga >= 0) uvria_CNISActionFakeSub_ms_iSwapFakePlayer[vaga] = -1;
}
/* os jogadores do gatilho ficam em dois grupos seguidos de seis */
static uint8_t uvria_jogador_do_gatilho(const uvria_CNISAct *ato, int i)
{
    const uvria_GrupoGatilho *g = &ato->grupos[i / 6];
    return i % 6 ? g->demais[i % 6 - 1] : g->primeiro;
}
static int32_t uvria_qual_troca(const uvria_CNISAct *ato, uint8_t numero)
{
    int32_t qual = 0;
    for (int i = 0; 2 * i + 1 < ato->grupos[2].demais[0]; i++)
        if (uvria_jogador_do_gatilho(ato, 2 * i + 1) == numero) qual = i;
    return qual;
}

/* _ZN17CNISActionFakeSub4InitEP10CNISActionP13CNISPlayerSeq @002e4238 : guarda: sem vaga a original grava antes da lista
*/
void uvria_CNISActionFakeSub_Init(uvria_CNISActionFakeSub *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    (void)anterior;
    uint8_t lado = seq->jogador->desconhecido_2c, numero = seq->jogador->desconhecido_2d;
    if (este->acao.modo_inicial) {
        uvria_desfaz_troca(numero);
        return;
    }
    uvria_TFakePlayers troca = { lado, 0, numero, false };
    int titular = -1, reserva = -1;
    int32_t qual = uvria_qual_troca(seq->cena->ato, numero);
    if (uvria_NISTEST_Active()) reserva = 6;
    else {
        uvria_SUB_GetSubPlayersByIndex(lado, qual, &titular, &reserva);
        troca.goleiro = titular == 0;
    }
    troca.entra = reserva;
    uvria_CNISActionFakeSub_ms_iSwapFakePlayer[uvria_CGfxFakePlayer_SetPlayers(&troca)] = (int8_t)numero;
}
