/* Animação de um jogador e movimento da bola durante a cena. */
#include "uvria_CNISActionPlayAnim.h"
#include "uvria_CPlayer.h"
typedef struct { uvria_TPoint3D posicao; } uvria_CBall_animacao;
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);
UVRIA_JOGO(cBall) extern uvria_CBall_animacao uvria_cBall;
UVRIA_JOGO(_ZTV18CNISActionPlayAnim) extern const void *const uvria_vt_CNISActionPlayAnim[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *valor);
UVRIA_JOGO(_ZN10CNISActionD2Ev) extern uvria_CNISAction *uvria_CNISAction_destroi(uvria_CNISAction *acao);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZNK15CNISAnimManager9CacheAnimEji) extern int uvria_CNISAnimManager_CacheAnim(const void *dados, unsigned animacao, int indice);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor, const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN5CBall16SetBallMoveToPosEP8TPoint3DS0_S0_ii) extern void uvria_CBall_SetBallMoveToPos(uvria_CBall_animacao *bola, uvria_TPoint3D *passo, uvria_TPoint3D origem, uvria_TPoint3D destino, int duracao, int modo);
UVRIA_JOGO(_ZN18CNISActionPlayAnim4PlayEP7CPlayer) extern void uvria_CNISActionPlayAnim_Play(uvria_CNISActionPlayAnim *acao, uvria_CPlayer *jogador);

static uvria_CNISAction *limpa_animacao(uvria_CNISActionPlayAnim *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionPlayAnim + 2);
    uvria_CNISRelVariable_destroi(&este->destino);
    uvria_CNISRelVariable_destroi(&este->origem);
    return uvria_CNISAction_destroi(&este->acao);
}
/* _ZN18CNISActionPlayAnimD2Ev @002e6418 */
uvria_CNISActionPlayAnim *uvria_CNISActionPlayAnim_destroi(uvria_CNISActionPlayAnim *este)
{
    return (uvria_CNISActionPlayAnim *)limpa_animacao(este);
}
/* _ZN18CNISActionPlayAnimD0Ev @002e6460 */
void uvria_CNISActionPlayAnim_destroi_e_apaga(uvria_CNISActionPlayAnim *este)
{
    limpa_animacao(este);
    uvria_apaga(este);
}
/* _ZN18CNISActionPlayAnim9CacheDataEP7CNISAct @002e64b0 */
void uvria_CNISActionPlayAnim_CacheData(uvria_CNISActionPlayAnim *este, uvria_CNISAct *ato)
{
    este->indice_cache = (uint8_t)uvria_CNISAnimManager_CacheAnim(ato->dados, este->animacao, -1);
}
/* _ZN18CNISActionPlayAnim4InitEP10CNISActionP13CNISPlayerSeq @002e64d4
*/
void uvria_CNISActionPlayAnim_Init(uvria_CNISActionPlayAnim *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    if (este->duracao > 0) {
        uvria_CNISScene *cena = seq->cena;
        uvria_cBall.posicao = uvria_CNISRelVariable_Get3D(&este->origem, cena);
        este->iniciou = 0;
        uvria_TPoint3D inicio = uvria_cBall.posicao;
        uvria_TPoint3D fim = uvria_CNISRelVariable_Get3D(&este->destino, cena);
        if (inicio.z < 4096) inicio.z = 4096;
        uvria_CBall_SetBallMoveToPos(&uvria_cBall, &este->passo, inicio, fim, este->duracao, -1);
    }
    if (este->modo == 2 && seq->cena->inicio < 2) este->modo = 0;
    uvria_CNISActionPlayAnim_Play(este, jogador);
}
