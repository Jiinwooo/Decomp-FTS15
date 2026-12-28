/* Finalização de ações de futebol e interação entre os jogadores. */
#include "uvria_CPlayer.h"
typedef struct { uint8_t desconhecido_0[100 + UVRIA_PONTEIROS(4)]; uint16_t rotacao; } uvria_Animacao_act;
typedef struct {
 uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)]; uvria_CPlayer *jogadores[2][11]; uint8_t desconhecido_6c[0x8ece - 0x6c + UVRIA_PONTEIROS(77)];uint16_t bloqueio;
 uint8_t desconhecido_8ed0[4], passe_a, desconhecido_8ed5[0x13]; int tempo_a;uint16_t estado_a;
 uint8_t desconhecido_8eee[11 + UVRIA_PONTEIROS(1)], espera_a, desconhecido_8efa[2], passe_b, desconhecido_8efd[0x13];int tempo_b;uint16_t estado_b;
 uint8_t desconhecido_8f16[11 + UVRIA_PONTEIROS(1)], espera_b, desconhecido_8f22[0x9160 - 0x8f22 + UVRIA_PONTEIROS(1)];int tempo_chute;
} uvria_TGame_act;
UVRIA_LAYOUT32(uvria_TGame_act,tempo_a,0x8ee8);
UVRIA_LAYOUT32(uvria_TGame_act,espera_b,0x8f21);
UVRIA_LAYOUT32(uvria_TGame_act,tempo_chute,0x9160);
UVRIA_JOGO(tGame) extern uvria_TGame_act uvria_tGame;
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int camisa,bool ativo,int tipo,const char *acao);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z14STAT_ShotStartii) extern void uvria_STAT_ShotStart(int time,int camisa);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Animacao_act *uvria_CPlayer_GetAnimData(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer *jogador,uvria_TPoint onde);
UVRIA_JOGO(_ZN7CPlayer20SetAnimFromStateLocoEiii) extern void uvria_CPlayer_SetAnimFromStateLoco(uvria_CPlayer *jogador,int modo,int angulo,int tempo);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_CPlayer *jogador,bool direto);
/* _Z19ACT_ClearanceFinishii @00294c48 */
void uvria_ACT_ClearanceFinish(int time, int camisa)
{
    uvria_GL_SetTouch(time,camisa,true,6,"Clearance");
}
/* _Z13ACT_LobFinishii @002972f8 */
void uvria_ACT_LobFinish(int time,int camisa)
{
    uvria_GL_SetTouch(time,camisa,true,3,"Lob");
}
/* _Z14ACT_PassFinishii @002985bc
*/
void uvria_ACT_PassFinish(int time,int camisa)
{
    int estado=uvria_tGame.jogadores[time][camisa]->estado;
    uvria_GL_SetTouch(time,camisa,true,(estado==8 || estado==17) ? 10 : 1,"Pass");
}
/* _Z14ACT_PassCancelv @00298bac */
void uvria_ACT_PassCancel(void)
{
    uvria_tGame.passe_a=0;uvria_tGame.tempo_a=0;uvria_tGame.espera_a=0;uvria_tGame.estado_a=0;
    uvria_tGame.passe_b=0;uvria_tGame.tempo_b=0;uvria_tGame.espera_b=0;uvria_tGame.estado_b=0;uvria_tGame.bloqueio=0;
}
/* _Z14ACT_ShotFinishii @00299fe8 */
void uvria_ACT_ShotFinish(int time,int camisa)
{
    uvria_tGame.tempo_chute=0;uvria_GL_SetTouch(time,camisa,true,2,"Shot");uvria_STAT_ShotStart(time,camisa);
}
/* _Z16ACT_GetImpactRotP7CPlayerS0_ @0029b344 */
int uvria_ACT_GetImpactRot(uvria_CPlayer *a,uvria_CPlayer *b)
{
    int32_t soma_x=(uint32_t)a->velocidade.x+b->velocidade.x,soma_y=(uint32_t)a->velocidade.y+b->velocidade.y;
    int32_t x=(uint32_t)a->velocidade.x-b->velocidade.x+soma_x/2;
    int32_t y=(uint32_t)a->velocidade.y-b->velocidade.y+soma_y/2;
    return uvria_XMATH_ArcTan(0u-(uint32_t)y,x);
}
/* _Z30ACT_PressureJostleStandDisableP7CPlayer @0029b68c
*/
void uvria_ACT_PressureJostleStandDisable(uvria_CPlayer *jogador)
{
    if(jogador->estado==0 && jogador->queda==5) uvria_CPlayer_SetStateStand(jogador,false);
}
/* _Z29ACT_PressureJostleStandEnableP7CPlayerS0_ @0029b6b0
*/
void uvria_ACT_PressureJostleStandEnable(uvria_CPlayer *jogador,uvria_CPlayer *outro)
{
    if(jogador->estado!=0)return;
    int rot=uvria_CPlayer_GetRotPoint(jogador,(uvria_TPoint){outro->posicao.x,outro->posicao.y});
    unsigned base=8192u-(uint32_t)rot+jogador->rot;
    int angulo=(int)(base&16383u)-8192;
    if(angulo>=-2365 && angulo<=2365)return;
    if(jogador->queda==5){
        const uvria_Animacao_act *anim=uvria_CPlayer_GetAnimData(jogador);
        int dif=(int)((anim->rotacao-base+16384u)&16383u)-8192;
        if(dif>=-2048 && dif<=2048)return;
    }
    jogador->estado=0;uvria_CPlayer_SetAnimFromStateLoco(jogador,5,angulo,0);
}
/* O TPoint3D entra nos registradores por valor; o ajudante não usa seu parâmetro ponto.
 * A chamada é mantida com uma referência C válida, sem converter a coordenada x em endereço. */
typedef struct { uint8_t desc[0x120 + UVRIA_PONTEIROS(1)];int rotacao_chute;uint8_t desc_124[0x38];uvria_TPoint3D alvo; } uvria_Chutador_act;
typedef struct uvria_Controle_act uvria_Controle_act;
UVRIA_JOGO(_Z18ACT_ClearanceSetupP11TControllerP7CPlayerP8TPoint3Di) extern void uvria_ACT_ClearanceSetup(uvria_Controle_act *controle,uvria_Chutador_act *jogador,const uvria_TPoint3D *ponto,int modo);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_Chutador_act *jogador,uvria_TActionSetup *acao,int tipo);
UVRIA_JOGO(_ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii) extern int uvria_CPlayer_NewPlayerStateXFKick(uvria_Chutador_act *jogador,uvria_TPoint3D ponto,int angulo,int tipo,uvria_TActionSetup *acao,int lado,int outro);
/* _Z17ACT_ClearanceInitP11TControllerP7CPlayer8TPoint3D @00294a20
*/
int uvria_ACT_ClearanceInit(uvria_Controle_act *controle,uvria_Chutador_act *jogador,uvria_TPoint3D ponto)
{
    uvria_TActionSetup acao;
    uvria_ACT_ClearanceSetup(controle,jogador,&ponto,-1);
    if(uvria_CPlayer_NewPlayerStateXFKick(jogador,jogador->alvo,jogador->rotacao_chute,5,&acao,-1,-1)!=1)return 1;
    uvria_CPlayer_ActionTendSetup(jogador,&acao,5);return 2;
}
