/* Seleção de jogadores e processamento dos controladores em campo. */
#include "uvria_CPlayer.h"

typedef struct {
    int16_t rot_destino;uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c-0x10],equipe,numero,desconhecido_2e[0x68-0x2e],cabeca_presa;
    uint8_t desconhecido_69[0xd4-0x69];
    uint32_t distancia;
    uint8_t desconhecido_d8[0x10c-0xd8 + UVRIA_PONTEIROS(1)], finta, desconhecido_10d[0x120-0x10d];
    int32_t ritmo;
    uint8_t desconhecido_124[8];int32_t acao;
    int8_t espera_acao;
    uint8_t desconhecido_131[5],receptor_passe,desconhecido_137;
    uint16_t finta_ok;
    uint8_t desconhecido_13a[0x15c-0x13a];
    uvria_TPoint3D chute;
} uvria_JogadorGC_2;
UVRIA_LAYOUT32(uvria_JogadorGC_2,cabeca_presa,0x68);
UVRIA_LAYOUT32(uvria_JogadorGC_2,distancia,0xd4);
UVRIA_LAYOUT32(uvria_JogadorGC_2,ritmo,0x120);
UVRIA_LAYOUT32(uvria_JogadorGC_2,receptor_passe,0x136);
UVRIA_LAYOUT32(uvria_JogadorGC_2,chute,0x15c);
typedef struct {
    uint8_t ativa,forca,desconhecido_2,duracao;
    int16_t rot;
} uvria_BotaoGC_2;
UVRIA_TAMANHO32(uvria_BotaoGC_2,6);
typedef struct {
    uint8_t modo,desconhecido_1[4],ordem,tipo,equipe,selecionando,desconhecido_9[3];
    uvria_JogadorGC_2 *jogador;
    int8_t numero,anterior,forcado;
    uint8_t desconhecido_13,alvo,desconhecido_15[3];
    uvria_TPoint pos_alvo;
    uint8_t desconhecido_20[8];
    uvria_TPoint memoria_pos;
    uint8_t desconhecido_30,muda;
    int16_t rot_anterior;
    uvria_BotaoGC_2 chute,passe,lob,quarto;
    uint8_t sprint,carrinho,pressiona,aux,desconhecido_50[2],finta,desconhecido_53;
    int32_t tipo_finta,tempo_a,tempo_b;
    uint8_t desconhecido_60[4];
    uint16_t rot_jogador,espera_rot;
    uint8_t estado,desconhecido_69[0x74-0x69];
    int32_t rot,tempo_rot;
    int16_t rot_secundaria;
    uint8_t desconhecido_7e[6];
    int32_t espera_modo;
    uvria_TPoint ponto_modo;
    int16_t espera_botao;
    uint8_t desconhecido_92[2];
} uvria_ControleGC_2;
UVRIA_TAMANHO32(uvria_ControleGC_2,0x94);
UVRIA_LAYOUT32(uvria_ControleGC_2,numero,0x10);
UVRIA_LAYOUT32(uvria_ControleGC_2,chute,0x34);
UVRIA_LAYOUT32(uvria_ControleGC_2,finta,0x52);
UVRIA_LAYOUT32(uvria_ControleGC_2,ponto_modo,0x88);
typedef struct {
    uint8_t automatico,total,desconhecido_2[2];
    uvria_ControleGC_2 *lista[6]; int32_t individual;
} uvria_EquipeGC_2;
UVRIA_TAMANHO32(uvria_EquipeGC_2,0x20);
typedef struct {
    uint8_t desconhecido_0[0x59e];
    int16_t prioridade;
    uint8_t desconhecido_5a0[0x68];
} uvria_EstadoGC_2;
UVRIA_TAMANHO32(uvria_EstadoGC_2,0x608);

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorGC_2 *jogadores[2][11],*goleiro[2];
    uint8_t desconhecido_74[0x7a2c-0x74 + UVRIA_PONTEIROS(47)];
    uvria_EstadoGC_2 ia[2];
    uint8_t desconhecido_863c[8 + UVRIA_PONTEIROS(1)];
    uvria_ControleGC_2 controles[6];
    uvria_EquipeGC_2 equipes[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase;
    uint8_t desconhecido_8a04[0x3c];
    int32_t time_reinicio;
    uint8_t desconhecido_8a44[0x68], restrito, desconhecido_8aad[0x11], entrada_ativa, desconhecido_8abf[0x2d + UVRIA_PONTEIROS(2)];
    int16_t drible_rot;
    int8_t drible_time,drible_jogador;
    uvria_TPoint drible_pos;
    uint8_t desconhecido_8af8[5],selecao_fixa,selecao_jogador,selecao_time;
    uint8_t desconhecido_8b00[0x134];
    int32_t espaco[2];
    uvria_JogadorGC_2 *alvo[2];
    uint8_t desconhecido_8c44[0x8cd0-0x8c44 + UVRIA_PONTEIROS(4)];
    int32_t alvo_numero[2];
    uint8_t desconhecido_8cd8[0x91b0-0x8cd8 + UVRIA_PONTEIROS(4)];
    int32_t tempo_finta;
    uint8_t desconhecido_91b4[0x943c-0x91b4];
    int32_t cobrador;
} uvria_GameGC_2;
UVRIA_LAYOUT32(uvria_GameGC_2,ia,0x7a2c);
UVRIA_LAYOUT32(uvria_GameGC_2,controles,0x8644);
UVRIA_LAYOUT32(uvria_GameGC_2,equipes,0x89bc);
UVRIA_LAYOUT32(uvria_GameGC_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GameGC_2,restrito,0x8aac);
UVRIA_LAYOUT32(uvria_GameGC_2,entrada_ativa,0x8abe);
UVRIA_LAYOUT32(uvria_GameGC_2,drible_rot,0x8aec);
UVRIA_LAYOUT32(uvria_GameGC_2,selecao_fixa,0x8afd);
UVRIA_LAYOUT32(uvria_GameGC_2,espaco,0x8c34);
UVRIA_LAYOUT32(uvria_GameGC_2,cobrador,0x943c);
typedef struct {
    uvria_TPoint3D posicao;
    uint8_t desconhecido_c[8];
    int32_t velocidade_y;
    uint8_t desconhecido_18[0xc];
    int32_t velocidade;
} uvria_BolaGC_2;
UVRIA_JOGO(tGame) extern uvria_GameGC_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGC_2 uvria_cBall;
UVRIA_JOGO(g_vZero) extern const uvria_TPoint uvria_g_vZero;
UVRIA_JOGO(_Z16CTRL_ButtonClearP17TControllerButton) extern void uvria_CTRL_ButtonClear(uvria_BotaoGC_2 *botao);

static int soma_gc(int a,int b){return (int32_t)((uint32_t)a+b);}
static int mult_gc(int a,int b){return (int32_t)((uint32_t)a*b);}
static bool bloqueado_gc(int equipe,int jogador)
{
    return uvria_tGame.fase==1 && uvria_tGame.selecao_fixa && uvria_tGame.selecao_time==equipe && uvria_tGame.selecao_jogador==jogador;
}
static bool restrito_gc(const uvria_ControleGC_2 *c)
{
    return uvria_tGame.restrito && ((c->numero==uvria_tGame.cobrador && c->equipe==uvria_tGame.time_reinicio) || (!c->numero && c->equipe!=uvria_tGame.time_reinicio));
}

/* _Z13GC_DribbleSetiii @002db488
*/
void uvria_GC_DribbleSet(int equipe,int numero,int rot)
{
    if (uvria_tGame.drible_time!=equipe || uvria_tGame.drible_jogador!=numero) {
        uvria_tGame.drible_pos=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
        uvria_tGame.drible_jogador=(int8_t)numero;uvria_tGame.drible_time=(int8_t)equipe;
    }
    uvria_tGame.drible_rot=(int16_t)rot;
}

/* _Z17GC_ControlsRotatev @002bda9c
 * Cada equipe em campo tem ao menos um controle (incluído o controle CPU).
*/
void uvria_GC_ControlsRotate(void)
{
    for(int t=0;t<2;t++) {
        uvria_EquipeGC_2 *e=&uvria_tGame.equipes[t];uvria_ControleGC_2 *p=e->lista[0];
        for(int i=1;i<e->total;i++) e->lista[i-1]=e->lista[i];
        e->lista[e->total-1]=p;
    }
}

/* _Z33GC_ControllerGetControlFromPlayerii @002bd804
*/
uvria_ControleGC_2 *uvria_GC_ControllerGetControlFromPlayer(int time,int jogador)
{
    for(int i=0;i<5;i++) if (uvria_tGame.controles[i].equipe==time && uvria_tGame.controles[i].numero==jogador) return &uvria_tGame.controles[i];
    return 0;
}
static int prioridade_gc(const uvria_ControleGC_2 *c)
{
    if(!c->jogador) return INT32_MAX;
    int espera=c->jogador->espera_acao;
    return soma_gc(c->jogador->ritmo,espera?100000+100*espera:0);
}
/* _Z15GC_ControlsSortP12TTeamControl @002be0c4
*/
void uvria_GC_ControlsSort(uvria_EquipeGC_2 *este)
{
    if(este->total<=1) return;
    for(int i=0;i<este->total;i++) este->lista[i]->ordem=(uint8_t)i;
    bool mudou;
    do {
        mudou=false;
        for(int i=0;i<este->total-1;i++) {
            uvria_ControleGC_2 *a=este->lista[i],*b=este->lista[i+1];
            if (b->tipo==4 && a->tipo<=3) continue;
            if (prioridade_gc(b)<prioridade_gc(a)) {
                este->lista[i]=b;este->lista[i+1]=a;b->ordem=(uint8_t)i;a->ordem=(uint8_t)(i+1);
                mudou=true;break;
            }
        }
    }while(mudou);
}

/* _Z17GC_ControllerZeroP11TControllerb @002bd720
 * O ponto membro de um controle válido não se sobrepõe ao global g_vZero.
*/
void uvria_GC_ControllerZero(uvria_ControleGC_2 *este,bool limpa)
{
    if (limpa) {este->rot=-1;este->rot_secundaria=-1;este->rot_anterior=-1;este->tempo_rot=0;}
    if (este->modo==1) {este->espera_modo=0;este->ponto_modo=uvria_g_vZero;}
    este->aux=0;
    uvria_CTRL_ButtonClear(&este->chute);uvria_CTRL_ButtonClear(&este->passe);uvria_CTRL_ButtonClear(&este->lob);uvria_CTRL_ButtonClear(&este->quarto);
    este->muda=0;este->alvo=255;este->sprint=0;este->finta=0;este->carrinho=0;este->pressiona=0;
    if (limpa) {este->estado=0;este->tempo_b=0;este->tempo_a=0;}
    este->espera_botao=0;
}

/* _Z20GC_ControllerZeroAllb @002bd65c
*/
void uvria_GC_ControllerZeroAll(bool limpa)
{
    for(int t=0;t<2;t++) for(int i=0;i<uvria_tGame.equipes[t].total;i++) uvria_GC_ControllerZero(uvria_tGame.equipes[t].lista[i],limpa);
}

/* _Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri @0029a12c
*/
void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool force,uvria_ControleGC_2 *controle,int jogador)
{
    (void)tipo;
    if (!controle) return;
    if (controle->forcado!=-1) jogador=controle->forcado;
    int t=controle->equipe;
    if (bloqueado_gc(t,jogador) || (!force && controle->jogador->espera_acao>=1 && controle->jogador->acao!=16)) return;
    uvria_EquipeGC_2 *e=&uvria_tGame.equipes[t];
    if (e->total>=2 && uvria_tGame.fase==1)
        for(int i=0;i<e->total;i++) if(e->lista[i]!=controle && e->lista[i]->numero==jogador) return;
    if (controle->numero==jogador) return;
    controle->anterior=controle->numero;controle->numero=(int8_t)jogador;
    controle->jogador=uvria_tGame.jogadores[t][jogador];
    if(controle->forcado==-1) controle->selecionando=0;
    if(uvria_tGame.time_reinicio!=t) uvria_GC_ControllerZero(controle,false);
    controle->rot_jogador=controle->jogador->rot;controle->espera_rot=0;
}

UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uvria_ControleGC_2 *uvria_GC_PlayerIsControlled(int t,int j);
UVRIA_JOGO(_Z14CPUAI_IsActivei) extern int uvria_CPUAI_IsActive(int time);
UVRIA_JOGO(_Z15CPUAI_SetActiveib) extern void uvria_CPUAI_SetActive(int time,bool ativa);
/* _Z37GC_SelectPlayerEnsurePlayerControlledii @0029a5b4
 * O primeiro parâmetro de GC_SelectPlayerControlSetToPlayer não é lido no ARM original (r0 é sobrescrito).
*/
uvria_ControleGC_2 *uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador)
{
    if (bloqueado_gc(time,jogador)) return 0;
    uvria_ControleGC_2 *c=uvria_GC_PlayerIsControlled(time,jogador);
    if(c) return c;
    uvria_EquipeGC_2 *e=&uvria_tGame.equipes[time];
    for(;;) {
        for(int i=0;i<e->total;i++) {
            c=e->lista[i];
            if(restrito_gc(c))return 0;
            uvria_GC_SelectPlayerControlSetToPlayer(0,true,c,jogador);
            if(c->numero==jogador) return c;
        }
        if(uvria_CPUAI_IsActive(time)) return 0;
        uvria_CPUAI_SetActive(time,true);
    }
}

UVRIA_JOGO(_Z18GC_SelectPlayerCPUP11TControllerb) extern void uvria_GC_SelectPlayerCPU(uvria_ControleGC_2 *c,bool nova);
/* _Z23GC_SelectPlayerNewScenev @0029a79c
*/
void uvria_GC_SelectPlayerNewScene(void)
{
    for(int t=0;t<2;t++) for(int i=0;i<uvria_tGame.equipes[t].total;i++) {
        uvria_ControleGC_2 *c=uvria_tGame.equipes[t].lista[i];
        c->jogador=0;c->numero=-1;c->memoria_pos=(uvria_TPoint){0,0};
        uvria_GC_SelectPlayerCPU(c,true);
    }
}

UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool a,uvria_ControleGC_2 *c);
/* _Z24GC_CheckExclusiveControlP11TControlleri @002bdd20
*/
void uvria_GC_CheckExclusiveControl(uvria_ControleGC_2 *este,int a)
{
    (void)a;
    if (restrito_gc(este)) return;
    uvria_EquipeGC_2 *e=&uvria_tGame.equipes[este->equipe];
    for(int i=0;i<e->total;i++) if(e->lista[i]!=este && e->lista[i]->numero==este->numero) uvria_GC_SelectPlayerReSelect(false,este);
}

UVRIA_JOGO(_Z19GC_AutoSelectPlayerP11TControllerbbb) extern void uvria_GC_AutoSelectPlayer(uvria_ControleGC_2 *c,bool a,bool b,bool d);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_JogadorGC_2 *jogador);
/* _Z23GC_SelectPlayerCheckAllv @0029a2f0
 * Equipe em jogo possui controle CPU ou humano e goleiro. O tipo passado para ControlSetToPlayer é ignorado no ARM.
*/
void uvria_GC_SelectPlayerCheckAll(void)
{
    for(int t=0;t<2;t++) {
        uvria_EquipeGC_2 *e=&uvria_tGame.equipes[t];
        for(int i=0;i<e->total;i++) {
            uvria_ControleGC_2 *c=e->lista[i];
            if (uvria_tGame.fase==1) {
                if(c->tipo==4){if(uvria_CPUAI_IsActive(t)==1)uvria_GC_SelectPlayerCPU(c,false);}
                else uvria_GC_AutoSelectPlayer(c,false,false,false);
            }
        }
        uvria_JogadorGC_2 *g=uvria_tGame.goleiro[t];
        if (g->cabeca_presa && g->distancia<0x4000 && !uvria_GC_PlayerIsControlled(t,0))
            uvria_GC_SelectPlayerControlSetToPlayer(0,true,e->lista[e->total-1],0);
        uvria_GC_ControlsSort(e);
        uvria_ControleGC_2 *c=e->lista[0];int n=uvria_tGame.alvo_numero[t];
        if(c->numero!=n && uvria_tGame.espaco[t]<0x4000 && !c->jogador->espera_acao && c->jogador->distancia>0x18000 && uvria_cBall.velocidade<0xa00 && !uvria_GC_PlayerIsControlled(t,n) && (n!=0 || uvria_tGame.ia[t].prioridade<0) && uvria_PLY_RUN_OK(uvria_tGame.alvo[t])==1)
            uvria_GC_SelectPlayerEnsurePlayerControlled(t,n);
    }
}

UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer19NewPlayerStateXDeekEiiiP12TActionSetup) extern bool uvria_CPlayer_NewPlayerStateXDeek(uvria_JogadorGC_2 *este,int estado,int rot,int tipo,uvria_TActionSetup *preparo);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern void *uvria_CPlayer_GetAnimData(const uvria_JogadorGC_2 *este);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_JogadorGC_2 *este,uvria_TActionSetup *preparo,int tipo);
UVRIA_JOGO(_Z24COMM_PlayCommentaryDelayi9ECommTypeiib) extern void uvria_COMM_PlayCommentaryDelay(int delay,int tipo,int a,int b,bool flag);
/* _Z14GC_DeekControlP11TControlleriP7CPlayer @002daa60
*/
void uvria_GC_DeekControl(uvria_ControleGC_2 *controle,int a,uvria_JogadorGC_2 *este)
{
    (void)a;
    int v=uvria_cBall.velocidade_y;if(v<0)v=(int32_t)(0u-(uint32_t)v);
    if(este->ritmo>=30 || uvria_tGame.tempo_finta<=120 || uvria_cBall.posicao.z>=0x2000 || v>=196 || !controle->finta)return;
    int rot=(uint16_t)controle->rot==65535?este->rot:(int16_t)controle->rot;
    int tipo=controle->tipo_finta;
    if(tipo==6) {
        if(este->finta>=85) tipo=uvria_XSYS_Random(3);
        else if(este->finta>74) tipo=uvria_XSYS_Random(100)<50?0:2;
        else tipo=2;
    } else if(tipo==5){rot=soma_gc(rot,0xa00);tipo=2;}
    else if(tipo==4){rot=soma_gc(rot,-0xa00);tipo=2;}
    uvria_TActionSetup preparo;
    if(uvria_CPlayer_NewPlayerStateXDeek(este,0x14,rot,tipo,&preparo)!=1) return;
    controle->finta=0;uvria_CPlayer_GetAnimData(este);
    uvria_CPlayer_ActionTendSetup(este,&preparo,0xe);
    uvria_tGame.tempo_finta=0;
    int chance=tipo==0?(int)este->finta-30:tipo==1?(int)este->finta-40:50;
    este->finta_ok=uvria_XSYS_Random(50)<chance;
    if(este->finta_ok && uvria_XSYS_Random(100)<25)uvria_COMM_PlayCommentaryDelay(60,34,56,-1,false);
}

UVRIA_JOGO(_Z12ACT_LobSetupP11TControllerP8TPoint3DbP7EACTION) extern void uvria_ACT_LobSetup(uvria_ControleGC_2 *controle,uvria_TPoint3D *origem,bool a,int *acao);
UVRIA_JOGO(_Z13ACT_KickSetupP11TControllerP8TPoint3Db) extern void uvria_ACT_KickSetup(uvria_ControleGC_2 *controle,uvria_TPoint3D *origem,bool a);
UVRIA_JOGO(_Z17ACT_ClearanceInitP11TControllerP7CPlayer8TPoint3D) extern int uvria_ACT_ClearanceInit(uvria_ControleGC_2 *controle,uvria_JogadorGC_2 *este,uvria_TPoint3D origem);
UVRIA_JOGO(_ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii) extern int uvria_CPlayer_NewPlayerStateXFKick(uvria_JogadorGC_2 *este,uvria_TPoint3D passo,int ritmo,int tipo,uvria_TActionSetup *preparo,int a,int b);
UVRIA_JOGO(_ZN12CPassManager13SetPrePassRunEii6TPoint) extern void uvria_CPassManager_SetPrePassRun(int jogador,int time,uvria_TPoint posicao);
/* _Z19GC_LobControlActioniP11TControllerP7CPlayer8TPoint3DS3_ @00297870
*/
int uvria_GC_LobControlAction(int time,uvria_ControleGC_2 *controle,uvria_JogadorGC_2 *este,uvria_TPoint3D origem,uvria_TPoint3D futuro)
{
    (void)time;(void)futuro;
    if(!controle->lob.duracao)return 0;
    int acao=3;uvria_TActionSetup preparo;
    uvria_ACT_LobSetup(controle,&origem,true,&acao);
    if(!uvria_CPlayer_NewPlayerStateXFKick(este,este->chute,este->ritmo,3,&preparo,-1,-1)){controle->alvo=255;return 1;}
    uvria_CPlayer_ActionTendSetup(este,&preparo,acao);
    uvria_CPassManager_SetPrePassRun((int8_t)controle->alvo,controle->equipe,controle->pos_alvo);
    este->receptor_passe=controle->alvo;return 2;
}
/* _Z20GC_KickControlActioniP11TControllerP7CPlayer8TPoint3DS3_ @00299f08
*/
int uvria_GC_KickControlAction(int time,uvria_ControleGC_2 *controle,uvria_JogadorGC_2 *este,uvria_TPoint3D origem,uvria_TPoint3D futuro)
{
    (void)futuro;
    if(!controle->chute.duracao)return 0;
    if(mult_gc(uvria_cBall.posicao.y,1-2*time)<1) return uvria_ACT_ClearanceInit(controle,este,origem);
    uvria_TActionSetup preparo;
    uvria_ACT_KickSetup(controle,&origem,true);
    if(uvria_CPlayer_NewPlayerStateXFKick(este,este->chute,este->ritmo,1,&preparo,-1,-1)==1){uvria_CPlayer_ActionTendSetup(este,&preparo,1);return 2;}
    return 1;
}

UVRIA_JOGO(_Z23CPUAI_ControllerProcessi) extern void uvria_CPUAI_ControllerProcess(int time);
UVRIA_JOGO(_Z23CTRL_ControllerGetInputP11TController) extern void uvria_CTRL_ControllerGetInput(uvria_ControleGC_2 *controle);
UVRIA_JOGO(_Z21CTRL_ControllerVerifyP11TController) extern void uvria_CTRL_ControllerVerify(uvria_ControleGC_2 *controle);
UVRIA_JOGO(_Z23CPUAI_ValidateCPUActivev) extern void uvria_CPUAI_ValidateCPUActive(void);
/* _Z24GC_ControllerGetInputAllb @002bdf3c
*/
void uvria_GC_ControllerGetInputAll(bool a)
{
    (void)a;
    if (uvria_tGame.entrada_ativa) {
        for(int t=0;t<2;t++) for(int i=0;i<uvria_tGame.equipes[t].total;i++) {
            uvria_ControleGC_2 *c=uvria_tGame.equipes[t].lista[i];
            if(c->tipo==4)uvria_CPUAI_ControllerProcess(t);
            else uvria_CTRL_ControllerGetInput(c);
            uvria_CTRL_ControllerVerify(c);
        }
        uvria_CPUAI_ValidateCPUActive();
    } else {
        uvria_tGame.controles[0].tipo=0;uvria_CTRL_ControllerGetInput(&uvria_tGame.controles[0]);
        uvria_tGame.controles[1].tipo=1;uvria_CTRL_ControllerGetInput(&uvria_tGame.controles[1]);
    }
}
