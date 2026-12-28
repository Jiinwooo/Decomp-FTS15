/* Atualização da animação de desapontamento. */
#include "uvria_CNISActionSad.h"
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao,*acao_atual;
    void *cabeca,*cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq,cena,0x18);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN13CNISActionSad8PlayAnimEP7CPlayer) extern void uvria_CNISActionSad_PlayAnim(uvria_CNISActionSad *este,uvria_CPlayer *jogador);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao,int delta);

/* _ZN13CNISActionSad7ProcessEi @002e6fd8
*/
int uvria_CNISActionSad_Process(uvria_CNISActionSad *este,int delta)
{
    uvria_CPlayer *j=este->acao.sequencia->jogador;
    if (este->modo==0) uvria_CPlayer_SetMoveDest_ponto(j,uvria_XMATH_Project(j->rot,0x28000));
    else if (este->modo>2) return uvria_CNISAction_Process(&este->acao,delta);
    if ((!este->espera || (int16_t)este->acao.tempo<este->espera) && este->animacao==(uint32_t)j->animacao)
        return uvria_CNISAction_Process(&este->acao,delta);
    uint16_t espera=este->acao.tempo;
    j=este->acao.sequencia->jogador;
    if (!este->modo) este->modo=2;
    else {
        este->modo=0;
        espera=(uint16_t)(espera+uvria_XSYS_Random(60)+60);
    }
    este->espera=(int16_t)espera;
    uvria_CNISActionSad_PlayAnim(este,j);
    return uvria_CNISAction_Process(&este->acao,delta);
}
