/* Início e atualização da animação em uma cena. */
#include "uvria_CNISActionPlayAnim.h"
#include "uvria_CPlayer.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);

typedef struct {
    uvria_CNISAction acao;
    uint32_t animacao;
    int16_t limite;
    int8_t cache;
    uint8_t desconhecido_1b;
    int32_t animacao_atual;
    bool tocando;
    int8_t percentual;
    uint8_t modo, desconhecido_23;
    uvria_CNISRelVariable origem, destino;
    int16_t quadro_impulso;
    uint8_t desconhecido_3e[2];
    uvria_TPoint3D passo;
    bool aplicou;
    uint8_t desconhecido_4d;
    int16_t duracao;
} uvria_CNISActionPlayAnim_2;
typedef struct { uint8_t desconhecido_0[0x18 + UVRIA_PONTEIROS(2)]; int16_t marcha; } uvria_TAnimData_play_2;
typedef struct { uvria_TPoint3D posicao, passo; } uvria_CBall_play_2;
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim_2, limite, 0x18);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim_2, animacao_atual, 0x1c);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim_2, quadro_impulso, 0x3c);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim_2, passo, 0x40);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim_2, duracao, 0x4e);
UVRIA_JOGO(cBall) extern uvria_CBall_play_2 uvria_cBall;
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZNK15CNISAnimManager9GetAnimIDEji) extern int uvria_CNISAnimManager_GetAnimID(const void *dados, unsigned animacao, int indice);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_TAnimData_play_2 *uvria_CPlayer_GetAnimData(const uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rotacao, bool ja);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador, int face);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rotacao);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);

/* _ZN18CNISActionPlayAnim4PlayEP7CPlayer @002e65c0
*/
void uvria_CNISActionPlayAnim_Play(uvria_CNISActionPlayAnim_2 *este, uvria_CPlayer *jogador)
{
    if (!uvria_PLY_ACT_OK(jogador) && este->modo) return;
    este->animacao_atual = uvria_CNISAnimManager_GetAnimID(este->acao.sequencia->cena->ato->dados, este->animacao, este->cache);
    uvria_CPlayer_SetAnim(jogador, este->animacao_atual);
    jogador->estado = UVRIA_JOGADOR_CENA;
    if (!este->modo) uvria_CPlayer_ClearBlend(jogador);
    if (!uvria_CPlayer_GetAnimData(jogador)->marcha) uvria_CPlayer_Stop(jogador, -1);
    else uvria_CPlayer_SetRot(jogador, jogador->rot, false);
    if (este->percentual != -1) jogador->passo = jogador->passo * este->percentual / 100;
    este->tocando = true;
}

/* _ZN18CNISActionPlayAnim7ProcessEi @002e669c
*/
int uvria_CNISActionPlayAnim_Process(uvria_CNISActionPlayAnim_2 *este, int delta)
{
    uvria_CPlayer *j = este->acao.sequencia->jogador;
    if (este->limite == -1) {
        if (!este->tocando) {
            uvria_CNISActionPlayAnim_Play(este, j);
            uvria_CPlayer_SetFace(j, j->rot);
            return 0;
        }
        if (j->animacao != este->animacao_atual) {
            uvria_CPlayer_Stop(j, j->rot);
            return 1;
        }
    } else {
        if ((int16_t)este->acao.tempo >= este->limite) {
            uvria_CPlayer_Reset(j);
            return 1;
        }
        if (j->animacao != este->animacao_atual) uvria_CNISActionPlayAnim_Play(este, j);
    }
    if (uvria_CPlayer_GetAnimData(j)->marcha < 1) uvria_CPlayer_SetFace(j, j->rot);
    else uvria_CPlayer_SetRot(j, j->rot, false);
    if (!este->modo) uvria_CPlayer_ClearBlend(j);
    if ((int16_t)este->acao.tempo >= este->quadro_impulso && !este->aplicou && este->duracao > 0) {
        uvria_cBall.passo = este->passo;
        este->aplicou = true;
    }
    return uvria_CNISAction_Process(&este->acao, delta);
}
