/* Ações com a bola: velocidade do chute e saídas do goleiro. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[4];
    uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[0xc],equipe,numero,desconhecido_2e[2];
    int32_t estado;
    uint8_t desconhecido_34[0x68-0x34];
    bool cabeca_presa;
    uint8_t desconhecido_69[0x130-0x69 + UVRIA_PONTEIROS(1)];
    int8_t acao;
    uint8_t desconhecido_131[3];
    uint16_t rot_acao;
    uint8_t desconhecido_136[0x15c-0x136];
    uvria_TPoint3D chute,spin_chute;
} uvria_CPlayer_GPA_2;
UVRIA_LAYOUT32(uvria_CPlayer_GPA_2,chute,0x15c);
UVRIA_LAYOUT32(uvria_CPlayer_GPA_2,rot_acao,0x134);
UVRIA_TAMANHO32(uvria_CPlayer_GPA_2,0x174);

typedef struct {
    uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(2)];
    uint32_t flags;
    uint8_t desconhecido_10[0x6e - 0x10 + UVRIA_PONTEIROS(2)];
    int16_t min_chute;
    uint8_t desconhecido_70[4];
    int16_t min_2d,max_chute;
    uint8_t desconhecido_78[2],tipo,desconhecido_7b[9];
} uvria_Anim_GPA_2;
UVRIA_LAYOUT32(uvria_Anim_GPA_2,min_chute,0x6e);
UVRIA_TAMANHO32(uvria_Anim_GPA_2,0x84);
typedef struct { uvria_TPoint3D posicao,passo; } uvria_CBall_GPA_2;
UVRIA_JOGO(cBall) extern uvria_CBall_GPA_2 uvria_cBall;
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_Anim_GPA_2 *uvria_CPlayer_GetAnimData(uvria_CPlayer_GPA_2 *jogador);
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *ponto);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *este);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *este,int tamanho);
UVRIA_JOGO(_Z17XMATH_Normalize2D8TPoint3Di) extern uvria_TPoint3D uvria_XMATH_Normalize2D(uvria_TPoint3D origem,int tamanho);

static int32_t soma_gpa(int a,int b) { return (int32_t)((uint32_t)a+b); }
static int32_t mult_gpa(int a,int b) { return (int32_t)((uint32_t)a*b); }

/* _Z18GPA_KickCheckSpeedP7CPlayerP8TPoint3D @002951e4
*/
void uvria_GPA_KickCheckSpeed(uvria_CPlayer_GPA_2 *este,uvria_TPoint3D *desejado)
{
    uvria_Anim_GPA_2 *a=uvria_CPlayer_GetAnimData(este);
    if (este->estado==13 && (a->flags&1)) {
        int atual=uvria_XMATH_Mag3D(&uvria_cBall.passo),alvo=uvria_XMATH_Mag3D(desejado);
        if (a->tipo==2 && uvria_cBall.passo.z<atual/5) uvria_cBall.passo.z=atual/5;
        int min=uvria_XMATH_InterpolateClamp(a->min_chute,0,16,4005,21627);
        int max=uvria_XMATH_InterpolateClamp(a->max_chute,0,16,4005,21627);
        int teto=soma_gpa(alvo/4,mult_gpa(max,3)/4);
        if (atual>teto) uvria_XMATH_Normalize3D(&uvria_cBall.passo,teto);
        else {
            int piso=soma_gpa(alvo/4,mult_gpa(min,3)/4);
            if (atual<piso) uvria_XMATH_Normalize3D(&uvria_cBall.passo,piso);
        }
    } else if (a->flags&16) {
        int atual=uvria_XMATH_Mag3D(&uvria_cBall.passo),alvo=uvria_XMATH_Mag3D(desejado);
        if (alvo<6408) alvo=6408;
        if (atual>alvo) uvria_XMATH_Normalize3D(&uvria_cBall.passo,alvo);
    } else {
        int atual=uvria_XMATH_Mag((const uvria_TPoint *)(const void *)&uvria_cBall.passo);
        int i=uvria_XMATH_InterpolateClamp(atual,4005,21627,0,16);
        if (i>a->max_chute || i<a->min_2d) {
            int teto=i>a->max_chute?a->max_chute:a->min_2d;
            int alvo=uvria_XMATH_InterpolateClamp(teto,0,16,4005,21627);
            uvria_TPoint3D p=uvria_XMATH_Normalize2D(uvria_cBall.passo,alvo);
            uvria_cBall.passo.x=p.x;uvria_cBall.passo.y=p.y;
        }
    }
}

typedef struct { uint8_t desconhecido_0[0x4]; } uvria_TController_GPA_2;
typedef struct { uint8_t desconhecido_0[4]; uvria_TController_GPA_2 *lista[6]; int32_t individual; } uvria_Controles_GPA_2;
UVRIA_TAMANHO32(uvria_Controles_GPA_2,32);
typedef struct {
    uint8_t desconhecido_0[0x89bc + UVRIA_PONTEIROS(81)];
    uvria_Controles_GPA_2 controles[2];
    uint8_t desconhecido_89fc[0x8a40-0x89fc];
    int32_t time;
    uint8_t desconhecido_8a44[8];
    int32_t time_passe;
    uint8_t desconhecido_8a50[9],time_toque;
    uint8_t desconhecido_8a5a[0x8a68-0x8a5a];
    int32_t time_posse;
    uint8_t desconhecido_8a6c[0x8aec-0x8a6c + UVRIA_PONTEIROS(2)];
    uint16_t rot_goleiro;
    int8_t equipe_goleiro,numero_goleiro;
    uvria_TPoint pos_goleiro;
    uint8_t desconhecido_8af8[0x8ecc-0x8af8 + UVRIA_PONTEIROS(7)];
    int16_t time_acao,tipo_acao,jogador_acao;
    uint8_t desconhecido_8ed2[0x9158-0x8ed2 + UVRIA_PONTEIROS(2)];
    uvria_CPlayer_GPA_2 *jogador_mao;
    uint8_t desconhecido_915c[0x9170-0x915c];
    int32_t contador_acao;
} uvria_TGame_GPA_2;
UVRIA_LAYOUT32(uvria_TGame_GPA_2,time,0x8a40);
UVRIA_LAYOUT32(uvria_TGame_GPA_2,rot_goleiro,0x8aec);
UVRIA_LAYOUT32(uvria_TGame_GPA_2,jogador_mao,0x9158);
UVRIA_LAYOUT32(uvria_TGame_GPA_2,contador_acao,0x9170);
typedef struct { uint8_t desconhecido_0[0x32f0]; } uvria_CBallProj_GPA_2;
UVRIA_JOGO(tGame) extern uvria_TGame_GPA_2 uvria_tGame;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj_GPA_2 uvria_cBallProj;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_CPlayer_GPA_2 *este);
UVRIA_JOGO(_ZN7CPlayer14GetActionPointEP8TPoint3D) extern void uvria_CPlayer_GetActionPoint(uvria_CPlayer_GPA_2 *este,uvria_TPoint3D *ponto);
UVRIA_JOGO(_ZN5CBall16SetBallMoveToPosEP8TPoint3DS0_S0_ii) extern int uvria_CBall_SetBallMoveToPos(uvria_CBall_GPA_2 *este,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo,int forca);
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj_GPA_2 *este,int tempo);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_CBallProj_GPA_2 *este,uvria_TPoint3D *ponto,int tempo);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_CPlayer_GPA_2 *este,uvria_TActionSetup *preparo,int tipo);
UVRIA_JOGO(_ZN5CBall9ApplySpinEP8TPoint3DS1_ii) extern void uvria_CBall_ApplySpin(uvria_CBall_GPA_2 *este,uvria_TPoint3D *a,uvria_TPoint3D *b,int c,int d);
UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool auto_selecao,uvria_TController_GPA_2 *controle);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo,int time,bool a);

/* _Z24GPA_GoalkeeperActionKickP7CPlayer @00294c80
*/
void uvria_GPA_GoalkeeperActionKick(uvria_CPlayer_GPA_2 *este)
{
    uvria_CPlayer_GetAnimData(este);
    este->velocidade=(uvria_TPoint3D){0,0,0};
    int tempo=uvria_CPlayer_GetActionTime(este);
    uvria_TActionSetup preparo;
    preparo.b=0;preparo.a=tempo;preparo.rot=este->rot;preparo.velocidade=uvria_g_vZero3;
    este->rot_acao=este->rot;
    uvria_TPoint3D destino;
    uvria_CPlayer_GetActionPoint(este,&destino);
    uvria_CBall_SetBallMoveToPos(&uvria_cBall,&uvria_cBall.passo,uvria_cBall.posicao,destino,tempo,0);
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,tempo);
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&preparo.destino,tempo);
    uvria_CPlayer_ActionTendSetup(este,&preparo,10);
    uvria_CBall_ApplySpin(&uvria_cBall,&este->spin_chute,&este->chute,-0x400,0);
    uvria_GC_SelectPlayerReSelect(false,uvria_tGame.controles[uvria_tGame.time].lista[0]);
    uvria_ACT_PassCancel();
    uvria_GL_NewPlayMode(1,uvria_tGame.time,true);
    uvria_tGame.tipo_acao=(int16_t)(este->acao+6);
    uvria_tGame.time_acao=-1;
    uvria_tGame.jogador_acao=0;
}

UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int jogador,bool a,int tipo,const char *texto);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot,int distancia);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_CBall_GPA_2 *este,int x,int y,int z);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool a);

/* _Z31GPA_GoalkeeperActionDribbleInitP7CPlayer @002db558
 * O teste de alias entre uma posição local e tGame a 0x8af0 só pode ser falso em uma pilha válida.
*/
void uvria_GPA_GoalkeeperActionDribbleInit(uvria_CPlayer_GPA_2 *este)
{
    uvria_GL_SetTouch(uvria_tGame.time,0,true,8,"GK Dribble");
    este->cabeca_presa=true;
    if (uvria_tGame.equipe_goleiro!=este->equipe || uvria_tGame.numero_goleiro!=este->numero) {
        uvria_tGame.pos_goleiro=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
        uvria_tGame.equipe_goleiro=(int8_t)este->equipe;
        uvria_tGame.numero_goleiro=(int8_t)este->numero;
    }
    uvria_tGame.rot_goleiro=este->rot;
    uvria_TPoint p=uvria_XMATH_Project(este->rot,0);
    uvria_CBall_SetVel(&uvria_cBall,soma_gpa(este->velocidade.x,p.x),soma_gpa(este->velocidade.y,p.y),-98);
    p=uvria_XMATH_PointProject((uvria_TPoint){este->posicao.x,este->posicao.y},este->rot,0x2aaa);
    uvria_cBall.posicao.x=p.x;uvria_cBall.posicao.y=p.y;
    uvria_GC_ControllerZeroAll(false);
    uvria_tGame.jogador_mao=NULL;
}

UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time,int jogador);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool a,uvria_TController_GPA_2 *controle,int jogador);
UVRIA_JOGO(_Z14ACT_PassFinishii) extern void uvria_ACT_PassFinish(int time,int jogador);

/* _Z25GPA_GoalkeeperActionThrowP7CPlayer @00294df4
*/
void uvria_GPA_GoalkeeperActionThrow(uvria_CPlayer_GPA_2 *este)
{
    uvria_GL_SetTouch(uvria_tGame.time,0,true,1,"GK Throw");
    uvria_CBall_SetVel(&uvria_cBall,este->chute.x,este->chute.y,soma_gpa(este->chute.z,0x100));
    uvria_GC_ControllerZeroAll(true);
    if (!uvria_GC_PlayerIsControlled(uvria_tGame.time,0)) uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.controles[uvria_tGame.time].lista[0],0);
    uvria_ACT_PassFinish(uvria_tGame.time,0);
    uvria_tGame.jogador_mao=NULL;
    uvria_tGame.contador_acao=-15;
    uvria_GL_NewPlayMode(1,uvria_tGame.time,true);
    uvria_tGame.tipo_acao=6;
    uvria_tGame.time_acao=este->equipe;
    uvria_tGame.jogador_acao=0;
    uvria_tGame.contador_acao=0;
    if (uvria_CMatchSetup_ms_tInfo.modo==7) uvria_tGame.time_acao=0;
    uvria_tGame.time_posse=uvria_tGame.time_passe=uvria_tGame.time;
    uvria_tGame.time_toque=(uint8_t)uvria_tGame.time;
}
