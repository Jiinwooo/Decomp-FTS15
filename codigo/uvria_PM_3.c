/* Decisões da IA para bolas paradas e jogo normal. */
#include "uvria_CTRL_3.h"
#include "uvria_GA_3.h"
typedef struct {int8_t numero;uint8_t d1[3];uvria_TPoint alvo;uint8_t d12[4];} uvria_PassePM_3;
typedef struct {uint8_t d0[0x7c];uvria_PassePM_3 passes[2];int numero_lob;uint8_t da0[4];uvria_TPoint alvo_lob;uint8_t dac[4];int8_t numero_cruza;uint8_t db1[0xe8-0xb1];int escolhida;int acoes[17];uint8_t d130[0x608-0x130];} uvria_EstrategiaPM_3;
typedef struct {
    uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x7a2c-0x6c + UVRIA_PONTEIROS(49)];uvria_EstrategiaPM_3 estrategia[2];
    uint8_t d863c[0x89bc-0x863c + UVRIA_PONTEIROS(7)];uvria_GrupoControles_3 grupos[2];uint8_t d89fc[2],imediato,d89ff;
    int fase,etapa;uint8_t d8a08[0x30];int tempo,numero,lado;int forca_ia[2];uint8_t d8a4c[0x8b00-0x8a4c + UVRIA_PONTEIROS(2)];int rot;uint8_t d8b04[0x8cf0-0x8b04 + UVRIA_PONTEIROS(6)];int posse[2];
    uint8_t d8cf8[0x9178-0x8cf8 + UVRIA_PONTEIROS(4)];int evento;uint8_t d917c[0x945c-0x917c];uvria_TPoint defesa;uint8_t d9464[8];uvria_TPoint alvo;uint8_t d9474[8];uvria_TPoint bola_alvo;uint8_t d9484[0x951d-0x9484 + UVRIA_PONTEIROS(3)], forca_acao;
} uvria_PartidaPM_3;
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez;} uvria_BolaPM_3;
UVRIA_LAYOUT32(uvria_PartidaPM_3,grupos,0x89bc);
UVRIA_LAYOUT32(uvria_PartidaPM_3,defesa,0x945c);
UVRIA_JOGO(tGame) extern uvria_PartidaPM_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaPM_3 uvria_cBall;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z14CPUAI_IsActivei) extern int uvria_CPUAI_IsActive(int t);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_Z12EX_ProcessAIP11TControllerb) extern bool uvria_EX_ProcessAI(uvria_ControlePartida_3 *c,bool ataque);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z36CTRL_ControllersCanRequestCPUActionsi) extern bool uvria_CTRL_ControllersCanRequestCPUActions(int t);
UVRIA_JOGO(_Z38CTRL_GetControllerRequestingCPUActionsi) extern uvria_ControlePartida_3 *uvria_CTRL_GetControllerRequestingCPUActions(int t);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int c,int d);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_3 *j,int rot,bool aplica);
UVRIA_JOGO(_Z31ACT_PassSetPieceSetTargetPlayerP11TController6TPoint9EPassType) extern bool uvria_ACT_PassSetPieceSetTargetPlayer(uvria_ControlePartida_3 *c,uvria_TPoint p,int tipo);
UVRIA_JOGO(_Z31LOG_SetPieceMarkerSetRotFromPos6TPoint) extern void uvria_LOG_SetPieceMarkerSetRotFromPos(uvria_TPoint p);
static int uvria_rot_bola_pm_3(uvria_CPlayer_3 *j){return uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-j->posicao.y,(unsigned)j->posicao.x-uvria_cBall.posicao.x);}
static void uvria_passe_meta_pm_3(int t,uvria_ControlePartida_3 *c,int n){
    c->alvo=n;c->botoes[1].ativo=1;uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][n];
    c->botoes[1].tipo=uvria_XMATH_InterpolateClamp(j->tempo_bola,0xa0000,0x140000,15,30);c->botoes[1].angulo=uvria_rot_bola_pm_3(uvria_tGame.jogadores[t][(int8_t)c->alvo]);
}
/* _Z20PM_GoalKickAICpuTakev @002b1124
*/
void uvria_PM_GoalKickAICpuTake(void){
    int t=uvria_tGame.lado;uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].cpu;int pedidos=uvria_CTRL_ControllersCanRequestCPUActions(t);
    if(!c||uvria_CPUAI_IsActive(t)!=1||uvria_tGame.etapa!=1||uvria_tGame.tempo<(pedidos?120:90))return;
    uvria_CPlayer_3 *j=c->jogador;int n=-1;
    if(pedidos==1){
        for(int i=0;i<uvria_tGame.grupos[t].total;i++){const uvria_ControlePartida_3 *p=uvria_CTRL_GetControllerRequestingCPUActions(t);if(p)n=p->fixo;}
        if(n!=-1)uvria_tGame.rot=uvria_rot_bola_pm_3(uvria_tGame.jogadores[t][n]);
    }
    uvria_TPoint p;
    if(uvria_XSYS_Random(100)<15){
        if(n!=-1){uvria_passe_meta_pm_3(t,c,n);return;}
        uint16_t orientacao=j->rot;uvria_CPlayer_SetRot(j,uvria_tGame.rot,false);
        p=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};uvria_ACT_PassSetPieceSetTargetPlayer(c,p,1);
        unsigned espaco=uvria_tGame.jogadores[t][(int8_t)c->alvo]->ajuste_disputa;uvria_CPlayer_SetRot(j,orientacao,false);
        if(espaco>0x9000){uvria_passe_meta_pm_3(t,c,(int8_t)c->alvo);return;}
    }else if(n!=-1){
        uvria_CPlayer_3 *alvo=uvria_tGame.jogadores[t][n];
        if(alvo->tempo_bola<0xc8000){uvria_passe_meta_pm_3(t,c,n);return;}
        p=(uvria_TPoint){alvo->posicao.x,alvo->posicao.y};goto marcador;
    }
    p=(uvria_TPoint){(unsigned)uvria_XSYS_Random(40)*32768-0xa0000,0};
marcador:
    uvria_LOG_SetPieceMarkerSetRotFromPos(p);c->botoes[0].ativo=1;c->botoes[0].tipo=30-uvria_XSYS_Random(3);c->botoes[0].angulo=uvria_tGame.rot;
}
static int uvria_abs_pm_3(int x){return x<0?(int)(0u-x):x;}
static void uvria_defesa_direta_pm_3(void){
    uvria_tGame.alvo.x=uvria_tGame.bola_alvo.x/2;uvria_tGame.alvo.y=uvria_tGame.bola_alvo.y/2;uvria_tGame.defesa=uvria_tGame.alvo;
}
/* _Z19PM_PenaltyCPUAISavev @002b1fac
*/
void uvria_PM_PenaltyCPUAISave(void){
    int t=1-uvria_tGame.lado;uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].cpu;
    if(!c||uvria_CPUAI_IsActive(t)!=1||c->numero!=0||(uvria_CMatchSetup_ms_tInfo.modo==12&&uvria_EX_ProcessAI(c,false)!=0))return;
    if(uvria_tGame.imediato||!(uvria_tGame.tempo&127)){
        if(uvria_tGame.fase==1&&uvria_cBall.rapidez<10680&&uvria_tGame.evento>10)uvria_defesa_direta_pm_3();
        else if(uvria_tGame.fase==5&&uvria_tGame.etapa==1){
            uvria_tGame.defesa.x=(unsigned)uvria_XSYS_Random(256)-128;
            uvria_tGame.defesa.y=(unsigned)uvria_XSYS_Random(256)-128;uvria_tGame.alvo=uvria_tGame.defesa;
        }
    }
    if(uvria_tGame.fase!=5)return;
    const volatile int *etapa=&uvria_tGame.etapa;
    if(*etapa!=2||uvria_CPlayer_GetActionTime(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero])!=2)return;
    if(uvria_XSYS_Random(256)<64){uvria_defesa_direta_pm_3();return;}
    uvria_tGame.alvo.x=(unsigned)uvria_XSYS_Random(4096)-2048;
    uvria_tGame.alvo.y=(unsigned)uvria_XSYS_Random(4096)-2048;
    while(uvria_abs_pm_3((unsigned)uvria_tGame.alvo.x-uvria_tGame.bola_alvo.x/2)<1024)uvria_tGame.alvo.x=(unsigned)uvria_XSYS_Random(4096)-2048;
    uvria_tGame.defesa=uvria_tGame.alvo;
}

UVRIA_JOGO(_Z20AIGAME_GetPossessioni) extern int uvria_AIGAME_GetPossession(int t);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int modo,bool imediato,uvria_ControlePartida_3 *c,int n);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_AnimGA_3 *uvria_CPlayer_GetAnimData(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z31PM_OpenPlayCPUAI_EvaluateAttackP11TController) extern void uvria_PM_OpenPlayCPUAI_EvaluateAttack(uvria_ControlePartida_3 *c);
UVRIA_JOGO(func_002ab11c) extern bool uvria_FUN_002bb11c(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z37AIPLAYER_EvaluateDefensiveSlideTackleP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensiveSlideTackle(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z35AIPLAYER_EvaluateDefensiveClearanceP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensiveClearance(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z32AIPLAYER_EvaluateDefensiveTackleP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensiveTackle(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z34AIPLAYER_EvaluateDefensivePressureP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensivePressure(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z26AIPLAYER_EvaluateLooseBallP7CPlayerP11TController) extern void uvria_AIPLAYER_EvaluateLooseBall(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
void uvria_PM_OpenPlayCPUAI_Execute(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z26GDIFF_AdjustOpenPlayActionP11TController) extern void uvria_GDIFF_AdjustOpenPlayAction(uvria_ControlePartida_3 *c);
static void uvria_limpa_acoes_pm_3(uvria_EstrategiaPM_3 *e){for(int i=0;i<17;i++)e->acoes[i]=0;}
static void uvria_avalia_defesa_pm_3(uvria_ControlePartida_3 *c){
    uvria_CPlayer_3 *j=c->jogador;uvria_EstrategiaPM_3 *e=&uvria_tGame.estrategia[c->lado];
    int afasta=uvria_FUN_002bb11c(j);
    uvria_limpa_acoes_pm_3(e);c->defesa=0;c->bloqueio=0;c->eixo=-1;c->reserva_76=-1;
    e->acoes[13]=uvria_AIPLAYER_EvaluateDefensiveSlideTackle(j);
    if(afasta==1)e->acoes[11]=uvria_AIPLAYER_EvaluateDefensiveClearance(j);
    e->acoes[15]=uvria_AIPLAYER_EvaluateDefensiveTackle(j);
    e->acoes[12]=uvria_AIPLAYER_EvaluateDefensivePressure(j);
    uvria_AIPLAYER_EvaluateLooseBall(j,c);
}
/* _Z20PM_OpenPlayCPUAIPlayi @002ab8b4
 * Trocar o primeiro limite a>=15 por a>=16 é equivalente: a>b e b<15 tornam aquele teste redundante no único valor que muda. O rot_controle_anterior mascarado com 0x3fff é consumido pelas avaliações chamadas e sobrescrito ao final; os dublês não observam o valor temporário. Mantida a máscara ARM original (bfc a partir do bit 14).
*/
void uvria_PM_OpenPlayCPUAIPlay(int t){
    int ativo=uvria_CPUAI_IsActive(t);if(uvria_tGame.etapa==2||ativo!=1)return;
    uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].cpu;uvria_CPlayer_3 *j=c->jogador;
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&!j->numero&&!j->cabeca_presa){uvria_GC_SelectPlayerControlSetToPlayer(2,true,c,10);return;}
    int posse=uvria_AIGAME_GetPossession(t),a=uvria_tGame.posse[t],b=uvria_tGame.posse[1-t];
    bool ataque=true;
    if((a>=15||b<15)&&a>b)ataque=posse!=0&&(a<15||b>=15||j->cabeca_presa!=0);
    c->movimento=1;
    if(c->ultimo_numero!=c->numero){
        if(j->estado==6)c->rot_controle_anterior=j->rot;
        else if(j->estado==4)c->rot_controle_anterior=(uvria_CPlayer_GetAnimData(j)->rot_corrida+j->rot)&16383;
        else c->rot_controle_anterior=65535;
    }
    if(ataque)uvria_PM_OpenPlayCPUAI_EvaluateAttack(c);else uvria_avalia_defesa_pm_3(c);
    if(uvria_tGame.forca_ia[t]&&uvria_tGame.forca_acao&&uvria_XSYS_Random(2)==0){uvria_EstrategiaPM_3 *e=&uvria_tGame.estrategia[t];uvria_limpa_acoes_pm_3(e);e->acoes[14]=4096;}
    uvria_PM_OpenPlayCPUAI_Execute(c);uvria_GDIFF_AdjustOpenPlayAction(c);
    if(uvria_CMatchSetup_ms_tInfo.modo==12)uvria_EX_ProcessAI(c,true);
    c->rot_controle_anterior=c->eixo;c->acao_anterior=c->contato;c->ultimo_numero=c->numero;
}

UVRIA_JOGO(_Z28GDIFF_AdjustOpenPlayDecisionP11TController) extern void uvria_GDIFF_AdjustOpenPlayDecision(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z28PM_OpenPlayValidateCPUActioni10ECpuAction) extern bool uvria_PM_OpenPlayValidateCPUAction(int time,int acao);
UVRIA_JOGO(_Z29AIPLAYER_OffensiveExecutePassP11TControlleri6TPoint) extern int uvria_AIPLAYER_OffensiveExecutePass(uvria_ControlePartida_3 *c,int n,uvria_TPoint p);
UVRIA_JOGO(_Z28AIPLAYER_OffensiveExecuteLobP11TControlleri6TPoint) extern int uvria_AIPLAYER_OffensiveExecuteLob(uvria_ControlePartida_3 *c,int n,uvria_TPoint p);
UVRIA_JOGO(_Z23AIPLAYER_OffensiveCrossP11TControlleri) extern int uvria_AIPLAYER_OffensiveCross(uvria_ControlePartida_3 *c,int n);
UVRIA_JOGO(_Z22AIPLAYER_OffensiveShotP11TController) extern int uvria_AIPLAYER_OffensiveShot(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_Z34AIPLAYER_OffensiveDribbleGoalwardsP7CPlayerP11TController) extern int uvria_AIPLAYER_OffensiveDribbleGoalwards(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z24AIPLAYER_CPUGetSafetyRotP7CPlayer) extern int uvria_AIPLAYER_CPUGetSafetyRot(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z29AIPLAYER_OffensiveDribbleStopP7CPlayerP11TController) extern int uvria_AIPLAYER_OffensiveDribbleStop(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z29AIPLAYER_LooseBallPassReceiveP7CPlayerP11TController) extern void uvria_AIPLAYER_LooseBallPassReceive(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z21AIPLAYER_LooseBallGetP7CPlayerP11TController) extern void uvria_AIPLAYER_LooseBallGet(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z27AIPLAYER_DefensiveClearanceP11TController) extern int uvria_AIPLAYER_DefensiveClearance(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z26AIPLAYER_DefensivePressureP11TController) extern int uvria_AIPLAYER_DefensivePressure(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z29AIPLAYER_DefensiveSlideTackleP11TController) extern int uvria_AIPLAYER_DefensiveSlideTackle(uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z22AIPLAYER_OffensiveDeekP7CPlayerP11TController) extern int uvria_AIPLAYER_OffensiveDeek(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(_Z24AIPLAYER_DefensiveTackleP7CPlayer) extern int uvria_AIPLAYER_DefensiveTackle(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z37AIPLAYER_OffensiveDribbleBeatOpponentP7CPlayerP11TController) extern bool uvria_AIPLAYER_OffensiveDribbleBeatOpponent(uvria_CPlayer_3 *j,uvria_ControlePartida_3 *c);
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
static void uvria_eixo_pm_3(uvria_ControlePartida_3 *c,int16_t r){c->eixo=r;c->reserva_76=r<0?-1:0;}
static int uvria_executa_pm_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,int time,uvria_EstrategiaPM_3 *e,int acao){
    switch(acao){
        case 0:uvria_eixo_pm_3(c,c->rot_controle_anterior);c->contato=c->acao_anterior;return 1;
        case 1:case 2:{const uvria_PassePM_3 *p=&e->passes[acao-1];return uvria_AIPLAYER_OffensiveExecutePass(c,p->numero,p->alvo);}
        case 3:return uvria_AIPLAYER_OffensiveExecuteLob(c,e->numero_lob,e->alvo_lob);
        case 4:return uvria_AIPLAYER_OffensiveCross(c,e->numero_cruza);
        case 5:if(!uvria_AIPLAYER_OffensiveShot(c)){uvria_eixo_pm_3(c,uvria_CPlayer_GetRotPoint(j,uvria_G_vGoalPos[1-time]));c->contato=c->acao_anterior;}return 1;
        case 6:return uvria_AIPLAYER_OffensiveDribbleGoalwards(j,c);
        case 7:uvria_eixo_pm_3(c,uvria_AIPLAYER_CPUGetSafetyRot(j));c->contato=0;return 1;
        case 8:return uvria_AIPLAYER_OffensiveDribbleStop(j,c);
        case 9:uvria_AIPLAYER_LooseBallPassReceive(j,c);return 1;
        case 10:uvria_AIPLAYER_LooseBallGet(j,c);return 1;
        case 11:return uvria_AIPLAYER_DefensiveClearance(c);
        case 12:return uvria_AIPLAYER_DefensivePressure(c);
        case 13:return uvria_AIPLAYER_DefensiveSlideTackle(c);
        case 14:return uvria_AIPLAYER_OffensiveDeek(j,c);
        case 15:return uvria_AIPLAYER_DefensiveTackle(j);
        case 16:return uvria_AIPLAYER_OffensiveDribbleBeatOpponent(j,c);
        default:return 0;
    }
}
/* _Z24PM_OpenPlayCPUAI_ExecuteP11TController @002ab374
*/
void uvria_PM_OpenPlayCPUAI_Execute(uvria_ControlePartida_3 *c){
    uvria_CPlayer_3 *j=c->jogador;int t=c->lado;
    uvria_GDIFF_AdjustOpenPlayDecision(c);if(uvria_CMatchSetup_ms_tInfo.modo==12&&uvria_EX_ProcessAI(c,false))return;
    uvria_EstrategiaPM_3 *e=&uvria_tGame.estrategia[t];e->acoes[16]=0;
    for(;;){
        int acao=0;
        for(int i=1;i<17;i++)if(e->acoes[i]>e->acoes[acao]&&uvria_PM_OpenPlayValidateCPUAction(t,i))acao=i;
        if(acao){
            c->botoes[0].ativo=0;c->botoes[1].ativo=0;c->botoes[2].ativo=0;
        }else{
            for(int i=0;i<3;i++)if(c->botoes[i].ativo){uvria_eixo_pm_3(c,c->botoes[i].angulo);return;}
            if(e->escolhida==12)acao=uvria_tGame.evento<2?8:12;
        }
        e->escolhida=acao;if(uvria_executa_pm_3(c,j,t,e,acao))return;
        e->acoes[acao]=-4096;
    }
}

static bool uvria_pedido_cobranca_pm_3(int t,uvria_ControlePartida_3 *c,bool angulo_lob){
    uvria_ControlePartida_3 *p=uvria_CTRL_GetControllerRequestingCPUActions(t);
    if(!p)return false;
    int botao=p->direcoes[0]?1:p->direcoes[2]?2:0;
    if(!botao)return false;
    uvria_CPlayer_3 *j=uvria_tGame.jogadores[uvria_tGame.lado][p->numero];
    c->botoes[botao].tipo=uvria_XMATH_InterpolateClamp(j->tempo_bola,0,botao==1?0xf0000:0x190000,1,30);
    c->botoes[botao].ativo=1;uvria_tGame.rot=uvria_rot_bola_pm_3(j);
    if(botao==1||angulo_lob)c->botoes[botao].angulo=uvria_tGame.rot;
    c->alvo=p->numero;return true;
}
static bool uvria_alvo_canto_pm_3(int t,int n){
    uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][n];
    return n!=uvria_tGame.numero&&!j->trava_estado&&(int)((unsigned)j->posicao.y*(1-2*t))>=0x128000;
}
static int uvria_escolhe_canto_pm_3(int t,uvria_ControlePartida_3 *c){
    int tipo=uvria_XSYS_Random(4),inicio=uvria_XSYS_Random(11);uvria_XSYS_Random(8);
    int n=-1;
    if(tipo==3||tipo==2){
        int melhor=tipo==3?INT32_MAX:0;
        for(int i=0;i<11;i++)if(uvria_alvo_canto_pm_3(t,i)){
            int dist=uvria_tGame.jogadores[t][i]->dist_bola;
            if(tipo==3?dist<melhor:dist>melhor){melhor=dist;n=i;}
        }
        if(tipo==2)tipo=uvria_XSYS_Random(2);
        if(n>=0)return n;
    }
    for(int k=0;k<2;k++){
        tipo=1-tipo;
        for(int i=0;i<11;i++){
            int p=(inicio+i)%10;
            if(uvria_alvo_canto_pm_3(t,p)){
                int x=uvria_tGame.jogadores[t][p]->posicao.x;
                if(tipo?x>0:x<0)return p;
            }
        }
    }
    n=uvria_tGame.numero;
    for(;;){c->alvo=n;n=(int8_t)c->alvo;if(n!=uvria_tGame.numero&&!uvria_tGame.jogadores[t][n]->trava_estado)return n;n=uvria_XSYS_Random(10)+1;}
}
/* _Z18PM_CornerCPUAITakev @002af9cc
*/
void uvria_PM_CornerCPUAITake(void){
    int t=uvria_tGame.lado;uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].cpu;
    int pedido=uvria_CTRL_ControllersCanRequestCPUActions(t),espera=pedido?240:120;
    if(!c||uvria_CPUAI_IsActive(t)!=1||uvria_tGame.fase!=7||uvria_tGame.etapa!=1)return;
    if(pedido==1&&uvria_pedido_cobranca_pm_3(t,c,true))return;
    if(uvria_tGame.tempo<=espera)return;
    int n=uvria_escolhe_canto_pm_3(t,c);uvria_tGame.rot=uvria_rot_bola_pm_3(uvria_tGame.jogadores[t][n]);
    uvria_CPlayer_3 *j=uvria_tGame.jogadores[t][n];uvria_tGame.rot=uvria_rot_bola_pm_3(j);unsigned dist=j->tempo_bola;
    if(dist>=0x60000){c->botoes[0].tipo=uvria_XMATH_InterpolateClamp(dist,0,0x190000,0,30);c->botoes[0].ativo=30;}
    else{c->botoes[1].tipo=uvria_XMATH_InterpolateClamp(dist,0x3c000,0xf0000,7,30);c->botoes[1].ativo=30;}
}
