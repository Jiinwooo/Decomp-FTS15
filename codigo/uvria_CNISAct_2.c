/* Guardar e restaurar o estado de campo, e avançar a sequência de cenas. */
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"

typedef struct {
    uint32_t tempo;
    uint8_t total, atual, jogadores[2][6], equipe, quantos_a, quantos_b, desconhecido_15[7];
    bool repete, restaura_jogadores, restaura_bola, congela_bola;
    uvria_CNISScene_ato *cenas[20];
    bool nao_altera_campo;
    uint8_t desconhecido_71[3];
    void *dados;
} uvria_CNISAct_2;

typedef struct {
    uint8_t equipe, jogadores[2][6], quantos_a, quantos_b;
} uvria_CNISInitParams_2;

typedef struct {
    uint8_t desconhecido_0[0x70], congelada, desconhecido_71[0x73];
} uvria_CBall_ato_2;

typedef struct {
    uint8_t desconhecido_0[0x4a30 + UVRIA_PONTEIROS(41)];
    uvria_CPlayer jogadores[33];
    uint8_t desconhecido_7a24[0x9158 - 0x4a30 - 33 * 0x174 + UVRIA_PONTEIROS(30)];
    uvria_CPlayer *jogador_bola;
} uvria_TGame_ato_2;

UVRIA_LAYOUT32(uvria_CNISAct_2, cenas, 0x20);
UVRIA_LAYOUT32(uvria_CNISAct_2, nao_altera_campo, 0x70);
UVRIA_LAYOUT32(uvria_CNISAct_2, repete, 0x1c);
UVRIA_LAYOUT32(uvria_TGame_ato_2, jogadores, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_ato_2, jogador_bola, 0x9158);
UVRIA_TAMANHO32(uvria_CBall_ato_2, 0xe4);

UVRIA_JOGO(tGame) extern uvria_TGame_ato_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_ato_2 uvria_cBall;
UVRIA_JOGO(_ZN7CNISAct14ms_tStoredBallE) extern uvria_CBall_ato_2 uvria_CNISAct_ms_tStoredBall;
UVRIA_JOGO(_ZN7CNISAct25ms_vStoredPlayerPositionsE) extern uvria_TPoint uvria_CNISAct_ms_vStoredPlayerPositions[33];
UVRIA_JOGO(_ZN7CNISAct25ms_vStoredPlayerRotationsE) extern uint32_t uvria_CNISAct_ms_vStoredPlayerRotations[33];
UVRIA_JOGO(_ZN7CNISAct15ms_bNPCExcludedE) extern bool uvria_CNISAct_ms_bNPCExcluded[2][4];
UVRIA_JOGO(_ZN7CPlayer16SetConstantSpeedEb) extern void uvria_CPlayer_SetConstantSpeed(uvria_CPlayer *este, bool liga);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rotacao, bool ja);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rotacao);
UVRIA_JOGO(_ZN7CPlayer22CancelHeadInputControlEv) extern void uvria_CPlayer_CancelHeadInputControl(uvria_CPlayer *este);
UVRIA_JOGO(_ZN9CNISScene3EndEv) extern void uvria_CNISScene_End(uvria_CNISScene_ato *cena);
UVRIA_JOGO(_ZN9CNISScene7ProcessEi) extern int uvria_CNISScene_Process(uvria_CNISScene_ato *cena, int quadros);
UVRIA_JOGO(_ZN9CNISScene4InitEv) extern int uvria_CNISScene_Init(uvria_CNISScene_ato *cena);

/* _ZN7CNISAct16SetupGameObjectsEv @002de1a0
*/
void uvria_CNISAct_SetupGameObjects(uvria_CNISAct_2 *este)
{
    if (este->nao_altera_campo) return;
    for (int i = 0; i < 33; ++i) {
        uvria_CPlayer *j = &uvria_tGame.jogadores[i];
        uvria_CNISAct_ms_vStoredPlayerPositions[i] = (uvria_TPoint){j->posicao.x, j->posicao.y};
        uvria_CNISAct_ms_vStoredPlayerRotations[i] = j->rot;
        if (j->desconhecido_2d >= 11) {
            uvria_CNISAct_ms_bNPCExcluded[j->desconhecido_2c][j->desconhecido_2d - 11] = j->trava_estado;
            j->trava_estado = true;
        }
        uvria_CPlayer_SetConstantSpeed(j, true);
    }
    uvria_CNISAct_ms_tStoredBall = uvria_cBall;
    uvria_cBall.congelada = este->congela_bola;
}

/* _ZN7CNISAct18RestoreGameObjectsEv @002de48c
*/
void uvria_CNISAct_RestoreGameObjects(uvria_CNISAct_2 *este)
{
    if (este->nao_altera_campo) return;
    for (int i = 0; i < 33; ++i) {
        uvria_CPlayer *j = &uvria_tGame.jogadores[i];
        if (este->restaura_jogadores) {
            uvria_CPlayer_Reset(j);
            uvria_CPlayer_SetPos(j, uvria_CNISAct_ms_vStoredPlayerPositions[i].x, uvria_CNISAct_ms_vStoredPlayerPositions[i].y, j->posicao.z);
            uvria_CPlayer_SetRot(j, uvria_CNISAct_ms_vStoredPlayerRotations[i], true);
            uvria_CPlayer_SetFace(j, uvria_CNISAct_ms_vStoredPlayerRotations[i]);
        }
        if (j->desconhecido_2d >= 11)
            j->trava_estado = uvria_CNISAct_ms_bNPCExcluded[j->desconhecido_2c][j->desconhecido_2d - 11];
        uvria_CPlayer_SetConstantSpeed(j, false);
        uvria_CPlayer_CancelHeadInputControl(j);
    }
    if (este->restaura_bola) uvria_cBall = uvria_CNISAct_ms_tStoredBall;
    if (este->congela_bola) uvria_cBall.congelada = 0;
    uvria_tGame.jogador_bola = NULL;
}

/* _ZN7CNISAct7ProcessEi @002de338
*/
int uvria_CNISAct_Process(uvria_CNISAct_2 *este, int quadros)
{
    int terminou = 0;
    if (este->cenas[este->atual] && uvria_CNISScene_Process(este->cenas[este->atual], quadros) == 1) {
        ++este->atual;
        if (este->atual < este->total) {
            uvria_CNISScene_End(este->cenas[este->atual - 1]);
            uvria_CNISScene_Init(este->cenas[este->atual]);
        } else if (este->repete) {
            este->atual = 0;
            uvria_CNISScene_End(este->cenas[0]);
            uvria_CNISScene_Init(este->cenas[0]);
        } else {
            int i = este->total - 1; /* nesta ramificação, atual já alcançou total */
            if (este->cenas[i]) uvria_CNISScene_End(este->cenas[i]);
            uvria_CNISAct_RestoreGameObjects(este);
            terminou = 1;
        }
    }
    este->tempo += (uint32_t)quadros;
    return terminou;
}

/* _ZN7CNISAct4InitERNS_11TInitParamsE @002de0e0
*/
int uvria_CNISAct_Init(uvria_CNISAct_2 *este, const uvria_CNISInitParams_2 *parametros)
{
    este->atual = 0;
    memset(este->jogadores, 0, sizeof este->jogadores);
    este->equipe = parametros->equipe;
    este->quantos_a = parametros->quantos_a;
    for (int i = 0; i < este->quantos_a; ++i)
        este->jogadores[0][i] = parametros->jogadores[0][i];
    este->quantos_b = parametros->quantos_b;
    for (int i = 0; i < este->quantos_b; ++i)
        este->jogadores[1][i] = parametros->jogadores[1][i];
    uvria_CNISAct_SetupGameObjects(este);
    if (uvria_CNISScene_Init(este->cenas[este->atual]))
        return uvria_CNISAct_Process(este, 1);
    return 0;
}
