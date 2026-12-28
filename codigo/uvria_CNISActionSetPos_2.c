/* Ação que posiciona e orienta o jogador de uma cena. */
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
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
    uvria_CNISAction acao;
    uvria_CNISRelVariable ponto;
    uvria_CNISDirection direcao;
    uvria_TPoint3D posicao;
    int16_t rotacao;
} uvria_CNISActionSetPos_2;
UVRIA_LAYOUT32(uvria_CNISActionSetPos_2,ponto,0x14);
UVRIA_LAYOUT32(uvria_CNISActionSetPos_2,direcao,0x20);
UVRIA_LAYOUT32(uvria_CNISActionSetPos_2,posicao,0x24);
UVRIA_LAYOUT32(uvria_CNISActionSetPos_2,rotacao,0x30);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador,int x,int y,int z);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao,const uvria_CNISScene *cena,uvria_TPoint *ponto);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador,int rotacao,bool ja);

/* _ZN16CNISActionSetPos4InitEP10CNISActionP13CNISPlayerSeq @002e7548
*/
void uvria_CNISActionSetPos_Init(uvria_CNISActionSetPos_2 *este,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao,anterior,seq);
    if (!este->acao.atualiza_ao_iniciar) return;
    uvria_CPlayer *jogador=este->acao.sequencia->jogador;
    este->posicao=uvria_CNISRelVariable_Get3D(&este->ponto,seq->cena);
    uvria_CPlayer_SetPos(jogador,este->posicao.x,este->posicao.y,este->posicao.z);
    if (este->direcao.variavel && este->direcao.variavel->tipo!=2)
        este->rotacao=(int16_t)uvria_CNISDirection_GetRotation(&este->direcao,seq->cena,(uvria_TPoint *)(void *)&este->posicao);
    int rot=este->direcao.variavel && este->direcao.variavel->tipo!=2?este->rotacao:jogador->rot;
    uvria_CPlayer_Reset(jogador);
    uvria_CPlayer_SetRot(jogador,rot,true);
    este->acao.vt->Process(&este->acao,0);
}
