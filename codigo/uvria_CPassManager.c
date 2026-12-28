/* Seleciona o recebedor e programa o movimento anterior ao passe. */
#include "uvria_CPassManager.h"
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer_passe *jogadores[2][11];
    uint8_t desconhecido_6c[0x8a68-0x6c + UVRIA_PONTEIROS(68)];
    int32_t lado;
    uint8_t desconhecido_8a6c[12];
    int8_t jogador_atual;
    uint8_t desconhecido_8a79[0x8ecc-0x8a79 + UVRIA_PONTEIROS(9)];
    int16_t time_agendado;
    uint16_t espera;
    int16_t jogador_agendado;
    uint8_t desconhecido_8ed2[2];
    uvria_PasseTime passes[2];
    uint8_t desconhecido_8f24[0x9170-0x8f24 + UVRIA_PONTEIROS(1)];
    int32_t bloqueio;
} uvria_TGame_passe;
typedef struct {
    uvria_TPoint3D posicao, velocidade;
    uint8_t desconhecido_18[0x9c-0x18];
    uvria_TPoint ponto_queda;
} uvria_CBall_passe;
typedef struct { uint8_t desconhecido_0[0xe4]; int32_t quadros; } uvria_CBallProj_passe;
UVRIA_LAYOUT32(uvria_TGame_passe, jogadores, 0x14);
UVRIA_LAYOUT32(uvria_TGame_passe, lado, 0x8a68);
UVRIA_LAYOUT32(uvria_TGame_passe, espera, 0x8ece);
UVRIA_LAYOUT32(uvria_TGame_passe, passes[1].corredor, 0x8f1c);
UVRIA_LAYOUT32(uvria_TGame_passe, bloqueio, 0x9170);
UVRIA_JOGO(tGame) extern uvria_TGame_passe uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_passe uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj_passe uvria_cBallProj;
UVRIA_JOGO(_Z26GU_FindBestInterceptPlayeriiib) extern int32_t uvria_GU_FindBestInterceptPlayer(int32_t time, int32_t anterior, int32_t excluido, bool passe);
UVRIA_JOGO(_Z30GM_CalcPlayerBallInterceptionsi) extern void uvria_GM_CalcPlayerBallInterceptions(int32_t time);
UVRIA_JOGO(_Z24GM_GetPlayerNearestPointi6TPointiPi) extern int32_t uvria_GM_GetPlayerNearestPoint(int32_t time, uvria_TPoint ponto, int32_t excluido, int32_t *distancia);
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj_passe *este, int32_t quadros);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_CBallProj_passe *este, uvria_TPoint *destino, int32_t quadro);
UVRIA_JOGO(_ZN12CPassManager15AutoPassReceiveEv) extern void uvria_CPassManager_AutoPassReceive(void);

/* _ZN12CPassManager13AutoPassSetupEii @002c6238
*/
void uvria_CPassManager_AutoPassSetup(int32_t time, int32_t excluido)
{
    if (time == -1) {
        uvria_CPassManager_AutoPassSetup(0, excluido);
        uvria_CPassManager_AutoPassSetup(1, excluido);
        return;
    }
    uvria_PasseTime *p = &uvria_tGame.passes[time];
    if ((uint16_t)p->jogador > 10) p->jogador = -1;
    int32_t indice = uvria_GU_FindBestInterceptPlayer(time, p->ativo ? p->jogador : -1, excluido, true);
    if (indice == -1 && uvria_cBallProj.quadros < 319) {
        uvria_CBallProj_EnsureProj(&uvria_cBallProj, 320);
        uvria_GM_CalcPlayerBallInterceptions(time);
        indice = uvria_GU_FindBestInterceptPlayer(time, -1, excluido, true);
    }
    if (indice == -1) {
        uvria_TPoint ponto;
        int32_t altura = (int32_t)((uint32_t)uvria_cBall.posicao.z + 15u * (uint32_t)uvria_cBall.velocidade.z);
        if (altura <= 32768)
            uvria_CBallProj_GetTimePos(&uvria_cBallProj, &ponto, 90);
        else
            ponto = uvria_cBall.ponto_queda;
        indice = uvria_GM_GetPlayerNearestPoint(time, ponto, excluido, NULL);
    }
    if (indice < 0 || (p->ativo && p->jogador == indice)) return;
    uvria_CPlayer_passe *escolhido = uvria_tGame.jogadores[time][indice];
    p->jogador = (int16_t)indice;
    p->tempo_intercepcao = escolhido->tempo_intercepcao;
    p->alvo = escolhido->intercepcao;
    p->ativo = 1;
    p->fase = 1;
}

/* _ZN12CPassManager13SetPrePassRunEii6TPoint @002c6e80
*/
void uvria_CPassManager_SetPrePassRun(int32_t jogador, int32_t time, uvria_TPoint destino)
{
    if (jogador < 1) return;
    uvria_CPlayer_passe *corredor = uvria_tGame.jogadores[time][jogador];
    if (!destino.x && !destino.y) {
        float angulo = (float)(2u * corredor->rot) * 3.14159274f * 0.00006103515625f;
        int32_t dx = (int32_t)((double)sinf(angulo) * 16384.0) / 16;
        int32_t dy = (int32_t)((double)cosf(angulo) * 16384.0) / 16;
        destino.x = (int32_t)((uint32_t)corredor->posicao.x + (uint32_t)(320 * dx));
        destino.y = (int32_t)((uint32_t)corredor->posicao.y - (uint32_t)(320 * dy));
    }
    uvria_PasseTime *p = &uvria_tGame.passes[time];
    p->ativo = 0;
    p->alvo = destino;
    p->corrida = 35;
    p->corredor = uvria_tGame.jogadores[time][jogador];
}

/* _ZN12CPassManager15AutoPassProcessEv @002c700c
*/
void uvria_CPassManager_AutoPassProcess(void)
{
    if (uvria_tGame.espera) {
        if (--uvria_tGame.espera == 0)
            uvria_CPassManager_AutoPassSetup(uvria_tGame.time_agendado, uvria_tGame.jogador_agendado);
    } else if (!uvria_tGame.bloqueio) {
        int32_t lado = uvria_tGame.lado;
        uvria_PasseTime *p = &uvria_tGame.passes[lado];
        if (!p->ativo && p->fase != 2) {
            uvria_tGame.time_agendado = (int16_t)lado;
            uvria_tGame.jogador_agendado = uvria_tGame.jogador_atual;
            uvria_tGame.espera = 5;
        }
    }
    uvria_CPassManager_AutoPassReceive();
}
