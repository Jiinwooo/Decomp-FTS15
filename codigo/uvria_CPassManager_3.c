/* Passe automático: quem recebe corre para o ponto do passe, fugindo do marcador e sem sair do campo. */
#include "uvria_CTRL_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_LIMITE_X 0x120000
#define UVRIA_LIMITE_Y 0x1b0000
#define UVRIA_FOLGA 0x8000
typedef struct {
    uint8_t ativo, desconhecido_1[3]; uvria_TPoint alvo; uint32_t desconhecido_c;
    int16_t jogador, desconhecido_12; int32_t tempo;                                        /* 0x10 */
    uint8_t desconhecido_18[0xd + UVRIA_PONTEIROS(1)], fixo, desconhecido_26[2];
} uvria_PasseTime_3;
UVRIA_TAMANHO32(uvria_PasseTime_3, 0x28);
typedef struct {
    uint8_t desconhecido_0000[0x14 + UVRIA_PONTEIROS(3)]; uvria_CPlayer_3 *jogadores[2][11]; uint8_t desconhecido_006c[0x89bc - 0x6c + UVRIA_PONTEIROS(56)];
    uvria_GrupoControles_3 grupos[2]; uint8_t desconhecido_89fc[0x8a3c - 0x89fc];
    int32_t numero_bola; uint8_t desconhecido_8a40[0x8a78 - 0x8a40];                        /* 0x8a3c */
    int8_t jogador_atual; uint8_t desconhecido_8a79[3]; int32_t time_goleiro;               /* 0x8a78 */
    uint8_t desconhecido_8a80[0x8c3c - 0x8a80 + UVRIA_PONTEIROS(2)]; uvria_CPlayer_3 *pressao[2];
    uint8_t desconhecido_8c44[0x8ce0 - 0x8c44 + UVRIA_PONTEIROS(4)]; int32_t mais_perto[2], desconhecido_8ce8[2], tempo_bola[2]; /* 0x8ce0 */
    uint8_t desconhecido_8cf8[0x8ed4 - 0x8cf8 + UVRIA_PONTEIROS(1)]; uvria_PasseTime_3 passes[2];
    uint8_t desconhecido_8f24[0x9170 - 0x8f24 + UVRIA_PONTEIROS(1)]; int32_t quadros_passe;
} uvria_PartidaPasse_3;
UVRIA_LAYOUT32(uvria_PartidaPasse_3, grupos, 0x89bc);
UVRIA_LAYOUT32(uvria_PartidaPasse_3, jogador_atual, 0x8a78);
UVRIA_LAYOUT32(uvria_PartidaPasse_3, mais_perto, 0x8ce0);
UVRIA_LAYOUT32(uvria_PartidaPasse_3, passes, 0x8ed4);
UVRIA_LAYOUT32(uvria_PartidaPasse_3, quadros_passe, 0x9170);
typedef struct { uvria_TPoint3D posicao; uint8_t desconhecido_0c[0x24 - 0xc]; int32_t em_jogo; } uvria_BolaPasse_3;

UVRIA_JOGO(tGame) extern uvria_PartidaPasse_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaPasse_3 uvria_cBall;
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time, int jogador);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo, bool imediato, uvria_ControlePartida_3 *controle, int numero);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z11GU_IsDirRot6TPointS_ii) extern bool uvria_GU_IsDirRot(uvria_TPoint pos, uvria_TPoint alvo, int rot, int abertura);
UVRIA_JOGO(_Z26GM_UpdateInterceptionPointP6TPointPiP7CPlayerP11TController) extern void uvria_GM_UpdateInterceptionPoint(uvria_TPoint *alvo, int32_t *tempo, uvria_CPlayer_3 *, uvria_ControlePartida_3 *);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer_3 *j, uvria_TPoint p);
UVRIA_JOGO(_Z17XMATH_ClipVectorXP6TPointS0_i) extern void uvria_XMATH_ClipVectorX(const uvria_TPoint *inicio, uvria_TPoint *fim, int32_t limite);
UVRIA_JOGO(_Z17XMATH_ClipVectorYP6TPointS0_i) extern void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio, uvria_TPoint *fim, int limite);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_3 *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer_3 *jogador, int urgencia);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);

/* O passe acabou: alguém já dominou a bola, a jogada foi bloqueada ou a bola parou. */
static bool passe_acabou(int32_t time, const uvria_CPlayer_3 **recebedor, const uvria_CPlayer_3 **marcador)
{
    if (uvria_tGame.pressao[time]->cabeca_presa) return true;
    *recebedor = uvria_tGame.jogadores[time][uvria_tGame.passes[time].jogador];
    if ((*recebedor)->cabeca_presa) return true;
    *marcador = uvria_tGame.jogadores[1 - time][uvria_tGame.mais_perto[1 - time]];
    if ((*marcador)->cabeca_presa) return true;
    if (uvria_tGame.grupos[time].lista[0]->jogador == *recebedor && (int8_t)(*recebedor)->acao_bloqueada >= 1) return true;
    return !uvria_cBall.em_jogo;
}

/* Passa um dos controles humanos para quem vai receber, menos o de quem está com a bola. */
static void da_controle(int32_t time)
{
    const uvria_GrupoControles_3 *grupo = &uvria_tGame.grupos[time];
    const uvria_PasseTime_3 *passe = &uvria_tGame.passes[time];
    if (!passe->jogador && time != uvria_tGame.time_goleiro) return;
    if (uvria_GC_PlayerIsControlled(time, passe->jogador)) return;
    if (grupo->total >= 2) {
        const uvria_ControlePartida_3 *passador = NULL;
        for (int32_t i = 0; i < grupo->total && !passador; i++) if (grupo->lista[i]->numero == uvria_tGame.jogador_atual) passador = grupo->lista[i];
        int32_t qual;
        do qual = uvria_XSYS_Random(grupo->total); while (grupo->lista[qual] == passador);
        uvria_GC_SelectPlayerControlSetToPlayer(1, true, grupo->lista[qual], passe->jogador);
    }
    uvria_GC_SelectPlayerControlSetToPlayer(1, true, grupo->lista[grupo->total - 1], passe->jogador);
}

/* Vale a pena trocar quem recebe pelo jogador mais perto da bola? */
static bool troca_recebedor(int32_t time, const uvria_CPlayer_3 *recebedor)
{
    int32_t perto = uvria_tGame.mais_perto[time], tempo = recebedor->espera_giro;
    if (!perto || perto == uvria_tGame.passes[time].jogador) return false;
    uvria_CPlayer_3 *candidato = uvria_tGame.jogadores[time][perto];
    if (uvria_tGame.quadros_passe >= 61 && uvria_cBall.posicao.z < 0x8000 && tempo > uvria_tGame.tempo_bola[1 - time] && tempo > uvria_tGame.tempo_bola[time] + 60
        && perto != uvria_tGame.numero_bola && uvria_PLY_RUN_OK(candidato)
        && uvria_GU_IsDirRot((uvria_TPoint){candidato->posicao.x, candidato->posicao.y}, candidato->ponto_tomada, candidato->rot, 0xc00)) return true;
    return uvria_tGame.quadros_passe >= 16 && tempo > uvria_tGame.tempo_bola[time] + 90 && uvria_PLY_RUN_OK(candidato);
}

static double distancia(uvria_TPoint a, const uvria_TPoint3D *b)
{
    int32_t x = (int32_t)((uint32_t)a.x - (uint32_t)b->x) / 256, y = (int32_t)((uint32_t)a.y - (uint32_t)b->y) / 256;
    return sqrt((double)(float)(int32_t)((uint32_t)x * (uint32_t)x + (uint32_t)y * (uint32_t)y));
}

/* Com o marcador colado e no caminho, abre a corrida em 22,5 graus para o lado livre. */
static void foge_do_marcador(uvria_TPoint *alvo, uvria_CPlayer_3 *recebedor, const uvria_CPlayer_3 *marcador)
{
    double corrida = distancia(*alvo, &recebedor->posicao);
    int32_t rot = uvria_CPlayer_GetRotPoint(recebedor, *alvo);
    uvria_TPoint do_marcador = {marcador->posicao.x, marcador->posicao.y};
    if ((int32_t)((uint32_t)(int32_t)distancia(do_marcador, &recebedor->posicao) << 8) >> 8 > 0xff) return;
    int32_t rot_marcador = uvria_CPlayer_GetRotPoint(recebedor, do_marcador);
    int32_t lado = (rot + 0x2000 - rot_marcador) & 0x3fff, separa = lado < 0x2000 ? 0x2000 - lado : lado - 0x2000;
    if (separa >= 0x400) return;
    float angulo = (float)(int32_t)(((uint32_t)rot_marcador + (lado < 0x2000 ? -0x400u : 0x400u)) * 2) * 3.14159274f * 6.10351562e-05f;
    float seno = sinf(angulo), cosseno = cosf(angulo);
    uint32_t passo = (uint32_t)(int32_t)corrida << 8;
    int32_t x = (int32_t)((double)seno * 16384.0) / 16, y = -((int32_t)((double)cosseno * 16384.0) / 16);
    alvo->x = recebedor->posicao.x + (int32_t)((uint32_t)x * passo) / 1024;
    alvo->y = recebedor->posicao.y + (int32_t)((uint32_t)y * passo) / 1024;
}

static void corta_no_campo(uvria_TPoint *alvo)
{
    const uvria_TPoint *bola = (const uvria_TPoint *)&uvria_cBall.posicao;
    if (bola->x > UVRIA_LIMITE_X + UVRIA_FOLGA || (alvo->x > UVRIA_LIMITE_X && bola->x < UVRIA_LIMITE_X)) uvria_XMATH_ClipVectorX(bola, alvo, UVRIA_LIMITE_X);
    if (bola->x < -UVRIA_LIMITE_X - UVRIA_FOLGA || (alvo->x < -UVRIA_LIMITE_X && bola->x > -UVRIA_LIMITE_X)) uvria_XMATH_ClipVectorX(bola, alvo, -UVRIA_LIMITE_X);
    if (bola->y > UVRIA_LIMITE_Y + UVRIA_FOLGA || (alvo->y > UVRIA_LIMITE_Y && bola->y < UVRIA_LIMITE_Y)) uvria_XMATH_ClipVectorY(bola, alvo, UVRIA_LIMITE_Y);
    if (bola->y < -UVRIA_LIMITE_Y - UVRIA_FOLGA || (alvo->y < -UVRIA_LIMITE_Y && bola->y > -UVRIA_LIMITE_Y)) uvria_XMATH_ClipVectorY(bola, alvo, -UVRIA_LIMITE_Y);
}

/* _ZN12CPassManager15AutoPassReceiveEv @002c64d8
 * : defeito da original: cancelar o passe de um time sai da função sem olhar o outro.
*/
void uvria_CPassManager_AutoPassReceive(void)
{
    for (int32_t time = 0; time < 2; time++) {
        uvria_PasseTime_3 *passe = &uvria_tGame.passes[time];
        if (!passe->ativo) continue;
        if (passe->tempo < 10) passe->tempo = 10;
        if ((uint16_t)passe->jogador > 10) continue;
        uvria_CPlayer_3 *recebedor, *marcador;
        if (passe_acabou(time, (const uvria_CPlayer_3 **)&recebedor, (const uvria_CPlayer_3 **)&marcador)) {
            uvria_ACT_PassCancel();
            return;
        }
        uvria_ControlePartida_3 *controle = uvria_tGame.grupos[time].lista[0];
        da_controle(time);
        if (troca_recebedor(time, recebedor)) {
            passe->jogador = (int16_t)uvria_tGame.mais_perto[time];
            passe->fixo = 0;
            recebedor = uvria_tGame.jogadores[time][passe->jogador];
        }
        uvria_GM_UpdateInterceptionPoint(&passe->alvo, &passe->tempo, recebedor, controle);
        foge_do_marcador(&passe->alvo, recebedor, marcador);
        corta_no_campo(&passe->alvo);
        uvria_CPlayer_SetMoveDest_ponto(recebedor, passe->alvo);
        uvria_CPlayer_SetUrgency(recebedor, controle->contato ? 0x1000 : 0x800);
    }
}
