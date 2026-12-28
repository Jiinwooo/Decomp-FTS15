/* Cores dos times e dos textos do placar. */
#include "uvria_CHudCompScore.h"

typedef struct {
    uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)];
    bool lados_invertidos;
} uvria_TGame_placar;
UVRIA_LAYOUT32(uvria_TGame_placar, lados_invertidos, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_placar uvria_tGame;
typedef struct {
    uint8_t desconhecido_0[0x10c8 + UVRIA_PONTEIROS(4)];
    int32_t uniformes[2];
} uvria_CMatchSetup_placar;
UVRIA_LAYOUT32(uvria_CMatchSetup_placar, uniformes, 0x10c8);

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_CMatchSetup_placar uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CHudComponent21GetBestTextTeamColourEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColour(int32_t time, int32_t uniforme);
UVRIA_JOGO(_ZN13CHudComponent13GetTeamColourEi) extern uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado);
UVRIA_JOGO(_ZTV13CHudCompScore) extern const void *const uvria_vt_CHudCompScore[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN13CHudCompScoreC2Ev @00285128 */
uvria_CHudCompScore *uvria_CHudCompScore_cria(uvria_CHudCompScore *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompScore + 2);
    return este;
}

/* _ZN13CHudCompScoreD1Ev @00285154 */
uvria_CHudCompScore *uvria_CHudCompScore_destroi(uvria_CHudCompScore *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN13CHudCompScoreD0Ev @00285158 */
void uvria_CHudCompScore_destroi_e_apaga(uvria_CHudCompScore *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN13CHudCompScore4InitEi @00285168 */
void uvria_CHudCompScore_Init(uvria_CHudCompScore *este, int32_t jogador)
{
    (void)jogador;
    este->alfa = 1.0f;
}

/* _ZN13CHudCompScore10SetColoursEv @00285174
*/
void uvria_CHudCompScore_SetColours(uvria_CHudCompScore *este)
{
    for (int lado = 0; lado < 2; ++lado) {
        este->fundos[lado] = uvria_CHudComponent_GetTeamColour(lado);
        int time = lado ^ uvria_tGame.lados_invertidos;
        int uniforme = uvria_CMatchSetup_ms_tInfo.uniformes[lado] != 0;
        este->textos[lado] = uvria_CHudComponent_GetBestTextTeamColour(time, uniforme);
    }
}
