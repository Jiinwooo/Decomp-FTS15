/* Movimento do jogador durante uma cena, em direção relativa ou posição alvo. */
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
#include "uvria_CPlayer.h"
#include "uvria_fts15_libc.h"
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
    uvria_CNISRelVariable posicao;
    uvria_CNISDirection direcao,face;
    uint8_t modo,urgencia;
    int16_t duracao,rotacao;
    uint16_t distancia;
    uvria_TPoint destino;
} uvria_CNISActionMove_2;
UVRIA_LAYOUT32(uvria_CNISActionMove_2,posicao,0x14);
UVRIA_LAYOUT32(uvria_CNISActionMove_2,direcao,0x20);
UVRIA_LAYOUT32(uvria_CNISActionMove_2,modo,0x28);
UVRIA_LAYOUT32(uvria_CNISActionMove_2,destino,0x30);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao,int delta);
UVRIA_JOGO(_ZN7CPlayer14SetUrgencyTimeEib) extern void uvria_CPlayer_SetUrgencyTime(uvria_CPlayer *jogador,int tempo,bool forca);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador,int urgencia);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador,int rotacao);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
UVRIA_JOGO(_ZN6TPoint15MagnitudeSquareEv) extern int uvria_TPoint_MagnitudeSquare(uvria_TPoint *este);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador,int face);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao,const uvria_CNISScene *cena,uvria_TPoint *ponto);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_ZNK15CNISRelVariable3GetEPK9CNISScene) extern uvria_TPoint uvria_CNISRelVariable_Get(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN7CPlayer20SetAnimFromStateLocoEiii) extern void uvria_CPlayer_SetAnimFromStateLoco(uvria_CPlayer *este,int a,int b,int c);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
static int dif_move(int a,int b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int soma_move(int a,int b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static bool tem_dir_move(const uvria_CNISDirection *d){return d->variavel&&d->variavel->tipo!=2;}
static uvria_TPoint pos_move(uvria_CPlayer *j){return (uvria_TPoint){j->posicao.x,j->posicao.y};}

/* _ZN14CNISActionMove7ProcessEi @002e5ad0
*/
int uvria_CNISActionMove_Process(uvria_CNISActionMove_2 *este,int delta)
{
    uvria_CPlayer *j=este->acao.sequencia->jogador;
    uvria_TPoint dif={dif_move(este->destino.x,j->posicao.x),dif_move(este->destino.y,j->posicao.y)};
    if(este->urgencia==255)uvria_CPlayer_SetUrgencyTime(j,este->duracao,false);
    else{
        uvria_CPlayer_SetUrgency(j,(int)(((float)(int8_t)este->urgencia*0.1f)*4096.0f));
        if(este->duracao!=-1&&este->duracao<=(int16_t)este->acao.tempo)return 1;
    }
    if(este->rotacao==-1)uvria_CPlayer_SetFace_ponto(j,este->destino);
    else uvria_CPlayer_SetFace(j,este->rotacao);
    uvria_CPlayer_SetMoveDest_ponto(j,este->destino);
    if(uvria_TPoint_MagnitudeSquare(&dif)>99)return uvria_CNISAction_Process(&este->acao,delta);
    uvria_CPlayer_Stop(j,este->rotacao);
    return 1;
}

/* _ZN14CNISActionMove4InitEP10CNISActionP13CNISPlayerSeq @002e58b0
 * As comparações do endereço de destino com temporários da pilha não podem dar igualdade; sqrt(NaN) não ocorre em coordenadas válidas de campo.
*/
void uvria_CNISActionMove_Init(uvria_CNISActionMove_2 *este,uvria_CNISAction *anterior,uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao,anterior,seq);
    int modo=este->modo&3;
    if(modo==1){
        uvria_CPlayer *j=este->acao.sequencia->jogador;
        int r;
        if(tem_dir_move(&este->direcao)){
            uvria_TPoint p=pos_move(j);
            r=uvria_CNISDirection_GetRotation(&este->direcao,seq->cena,&p);
        }else r=j->rot;
        uvria_TPoint p=pos_move(j);
        uvria_TPoint proj=uvria_XMATH_Project(r,este->distancia*1024);
        este->destino=(uvria_TPoint){soma_move(p.x,proj.x),soma_move(p.y,proj.y)};
        if(tem_dir_move(&este->face)){
            p=pos_move(j);
            este->rotacao=(int16_t)uvria_CNISDirection_GetRotation(&este->face,seq->cena,&p);
        }else este->rotacao=-1;
    }else if(modo==0){
        uvria_CPlayer *j=este->acao.sequencia->jogador;
        este->destino=uvria_CNISRelVariable_Get(&este->posicao,seq->cena);
        if(tem_dir_move(&este->face)){
            uvria_TPoint p=pos_move(j);
            este->rotacao=(int16_t)uvria_CNISDirection_GetRotation(&este->face,seq->cena,&p);
        }
        if(seq->cena->inicio==0&&j->estado!=4){
            int x=dif_move(este->destino.x,j->posicao.x)/256,y=dif_move(este->destino.y,j->posicao.y)/256;
            int quadrado=(int32_t)((uint32_t)x*x+(uint32_t)y*y);
            double distancia=__builtin_sqrt((double)(float)quadrado);
            int d=(int32_t)((uint32_t)(int32_t)distancia<<8)>>8;
            if(d>128){
                j->estado=4;
                uvria_CPlayer_SetAnimFromStateLoco(j,40,0,384);
                uvria_CPlayer_ClearBlend(j);
            }
        }
    }
}
