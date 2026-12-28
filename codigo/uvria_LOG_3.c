/* Critérios para a arbitragem e as bolas paradas. */
#include "uvria_LOG_3.h"
UVRIA_JOGO(tGame) extern uvria_PartidaLOG_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaLOG_3 uvria_cBall;
static int uvria_ang_log_3(unsigned a,unsigned b){int d=(int)((a+8192-b)&16383)-8192;return d<0?-d:d;}
static unsigned uvria_rot_canto_3(unsigned r,int x,int y){
    if(y<=0){if(x<0&&!(r>=4096&&r<=8192))return r<4096?4096:8192;if(x>0&&!(r>=8192&&r<=12288))return r>=8192?12288:8192;}
    else{if(x<0&&r>4096)return r>8192?0:4096;if(x>0&&(r>>12)<=2)return r<4096?16383:12288;}return r;
}
/* _Z26LOG_SetPieceMarkerValidatev @002cb54c
*/
void uvria_LOG_SetPieceMarkerValidate(void){
    unsigned r=(unsigned)uvria_tGame.rot&16383;
    switch(uvria_tGame.fase){case 2:{unsigned frente=uvria_tGame.lado?0:8192;
        if(uvria_ang_log_3(r,frente)>2048){unsigned a=frente+2048,b=frente-2048;r=uvria_ang_log_3(b,r)<=uvria_ang_log_3(a,r)?b:a;}break;}
    case 8:if(uvria_cBall.posicao.x<=0){if(r-227<0x2f1eu){if(r>0x1f1d)r=0x1f1d;}else r=227;}
        else if(r-4096<0x2f1eu){if(r<0x20e3)r=0x20e3;}else r=(unsigned)-227;break;
    case 7:r=uvria_rot_canto_3(r,uvria_cBall.posicao.x,uvria_cBall.posicao.y);break;default:break;}
    uvria_tGame.rot=r&16383;
}

UVRIA_JOGO(_ZN9CGameData18GetRolePlayerIndexEi7TTDRole) extern int uvria_CGameData_GetRolePlayerIndex(int t,int papel);
UVRIA_JOGO(_Z26GAI_FORMATION_NUMSTATICDEFi) extern int uvria_GAI_FORMATION_NUMSTATICDEF(int time);
UVRIA_JOGO(_Z26GAI_FORMATION_NUMSTATICMIDi) extern int uvria_GAI_FORMATION_NUMSTATICMID(int time);
static int uvria_lateral_log_3(int t){
    int cobrador=uvria_tGame.proximo[uvria_tGame.lado];int d=uvria_GAI_FORMATION_NUMSTATICDEF(t),m=uvria_GAI_FORMATION_NUMSTATICMID(t);
    bool lado=(int)((unsigned)uvria_cBall.posicao.x*(1-2*t))>0;int perto=lado?1:d;
    if(d>3&&!uvria_tGame.jogadores[t][perto]->trava_estado)return perto;
    int proximo=lado?d+1:d+m;return uvria_tGame.jogadores[t][proximo]->trava_estado?cobrador:proximo;
}
/* _Z41LOG_SetPieceGetKickTakerIndexFromPlayModeiii @002c9974
*/
int uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(int modo,int time,int id){
    switch(modo){
    case 4:if(id==-1)return uvria_CGameData_GetRolePlayerIndex(time,2);
        for(int i=0;i<10;i++){const uvria_FichaLOG_3 *j=&uvria_tGame.equipes[time].elenco[i];if(j->id==id&&j->situacao<2)return i;}return 10;
    case 5:return uvria_CGameData_GetRolePlayerIndex(time,1);
    case 7:return uvria_CGameData_GetRolePlayerIndex(time,(uvria_cBall.posicao.x<0)!=(uvria_cBall.posicao.y<0)?4:3);
    case 8:return uvria_lateral_log_3(time);
    default:return 10;}
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10GetTrueRotEv) extern uint16_t uvria_CPlayer_GetTrueRot(const uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z23GM_PointIsBetweenPoints6TPointS_S_i) extern bool uvria_GM_PointIsBetweenPoints(uvria_TPoint a,uvria_TPoint b,uvria_TPoint c,int abertura);
UVRIA_JOGO(_Z10GL_SetFoulP7CPlayerS0_iii6TPoint) extern void uvria_GL_SetFoul(uvria_CPlayer_3 *j,uvria_CPlayer_3 *vitima,int t,int camisa,int outra,uvria_TPoint p);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int r);
static uvria_TPoint uvria_pos_log_3(const uvria_CPlayer_3 *j){return (uvria_TPoint){j->posicao.x,j->posicao.y};}
static uvria_TPoint uvria_bola_log_3(void){return (uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};}
static int uvria_abs_log_3(int x){return x<0?(int)(0u-x):x;}
static void uvria_vantagem_log_3(uvria_CPlayer_3 *j,uvria_CPlayer_3 *v){
    if(uvria_tGame.vantagem)return;uvria_tGame.vantagem=420;
    uvria_tGame.local_falta=uvria_pos_log_3(v);uvria_tGame.marcou=0;
    if((int)((unsigned)uvria_cBall.posicao.y*(2*j->time-1))<0)uvria_tGame.vantagem=60;
    uvria_tGame.lado_falta=j->time;uvria_tGame.infrator=j->numero;uvria_tGame.vitima=v->numero;uvria_tGame.j_infrator=j;uvria_tGame.j_vitima=v;
    int r=uvria_XSYS_Random(2);uvria_SNDGAME_Crowd_PlayReaction((unsigned)r+4);
}
/* _Z16LOG_FoulEvaluateRbP7CPlayerS1_ @002c0ae8
*/
void uvria_LOG_FoulEvaluate(bool *resultado,uvria_CPlayer_3 *j,uvria_CPlayer_3 *v){
    int t=j->time;*resultado=true;if(uvria_CMatchSetup_ms_tInfo.modo==7)return;int sinal=1-2*t;
    if((int)((unsigned)v->posicao.y*sinal)<-0x128000&&uvria_abs_log_3(v->posicao.x)<0xb0000)*resultado=false;
    if((int)((unsigned)uvria_cBall.posicao.y*sinal)>0)*resultado=false;
    if(v->dist_bola>16384&&uvria_tGame.pressao[1-j->time]<2048&&j->estado==9)*resultado=false;
    int a=uvria_CPlayer_GetRotPoint(j,uvria_pos_log_3(v)),b=uvria_CPlayer_GetTrueRot(v);
    if(uvria_ang_log_3(a,b)<1024&&v->dist_bola<j->dist_bola)*resultado=false;
    if(uvria_GM_PointIsBetweenPoints(uvria_pos_log_3(v),uvria_pos_log_3(j),uvria_bola_log_3(),0x15dd)||
       uvria_GM_PointIsBetweenPoints(uvria_tGame.ponto_atual,uvria_tGame.ponto_anterior,uvria_bola_log_3(),0x15dd))*resultado=false;
    if(uvria_cBall.tempo_evento<180&&uvria_abs_log_3(uvria_cBall.desvio)<(int)((unsigned)uvria_cBall.rapidez*2+0x28000))*resultado=true;
    if(!*resultado)uvria_GL_SetFoul(j,v,j->time,j->numero,v->numero,uvria_pos_log_3(v));else uvria_vantagem_log_3(j,v);
}

#include "uvria_GA_3.h"
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimGA_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj *p,int t);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
static uvria_TPoint uvria_queda_log_3(void){
    int pico=0;for(int t=0;;t++){const uvria_AmostraBola *a=&uvria_cBallProj.amostras[(uvria_cBallProj.primeiro+t)%320];
        if(pico<a->posicao.z)pico=a->posicao.z;
        if((pico>0x15555&&a->posicao.z<0x11555&&a->velocidade.z<0)||uvria_abs_log_3(a->posicao.y)>0x1b8000||uvria_abs_log_3(a->posicao.x)>0x128000||t==119)return (uvria_TPoint){a->posicao.x,a->posicao.y};
    }
}
/* _Z28LOG_SetPieceAdjustRotForSpinP7CPlayer @002ca380
 * A multiplicação do giro por 1024 é a da original; o giro temporário é lido por EnsureProj e depois restaurado, por isso mudar esse fator sobrevive ao dublê que não recalcula a projeção.
*/
void uvria_LOG_SetPieceAdjustRotForSpin(uvria_CPlayer_3 *j){
    uvria_BolaLOG_3 salva=uvria_cBall;uvria_cBall.velocidade=j->chute_vel;uvria_cBall.giro=j->chute_giro;
    int spin=(int16_t)uvria_CAnimManager_s_tAnimData[uvria_tGame.animacao].desconhecido_66;int rnd=uvria_XSYS_Random(512);
    uvria_cBall.giro.z=(unsigned)uvria_cBall.giro.z+(unsigned)spin*1024+rnd-256;
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,120);uvria_TPoint alvo=uvria_queda_log_3();
    int a=uvria_XMATH_ArcTan(0u-j->chute_vel.y,j->chute_vel.x);
    int b=uvria_XMATH_ArcTan((unsigned)salva.posicao.y-alvo.y,(unsigned)alvo.x-salva.posicao.x);
    int d=(int)(((unsigned)a+8192-b)&16383)-8192;float ang=(float)(d*2)*3.1415927f/16384.f;
    int sn=(int)(sinf(ang)*16384.f),cs=(int)(cosf(ang)*16384.f),x=j->chute_vel.x,y=j->chute_vel.y;
    j->chute_vel.x=(int)((unsigned)cs*x-(unsigned)y*sn)/16384;j->chute_vel.y=(int)((unsigned)cs*y+(unsigned)sn*x)/16384;
    uvria_tGame.rot=(unsigned)uvria_tGame.rot+d;uvria_cBall=salva;
}

UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador);
static void uvria_escolhe_livre_log_3(int t){
    uvria_tGame.numero=uvria_tGame.proximo[t];
    if(uvria_XMATH_Distance(&uvria_tGame.parada,&uvria_G_vGoalPos[t])<0xe0000&&uvria_abs_log_3(uvria_tGame.parada.x)<0xb0000){uvria_tGame.numero=0;return;}
    int melhor=INT32_MAX;for(int i=1;i<=10;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][i];if(!j->trava_estado){int d=uvria_XMATH_DistanceSq(&j->pos_formacao,(const uvria_TPoint *)&uvria_cBall);if(d<melhor){melhor=d;uvria_tGame.numero=i;}}}
}
static void uvria_redistribui_cobrador_3(int t){
    uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][uvria_tGame.numero];
    while(j->trava_estado){if(uvria_CMatchSetup_ms_tInfo.modo==7)uvria_tGame.numero=(uvria_tGame.numero+10)%11;
        else uvria_tGame.numero=(uvria_tGame.numero+8)%10+1;
        j=uvria_tGame.jogadores[t][uvria_tGame.numero];}
    for(int i=0;i<uvria_tGame.grupos[t].total;i++){uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].lista[i];if(c->numero==uvria_tGame.numero){c->jogador=j;return;}}
    uvria_GC_SelectPlayerEnsurePlayerControlled(t,uvria_tGame.numero);
}
/* _Z25LOG_SetPieceInitKickTaker10EKickTakeri @002c910c
*/
void uvria_LOG_SetPieceInitKickTaker(int tipo,int id){
    int t=uvria_tGame.lado;switch(tipo){case 0:uvria_tGame.numero=uvria_CGameData_GetRolePlayerIndex(t,1);break;
    case 1:uvria_tGame.numero=uvria_CGameData_GetRolePlayerIndex(t,(uvria_cBall.posicao.x<0)!=(uvria_cBall.posicao.y<0)?4:3);break;
    case 2:uvria_tGame.numero=uvria_LOG_SetPieceGetKickTakerIndexFromPlayMode(4,t,id);break;case 3:uvria_escolhe_livre_log_3(t);break;}
    int tentativas=0;for(;;){int n=uvria_tGame.numero;
        if(n<11&&uvria_tGame.equipes[t].elenco[n].situacao<2&&!uvria_tGame.jogadores[t][n]->trava_estado)break;
        if(tentativas==20){tentativas++;break;}tentativas++;uvria_tGame.numero=(unsigned)uvria_XSYS_Random(10)+1;}
    if(tentativas>=20)uvria_tGame.numero=0;uvria_tGame.animacao=0;
    if(uvria_tGame.fase==7){const volatile int *etapa=&uvria_tGame.etapa;if(*etapa==0)return;}
    uvria_redistribui_cobrador_3(t);
}

UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int c,int d);
UVRIA_JOGO(_ZN7CPlayer16NewPlayerStateXFEiiii) extern void uvria_CPlayer_NewPlayerStateXF(uvria_CPlayer_3 *j,int estado,int rot,int velocidade,int limite);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer_3 *j,int rot);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_3 *j,int rot,bool imediato);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer_3 *j,int x,int y,int z);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer_3 *j,int anim);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer_3 *j,int urgencia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer14GetRootBoneOfsEP6TPointP9TAnimData) extern void uvria_CPlayer_GetRootBoneOfs(uvria_CPlayer_3 *j,uvria_TPoint *ofs,uvria_AnimGA_3 *anim);
UVRIA_JOGO(_Z18GL_NewPlayModeStep13EPlayModeStep) extern void uvria_GL_NewPlayModeStep(int etapa);
static int uvria_rotacao_cobranca_log_3(int fase){return fase==5||fase==14?(uvria_cBall.posicao.y<0?0:8192):uvria_tGame.rot;}
static uvria_TPoint uvria_posicao_cobranca_log_3(int r,int d){
    float ang=(float)(2*r)*3.1415927f/16384.f;
    int x=(int)((unsigned)(int)((double)sinf(ang)*16384.0)*d)/32;
    int y=(int)((unsigned)(int)((double)cosf(ang)*16384.0)*d)/32;
    return (uvria_TPoint){(unsigned)uvria_cBall.posicao.x-x,(unsigned)uvria_cBall.posicao.y+y};
}
static int uvria_passos_cobranca_log_3(const uvria_CPlayer_3 *j,int fase){
    if(uvria_tGame.etapa<2)return fase==5?12:fase==7?10:16;
    if(fase==5)return uvria_XMATH_InterpolateClamp(uvria_tGame.forca,0,96,0,16);
    unsigned x=j->chute_vel.x,y=j->chute_vel.y,z=j->chute_vel.z;
    double quad=(double)(float)(int)(x*x+y*y+z*z),raiz=__builtin_sqrt(quad);
    return (int)((unsigned)(int)raiz<<4)/0x547b;
}
static bool uvria_animacao_cobranca_log_3(uvria_CPlayer_3 *j,int fase){
    if(uvria_tGame.animacao!=0){
        unsigned f=uvria_CAnimManager_s_tAnimData[uvria_tGame.animacao].bandeiras;
        uvria_tGame.animacao+=(j->atributos[0]&0xfd)?-(int)((f>>8)&1):(int)((f>>7)&1);return true;
    }
    uvria_CPlayer_3 salvo=*j;uvria_tGame.rot_ajustada=uvria_rotacao_cobranca_log_3(fase);
    int passos=uvria_passos_cobranca_log_3(j,fase);
    if(passos<8&&uvria_tGame.etapa==2&&(unsigned)uvria_tGame.fase<8&&(0x94u>>uvria_tGame.fase&1)){
        *j=salvo;uvria_tGame.passo_fase=20000;return false;
    }
    bool pe=(j->atributos[0]|2)==2;
    uvria_CPlayer_NewPlayerStateXF(j,14,(j->rot+(pe?2048:14336))&16383,passos,pe?0x1000000:0x800000);
    uvria_tGame.animacao=j->animacao;*j=salvo;
    if(uvria_tGame.etapa==2)uvria_LOG_SetPieceAdjustRotForSpin(j);
    return true;
}
static void uvria_pos_penalti_log_3(uvria_CPlayer_3 *j){
    uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[uvria_tGame.animacao];int d=(int)((unsigned)j->escala*a->pontos[0].distancia)/1024;
    int t=uvria_CPlayer_GetActionTime(j);int r=uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-uvria_tGame.alvo_penalti.y,(unsigned)uvria_tGame.alvo_penalti.x-uvria_cBall.posicao.x);
    uvria_tGame.rot_ajustada=(unsigned)uvria_tGame.rot_ajustada+((int)((r+8192u-uvria_tGame.rot_ajustada)&16383)-8192)/(t<0?1:t+1);
    r=(uvria_tGame.rot_ajustada-a->rot_corrida+a->pontos[0].rot)&16383;
    uvria_TPoint p=uvria_posicao_cobranca_log_3(r,d);uvria_CPlayer_SetRot(j,r,true);j->rot_controle=r;j->velocidade.x=0;j->velocidade.y=0;
    uvria_CPlayer_SetPos(j,p.x,p.y,j->posicao.z);uvria_CPlayer_GetRootBoneOfs(j,&p,a);j->posicao.x=(unsigned)j->posicao.x+p.x;j->posicao.y=(unsigned)j->posicao.y+p.y;
}
/* _Z33LOG_SetPiecePositionPlayerForKickb @002ca7d0
 * Cobertura parcial: os dois caminhos de restauração que entram em 0x2cada8 e 0x2cb148 exigem que o jogador (r4, objeto da partida) seja o endereço da cópia local (r6=sp+0xc). São objetos distintos durante a chamada; as 18 instruções dessas alternativas de autoatribuição são inalcançáveis.
*/
void uvria_LOG_SetPiecePositionPlayerForKick(bool aplica){
    int fase=uvria_tGame.fase;uvria_CPlayer_3 *j=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    if(uvria_tGame.passo_fase>=10000){if(fase==5)uvria_pos_penalti_log_3(j);return;}
    if(!uvria_animacao_cobranca_log_3(j,fase))return;
    uvria_AnimGA_3 *a=&uvria_CAnimManager_s_tAnimData[uvria_tGame.animacao];int d=(int)((unsigned)j->escala*a->pontos[0].distancia)/1024;
    uvria_tGame.rot_ajustada=uvria_rotacao_cobranca_log_3(fase);int r=(uvria_tGame.rot_ajustada-a->rot_corrida)&16383;
    uvria_TPoint p=uvria_posicao_cobranca_log_3(r,d);
    int x=(int)((unsigned)p.x-j->posicao.x)/1024,y=(int)((unsigned)p.y-j->posicao.y)/1024,dist=(int)((unsigned)x*x+(unsigned)y*y);
    if((dist<101&&(dist<1||(j->estado==0&&uvria_tGame.etapa!=2)))||(uvria_tGame.etapa==2&&uvria_tGame.tempo>180)){
        uvria_CPlayer_Stop(j,r);
        if(uvria_ang_log_3(j->rot,r)<=728){j->rot_controle=r;if(aplica){uvria_CPlayer_SetPos(j,p.x,p.y,j->posicao.z);j->estado=14;uvria_CPlayer_SetAnim(j,uvria_tGame.animacao);uvria_GL_NewPlayModeStep(10000);}else uvria_CPlayer_SetUrgency(j,0);}
    }else{uvria_CPlayer_SetMoveDest_ponto(j,p);uvria_CPlayer_SetUrgency(j,2048);}
}

UVRIA_JOGO(_ZN21CHudCompSetPieceTaker18ms_bSelectingTakerE) extern bool uvria_CHudCompSetPieceTaker_ms_bSelectingTaker;
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker19m_iSelectPlayerTimeE) extern int uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime;
UVRIA_JOGO(g_vZero) extern const uvria_TPoint uvria_g_vZero;
UVRIA_JOGO(_Z24GC_CheckExclusiveControlP11TControlleri) extern void uvria_GC_CheckExclusiveControl(uvria_ControlePartida_3 *c,int i);
UVRIA_JOGO(_Z29GC_SelectPlayerUserSelectionsP11TController) extern void uvria_GC_SelectPlayerUserSelections(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z18GC_MovementOffBalliP11TControllerP7CPlayer) extern void uvria_GC_MovementOffBall(int t,uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z25GM_PlayerLimitDistanceDirP7CPlayeriiP6TPoint) extern void uvria_GM_PlayerLimitDistanceDir(uvria_CPlayer_3 *j,int raio,int dir,uvria_TPoint *p);
UVRIA_JOGO(_Z25XCTRL_GetGameTouchPressedi) extern uint8_t uvria_XCTRL_GetGameTouchPressed(int c);
UVRIA_JOGO(_Z26XCTRL_GetGameTouchTouchingi) extern uint8_t uvria_XCTRL_GetGameTouchTouching(int c);
UVRIA_JOGO(_Z20XCTRL_GetGameDownPosi) extern uvria_TPoint uvria_XCTRL_GetGameDownPos(int c);
UVRIA_JOGO(_Z21XCTRL_GetGameTouchPosi) extern uvria_TPoint uvria_XCTRL_GetGameTouchPos(int c);
UVRIA_JOGO(_Z13ACT_KickSetupP11TControllerP8TPoint3Db) extern void uvria_ACT_KickSetup(uvria_ControlePartida_3 *c,uvria_TPoint3D *p,bool b);
UVRIA_JOGO(_Z18ACT_ClearanceSetupP11TControllerP7CPlayerP8TPoint3Di) extern void uvria_ACT_ClearanceSetup(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,uvria_TPoint3D *p,int modo);
UVRIA_JOGO(_Z17ACT_FreeKickSetupP11TControllerP8TPoint3D) extern void uvria_ACT_FreeKickSetup(uvria_ControlePartida_3 *c,uvria_TPoint3D *p);
UVRIA_JOGO(_Z13ACT_PassSetupP11TControllerP8TPoint3DbP7EACTION) extern void uvria_ACT_PassSetup(uvria_ControlePartida_3 *c,uvria_TPoint3D *p,bool b,int *acao);
UVRIA_JOGO(_Z12ACT_LobSetupP11TControllerP8TPoint3DbP7EACTION) extern void uvria_ACT_LobSetup(uvria_ControlePartida_3 *c,uvria_TPoint3D *p,bool b,int *acao);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);

static void uvria_gesto_log_3(uvria_ControlePartida_3 *c){
    if(uvria_XCTRL_GetGameTouchPressed(c->origem)==1){uvria_XCTRL_GetGameDownPos(c->origem);uvria_tGame.toque.y=1;}
    if(uvria_tGame.toque.y&&uvria_XCTRL_GetGameTouchTouching(c->origem)==1){
        uvria_TPoint inicio=uvria_XCTRL_GetGameDownPos(c->origem),agora=uvria_XCTRL_GetGameTouchPos(c->origem);
        if(uvria_tGame.toque.x==0){
            if(uvria_abs_log_3((unsigned)agora.x-inicio.x)<=(int)((unsigned)uvria_abs_log_3((unsigned)agora.y-inicio.y)*2))return;
            uvria_tGame.toque=inicio;
        }
        uvria_tGame.rot=(uvria_tGame.rot+((unsigned)uvria_tGame.toque.x-agora.x)*4)&16383;
        uvria_tGame.toque=agora;
    }else{
        if(uvria_tGame.toque.x)c->botoes[0].ativo=0;
        uvria_tGame.toque=uvria_g_vZero;
    }
}
static void uvria_chute_escala_log_3(uvria_CPlayer_3 *j,int escala){
    j->chute_vel.x=(int)((unsigned)j->chute_vel.x*escala)/1024;
    j->chute_vel.y=(int)((unsigned)j->chute_vel.y*escala)/1024;
    j->chute_vel.z=(int)((unsigned)j->chute_vel.z*escala)/1024;
}
static void uvria_comando_cobranca_log_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j){
    int espera=uvria_CMatchSetup_ms_tInfo.multijogador?900:720;
    uvria_gesto_log_3(c);
    uvria_BotaoPartida_3 *chute=&c->botoes[0],*passe=&c->botoes[1],*lob=&c->botoes[2];
    if(!c->opcoes[0]&&(chute->ativo||passe->ativo||lob->ativo))chute->angulo=passe->angulo=lob->angulo=uvria_tGame.rot;
    uvria_LOG_SetPieceMarkerValidate();
    if(!uvria_CHudCompSetPieceTaker_ms_bSelectingTaker&&(int)((unsigned)uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime+espera)<uvria_tGame.tempo){
        chute->ativo=1;chute->angulo=uvria_tGame.rot;chute->tipo=26;
    }
    if(uvria_tGame.fase==8){
        if(chute->ativo){passe->ativo=1;passe->tipo=chute->tipo;passe->angulo=chute->angulo;chute->ativo=0;}
        if(lob->ativo){passe->ativo=1;passe->tipo=lob->tipo;passe->angulo=lob->angulo;lob->ativo=0;}
    }
    if(c->confirmou||chute->ativo){
        switch(uvria_tGame.fase){case 2:uvria_ACT_ClearanceSetup(c,c->jogador,&uvria_cBall.posicao,-1);uvria_chute_escala_log_3(j,1152);break;
        case 7:uvria_ACT_KickSetup(c,&uvria_cBall.posicao,false);break;case 4:uvria_ACT_FreeKickSetup(c,&uvria_cBall.posicao);break;}
        uvria_GL_NewPlayModeState(2);
    }
    if(passe->ativo){
        uvria_ACT_PassSetup(c,&uvria_cBall.posicao,true,NULL);j->receptor=c->alvo;
        if(uvria_tGame.fase==8){
            uvria_chute_escala_log_3(j,960);j->chute_vel.z=uvria_XMATH_InterpolateClamp(passe->tipo,7,30,0,4005);
            uvria_tGame.rot=passe->angulo;uvria_LOG_SetPieceMarkerValidate();passe->angulo=uvria_tGame.rot;
        }
        if(!c->opcoes[0])uvria_GL_NewPlayModeState(2);
    }
    if(lob->ativo){uvria_ACT_LobSetup(c,&uvria_cBall.posicao,false,NULL);j->receptor=c->alvo;uvria_GL_NewPlayModeState(2);}
    if(c->opcoes[0]==1&&passe->ativo){if(passe->ativo<38)uvria_GL_NewPlayModeState(2);passe->ativo--;}
    if(uvria_tGame.etapa==2){
        int rot=uvria_XMATH_ArcTan(0u-j->chute_vel.y,j->chute_vel.x),dif=(unsigned)rot-uvria_tGame.rot;
        if(dif>1024)uvria_tGame.rot=(unsigned)rot-1024;else if(dif< -1024)uvria_tGame.rot=(unsigned)rot+1024;
        uvria_LOG_SetPieceMarkerValidate();
    }
}
/* _Z26LOG_SetPieceProcessControlv @002cb8a0
*/
void uvria_LOG_SetPieceProcessControl(void){
    int t=uvria_XSYS_Random(2);
    for(int k=0;k<2;k++){
        t=1-t;
        for(int i=0;i<uvria_tGame.grupos[t].total;i++){
            uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].lista[i];uvria_GC_CheckExclusiveControl(c,i);uvria_CPlayer_3 *j=c->jogador;
            if(uvria_tGame.etapa==1&&t==uvria_tGame.lado&&c->numero==uvria_tGame.numero)uvria_comando_cobranca_log_3(c,j);
            else if(t!=uvria_tGame.lado||c->numero!=uvria_tGame.numero){
                uvria_GC_SelectPlayerUserSelections(c);uvria_GC_MovementOffBall(t,c,j);uvria_GM_PlayerLimitDistanceDir(j,0x50000,0,NULL);
            }
        }
    }
}
