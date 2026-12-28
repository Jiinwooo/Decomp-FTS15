/* Resolve animações e obtém posições do esqueleto dos jogadores. */
#include "uvria_CAnimManager.h"
typedef struct { uint16_t quadro; uint8_t desconhecido_2[10]; } uvria_EventoAnim;
typedef struct { uint8_t desconhecido_0[16 + UVRIA_PONTEIROS(2)]; int divisor; uint8_t desconhecido_14[12]; uvria_EventoAnim eventos[4]; uint8_t final[0x84 - 0x50 + UVRIA_PONTEIROS(2)]; } uvria_Animacao_tempo;
UVRIA_TAMANHO32(uvria_Animacao_tempo, 0x84);
UVRIA_JOGO(_ZN12CAnimManager13s_pAnimPlayerE) extern uvria_CPlayer *uvria_CAnimManager_jogador;
UVRIA_JOGO(_ZN12CAnimManager12s_tStateListE) extern uvria_EstadoAnim uvria_CAnimManager_s_tStateList[21];
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_Animacao_tempo *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(ANIM_uHashName) extern const uint32_t uvria_ANIM_nomes[1531];
UVRIA_JOGO(_ZN10CGfxPlayer15GetBonePositionEP8TPoint3DP7CPlayeri) extern void uvria_CGfxPlayer_GetBonePosition(uvria_TPoint3D *saida, uvria_CPlayer *jogador, int osso);
/* _ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer @002b5258 */
void uvria_CAnimManager_ApplyBoneAnimation(uvria_CPlayer *jogador)
{
    uvria_CAnimManager_jogador = jogador;
}
/* _ZN12CAnimManager20GetBoneWorldPositionEiP8TPoint3Di @002b5278 */
void uvria_CAnimManager_GetBoneWorldPosition(int osso, uvria_TPoint3D *saida, int modo)
{
    (void)modo;
    uvria_CGfxPlayer_GetBonePosition(saida, uvria_CAnimManager_jogador, osso);
}
/* _ZN12CAnimManager20GetBoneWorldPositionEP7CPlayeriP8TPoint3Di @002b52a4 */
void uvria_CAnimManager_GetBoneWorldPosition_jogador(uvria_CPlayer *jogador, int osso, uvria_TPoint3D *saida, int modo)
{
    (void)modo;
    uvria_CGfxPlayer_GetBonePosition(saida, jogador, osso);
}
/* _ZN12CAnimManager8GetStateEi @002b52b8
*/
int uvria_CAnimManager_GetState(int animacao)
{
    for (int e = 0; e < 21; ++e) {
        const uvria_EstadoAnim *estado = &uvria_CAnimManager_s_tStateList[e];
        for (int i = estado->total; i > 0; --i)
            if (estado->animacoes[i-1] == animacao) return e;
    }
    return 0;
}
/* _ZN12CAnimManager12StateInfoGetEi @002b533c
*/
uvria_EstadoAnim *uvria_CAnimManager_StateInfoGet(int estado)
{
    return &uvria_CAnimManager_s_tStateList[estado];
}
/* _ZN12CAnimManager21StateInfoGetAnimCountEi @002b535c
*/
int uvria_CAnimManager_StateInfoGetAnimCount(int estado)
{
    return uvria_CAnimManager_s_tStateList[estado].total;
}
/* _ZN12CAnimManager13GetActionTimeEii @002b5660
*/
int uvria_CAnimManager_GetActionTime(int animacao, int evento)
{
    const uvria_Animacao_tempo *a = &uvria_CAnimManager_s_tAnimData[animacao];
    return a->eventos[evento].quadro / a->divisor;
}
/* _ZN12CAnimManager9GetAnimIDEj @002b56f0 */
int uvria_CAnimManager_GetAnimID(unsigned chave)
{
    for (int i = 0; i < 1531; ++i) if (uvria_ANIM_nomes[i] == chave) return i;
    return -1;
}
typedef struct { uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)]; uvria_CPlayer *primeiro; uint8_t desconhecido_18[0x9154-0x18 + UVRIA_PONTEIROS(100)]; int mao; uvria_CPlayer *dono; } uvria_TGame_anim;
UVRIA_LAYOUT32(uvria_TGame_anim, dono, 0x9158);
UVRIA_JOGO(tGame) extern uvria_TGame_anim uvria_tGame;
UVRIA_JOGO(GFXPLAYER_pPlayer) extern void *uvria_placar_jogadores[33];
UVRIA_JOGO(_ZN10CGfxPlayer16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CGfxPlayer_GetHandsPosition(uvria_CPlayer *este, int mao);
/* _ZN12CAnimManager16GetHandsPositionEP7CPlayeri @002b41d0 : guarda: jogador fora da lista em campo não tem modelo
*/
uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_CPlayer *este, int mao)
{
    uvria_tGame.dono = este;
    uvria_tGame.mao = mao;
    ptrdiff_t n = este - uvria_tGame.primeiro;
    if (n >= 0 && n < 33 && uvria_placar_jogadores[n])
        return uvria_CGfxPlayer_GetHandsPosition(este, mao);
    return (uvria_TPoint3D){este->posicao.x, este->posicao.y, 65536};
}
