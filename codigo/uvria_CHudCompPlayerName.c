/* Nomes dos jogadores e cores dos dois times. */
#include "uvria_CHudCompPlayerName.h"

typedef struct {
    uint32_t cor;
    uint8_t desconhecido_4[0x28 - 4];
} uvria_Uniforme_nome;
UVRIA_TAMANHO32(uvria_Uniforme_nome, 0x28);

typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    struct {
        uint8_t inicio_do_item[0x18];
        uvria_Uniforme_nome uniformes[4];
        uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)];
    } times[2];
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    bool lados_invertidos;
} uvria_TGame_nome;
UVRIA_LAYOUT32(uvria_TGame_nome, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_nome, lados_invertidos, 0x8aab);

typedef struct {
    uint8_t desconhecido_0[0x10c8 + UVRIA_PONTEIROS(4)];
    int32_t uniformes[2];
} uvria_CMatchSetup_nome;
UVRIA_LAYOUT32(uvria_CMatchSetup_nome, uniformes, 0x10c8);

UVRIA_JOGO(tGame) extern uvria_TGame_nome uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_CMatchSetup_nome uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CHudComponent21GetBestTextTeamColourEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColour(int32_t time, int32_t uniforme);
UVRIA_JOGO(_ZTV18CHudCompPlayerName) extern const void *const uvria_vt_CHudCompPlayerName[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN18CHudCompPlayerNameC1Ev @00282868 */
uvria_CHudCompPlayerName *uvria_CHudCompPlayerName_cria(uvria_CHudCompPlayerName *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPlayerName + 2);
    return este;
}

/* _ZN18CHudCompPlayerNameD2Ev @00282894 */
uvria_CHudCompPlayerName *uvria_CHudCompPlayerName_destroi(uvria_CHudCompPlayerName *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN18CHudCompPlayerNameD0Ev @00282898 */
void uvria_CHudCompPlayerName_destroi_e_apaga(uvria_CHudCompPlayerName *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN18CHudCompPlayerName4InitEi @002828a8 */
void uvria_CHudCompPlayerName_Init(uvria_CHudCompPlayerName *este, int32_t jogador)
{
    (void)jogador;
    este->estado_nome = 0;
    este->jogador_anterior = -1;
    este->quadros = 0;
}

/* _ZN18CHudCompPlayerName10SetColoursEv @00283310
*/
void uvria_CHudCompPlayerName_SetColours(uvria_CHudCompPlayerName *este)
{
    for (int lado = 0; lado < 2; ++lado) {
        int time = lado ^ uvria_tGame.lados_invertidos;
        int uniforme = uvria_CMatchSetup_ms_tInfo.uniformes[lado];
        este->fundos[lado] = uvria_tGame.times[time].uniformes[uniforme].cor;
        este->textos[lado] = uvria_CHudComponent_GetBestTextTeamColour(time, uniforme);
    }
}
