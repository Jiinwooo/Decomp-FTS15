/* Entrada, cobrança e comentários da partida. */
#include "uvria_GC_3.h"
extern double sqrt(double);
UVRIA_JOGO(tGame) extern uvria_PartidaGC_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGC_3 uvria_cBall;
UVRIA_JOGO(_Z33LOG_SetPiecePositionPlayerForKickb) extern void uvria_LOG_SetPiecePositionPlayerForKick(bool final);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_3 *j,int rot,bool atualiza);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z18GL_NewPlayModeStep13EPlayModeStep) extern void uvria_GL_NewPlayModeStep(int etapa);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN5CBall16SetBallMoveToPosEP8TPoint3DS0_S0_ii) extern int uvria_CBall_SetBallMoveToPos(uvria_BolaGC_3 *bola,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo,int forca);
UVRIA_JOGO(_ZN5CBall9CalcSpeedEv) extern void uvria_CBall_CalcSpeed(uvria_BolaGC_3 *bola);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int time,int jogador,bool posse,int tipo,const char *texto);
UVRIA_JOGO(_Z14STAT_ShotStartii) extern void uvria_STAT_ShotStart(int time,int numero);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_ControlePartida_3 *c,bool total);
static void uvria_chuta_penalti_gc_3(uvria_ControlePartida_3 *c){
    uvria_tGame.angulo=uvria_XMATH_ArcTan((unsigned)uvria_tGame.alvo.y-uvria_cBall.posicao.y,(unsigned)uvria_tGame.alvo.x-uvria_cBall.posicao.x);
    int f=uvria_XMATH_Clamp(uvria_tGame.forca,32,96),forca=(int)((unsigned)f*21360)/96;
    if(forca<9345)forca=9345;int erro=(int)((unsigned)f*256-22016)/9;if(erro<0)erro=0;
    uvria_TPoint3D alvo=uvria_tGame.alvo;int limite=(unsigned)erro*256,centro=(unsigned)erro*128;
    int dx=uvria_XSYS_Random(limite),dy=uvria_XSYS_Random(limite),dz=uvria_XSYS_Random(limite);
    alvo.x+=(unsigned)dx-centro;alvo.y+=(unsigned)dy-centro;alvo.z+=(unsigned)dz-centro;
    uvria_CBall_SetBallMoveToPos(&uvria_cBall,&uvria_cBall.velocidade,uvria_cBall.posicao,alvo,0,forca);uvria_CBall_CalcSpeed(&uvria_cBall);
    uvria_GL_SetTouch(uvria_tGame.lado,uvria_tGame.numero,true,2,"Penalty");uvria_STAT_ShotStart(uvria_tGame.lado,uvria_tGame.numero);
    uvria_GC_ControllerZero(c,false);uvria_tGame.espera=0;
}
/* _Z14GC_TakePenaltyv @002d9ad0
 * Mutante do índice inicial 0->1 equivale: c já é lista[0] e as ocorrências seguintes o substituem na mesma ordem.
*/
bool uvria_GC_TakePenalty(void){
    uvria_GrupoControles_3 *g=&uvria_tGame.grupos[uvria_tGame.lado];uvria_ControlePartida_3 *c=g->lista[0];
    uvria_CPlayer_3 *j=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    for(int i=0;i<g->total;i++)if(g->lista[i]->numero==uvria_tGame.numero)c=g->lista[i];
    uvria_LOG_SetPiecePositionPlayerForKick(false);switch(uvria_tGame.etapa){
      case 5000:uvria_GL_NewPlayModeStep(5360);break;
      case 5360:uvria_LOG_SetPiecePositionPlayerForKick(true);break;
      case 10000:uvria_CPlayer_SetRot(j,j->rot_controle,false);if(uvria_CPlayer_GetActionTime(j)<2)uvria_GL_NewPlayModeStep(11000);break;
      case 11000:uvria_chuta_penalti_gc_3(c);return true;
      default:uvria_GL_NewPlayModeStep(5000);break;
    }return false;
}

UVRIA_JOGO(_Z23COMM_PlayCommentaryNameiii) extern bool uvria_COMM_PlayCommentaryName(int atleta,int situacao,int prioridade);
UVRIA_JOGO(_Z23COMM_PlayCommentaryKick9ECommTypeii) extern void uvria_COMM_PlayCommentaryKick(int fala,int prioridade,int jogador);
static int uvria_mod_gc_3(int n){return n<0?(int)(0u-(unsigned)n):n;}
/* _Z21GC_PlayKickCommentaryiii @00295c18
*/
void uvria_GC_PlayKickCommentary(int time,int numero,int tipo){
    int x=uvria_cBall.velocidade.x,y=uvria_cBall.velocidade.y,z=uvria_cBall.velocidade.z;
    int q=(unsigned)x*x+(unsigned)y*y+(unsigned)z*z;double norma=sqrt((double)(float)q);
    int dir=1-2*time,fala,prioridade=68;
    switch(tipo){
      case 1:
        if(uvria_COMM_PlayCommentaryName(uvria_tGame.equipes[time].elenco[numero].id,1,75))return;
        prioridade=75;if(uvria_tGame.comentario)fala=0x8f;
        else if(uvria_cBall.posicao.z>=0x5556&&uvria_XSYS_Random(100)<25)fala=0x90;
        else fala=uvria_tGame.ritmo[1-uvria_tGame.lado]<=0xb8000?0x8e:0x8c;
        break;
      case 3:
        if((int)norma<0x3427||uvria_tGame.espaco[1-time]<=0x168000)return;
        if((int)((unsigned)y*dir*2)<=(int)(3u*uvria_mod_gc_3(x)))return;
        fala=0x7b;prioridade=64;break;
      case 5:{
        if(!numero)return;int frente=(unsigned)uvria_cBall.posicao.y*dir;bool perto=false,centro=false;
        if(frente< -0x128000){int largura=uvria_mod_gc_3(uvria_cBall.posicao.x);perto=largura<0xb0000;centro=frente< -0x1a8000&&largura<0x20000;}
        if(uvria_COMM_PlayCommentaryName(uvria_tGame.equipes[time].elenco[numero].id,4,68))return;
        if(uvria_tGame.comentario&&uvria_XSYS_Random(100)<50)fala=16;
        else if(centro||perto)fala=14;
        else {if(uvria_mod_gc_3(uvria_cBall.alcance_chute)>=0x118000)return;fala=15;}
        break;
      }
      case 6:fala=0x76;break;
      default:return;
    }uvria_COMM_PlayCommentaryKick(fala,prioridade,-1);
}

#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN10CMyProfile24GetPlayedPenaltyTutorialEi) extern bool uvria_CMyProfile_GetPlayedPenaltyTutorial(uvria_CMyProfile *p,int i);
UVRIA_JOGO(_Z24GC_ControllerGetInputAllb) extern void uvria_GC_ControllerGetInputAll(bool todos);
UVRIA_JOGO(_Z19PM_PenaltyCPUAITakev) extern void uvria_PM_PenaltyCPUAITake(void);
UVRIA_JOGO(_Z19PM_PenaltyCPUAISavev) extern void uvria_PM_PenaltyCPUAISave(void);
UVRIA_JOGO(_Z24GC_CheckExclusiveControlP11TControlleri) extern void uvria_GC_CheckExclusiveControl(uvria_ControlePartida_3 *c,int i);
bool uvria_GC_PenaltyProcessPlatform(uvria_ControlePartida_3 *este);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);
/* _Z25GC_PenaltyControlPlatformv @002d8d6c
*/
void uvria_GC_PenaltyControlPlatform(void){
    uvria_ControlePartida_3 *local=uvria_tGame.local;
    if(local->lado==uvria_tGame.lado&&local->numero==uvria_tGame.numero&&!uvria_CMyProfile_GetPlayedPenaltyTutorial(&uvria_MP_cMyProfile,0))return;
    int lado=uvria_XSYS_Random(2);uvria_GC_ControllerGetInputAll(true);uvria_PM_PenaltyCPUAITake();uvria_PM_PenaltyCPUAISave();
    for(int par=0;par<2;par++){
        lado=1-lado;uvria_GrupoControles_3 *g=&uvria_tGame.grupos[lado];
        for(int i=0;i<g->total;i++){
            uvria_ControlePartida_3 *c=g->lista[i];int prazo=uvria_CMatchSetup_ms_tInfo.multijogador?900:18000;
            uvria_GC_CheckExclusiveControl(c,i);
            bool chuta=uvria_tGame.fase!=0&&lado==uvria_tGame.lado&&c->numero==uvria_tGame.numero;
            bool defende=uvria_tGame.fase!=0&&lado!=uvria_tGame.lado&&c->numero==0&&uvria_cBall.rapidez_plana==0;
            if(chuta&&uvria_tGame.modo==5&&uvria_tGame.fase!=2){
                uvria_GC_PenaltyProcessPlatform(c);
                if((unsigned)uvria_tGame.fase-1u<2){
                    int z=0xaaaa+(int)((unsigned)uvria_tGame.mira.y*-0xaaaa)/4096;
                    int dir=uvria_cBall.posicao.y<0?-1:1;
                    uvria_tGame.alvo.x=(int)((unsigned)uvria_tGame.mira.x*dir*-0x20000)>>12;
                    uvria_tGame.alvo.z=z<0x1000?0x1000:(z>0x1d555?0x1d555:z);
                    uvria_tGame.alvo.x=uvria_XMATH_Clamp(uvria_tGame.alvo.x,-0x20000,0x20000);
                    uvria_tGame.alvo.y=uvria_tGame.lado? -0x1b0000:0x1b0000;
                }
                if(c->confirmou||uvria_tGame.tempo>=prazo){uvria_tGame.efeito=0;uvria_GL_NewPlayModeState(2);uvria_tGame.espera=0;}
            }else if(defende)uvria_GC_PenaltyProcessPlatform(c);
        }
    }
}

UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool imediato,uvria_ControlePartida_3 *controle,int numero);
UVRIA_JOGO(_Z30CTRL_GetTeamControlActiveCounti) extern int uvria_CTRL_GetTeamControlActiveCount(int time);
UVRIA_JOGO(_Z21GC_ControlsRotateTeami) extern void uvria_GC_ControlsRotateTeam(int time);
static void uvria_separa_cobrador_gc_3(int time){
    int n=time==uvria_tGame.lado?uvria_tGame.cobrador:0;uvria_GrupoControles_3 *g=&uvria_tGame.grupos[time];
    if(!g->total)return;uvria_CPlayer_3 *alvo=uvria_tGame.jogadores[time][n];
    for(int i=0;i<g->total;i++)for(;;){
        uvria_ControlePartida_3 *c=g->lista[i];
        if((c->jogador!=alvo&&c->numero!=0)||c->fixo==alvo->numero)break;
        int outro=uvria_XSYS_Random(11);uvria_GC_SelectPlayerControlSetToPlayer(2,true,c,outro);
    }
}
/* _Z23GC_ShootoutCheckControlv @002d83d0
*/
void uvria_GC_ShootoutCheckControl(void){
    if(uvria_tGame.disputa){
        uvria_separa_cobrador_gc_3(0);uvria_separa_cobrador_gc_3(1);
        if(uvria_tGame.grupos[uvria_tGame.lado].individual!=1){
            for(int eq=0;eq<2;eq++){
                int lado=uvria_tGame.vez^eq;
                while(uvria_CTRL_GetTeamControlActiveCount(lado)>1&&uvria_tGame.origem[eq]!=uvria_tGame.grupos[lado].lista[0]->origem){
                    uvria_GC_ControlsRotateTeam(lado);lado=uvria_tGame.vez^eq;
                }
            }
            uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[1-uvria_tGame.lado].lista[0],0);
            uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[uvria_tGame.lado].lista[0],uvria_tGame.cobrador);
        }
    }
    uvria_GC_SelectPlayerEnsurePlayerControlled(1-uvria_tGame.lado,0);
    uvria_GC_SelectPlayerEnsurePlayerControlled(uvria_tGame.lado,uvria_tGame.cobrador);
}

UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z21XCTRL_GetGameTouchPosi) extern uvria_TPoint uvria_XCTRL_GetGameTouchPos(int controle);
UVRIA_JOGO(_Z25XCTRL_GetGameTouchPressedi) extern uint8_t uvria_XCTRL_GetGameTouchPressed(int controle);
UVRIA_JOGO(_Z26XCTRL_GetGameTouchReleasedi) extern uint8_t uvria_XCTRL_GetGameTouchReleased(int controle);
UVRIA_JOGO(_Z26XCTRL_GetGameTouchTouchingi) extern uint8_t uvria_XCTRL_GetGameTouchTouching(int controle);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int de,int ate,int minimo,int maximo);
static void uvria_direcao_goleiro_gc_3(uvria_TPoint p){
    if((float)p.x<90||(float)p.x>390||(float)p.y<24||(float)p.y>140)return;
    uvria_tGame.toque_gol=p;
    uvria_tGame.canto=uvria_XMATH_InterpolateClamp(p.x,90,390,-2048,2048);
    uvria_tGame.altura=uvria_XMATH_InterpolateClamp(p.y,24,140,2048,-2048);
}
static bool uvria_toque_batedor_gc_3(uvria_ControlePartida_3 *c,uvria_TPoint p){
    if(uvria_XCTRL_GetGameTouchPressed(c->origem)!=1){
        if(uvria_tGame.inicio>0&&uvria_XCTRL_GetGameTouchReleased(c->origem)==1){
            if(p.x<0||!((float)p.x<=uvria_CContext_s_fViewportWidth+0.0f)||p.y<0||(float)p.y>140)return false;
            uvria_tGame.forca=uvria_XMATH_InterpolateClamp((unsigned)uvria_tGame.quadro-uvria_tGame.inicio,10,30,96,0);
            uvria_tGame.mira.x=(int)((unsigned)(int)((float)p.x-240.0f)<<12)/150;
            uvria_tGame.mira.y=(int)((unsigned)(int)((float)p.y-82.0f)<<12)/58;
            uvria_tGame.toque_chute=p;c->confirmou=1;return true;
        }
        if(uvria_XCTRL_GetGameTouchTouching(c->origem)!=1){uvria_tGame.inicio=-1;return false;}
    }
    if((float)p.x>=176&&(float)p.x<=304&&(float)p.y>=202&&(float)p.y<=330)uvria_tGame.inicio=uvria_tGame.quadro;
    return false;
}
/* _Z25GC_PenaltyProcessPlatformP11TController @002d87fc
*/
bool uvria_GC_PenaltyProcessPlatform(uvria_ControlePartida_3 *este){
    uvria_CPlayer_3 *observado=este->jogador,*cobrador=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    bool goleiro=este->lado!=uvria_tGame.lado&&!este->numero;
    if(este->origem==4)return false;
    const volatile int *fase=&uvria_tGame.fase;int estado=*fase;
    if(!estado||uvria_tGame.modo!=5||(estado==2&&!goleiro))return false;
    bool cena=uvria_NIS_Active(false);if((observado!=cobrador&&!goleiro)||uvria_tGame.tempo<=14||cena)return false;
    uvria_TPoint p=uvria_XCTRL_GetGameTouchPos(este->origem);
    if(observado==cobrador)return uvria_toque_batedor_gc_3(este,p);
    if(goleiro&&uvria_XCTRL_GetGameTouchTouching(este->origem)==1)uvria_direcao_goleiro_gc_3(p);
    return false;
}

#include "uvria_CAnimManager.h"
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_EstadoAnim *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z12GU_IsRotWide6TPointS_i) extern bool uvria_GU_IsRotWide(uvria_TPoint pos,uvria_TPoint alvo,int rot);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(uvria_CPlayer_3 *j,uvria_TPoint3D p);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer11IsSprintingEv) extern bool uvria_CPlayer_IsSprinting(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer_3 *j,int urgencia);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer_3 *j,int rot);
extern float sinf(float);extern float cosf(float);
static int uvria_giro_signed_gc_3(int r,int frente){return ((r+8192u-frente)&16383)-8192;}
static uvria_TPoint uvria_vetor_gc_3(int r){float rad=(int)((unsigned)r*2)*3.14159274f*0.00006103515625f;
    return (uvria_TPoint){(int)((double)sinf(rad)*16384)/16,(int)((double)cosf(rad)*16384)/16};}
static bool uvria_disputa_lance_gc_3(uvria_CPlayer_3 *j,uvria_CPlayer_3 *r,uvria_ControlePartida_3 *c,int time){
    int t=j->espera_giro,rt=r->espera_giro;
    if(t>=(int)((unsigned)rt*2))return false;
    if((r->tempo_bola>>15)<=2&&((rt<20&&rt<t)||r->cabeca_presa)){
        if(j->tempo_bola<32768)return true;
        return j->dist_bola<r->dist_bola&&uvria_GU_IsRotWide((uvria_TPoint){j->posicao.x,j->posicao.y},j->ponto_tomada,c->eixo);
    }
    bool teclas=c->origem!=4||c->botoes[0].ativo||c->botoes[1].ativo||c->botoes[2].ativo;
    if(uvria_tGame.idade_lance>=16&&uvria_tGame.marcador[time]==j){
        if(teclas){if(t<(int)((unsigned)rt+15))return true;}
        else if(t<(int)((unsigned)rt-1)&&uvria_cBall.posicao.z<32768)return true;
    }
    if(t<=20)return true;if(t>30)return false;
    const volatile int *velocidade=&uvria_cBall.rapidez_plana;return *velocidade<2670;
}
static int uvria_corrige_direcao_gc_3(uvria_CPlayer_3 *j,uvria_CPlayer_3 *r,bool conduz,int escolha,int *raio){
    int rot;if(conduz){rot=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.posicao);*raio=32768;}
    else rot=uvria_CPlayer_GetRotPoint(j,j->ponto_tomada);
    int dx=(int)((unsigned)r->posicao.x-j->posicao.x)/256,dy=(int)((unsigned)r->posicao.y-j->posicao.y)/256;
    int q=(unsigned)dx*dx+(unsigned)dy*dy;
    if((int)((unsigned)(int)sqrt((double)(float)q)*256)<*raio){
        int meta=uvria_CPlayer_GetRotPoint(j,(uvria_TPoint){r->posicao.x,r->posicao.y});int delta=uvria_giro_signed_gc_3(rot,meta);
        if(uvria_mod_gc_3(delta)<512)rot=(unsigned)meta+(delta<0?-512:512);
    }
    if(escolha!=-1&&uvria_mod_gc_3(uvria_giro_signed_gc_3(rot,j->rot))>3072){int d=uvria_giro_signed_gc_3(rot,escolha);
        if(uvria_mod_gc_3(d)>3072)rot=(unsigned)escolha+(d<0?-3072:3072);}
    return rot;
}
static void uvria_move_sem_bola_gc_3(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c,int rot,int raio){
    bool retoma=rot!=-1;
    if(!retoma){
        if(j->cabeca_presa)return;
        if(!j->estado){uvria_CPlayer_Stop(j,-1);return;}
        uvria_CPlayer_SetUrgency(j,0);if(!j->urgencia){uvria_CPlayer_Stop(j,-1);return;}
        rot=uvria_XMATH_ArcTan(0u-j->velocidade.y,j->velocidade.x);
    }else{
        bool corre=uvria_CPlayer_IsSprinting(j);if(j->cabeca_presa){uvria_CPlayer_SetRot(j,rot&16383,false);return;}
        if(corre){int d=uvria_giro_signed_gc_3(rot,j->rot),m=uvria_mod_gc_3(d);if(m>=97&&m<=3071)rot=j->rot+(d<=0?-96:96);}
    }
    uvria_TPoint v=uvria_vetor_gc_3(rot),p={j->posicao.x+(unsigned)((int)((unsigned)v.x*raio)/1024),j->posicao.y+(unsigned)((int)(0u-(unsigned)v.y*raio)/1024)};
    if(retoma&&j->urgencia_destino<2048)uvria_CPlayer_SetUrgency(j,2048);
    if(c->eixo!=-1){int dx=(int)((unsigned)p.x-j->posicao.x)/1024,dy=(int)((unsigned)p.y-j->posicao.y)/1024;
        if((int)((unsigned)dx*dx+(unsigned)dy*dy)<1024){p.x+=(unsigned)(p.x-(unsigned)j->posicao.x)*10;p.y+=(unsigned)(p.y-(unsigned)j->posicao.y)*10;}}
    uvria_CPlayer_SetMoveDest_ponto(j,p);if(c->eixo!=-1)j->rot_controle=j->rot;
    if(rot!=-1&&uvria_tGame.modo!=1&&c->contato)uvria_CPlayer_SetUrgency(j,4096);
}
/* _Z18GC_MovementOffBalliP11TControllerP7CPlayer @00293fd0
*/
void uvria_GC_MovementOffBall(int time,uvria_ControlePartida_3 *controle,uvria_CPlayer_3 *este){
    (void)uvria_CAnimManager_StateInfoGet(este->estado);int rival=1-time;uvria_CPlayer_3 *r=uvria_tGame.jogadores[rival][uvria_tGame.marcado[rival]];
    bool bloqueia=uvria_tGame.modo!=1;uvria_GrupoControles_3 *g=&uvria_tGame.grupos[time];
    if(!bloqueia&&g->total>=3&&uvria_tGame.lado==time){uvria_CPlayer_3 *d=uvria_tGame.jogadores[time][uvria_tGame.numero];bloqueia=d!=este&&d->cabeca_presa;}
    bool conduz=r->cabeca_presa&&r->tempo_bola<65536;controle->movimento=1;
    if(este->estado==2){if(controle->eixo!=-1){if(uvria_PLY_ACT_OK(este)){este->estado=0;este->queda=este->cabeca_presa?6:1;}else if(este->estado==6)(void)uvria_PLY_ACT_OK(este);}}
    else if(este->estado==6)(void)uvria_PLY_ACT_OK(este);
    if(!uvria_PLY_ACT_OK(este)){
        if(este->tipo_acao!=15){uvria_CPlayer_SetRot(este,este->rot,false);if(controle->eixo==-1)uvria_CPlayer_Stop(este,-1);else uvria_CPlayer_SetRot(este,este->rot,false);}
        return;
    }
    if(g->total>=3)bloqueia|=uvria_tGame.pressao[time]!=este;
    for(int i=0;i<g->total;i++)bloqueia|=g->lista[i]->jogador->cabeca_presa!=0;
    bool disputa=!bloqueia&&uvria_disputa_lance_gc_3(este,r,controle,time);
    int escolha=controle->eixo,raio=uvria_CPlayer_IsSprinting(este)?327680:196608,rot=escolha;
    if(disputa){
        if(uvria_cBall.posicao.z>32768){uvria_TPoint v=uvria_vetor_gc_3(escolha==-1?este->rot:escolha);
            uvria_CPlayer_SetMoveDest_ponto(este,(uvria_TPoint){este->ponto_tomada.x-(unsigned)v.x*16,este->ponto_tomada.y+(unsigned)v.y*16});return;}
        rot=uvria_corrige_direcao_gc_3(este,r,conduz,escolha,&raio);
    }
    uvria_move_sem_bola_gc_3(este,controle,rot,raio);
}

UVRIA_JOGO(_Z27PM_GoalkeepersBallCPUAITakev) extern void uvria_PM_GoalkeepersBallCPUAITake(void);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z20GM_GetPlayerSpaceRotP7CPlayeriiii) extern int uvria_GM_GetPlayerSpaceRot(uvria_CPlayer_3 *j,int r,int abertura,int inicio,int fim);
UVRIA_JOGO(_Z29GC_SelectPlayerUserSelectionsP11TController) extern void uvria_GC_SelectPlayerUserSelections(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z25GM_PlayerLimitDistanceDirP7CPlayeriiP6TPoint) extern void uvria_GM_PlayerLimitDistanceDir(uvria_CPlayer_3 *j,int raio,int dir,uvria_TPoint *alvo);
UVRIA_JOGO(_Z18ACT_ClearanceSetupP11TControllerP7CPlayerP8TPoint3Di) extern void uvria_ACT_ClearanceSetup(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,uvria_TPoint3D *bola,int tipo);
UVRIA_JOGO(_Z13ACT_PassSetupP11TControllerP8TPoint3DbP7EACTION) extern void uvria_ACT_PassSetup(uvria_ControlePartida_3 *c,uvria_TPoint3D *bola,bool goleiro,int *acao);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *v);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer_3 *j,int direcao);
static void uvria_passo_area_gc_3(uvria_CPlayer_3 *j,int eixo,int face){
    if(eixo!=-1){uvria_TPoint v=uvria_vetor_gc_3(eixo);int x=j->posicao.x+(unsigned)v.x*32;
        if(uvria_mod_gc_3(x)<0xa8000){int y=j->posicao.y-(unsigned)v.y*32;
            if(uvria_mod_gc_3(y)>0x130000){uvria_CPlayer_SetRot(j,eixo,false);uvria_CPlayer_SetFace(j,face);uvria_CPlayer_SetUrgency(j,2048);return;}}}
    uvria_CPlayer_Stop(j,face);
}
static int uvria_forca_reposicao_gc_3(int v){return (int)((unsigned)v*0x430)/1024;}
static void uvria_solta_bola_gc_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,int face){
    int eixo=c->eixo;if(uvria_tGame.tempo<30){uvria_passo_area_gc_3(j,eixo,face);return;}
    int espaco=uvria_GM_GetPlayerSpaceRot(j,j->rot,2048,0,49152);
    if(uvria_tGame.tempo>360){c->botoes[0].tipo=30-uvria_XSYS_Random(3);c->botoes[0].ativo=1;c->botoes[0].angulo=j->rot;espaco=2147483647;}
    if(c->botoes[0].ativo||c->botoes[2].ativo){
        if(c->botoes[2].ativo){c->botoes[0].tipo=c->botoes[2].tipo;c->botoes[0].angulo=c->botoes[2].angulo;}
        if(espaco<=0x28000){uvria_CPlayer_Stop(j,-1);return;}
        int ang=c->botoes[0].angulo,d=uvria_giro_signed_gc_3(ang,j->rot);
        if(uvria_mod_gc_3(d)>=2048)c->botoes[0].angulo=j->rot+(d<=0?-2048:2048);
        uvria_ACT_ClearanceSetup(c,c->jogador,&uvria_cBall.posicao,-1);
        j->chute_vel.x=uvria_forca_reposicao_gc_3(j->chute_vel.x);
        j->chute_vel.y=uvria_forca_reposicao_gc_3(j->chute_vel.y);
        j->chute_vel.z=uvria_forca_reposicao_gc_3(j->chute_vel.z);
        j->rot_controle=c->botoes[0].angulo==-1?j->rot:c->botoes[0].angulo;
        uvria_tGame.efeito=1;uvria_GL_NewPlayModeState(2);return;
    }
    if((uint8_t)(c->botoes[1].ativo-1)<37){
        c->botoes[1].tipo=c->botoes[1].tipo*5/6;uvria_ACT_PassSetup(c,&uvria_cBall.posicao,true,0);
        c->jogador->chute_vel.z=uvria_XMATH_InterpolateClamp(c->botoes[1].tipo,6,30,-0x642,0x10b0);
        uvria_tGame.angulo=c->botoes[1].angulo;uvria_tGame.efeito=0;
        j->rot_controle=c->botoes[1].angulo==-1?j->rot:c->botoes[1].angulo;uvria_GL_NewPlayModeState(2);
    }else if(c->largou&&uvria_XMATH_Mag((const uvria_TPoint *)(const void *)&c->jogador->velocidade)<50){uvria_tGame.efeito=2;uvria_GL_NewPlayModeState(2);}
    uvria_passo_area_gc_3(j,eixo,face);
}
/* _Z25GC_GoalkeepersBallControlv @002d3040
*/
void uvria_GC_GoalkeepersBallControl(void){
    int lado=uvria_XSYS_Random(2);uvria_PM_GoalkeepersBallCPUAITake();
    for(int equipe=0;equipe<2;equipe++){
        lado=1-lado;uvria_GrupoControles_3 *g=&uvria_tGame.grupos[lado];
        for(int i=0;i<g->total;i++){uvria_ControlePartida_3 *c=g->lista[i];uvria_GC_CheckExclusiveControl(c,i);
            uvria_CPlayer_3 *j=c->jogador;
            bool ativo=uvria_tGame.fase==1&&lado==uvria_tGame.lado&&c->numero==uvria_tGame.numero&&uvria_PLY_RUN_OK(j);
            if(j->estado==15)continue;
            if(ativo){uvria_solta_bola_gc_3(c,j,lado?0:8192);continue;}
            if(lado==uvria_tGame.lado&&c->numero==uvria_tGame.numero)continue;
            uvria_GC_SelectPlayerUserSelections(c);
            if(g->individual==1||g->total>1){
                if((int)((j->posicao.y-(unsigned)uvria_cBall.posicao.y)*(1-2*lado))< -0x1ffff){
                    int dono=uvria_tGame.lado;uvria_GC_MovementOffBall(lado,c,j);uvria_GM_PlayerLimitDistanceDir(j,0xa0000,1-2*dono,0);
                }else uvria_CPlayer_SetMoveDest_ponto(j,(uvria_TPoint){j->posicao.x,0});
            }
        }
    }
}

#include "uvria_CBallProj.h"
typedef struct {uint8_t inicio[0x54 + UVRIA_PONTEIROS(2)];void *raiz,*giros;uint8_t d5c[8];uint16_t rot_corrida;} uvria_AnimDribleGC_3;
UVRIA_LAYOUT32(uvria_AnimDribleGC_3,rot_corrida,0x64);
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern int uvria_CBallProj_GetTimePos(uvria_CBallProj *b,uvria_TPoint *saida,int t);
UVRIA_JOGO(_ZN9CBallProj13GetTimeHeightEi) extern int uvria_CBallProj_GetTimeHeight(uvria_CBallProj *b,int t);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimDribleGC_3 *uvria_CPlayer_GetAnimData(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer6SetRotE6TPointb) extern void uvria_CPlayer_SetRot_ponto(uvria_CPlayer_3 *j,uvria_TPoint alvo,bool ja);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int fala,int prioridade,int atleta,bool fila);
UVRIA_JOGO(_Z17GA_SetAnimDribbleP7CPlayeriiiP12TActionSetup) extern bool uvria_GA_SetAnimDribble(uvria_CPlayer_3 *j,int rot,int tipo,int ritmo,uvria_TActionSetup *saida);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_CPlayer_3 *j,uvria_TActionSetup *acao,int tipo);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_CPlayer_3 *j,int atrib,int a,int b,int c,int d,int e);
UVRIA_JOGO(_Z11GU_IsDirRot6TPointS_ii) extern bool uvria_GU_IsDirRot(uvria_TPoint pos,uvria_TPoint alvo,int rot,int abertura);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z21GPA_DribblingStopBallP7CPlayer) extern void uvria_GPA_DribblingStopBall(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z18GPM_DribbleIsValidP7CPlayer) extern bool uvria_GPM_DribbleIsValid(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z16GPM_DribbleTouchP7CPlayeriP11TController) extern void uvria_GPM_DribbleTouch(uvria_CPlayer_3 *j,int rot,uvria_ControlePartida_3 *c);
static uvria_TPoint uvria_bola_xy_gc_3(void){return (uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};}
static bool uvria_primeiro_drible_gc_3(uvria_CPlayer_3 *j,int rot){
    bool tentar=false;
    if(j->estado==2)tentar=j->queda>=24;
    else if(j->estado==0){
        if(rot!=-1||j->queda==6)tentar=uvria_cBall.rapidez_plana<=1067;
        else if(j->queda==5&&!uvria_cBall.rapidez_plana&&uvria_cBall.posicao.z<=8192&&j->tempo_bola<=16384){
            int r=uvria_CPlayer_GetRotPoint_3d(j,uvria_cBall.posicao);if(uvria_mod_gc_3(uvria_giro_signed_gc_3(r,j->rot))<=2048){uvria_CPlayer_SetRot_ponto(j,(uvria_TPoint){j->posicao.x,j->posicao.y},false);return true;}
        }
    }
    if(!tentar)return false;
    if(rot==-1){uvria_CPlayer_Stop(j,-1);return true;}
    uvria_TActionSetup a;if(uvria_GA_SetAnimDribble(j,rot,32,1024,&a)){
        j->rot_controle=(rot+uvria_CPlayer_GetAnimData(j)->rot_corrida)&16383;j->peso_acao=2560;uvria_CPlayer_ActionTendSetup(j,&a,15);
    }else uvria_CPlayer_SetRot_ponto(j,uvria_bola_xy_gc_3(),false);
    return true;
}
static int uvria_magnitude_drible_gc_3(int x,int y){return (int)sqrt((double)(float)(int)((unsigned)x*x+(unsigned)y*y));}
static bool uvria_anima_giro_drible_gc_3(uvria_CPlayer_3 *j,int rot,int delta,const uvria_AnimDribleGC_3 *an){
    if(rot==-1||j->novo_quadro||delta<512)return false;
    if(j->estado==5){int d=uvria_mod_gc_3(uvria_giro_signed_gc_3(an->rot_corrida,0));if(delta<=2048||d>=2048)return false;}
    int vel=uvria_magnitude_drible_gc_3(j->velocidade.x,j->velocidade.y);
    if(delta<=2048&&vel<1870)return false;
    uvria_TActionSetup a;if(!uvria_GA_SetAnimDribble(j,rot,j->urgencia>3072?16:8,1024,&a))return false;
    uvria_CPlayer_ActionTendSetup(j,&a,15);return true;
}
static void uvria_drible_sem_direcao_gc_3(uvria_CPlayer_3 *j){
    bool alta=uvria_mod_gc_3(uvria_cBall.velocidade.z)>=1336||uvria_cBall.posicao.z>8192;
    uvria_TPoint ponto;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&ponto,10);int dist;
    if(j->estado==4){uvria_TPoint passo={j->posicao.x+(unsigned)j->velocidade.x*10,j->posicao.y+(unsigned)j->velocidade.y*10};dist=uvria_XMATH_Distance(&passo,&ponto);}
    else {int dx=(int)((unsigned)ponto.x-j->posicao.x)/256,dy=(int)((unsigned)ponto.y-j->posicao.y)/256;dist=(unsigned)uvria_magnitude_drible_gc_3(dx,dy)*256;}
    if(!alta&&dist<32768&&j->estado!=4){uvria_CPlayer_Stop(j,-1);return;}
    int prioridade=uvria_XMATH_InterpolateClamp(dist,16384,32768,0,2048);
    if(dist<24576&&(dist<=8192||j->estado!=4))uvria_CPlayer_Stop(j,-1);
    else {uvria_CPlayer_SetRot_ponto(j,ponto,false);uvria_CPlayer_SetUrgency(j,prioridade);}
    if(alta||(dist<0x3333&&uvria_cBall.rapidez_plana>0x216))uvria_GPA_DribblingStopBall(j);
}
static void uvria_persegue_drible_gc_3(uvria_CPlayer_3 *j,int tempo){
    uvria_TPoint p;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,tempo);uvria_CPlayer_SetRot_ponto(j,p,false);
}
static void uvria_drible_direcionado_gc_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,int time,int rot,int dir,int distancia,int delta,int modulo,bool prepara,int flags){
    if((distancia>143||(flags&8))&&(distancia>255||(rot==-1&&modulo<1024))&&(modulo>=4096||!prepara)){uvria_persegue_drible_gc_3(j,15);return;}
    if(uvria_tGame.idade_posse<15){
        bool mira=false;if(uvria_tGame.idade_posse>=8){
            if(uvria_tGame.drible_rot!=-1)dir=uvria_tGame.drible_rot;
            bool ok=uvria_GU_IsDirRot((uvria_TPoint){j->posicao.x,j->posicao.y},uvria_bola_xy_gc_3(),j->rot,2048);
            mira=distancia<37||!ok;
        }
        if(!mira){uvria_persegue_drible_gc_3(j,15);return;}
    }else if(uvria_cBall.posicao.z<=8192){
        bool corre=uvria_CPlayer_IsSprinting(j);
        if((unsigned)(modulo-1025)<0x13ff&&corre)dir=(j->rot+(delta<0?-1024:1024))&16383;
    }else dir=uvria_tGame.drible_rot==-1?j->rot:uvria_tGame.drible_rot;
    uvria_CPlayer_SetRot(j,dir,false);int h=uvria_CBallProj_GetTimeHeight(&uvria_cBallProj,15);
    if(h>32768&&uvria_cBall.rapidez_total>640){
        uvria_GL_SetTouch(time,c->numero,true,8,"DribbleM");j->cabeca_presa=1;
        uvria_cBall.velocidade.x=j->velocidade.x/4;uvria_cBall.velocidade.y=j->velocidade.y/4;
        if(uvria_cBall.velocidade.z>0)uvria_cBall.velocidade.z=0;return;
    }
    if((prepara||(distancia<144&&j->estado!=1&&j->estado!=5))&&uvria_GPM_DribbleIsValid(j)){
        uvria_GL_SetTouch(time,c->numero,true,8,"Dribble0");uvria_GPM_DribbleTouch(j,-1,c);
    }else uvria_persegue_drible_gc_3(j,10);
}
/* _Z19GC_DribblingControlP11TControlleriP7CPlayerS2_ @002dbba0
 * Prova dirigida: contato=0, sprint=1, urgência destino=4096 e tempo_bola=32769;
 * original igual em 952 casos; mutante limiar 32769 falhou no caso 4.
 * Inalcançáveis: em 002dbf38 a bola teria de ultrapassar 65536 depois de já ter altura <=65536 neste quadro; as rotinas intermediárias de orientação, urgência e narração não movem a bola. Em 002dc630/34/38 o caminho já exige eixo presente, logo a alternativa rot==-1 está excluída e dist>255 foi necessária: dist<=169 é impossível.
*/
void uvria_GC_DribblingControl(uvria_ControlePartida_3 *controle,int time,uvria_CPlayer_3 *este,uvria_CPlayer_3 *rival){
    if(!controle)return;int dist=(int)este->dist_bola,rot=controle->eixo==-1?-1:(controle->eixo&16383);
    const uvria_EstadoAnim *estado=uvria_CAnimManager_StateInfoGet(este->estado);if(!este->cabeca_presa)return;
    if(uvria_cBall.posicao.z>65536){este->cabeca_presa=0;return;}
    int flags=(uint16_t)estado->tipo;int *posse=&uvria_tGame.posse_equipe[time];if(!*posse)*posse=1;
    if(este->estado==20){uvria_CPlayer_SetRot(este,este->rot,false);return;}
    if(uvria_tGame.idade_bola<10||este->posicao.z>8192)return;
    if(este->tempo_bola>163840||(rival&&rival->cabeca_presa&&rival->tempo_bola<este->tempo_bola)){este->cabeca_presa=0;return;}
    bool corre=controle->contato||(uvria_CPlayer_IsSprinting(este)&&este->urgencia_destino==4096&&este->tempo_bola>32768);
    uvria_CPlayer_SetUrgency(este,corre?4096:2048);
    if(!controle->numero&&*posse==300&&uvria_mod_gc_3(uvria_cBall.posicao.y)<0x118000)uvria_COMM_PlayCommentary(0x62,70,-1,false);
    uvria_tGame.comentario=0;if(uvria_primeiro_drible_gc_3(este,rot)||uvria_cBall.posicao.z>65536)return;
    int dir=rot==-1?este->rot:rot;if(uvria_tGame.drible_time!=time||uvria_tGame.drible_numero!=este->numero){
        uvria_tGame.drible_inicio=uvria_bola_xy_gc_3();uvria_tGame.drible_time=time;uvria_tGame.drible_numero=este->numero;uvria_tGame.drible_rot=este->rot;
    }
    int intervalo=uvria_tGame.intervalo_drible,lim=uvria_CPlayer_AttributeInterpolate_Internal(este,4,45,0,-1,-1,-1);
    if(intervalo<lim||controle->acao||este->cansaco)dir=este->rot;
    int atual=este->rot;const uvria_AnimDribleGC_3 *an=uvria_CPlayer_GetAnimData(este);
    int delta=uvria_giro_signed_gc_3(dir,atual),modulo=uvria_mod_gc_3(delta);
    if(uvria_anima_giro_drible_gc_3(este,rot,modulo,an)||(este->estado==5&&este->acao_bloqueada))return;
    bool prepara=modulo<1024&&este->proxima_acao>=0;
    if(rot==-1)uvria_drible_sem_direcao_gc_3(este);else uvria_drible_direcionado_gc_3(controle,este,time,rot,dir,dist,delta,modulo,prepara,flags);
}

