/* Ação de caminhar até a bola e recolhê-la. */
#include "uvria_CNISActionPickUpBall.h"
#include "uvria_CPlayer.h"

struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao,*acao_atual;
    void *cabeca,*cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq,cena,0x18);
typedef struct {
    uvria_CNISActionPickUpBall base;
    uvria_TPoint destino,alvo;
    uint8_t iniciou,desconhecido_31;
    uint16_t animacao;
    uint32_t id_animacao;
} uvria_CNISActionPickUpBall_2;
UVRIA_LAYOUT32(uvria_CNISActionPickUpBall_2,destino,0x20);
UVRIA_LAYOUT32(uvria_CNISActionPickUpBall_2,alvo,0x28);
UVRIA_LAYOUT32(uvria_CNISActionPickUpBall_2,animacao,0x32);
UVRIA_LAYOUT32(uvria_CNISActionPickUpBall_2,id_animacao,0x34);
typedef struct { uvria_TPoint posicao; int32_t altura; uvria_TPoint3D passo,spin; } uvria_BolaPickUp_2;
UVRIA_LAYOUT32(uvria_BolaPickUp_2,spin,0x18);
typedef struct {
    uint8_t desconhecido_0[0x9154 + UVRIA_PONTEIROS(104)];
    int32_t modo_bola;
    uvria_CPlayer *jogador_bola;
} uvria_GamePickUp_2;
UVRIA_LAYOUT32(uvria_GamePickUp_2,jogador_bola,0x9158);
UVRIA_JOGO(tGame) extern uvria_GamePickUp_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaPickUp_2 uvria_cBall;
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_TAnimData *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZNK15CNISAnimManager9GetAnimIDEji) extern int uvria_CNISAnimManager_GetAnimID(const void *dados,unsigned animacao,int indice);
UVRIA_JOGO(_ZNK15CNISRelVariable3GetEPK9CNISScene) extern uvria_TPoint uvria_CNISRelVariable_Get(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_ZN7CPlayer18GetAnimActionPointEP6TPointP9TAnimDataii) extern void uvria_CPlayer_GetAnimActionPoint(uvria_CPlayer *jogador,uvria_TPoint *ponto,uvria_TAnimData *dados,int rotacao,int modo);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador,int animacao);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador,int urgencia);
static int32_t dif_pickup(int a,int b) { return (int32_t)((uint32_t)a-b); }
static int32_t abs_dif_pickup(int a,int b) { int32_t d=dif_pickup(a,b);return d<0?(int32_t)(0u-(uint32_t)d):d; }

/* _ZN20CNISActionPickUpBall4InitEP10CNISActionP13CNISPlayerSeq @002e5df8
 * As comparações entre membro e variável temporária da pilha ou cBall jamais dão igualdade em um objeto de ação válido.
*/
void uvria_CNISActionPickUpBall_Init(uvria_CNISActionPickUpBall_2 *este,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq)
{
    uvria_CPlayer *j=seq->jogador;
    int x=j->posicao.x,y=j->posicao.y;
    uvria_CNISAction_Init(&este->base.acao,anterior,seq);
    este->animacao=(uint16_t)uvria_CNISAnimManager_GetAnimID(este->base.acao.sequencia->cena->ato->dados,este->id_animacao,-1);
    uvria_TAnimData *dados=&uvria_CAnimManager_s_tAnimData[este->animacao];
    if (este->base.posicao.tipo!=2) {
        este->alvo=uvria_CNISRelVariable_Get(&este->base.posicao,seq->cena);
        uvria_cBall.posicao=este->alvo;
    }
    int rot=uvria_XMATH_ArcTan(dif_pickup(y,uvria_cBall.posicao.y),dif_pickup(uvria_cBall.posicao.x,x));
    uvria_TPoint contato;
    uvria_CPlayer_GetAnimActionPoint(j,&contato,dados,rot,0);
    este->destino=(uvria_TPoint){dif_pickup(uvria_cBall.posicao.x,contato.x),dif_pickup(uvria_cBall.posicao.y,contato.y)};
}

/* _ZN20CNISActionPickUpBall7ProcessEi @002e5f54
 * A igualdade de endereço de membro de ação e cBall é impossível em objeto válido.
*/
bool uvria_CNISActionPickUpBall_Process(uvria_CNISActionPickUpBall_2 *este,int delta)
{
    (void)delta;
    uvria_CPlayer *j=este->base.acao.sequencia->jogador;
    if (abs_dif_pickup(j->posicao.x,este->destino.x)<0x800 && abs_dif_pickup(j->posicao.y,este->destino.y)<0x800 && !este->iniciou) {
        uvria_CPlayer_SetAnim(j,este->animacao);
        j->estado=15;
        este->iniciou=1;
        return false;
    }
    if (!este->iniciou) {
        uvria_cBall.posicao=este->alvo;
        uvria_CPlayer_SetMoveDest_ponto(j,este->destino);
        uvria_CPlayer_SetUrgency(j,0);
    } else if (j->quadro>=uvria_CAnimManager_s_tAnimData[este->animacao].quadro_acao) {
        uvria_tGame.jogador_bola=j;
        uvria_tGame.modo_bola=3;
        uvria_cBall.spin=uvria_g_vZero3;
        return j->quadro>=65536-j->passo;
    }
    return false;
}
