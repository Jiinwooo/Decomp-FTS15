/* Seleção e finalização de jogadas com a bola. */
#include "uvria_GPA_3.h"
UVRIA_JOGO(tGame) extern uvria_PartidaChute_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_CBallProj *p,uvria_TPoint *saida,int t);
static int uvria_quad_chute_3(const uvria_CPlayer_3 *j,uvria_TPoint ponto){
    int x=(int)((unsigned)j->posicao.x-ponto.x)/1024,y=(int)((unsigned)j->posicao.y-ponto.y)/1024;
    return (int)((unsigned)x*x+(unsigned)y*y);
}
static int uvria_abs_chute_3(int x){return x<0?(int)(0u-x):x;}
static bool uvria_marca_chute_3(uvria_CPlayer_3 *j,int t,int outro){
    if(uvria_tGame.tempo_intercepta[j->time]>uvria_tGame.tempo_intercepta[outro])return true;
    if(j->cabeca_presa)return uvria_tGame.pressao[outro]->dist_bola<j->dist_bola;
    if(uvria_cBall.rapidez_plana<=0xfa5)return false;
    uvria_TPoint a,b,c;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&a,t);int d=uvria_quad_chute_3(j,a);
    uvria_CBallProj_GetTimePos(&uvria_cBallProj,&b,(unsigned)t+1);int e=uvria_quad_chute_3(j,b);
    uvria_CBallProj_GetTimePos(&uvria_cBallProj,&c,j->espera_giro);return d<e&&uvria_quad_chute_3(j,c)>0x1000;
}
/* _Z27GPA_KickSetupSelectionFlagsP7CPlayeriii @00295474
*/
unsigned uvria_GPA_KickSetupSelectionFlags(uvria_CPlayer_3 *este,int t,int reservado,int tipo){
    (void)reservado;int time=este->time,outro=1-time;unsigned f=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero]==este?32:0;
    bool marca=uvria_marca_chute_3(este,t,outro);uvria_TPoint p;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,t);
    if(uvria_tGame.tempo_intercepta[time]<=uvria_tGame.tempo_intercepta[outro]&&uvria_abs_chute_3(p.x)<=0x108000&&uvria_abs_chute_3(p.y)<=0x158000){if(este->ajuste_disputa>0x4000)f|=0x100;}else f|=0x80;
    if(marca)f|=2;int habilidade=este->atributos[8];if(habilidade>=85){f|=4;if(habilidade>89&&((*(volatile int *)&uvria_tGame.quadro/32)&3)==0)f|=0x200;}
    else if(habilidade>74&&((*(volatile int *)&uvria_tGame.quadro/32)&3)==0)f|=4;
    if(tipo>7&&uvria_tGame.distancia_trave[outro]>0xb0000)f&=~0x204u;return f;
}

UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimChute_3 *uvria_CPlayer_GetAnimData(uvria_CPlayer_3 *jogador);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_ZN7CPlayer4TripEii) extern void uvria_CPlayer_Trip(uvria_CPlayer_3 *j,int tipo,int rot);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_CBall *b,int x,int y,int z);
UVRIA_JOGO(_Z18GPA_KickCheckSpeedP7CPlayerP8TPoint3D) extern void uvria_GPA_KickCheckSpeed(uvria_CPlayer_3 *j,uvria_TPoint3D *anterior);
UVRIA_JOGO(_Z21GPA_KickAnimApplySpinP7CPlayer) extern void uvria_GPA_KickAnimApplySpin(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z18ACT_DetectKickTypeP7CPlayer) extern int uvria_ACT_DetectKickType(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
UVRIA_JOGO(_Z23ACT_GetPassTimeFromDest6TPoint) extern int uvria_ACT_GetPassTimeFromDest(uvria_TPoint destino);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time,int camisa);
UVRIA_JOGO(_Z25GC_GetDifferentControllerP11TController) extern uvria_ControleChute_3 *uvria_GC_GetDifferentController(uvria_ControleChute_3 *j);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool imediato,uvria_ControleChute_3 *controle,int numero);
UVRIA_JOGO(_Z13ACT_LobFinishii) extern void uvria_ACT_LobFinish(int time,int numero);
UVRIA_JOGO(_Z14ACT_ShotFinishii) extern void uvria_ACT_ShotFinish(int time,int numero);
UVRIA_JOGO(_Z14ACT_PassFinishii) extern void uvria_ACT_PassFinish(int time,int numero);
UVRIA_JOGO(_Z19ACT_ClearanceFinishii) extern void uvria_ACT_ClearanceFinish(int time,int numero);
UVRIA_JOGO(_Z21GC_PlayKickCommentaryiii) extern void uvria_GC_PlayKickCommentary(int time,int numero,int tipo);
UVRIA_JOGO(_Z14STAT_PassStartii) extern void uvria_STAT_PassStart(int time,int numero);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool tudo);
static void uvria_chute_movimento_3(uvria_CPlayer_3 *j,uvria_TPoint3D *anterior){
    if(uvria_tGame.fase==3&&(*(volatile int *)&uvria_cBall.posicao.z)<0x4000){int ang=uvria_XMATH_ArcTan((int)(0u-j->velocidade.y),j->velocidade.x);uvria_CPlayer_Trip(j,20,ang);}
    uvria_XMATH_ArcTan((int)(0u-j->chute_vel.y),j->chute_vel.x);uvria_CBall_SetVel(&uvria_cBall,j->chute_vel.x,j->chute_vel.y,j->chute_vel.z);
    uvria_GPA_KickCheckSpeed(j,anterior);uvria_cBall.derivados_iniciais[0]=j->chute_giro.x;uvria_cBall.derivados_iniciais[1]=j->chute_giro.y;uvria_cBall.derivados_iniciais[2]=j->chute_giro.z;uvria_GPA_KickAnimApplySpin(j);
}
static void uvria_chute_receptor_3(uvria_ControleChute_3 *controle,uvria_CPlayer_3 *j,int time){
    unsigned camisa=j->receptor;if(camisa>=11){uvria_tGame.motivo_cancelado=6;uvria_tGame.lado_cancelado=time;uvria_tGame.alvo_cancelado=-1;return;}
    uvria_PasseChute_3 *p=&uvria_tGame.passe[time];p->ativo=1;if(&p->alvo!=&controle->alvo)p->alvo=controle->alvo;
    p->tempo=uvria_ACT_GetPassTimeFromDest(controle->alvo);p->jogador=(int8_t)(j->receptor);
    if(!uvria_GC_PlayerIsControlled(time,p->jogador)){uvria_ControleChute_3 *outro=uvria_GC_GetDifferentController(controle);uvria_GC_SelectPlayerControlSetToPlayer(1,true,outro,p->jogador);}
    j->receptor=255;
}
/* _Z14GPA_KickFinishP11TControllerP7CPlayerii @002957d4
*/
void uvria_GPA_KickFinish(uvria_ControleChute_3 *controle,uvria_CPlayer_3 *j,int time,int numero){
    const uvria_AnimChute_3 *an=uvria_CPlayer_GetAnimData(j);uvria_TPoint3D antes=uvria_cBall.velocidade;int acao=j->tipo_acao;uvria_chute_movimento_3(j,&antes);
    uvria_tGame.rasteiro=an->flags&1;uvria_tGame.aereo=0;if(!uvria_tGame.rasteiro&&(*(volatile int *)&uvria_cBall.posicao.z)>0x4000&&uvria_tGame.sem_chute>15&&uvria_tGame.sem_chute<=(*(volatile int *)&uvria_tGame.tempo_aereo))uvria_tGame.aereo=1;
    uvria_tGame.especial=(uint8_t)an->flags>>7;int tipo=uvria_ACT_DetectKickType(j);if(uvria_tGame.fase==1)uvria_tGame.lado=time;
    uvria_ACT_PassCancel();uvria_chute_receptor_3(controle,j,time);
    switch(tipo){case 1:uvria_ACT_ShotFinish(time,numero);break;case 2:uvria_ACT_PassFinish(time,numero);break;case 3:case 6:uvria_ACT_LobFinish(time,numero);break;case 5:uvria_ACT_ClearanceFinish(time,numero);break;}
    uvria_tGame.ultima_acao=acao;
    if(uvria_tGame.fase==1&&(*(volatile int *)&uvria_tGame.tempo)>30)uvria_GC_PlayKickCommentary(time,numero,tipo);
    uvria_tGame.bola_sem_toque=0;uvria_tGame.limite_bola=512;uvria_tGame.sem_chute=0;
    if(tipo!=1){uvria_tGame.passes[time]=(unsigned)uvria_tGame.passes[time]+1;uvria_tGame.sem_passe=0;unsigned fase=uvria_tGame.fase;if(fase==1||(uvria_tGame.etapa==2&&fase<16&&((1u<<fase)&0x80fcu)))uvria_STAT_PassStart(time,numero);}
    uvria_GC_ControllerZeroAll(false);
}
extern double sqrt(double x);
extern float sinf(float x),cosf(float x);
extern void *memcpy(void *destino,const void *origem,size_t n);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_CBallProj *p,uvria_TPoint3D *saida,int t);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z12GU_IsRotWide6TPointS_i) extern bool uvria_GU_IsRotWide(uvria_TPoint pos,uvria_TPoint alvo,int rot);
UVRIA_JOGO(_ZN7CPlayer11IsSprintingEv) extern bool uvria_CPlayer_IsSprinting(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer22SetAnimFromStateActionEiiiiiiP12TActionSetupii) extern int uvria_CPlayer_SetAnimFromStateAction(uvria_CPlayer_3 *j,int rot,int vel,int modo,int inicio,int flags,int passo,uvria_TActionSetup *setup,int janelas,int limite);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_CPlayer_3 *j,uvria_TActionSetup *setup,int tipo);
static void uvria_restaura_drible_3(uvria_CPlayer_3 *este,const uvria_CPlayer_3 *salvo){
    /* A atribuição de CPlayer não copia os campos de preenchimento em 56, 76, 113 e 12a. Os intervalos nomeados também acompanham o ponteiro situacao quando ele cresce no ARM64. */
#define UVRIA_TRECHO_DRIBLE(inicio,fim) memcpy(&este->inicio,&salvo->inicio,offsetof(uvria_CPlayer_3,fim)-offsetof(uvria_CPlayer_3,inicio))
    UVRIA_TRECHO_DRIBLE(rot_destino,desconhecido_56);UVRIA_TRECHO_DRIBLE(destino,desconhecido_76);
    UVRIA_TRECHO_DRIBLE(pos_futura,desconhecido_113);UVRIA_TRECHO_DRIBLE(ponto_tomada,desconhecido_12a);
    memcpy(&este->tipo_acao,&salvo->tipo_acao,sizeof(*este)-offsetof(uvria_CPlayer_3,tipo_acao));
#undef UVRIA_TRECHO_DRIBLE
}
/* _Z21GPA_DribblingStopBallP7CPlayer @002dafe0
 * 0x2db358–0x2db378: a restauração testa se o jogador recebido é a própria cópia automática criada dentro desta chamada. O chamador não pode passar o endereço desse objeto de duração ainda não iniciada; as nove instruções exclusivas da autoatribuição são impossíveis.
*/
int uvria_GPA_DribblingStopBall(uvria_CPlayer_3 *este){
    uvria_TPoint3D p;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,11);
    int dx=(int)((unsigned)p.x-este->posicao.x)/256,dy=(int)((unsigned)p.y-este->posicao.y)/256;
    int q=(int)((unsigned)dx*dx+(unsigned)dy*dy);double raiz=sqrt((double)(float)q);int dist=256u*(raiz==raiz?(int)raiz:0);
    if(uvria_PLY_ACT_OK(este)!=1||este->tipo_acao==12||dist>=65536||p.z>=5120)return 0;
    uvria_TPoint pos={este->posicao.x,este->posicao.y},bola={uvria_cBall.posicao.x,uvria_cBall.posicao.y};bool largo=uvria_GU_IsRotWide(pos,bola,este->rot);
    if(dist>=16384&&!largo)return 0;
    uvria_CPlayer_3 salvo=*este;int rot=este->rot;este->cabeca_presa=1;
    if(uvria_tGame.drible_time!=este->time||uvria_tGame.drible_numero!=este->numero){uvria_tGame.drible_inicio=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};uvria_tGame.drible_time=este->time;uvria_tGame.drible_numero=este->numero;}
    uvria_tGame.drible_rot=rot;este->estado=2;int modo=uvria_CPlayer_IsSprinting(este)?48:(este->urgencia>1024?32:24);uvria_TActionSetup acao;
    if(uvria_CPlayer_SetAnimFromStateAction(este,rot,0,modo,11,0,1024,&acao,1,-1)!=1){uvria_restaura_drible_3(este,&salvo);return 0;}
    uvria_CPlayer_ActionTendSetup(este,&acao,12);este->rot_controle=acao.rot;float a=(float)(int)((unsigned)acao.rot*2)*3.1415927f/16384.f;
    este->chute_vel.x=(int)(sinf(a)*16384.f);este->chute_vel.y=-(int)(cosf(a)*16384.f);return 1;
}
