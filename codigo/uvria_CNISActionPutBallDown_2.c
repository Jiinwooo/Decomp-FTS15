/* Conduz o jogador até a posição e conclui o gesto de colocar a bola. */
#include "uvria_CNISActionPutBallDown.h"
#include "uvria_CPlayer.h"

struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
    int8_t urgencia;
    uint8_t desconhecido_21[3];
    uint32_t animacao;
    uvria_TPoint alvo;
    bool iniciou;
} uvria_CNISActionPutBallDown_2;
typedef struct {
    uint8_t desconhecido_0[0x9154 + UVRIA_PONTEIROS(104)];
    int32_t modo_bola;
    uvria_CPlayer *jogador_bola;
} uvria_TGame_bolachao_2;
typedef struct { uvria_TPoint3D posicao, deslocamento, velocidade; } uvria_CBall_bolachao_2;
UVRIA_LAYOUT32(uvria_CNISActionPutBallDown_2, urgencia, 0x20);
UVRIA_LAYOUT32(uvria_CNISActionPutBallDown_2, animacao, 0x24);
UVRIA_LAYOUT32(uvria_CNISActionPutBallDown_2, alvo, 0x28);
UVRIA_LAYOUT32(uvria_TGame_bolachao_2, jogador_bola, 0x9158);
UVRIA_LAYOUT32(uvria_CBall_bolachao_2, velocidade, 0x18);
UVRIA_JOGO(tGame) extern uvria_TGame_bolachao_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_bolachao_2 uvria_cBall;
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_TAnimData *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZNK15CNISAnimManager9GetAnimIDEji) extern int uvria_CNISAnimManager_GetAnimID(const void *dados, unsigned animacao, int indice);
UVRIA_JOGO(_ZNK15CNISRelVariable3GetEPK9CNISScene) extern uvria_TPoint uvria_CNISRelVariable_Get(const uvria_CNISRelVariable *valor, const uvria_CNISScene *cena);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y, int x);
UVRIA_JOGO(_ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii) extern void uvria_CPlayer_GetAnimActionPoint(uvria_CPlayer *jogador, uvria_TPoint *ponto, uvria_TAnimData *dados, int rotacao, int modo);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rotacao, bool ja);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rotacao);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador, int face);
UVRIA_JOGO(_ZN6TPoint9MagnitudeEv) extern int uvria_TPoint_Magnitude(const uvria_TPoint *este);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador, int urgencia);

static void segura_bola(uvria_CPlayer *j)
{
    uvria_tGame.jogador_bola = j;
    uvria_tGame.modo_bola = 3;
    uvria_cBall.velocidade = uvria_g_vZero3;
}

/* _ZN21CNISActionPutBallDown4InitEP10CNISActionP13CNISPlayerSeq @002e6a08
 * Os ramos 0x2e6a94 e 0x2e6b04 de igualdade endereçam uma variável na pilha e um campo de objeto distinto: impossível em execução válida.
*/
void uvria_CNISActionPutBallDown_Init(uvria_CNISActionPutBallDown_2 *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CPlayer *j = seq->jogador;
    int32_t x = j->posicao.x, y = j->posicao.y;
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    int animacao = uvria_CNISAnimManager_GetAnimID(este->acao.sequencia->cena->ato->dados, este->animacao, -1);
    uvria_TAnimData *dados = &uvria_CAnimManager_s_tAnimData[animacao];
    este->alvo = uvria_CNISRelVariable_Get(&este->posicao, seq->cena);
    int rotacao = uvria_XMATH_ArcTan((int32_t)((uint32_t)y - este->alvo.y), (int32_t)((uint32_t)este->alvo.x - x));
    uvria_TPoint contato;
    uvria_CPlayer_GetAnimActionPoint(j, &contato, dados, rotacao, 0);
    este->alvo.x = (int32_t)((uint32_t)este->alvo.x - contato.x);
    este->alvo.y = (int32_t)((uint32_t)este->alvo.y - contato.y);
    segura_bola(j);
    uvria_CPlayer_SetAnim(j, este->urgencia > 3 ? 0x19c : 0x19b);
    uvria_CPlayer_SetRot(j, rotacao, false);
    j->estado = UVRIA_JOGADOR_CENA;
}

/* _ZN21CNISActionPutBallDown7ProcessEi @002e6be8
*/
int uvria_CNISActionPutBallDown_Process(uvria_CNISActionPutBallDown_2 *este, int delta)
{
    (void)delta;
    uvria_CPlayer *j = este->acao.sequencia->jogador;
    segura_bola(j);
    uvria_CPlayer_SetFace(j, j->rot);
    if (este->iniciou) {
        int animacao = uvria_CNISAnimManager_GetAnimID(este->acao.sequencia->cena->ato->dados, este->animacao, -1);
        if (j->quadro >= (int)uvria_CAnimManager_s_tAnimData[animacao].quadro_acao - j->passo) {
            uvria_tGame.jogador_bola = NULL;
            if (j->quadro >= 65536 - j->passo) {
                uvria_CPlayer_Stop(j, -1);
                j->estado = 0;
                return 1;
            }
        }
        return 0;
    }
    uvria_TPoint d = {(int32_t)((uint32_t)j->posicao.x - este->alvo.x), (int32_t)((uint32_t)j->posicao.y - este->alvo.y)};
    if (uvria_TPoint_Magnitude(&d) < 0x4000) {
        int animacao = uvria_CNISAnimManager_GetAnimID(este->acao.sequencia->cena->ato->dados, este->animacao, -1);
        uvria_CPlayer_SetAnim(j, animacao);
        j->estado = UVRIA_JOGADOR_CENA;
        este->iniciou = true;
    } else {
        uvria_CPlayer_SetMoveDest_ponto(j, este->alvo);
        uvria_CPlayer_SetUrgency(j, este->urgencia);
    }
    return 0;
}
