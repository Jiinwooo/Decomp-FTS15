/* Deslocamento e gestos do técnico na área técnica. */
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
typedef struct {
    uvria_CNISAction acao;
    uint16_t duracao;
    uint8_t canto_longe,canto_perto;
    uvria_TPoint destino;
    uint8_t olha_bola,gesticula;
} uvria_CNISActionManagerFollow_2;
UVRIA_LAYOUT32(uvria_CNISActionManagerFollow_2,duracao,0x14);
UVRIA_LAYOUT32(uvria_CNISActionManagerFollow_2,destino,0x18);
UVRIA_LAYOUT32(uvria_CNISActionManagerFollow_2,gesticula,0x21);
typedef struct { uvria_TPoint posicao; } uvria_BolaManagerFollow_2;
UVRIA_JOGO(cBall) extern uvria_BolaManagerFollow_2 uvria_cBall;

UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador,int animacao);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador,int urgencia);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao,int delta);
static int32_t soma_manager(int a,int b) { return (int32_t)((uint32_t)a+b); }
static int32_t abs_dif_manager(int a,int b) { int32_t d=(int32_t)((uint32_t)a-b);return d<0?(int32_t)(0u-(uint32_t)d):d; }

/* _ZN23CNISActionManagerFollow14SetNewPositionEb @002e4e78
*/
void uvria_CNISActionManagerFollow_SetNewPosition(uvria_CNISActionManagerFollow_2 *este,bool inicia)
{
    uvria_CPlayer *j=este->acao.sequencia->jogador;
    bool casa=j->desconhecido_2c==0;
    int min=casa?0x10000:-0x70000,max=casa?0x70000:-0x10000;
    int y=(int)((double)(float)uvria_cBall.posicao.y/((double)(float)0x1b8000*0.8)*(double)(float)(max-min));
    y=soma_manager(y,uvria_XSYS_Random(4)*0x4000-0x8000);
    if (y<min) y=min;
    else if (y>max) y=max;
    if (abs_dif_manager(y,este->destino.y)>0x10000 || inicia) {
        este->destino.x=0x138000+uvria_XSYS_Random(3)*0x8000;
        este->destino.y=y;
        este->gesticula=1;
        if ((uint32_t)j->animacao-0x33bu<3) {
            j->estado=15;
            uvria_CPlayer_SetAnim(j,0x33b);
        }
    }
    este->gesticula=uvria_XSYS_Random(2)!=0;
    este->olha_bola=1;
    uvria_CPlayer_SetFace_ponto(j,uvria_cBall.posicao);
}

/* _ZN23CNISActionManagerFollow7ProcessEi @002e4fec
*/
int uvria_CNISActionManagerFollow_Process(uvria_CNISActionManagerFollow_2 *este,int delta)
{
    uvria_CPlayer *j=este->acao.sequencia->jogador;
    if (!uvria_XSYS_Random(1000)) uvria_CNISActionManagerFollow_SetNewPosition(este,false);
    uvria_CPlayer_SetMoveDest_ponto(j,este->destino);
    uvria_CPlayer_SetUrgency(j,0);
    if (!uvria_XSYS_Random(100) || este->olha_bola) {
        uvria_CPlayer_SetFace_ponto(j,uvria_cBall.posicao);
        este->olha_bola=1;
        if (abs_dif_manager(j->rot,j->face)<5) este->olha_bola=0;
    } else {
        uvria_TPoint p=uvria_XMATH_Project(j->rot,0x28000);
        p.x=soma_manager(p.x,j->posicao.x);p.y=soma_manager(p.y,j->posicao.y);
        uvria_CPlayer_SetFace_ponto(j,p);
    }
    if (este->gesticula && (int16_t)este->acao.tempo>=2 && j->rot_destino==-1 &&
        uvria_PLY_ACT_OK(j)==1 && (uint32_t)j->animacao-0x33bu>=3 && (uint32_t)j->mistura_animacao-0x33bu>=3) {
        j->estado=15;
        uvria_CPlayer_SetAnim(j,0x33d);
    }
    if ((int16_t)este->acao.tempo<este->duracao) return uvria_CNISAction_Process(&este->acao,delta);
    if ((uint32_t)j->animacao-0x33bu<3) uvria_CPlayer_SetAnim(j,0x33b);
    return 1;
}
