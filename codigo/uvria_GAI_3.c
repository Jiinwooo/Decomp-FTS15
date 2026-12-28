/* Decisões do goleiro na partida. */
#include "uvria_GAI_3.h"
UVRIA_JOGO(tGame) extern uvria_JogoGAI_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGAI_3 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_GoleiroGAI_3 *j);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_GoleiroGAI_3 *j,uvria_TPoint alvo);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_CBallProj *p,uvria_TPoint *saida,int t);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_CBallProj *p,uvria_TPoint3D *saida,int t);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int a,int b);
UVRIA_JOGO(_ZN9CBallProj13GetTimeHeightEi) extern int uvria_CBallProj_GetTimeHeight(uvria_CBallProj *p,int t);
UVRIA_JOGO(_Z22GA_SetAnimGKSaveDirectP7CPlayer8TPoint3DiiP12TActionSetupi) extern bool uvria_GA_SetAnimGKSaveDirect(uvria_GoleiroGAI_3 *j,uvria_TPoint3D alvo,int tipo,int t,uvria_TActionSetup *saida,int flags);
UVRIA_JOGO(_Z14GAI_GKSetStateP7CPlayer14TPlayerAIState) extern void uvria_GAI_GKSetState(uvria_GoleiroGAI_3 *j,int estado);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_GoleiroGAI_3 *j);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_GoleiroGAI_3 *j,uvria_TActionSetup *acao,int tipo);
UVRIA_JOGO(_Z18GAI_SideStepToDestP7CPlayer6TPoint) extern void uvria_GAI_SideStepToDest(uvria_GoleiroGAI_3 *j,uvria_TPoint alvo);
static int uvria_abs_gai_3(int v){return v<0?(int)(0u-v):v;}
static bool uvria_perto_gai_3(int x,int z,int a,int h){
    int dx=(int)((unsigned)x-a)/1024,dz=(int)((unsigned)z-h)/1024;
    return (int)((unsigned)dx*dx+(unsigned)dz*dz)<2500;
}
/* _Z26GAI_GKProcessPenaltyActionP7CPlayerii @0029fbac
*/
void uvria_GAI_GKProcessPenaltyAction(uvria_GoleiroGAI_3 *este,int time,int outro)
{
    (void)outro;if(uvria_tGame.cobrador==time||!uvria_PLY_RUN_OK(este))return;
    int canto=uvria_tGame.canto,x=este->posicao.x,y=este->posicao.y;unsigned habilidade=este->atributos[12];
    uvria_CPlayer_SetMoveDest_ponto(este,(uvria_TPoint){x,y});
    int limite=(int)(((uint64_t)(habilidade<<17)*0xa57eb503u)>>38);
    int lado=y<0?-1:1,alvo=(unsigned)canto*lado*(0u-64),d=(unsigned)alvo-x;
    if(d< -limite)alvo=(unsigned)x-limite;if(d>limite)alvo=(unsigned)x+limite;
    int v=uvria_cBall.velocidade.y;if(uvria_abs_gai_3(v)<51)return;
    int t=uvria_abs_gai_3((int)((unsigned)este->posicao.y-uvria_cBall.posicao.y)/v)/2,seguinte;
    uvria_TPoint p;do{uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,t);seguinte=(unsigned)t+1;
        if(seguinte>=300||(int)((unsigned)p.y*lado)>=0x1b0000)break;t=seguinte;
    }while(true);
    int altura=uvria_XMATH_Clamp(0xaaaa-(int)((unsigned)uvria_tGame.altura*0x15555)/4096,0,0x15555);
    uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,seguinte);int h=uvria_CBallProj_GetTimeHeight(&uvria_cBallProj,seguinte);
    if(uvria_perto_gai_3(alvo,altura,p.x,h)){alvo=p.x;altura=h;}
    uvria_TActionSetup acao;if(uvria_GA_SetAnimGKSaveDirect(este,(uvria_TPoint3D){alvo,lado*0x1b4000,altura},1,t,&acao,0)){
        uvria_TPoint3D a;uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&a,acao.a);
        if(uvria_perto_gai_3(a.x,a.z,acao.destino.x,acao.destino.z))acao.destino=a;
        uvria_GAI_GKSetState(este,101);este->tempo_defesa=uvria_CPlayer_GetActionTime(este);
        este->rot_controle=(uvria_XMATH_ArcTan(0u-este->posicao.y,este->posicao.x)+8192u)&16383;
        uvria_CPlayer_ActionTendSetup(este,&acao,11);return;
    }
    y=este->posicao.y;uvria_GAI_SideStepToDest(este,(uvria_TPoint){(unsigned)uvria_tGame.canto*(y<0?-1:1)*(0u-64),y});
}

UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimGA_3 *uvria_CPlayer_GetAnimData(uvria_GoleiroGAI_3 *j);
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern uvria_StatsGAI_3 *uvria_STAT_GetPlayerStatPointer(int time,uvria_InfoGAI_3 *info);
UVRIA_JOGO(_Z19STAT_PlayerValidateP7TPStats) extern void uvria_STAT_PlayerValidate(uvria_StatsGAI_3 *stats);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *p);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int n,bool posse,int tipo,const char *descricao);
UVRIA_JOGO(_Z15GAI_GKParryBalli) extern void uvria_GAI_GKParryBall(int time);
UVRIA_JOGO(_Z15GAI_GKCatchBalli) extern void uvria_GAI_GKCatchBall(int time);
UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_BolaGAI_3 *b);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int efeito,bool repetir);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *vel,int alvo);
UVRIA_JOGO(_ZN5CBall7DeflectEb) extern void uvria_CBall_Deflect(uvria_BolaGAI_3 *bola,bool desvio);
static int uvria_rapidez_gai_3(void){
    uvria_TPoint p={uvria_cBall.velocidade.x,uvria_cBall.velocidade.y};return uvria_XMATH_Mag(&p);
}
/* _Z17GAI_GKProcessSavei @002a16c0
*/
int uvria_GAI_GKProcessSave(int time)
{
    uvria_GoleiroGAI_3 *j=uvria_tGame.goleiros[time];const uvria_AnimGA_3 *a=uvria_CPlayer_GetAnimData(j);
    if(j->estado!=16)uvria_GAI_GKSetState(j,100);
    if(uvria_tGame.espera_defesa>0)return 0;
    (void)uvria_CPlayer_GetActionTime(j);int acao=j->proxima_acao;if(acao==-1)return 0;
    uvria_EquipeGAI_3 *e=&uvria_tGame.equipes[time];if(e->info){
        uvria_StatsGAI_3 *s=uvria_STAT_GetPlayerStatPointer(time,e->info);
        if(s){s->defesas++;uvria_STAT_PlayerValidate(s);}
        if(e->info){s=uvria_STAT_GetPlayerStatPointer(time,e->info);if(s){s->participacoes++;uvria_STAT_PlayerValidate(s);}}
    }
    int inicial=uvria_rapidez_gai_3();uvria_tGame.reacao=90;uvria_tGame.aleatorio=(unsigned)uvria_XSYS_Random(10)+50;
    uvria_tGame.espera_defesa=90;uvria_ACT_PassCancel();uvria_tGame.evento=8;
    bool encaixe=a->tipo==2&&((unsigned)acao-8)>5;
    if(uvria_tGame.time_toque==time)uvria_tGame.atraso_toque=30;
    uvria_GL_SetTouch(time,0,false,9,"keeper save");if(uvria_abs_gai_3(uvria_cBall.posicao.y)>0x1b9000)return 0;
    if(encaixe){
        uvria_GAI_GKCatchBall(time);uvria_CBall_Stop(&uvria_cBall);uvria_tGame.efeito=j->rot_destino<8192?32768:-32768;
    }else uvria_GAI_GKParryBall(time);
    uvria_SNDGAME_PlaySFX(encaixe?26:30,false);if(uvria_cBall.rapidez_plana>=2671)uvria_SNDGAME_Crowd_PlayReaction(1);
    if(!encaixe){
        int max=(int)((unsigned)inicial*3)/4;if(max<5340)max=5340;int v=uvria_rapidez_gai_3();
        if(v>max)uvria_XMATH_Normalize3D(&uvria_cBall.velocidade,max);else if(v<4096)uvria_XMATH_Normalize3D(&uvria_cBall.velocidade,4096);
    }
    uvria_CBall_Deflect(&uvria_cBall,true);return 0;
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z18GAI_GKMoveCautiousi) extern void uvria_GAI_GKMoveCautious(int time);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_GoleiroGAI_3 *j,uvria_TPoint3D p);
UVRIA_JOGO(_Z24GU_GetNearestPlayerInRoti6TPointiiiPP7CPlayeri) extern int uvria_GU_GetNearestPlayerInRot(int time,uvria_TPoint p,int rot,int distancia,int abertura,uvria_GoleiroGAI_3 **achado,int exclui);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p,int modulo);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_GoleiroGAI_3 *j,int urgencia);
static void uvria_recuar_gai_3(uvria_GoleiroGAI_3 *j,int time){uvria_GAI_GKSetState(j,100);uvria_GAI_GKMoveCautious(time);}
static int uvria_giro_gai_3(int a,int b){return uvria_abs_gai_3((int)(((unsigned)a+8192-b)&16383)-8192);}
/* _Z22GAI_GKProcessCloseDowni @0029e8ec
 * No ARM 0029ea10 compara a cópia na pilha com G_vGoalPos[time]. Uma variável local nunca é aquele global; a alternativa em 0029ea38-48 é impossível.
*/
void uvria_GAI_GKProcessCloseDown(int time){
    uvria_GoleiroGAI_3 *j=uvria_tGame.goleiros[time];
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&uvria_tGame.espaco[time]>0x70000){uvria_recuar_gai_3(j,time);return;}
    uvria_TPoint pos={j->posicao.x,j->posicao.y};int rot=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.posicao);
    uvria_GoleiroGAI_3 *achado;int perto=uvria_GU_GetNearestPlayerInRot(time,pos,rot,65536,2048,&achado,0);
    if(achado&&perto<(int)(7u*j->tempo_bola)/8){uvria_recuar_gai_3(j,time);return;}
    uvria_TPoint gol=uvria_G_vGoalPos[time];int minimo=(int)(6u*uvria_XMATH_Distance(&gol,&uvria_cBall.futura))/10;
    int dx=(int)((unsigned)gol.x-j->posicao.x)/256,dy=(int)((unsigned)gol.y-j->posicao.y)/256;
    int d=(unsigned)(int)sqrt((double)(float)(int)((unsigned)dx*dx+(unsigned)dy*dy))*256;
    uvria_TPoint passo={(unsigned)uvria_cBall.futura.x-gol.x,(unsigned)uvria_cBall.futura.y-gol.y};
    if(d>uvria_tGame.espaco[time])d=uvria_tGame.espaco[time];if(d<minimo)d=minimo;
    uvria_XMATH_Normalize(&passo,d);uvria_CPlayer_SetMoveDest_ponto(j,(uvria_TPoint){(unsigned)gol.x+passo.x,(unsigned)gol.y+passo.y});
    int x=uvria_XMATH_Clamp(uvria_cBall.posicao.x,-131072,131072);
    int da_linha=uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-uvria_G_vGoalPos[time].y,(unsigned)x-uvria_cBall.posicao.x);
    int do_goleiro=uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-j->posicao.y,(unsigned)j->posicao.x-uvria_cBall.posicao.x);
    int giro=uvria_giro_gai_3(da_linha,do_goleiro);uvria_CPlayer_SetUrgency(j,(j->estado==4&&giro>=1138)||(j->estado==3&&giro>1365)?2560:2048);
}

UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_GoleiroGAI_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer11SetFaceDestEv) extern void uvria_CPlayer_SetFaceDest(uvria_GoleiroGAI_3 *j);
static unsigned uvria_distancia_curta_gai_3(uvria_GoleiroGAI_3 *a,uvria_GoleiroGAI_3 *b){
    int dx=(int)((unsigned)a->posicao.x-b->posicao.x)/256,dy=(int)((unsigned)a->posicao.y-b->posicao.y)/256;
    return 256u*(unsigned)(int)sqrt((double)(float)(int)((unsigned)dx*dx+(unsigned)dy*dy));
}
static bool uvria_carga_antecipa_gai_3(uvria_GoleiroGAI_3 *j,uvria_GoleiroGAI_3 *adversario,int lado){
    if((unsigned)j->ponto_tomada.x+0xa0000<=0x140000&&(int)((unsigned)j->ponto_tomada.y*lado)<=-0x138000)return false;
    for(int t=j->espera_giro;;t=(unsigned)t+5){
        uvria_TPoint alvo;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&alvo,(unsigned)t+5);
        if((unsigned)alvo.x+0x9ffff<0x13ffff&&(int)((unsigned)alvo.y*lado)<-0x138000){
            if(adversario->espera_giro<=(int)((unsigned)t+25))return false;
            uvria_CPlayer_SetMoveDest_ponto(j,alvo);return true;
        }
        if(t>=(int)((unsigned)j->espera_giro+110))return false;
    }
}
/* _Z19GAI_GKProcessChargei @0029ec48
 * Inalcançável: 0029ef14 compara &p local com &goleiro->ponto_tomada. O goleiro da equipe não é o quadro de pilha desta chamada (0029ef80).
*/
void uvria_GAI_GKProcessCharge(int time){
    uvria_GoleiroGAI_3 *adversario=uvria_tGame.rival[1-time],*j=uvria_tGame.goleiros[time];
    uvria_GoleiroGAI_3 *ativo=uvria_tGame.inputs[time].controles[0]->atleta;
    if(uvria_cBall.posicao.z<32768&&ativo->espera_giro<(int)((unsigned)j->espera_giro+30)&&(int)((unsigned)ativo->espera_giro+30)<adversario->espera_giro){uvria_recuar_gai_3(j,time);return;}
    if(!uvria_tGame.inputs[time].cpu&&((int)((unsigned)adversario->espera_giro+10)<j->espera_giro||(int)((unsigned)uvria_cBall.tempo_previsao+10)<j->espera_giro)){
        if(uvria_distancia_curta_gai_3(ativo,j)<j->tempo_bola||ativo->espera_giro<j->espera_giro||(int)((unsigned)uvria_cBall.tempo_previsao+10)<j->espera_giro){uvria_recuar_gai_3(j,time);return;}
    }
    if(uvria_carga_antecipa_gai_3(j,adversario,1-2*time))return;
    int t=j->espera_giro;uvria_TPoint p;
    if(t<uvria_cBallProj.total&&(uvria_cBall.rapidez_plana>5340||!adversario->cabeca_presa)){
        int idx=(int)((unsigned)uvria_cBallProj.primeiro+t)%320;
        p=(uvria_TPoint){uvria_cBallProj.amostras[idx].posicao.x,uvria_cBallProj.amostras[idx].posicao.y};
    }else p=j->ponto_tomada;
    p.x=uvria_XMATH_Clamp(p.x,-0x128000,0x128000);p.y=uvria_XMATH_Clamp(p.y,-0x1b8000,0x1b8000);
    uvria_CPlayer_SetMoveDest_ponto(j,p);int r=j->rot;int direcao=uvria_CPlayer_GetRotPoint(j,p);
    (void)uvria_CPlayer_GetRotPoint_3d(j,(uvria_TPoint3D){uvria_cBall.futura.x,uvria_cBall.futura.y,uvria_cBall.altura_futura});
    int urgencia=2048;if(uvria_giro_gai_3(r,direcao)<2048){
        int dx=(int)((unsigned)p.x-j->posicao.x)/1024,dy=(int)((unsigned)p.y-j->posicao.y)/1024;
        if((int)((unsigned)dx*dx+(unsigned)dy*dy)>65536||(adversario->espera_giro<(int)((unsigned)j->espera_giro+15)&&j->dist_tomada<65536)){
            uvria_CPlayer_SetFaceDest(j);urgencia=4096;
        }
    }
    uvria_CPlayer_SetUrgency(j,urgencia);
}

UVRIA_JOGO(_ZN7CPlayer10GetRotBallEv) extern int uvria_CPlayer_GetRotBall(uvria_GoleiroGAI_3 *j);
UVRIA_JOGO(_Z12GM_IsOnPitch6TPoint) extern bool uvria_GM_IsOnPitch(uvria_TPoint p);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
static bool uvria_tem_caminho_gai_3(uvria_GoleiroGAI_3 *j,int time){
    int bola=uvria_CPlayer_GetRotBall(j);uvria_TPoint pos={j->posicao.x,j->posicao.y};
    int rot=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.posicao);uvria_GoleiroGAI_3 *achado;
    int dist=uvria_GU_GetNearestPlayerInRot(time,pos,rot,65536,2048,&achado,0);
    if(uvria_CMatchSetup_ms_tInfo.modo!=7&&(!achado||dist>(int)(j->tempo_bola+8192))&&
            uvria_abs_gai_3((int)(((unsigned)bola+8192u*time)&16383)-8192)<2048)return true;
    return j->tempo_bola/65536<7&&(int)(j->tempo_bola*7)/8<dist;
}
static bool uvria_alvo_carga_gai_3(int time,int rival){
    if(!uvria_tGame.candidato[time]&&!uvria_tGame.elenco[uvria_tGame.lado].jogadores[uvria_tGame.numero]->cabeca_presa&&
       (uvria_tGame.lado==time||(time==0?uvria_cBall.futura.y>-0x1b8000:uvria_cBall.futura.y<0x1b8000))&&
       uvria_cBall.posicao.z<32768&&uvria_cBall.rapidez_plana<10680&&uvria_tGame.tempo_equipe[time]<uvria_tGame.tempo_equipe[rival])return true;
    return false;
}
/* _Z21GAI_GKCheckChargeVarsiPiS_S_S_S_ @0029f370
*/
void uvria_GAI_GKCheckChargeVars(int time,int *chute,int *livre,int *carga,int *alvo,int *caminho){
    int rival=1-time;uvria_GoleiroGAI_3 *j=uvria_tGame.goleiros[time],*adv=uvria_tGame.elenco[rival].jogadores[uvria_tGame.candidato[rival]];
    (void)uvria_XMATH_Distance(&uvria_G_vGoalPos[time],&j->ponto_tomada);
    *chute=0;if(uvria_cBall.tempo_chute<320&&uvria_cBall.rapidez_plana>=5340&&uvria_cBall.tempo_chute>=0&&(unsigned)uvria_cBall.largura_chute+0x2ffff<=0x5fffe)*chute=1;
    *livre=0;if(!*chute&&uvria_tGame.loco[rival].ativo&&uvria_tGame.loco[rival].numero!=-1&&uvria_cBall.tempo_chegada<320&&
        (unsigned)uvria_cBall.chegada.x+0xaffff<=0x15fffe&&(unsigned)uvria_cBall.chegada.y*(2*time-1)-0x128001<=0x8fffe)*livre=1;
    *caminho=0;if((adv->cabeca_presa||(adv->espera_giro<30&&uvria_cBall.rapidez_plana<5340))&&uvria_tGame.espaco[time]<0xf0000&&uvria_tem_caminho_gai_3(j,time))*caminho=1;
    *carga=0;bool pressao=uvria_tGame.vantagem[rival]>3072&&j->espera_giro<adv->espera_giro&&
        ((uvria_CMatchSetup_ms_tInfo.modo!=7&&uvria_CMatchSetup_ms_tInfo.modo!=12)||uvria_tGame.espaco[time]<0x70000)&&
        (uvria_tGame.apoio[time]||adv->cabeca_presa)&&(uvria_tGame.lado!=time||!uvria_tGame.elenco[time].jogadores[uvria_tGame.numero]->cabeca_presa)&&uvria_cBall.rapidez_plana<5340;
    if(pressao)*carga=1;
    if(uvria_tGame.espaco[time]<0x30000&&uvria_cBall.rapidez_plana<5340&&uvria_tGame.lado!=time){*carga=1;pressao=true;}
    if(pressao&&uvria_tGame.espaco[time]>0x140000&&(int)((unsigned)(uvria_tGame.ritmos[time]/1024)*j->dist_bola)>100000)*carga=0;
    *alvo=0;if(uvria_alvo_carga_gai_3(time,rival))*alvo=1;
    if(j->espera_giro<uvria_tGame.tempo_equipe[rival]&&uvria_cBall.rapidez_plana<10680&&
      (!uvria_tGame.candidato[time]||uvria_tGame.tempo_equipe[rival]<(int)((unsigned)uvria_tGame.tempo_equipe[time]+10))&&uvria_GM_IsOnPitch(j->ponto_tomada)&&uvria_XMATH_DistanceSq(&j->ponto_tomada,&uvria_G_vGoalPos[time])<0x64000)*alvo=1;
    if(uvria_tGame.especial&&!uvria_tGame.numero){*carga=0;*alvo=0;}
}

UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_GoleiroGAI_3 *j,bool liga);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_GoleiroGAI_3 *j,int rot);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_GoleiroGAI_3 *j);
UVRIA_JOGO(_Z23GAI_GKPenaltyMoveOnLineP7CPlayeri) extern void uvria_GAI_GKPenaltyMoveOnLine(uvria_GoleiroGAI_3 *j,int time);
UVRIA_JOGO(_Z20GAI_GKCheckReactionsi) extern void uvria_GAI_GKCheckReactions(int time);
UVRIA_JOGO(_Z18GAI_GKCheckActionsi) extern void uvria_GAI_GKCheckActions(int time);
static void uvria_posicao_parada_gai_3(uvria_GoleiroGAI_3 *j,int time){
    int lado=2*time-1;uvria_TPoint gol=uvria_G_vGoalPos[time],p={j->posicao.x,j->posicao.y};
    int dx=(int)((unsigned)gol.x-p.x)/1024,dy=(int)((unsigned)gol.y-p.y)/1024;
    if((int)((unsigned)dx*dx+(unsigned)dy*dy)>0x64000)p=(uvria_TPoint){0,(unsigned)gol.y-0x38000u*lado};
    else if(uvria_tGame.modo==4&&uvria_tGame.recuo&&uvria_tGame.lado!=time)p=(uvria_TPoint){uvria_cBall.posicao.x>0?-0xaaaa:0xaaaa,lado*0x1b7000};
    else if(uvria_tGame.modo==6||uvria_tGame.modo==15)p=(uvria_TPoint){0,lado*0x188000};
    uvria_CPlayer_SetMoveDest_ponto(j,p);uvria_GAI_GKCheckReactions(time);
}
static void uvria_posicao_fixa_gai_3(uvria_GoleiroGAI_3 *j){uvria_CPlayer_SetMoveDest_ponto(j,(uvria_TPoint){j->posicao.x,j->posicao.y});}
static void uvria_zerar_estado_gai_3(uvria_GoleiroGAI_3 *j){j->reacao=-1;j->estado_ia=100;j->tempo_defesa=0;}
static bool uvria_processo_livre_gai_3(uvria_GoleiroGAI_3 *j,int time){
    uvria_ControlesGAI_3 *g=&uvria_tGame.inputs[time];for(int i=0;i<g->total;i++)if(!g->controles[i]->numero){
        if(j->cabeca_presa&&uvria_tGame.lado_defesa==time){j->reacao=-1;if(j->estado_ia!=100){j->estado_ia=100;j->tempo_defesa=0;}}break;
    }
    if((uvria_tGame.modo|2)!=3){uvria_posicao_parada_gai_3(j,time);return true;}
    if(uvria_tGame.espaco[time]>0xf0000&&uvria_tGame.zonas[time].dist>0xf0000){
        int i=0;while(i<g->total&&!g->controles[i]->pressiona)i++;
        if(i==g->total){j->estado_ia=100;uvria_GAI_GKMoveCautious(time);return true;}
    }
    return false;
}
/* _Z13GAI_GKProcessi @0029d5f0
*/
void uvria_GAI_GKProcess(int time){
    uvria_GoleiroGAI_3 *j=uvria_tGame.goleiros[time];if(j->trava)return;
    if(uvria_tGame.modo!=3&&!j->estado&&j->queda==3)uvria_CPlayer_SetStateStand(j,false);
    if(uvria_tGame.penalti&&uvria_tGame.lado!=time){
        if(uvria_tGame.disputa&&j!=uvria_tGame.goleiros[0])return;
        if((unsigned)uvria_tGame.elenco[uvria_tGame.lado].jogadores[uvria_tGame.numero]->dist_bola<1024||uvria_cBall.rapidez_plana>2048)uvria_GAI_GKProcessPenaltyAction(j,time,time?4:8);
        if(uvria_PLY_RUN_OK(j)&&(uvria_tGame.tempo<45||uvria_tGame.modo==5||uvria_tGame.modo==14)){uvria_GAI_GKPenaltyMoveOnLine(j,time);return;}
    }else if(uvria_processo_livre_gai_3(j,time))return;
    uvria_CPlayer_SetUrgency(j,2048);uvria_GAI_GKCheckReactions(time);j->tempo_defesa--;
    if(j->tempo_defesa< -15){if(j->estado_ia!=100)uvria_zerar_estado_gai_3(j);}
    else switch(j->estado_ia){
        case 100:break;case 101:(void)uvria_GAI_GKProcessSave(time);return;
        case 102:uvria_GAI_GKProcessCloseDown(time);uvria_GAI_GKCheckActions(time);return;
        case 103:uvria_GAI_GKProcessCharge(time);uvria_GAI_GKCheckActions(time);return;
        default:uvria_zerar_estado_gai_3(j);return;
    }
    if(uvria_tGame.trava||uvria_tGame.modo!=1){uvria_posicao_fixa_gai_3(j);return;}
    if(!uvria_PLY_ACT_OK(j)){uvria_CPlayer_Stop(j,j->rot);return;}
    if(uvria_tGame.penalti){
        if(uvria_tGame.tempo>30&&uvria_tGame.modo==1)uvria_posicao_fixa_gai_3(j);
        int x=(int)((unsigned)j->posicao.x*(1-2*time))/64;if(uvria_abs_gai_3((unsigned)uvria_tGame.canto-x)>=512)return;
    }else{uvria_GAI_GKMoveCautious(time);if(uvria_tGame.atraso_toque<1||uvria_tGame.tempo<1)return;}
    uvria_GAI_GKCheckActions(time);
}
