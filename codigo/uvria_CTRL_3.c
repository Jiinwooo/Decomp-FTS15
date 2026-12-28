/* Verifica e prepara comandos de controle da partida. */
#include "uvria_CTRL_3.h"
#include "uvria_CBall.h"
UVRIA_JOGO(tGame) extern uvria_PartidaCtrl_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_3 *jogador);
UVRIA_JOGO(_Z16CTRL_ButtonClearP17TControllerButton) extern void uvria_CTRL_ButtonClear(uvria_BotaoPartida_3 *botao);
UVRIA_JOGO(_Z32CTRL_ControllerAllowedPauseInputP11TController) extern bool uvria_CTRL_ControllerAllowedPauseInput(uvria_ControlePartida_3 *controle);
static void uvria_limpa_teclas_3(uvria_ControlePartida_3 *c,int quantidade){for(int i=0;i<quantidade;i++)uvria_CTRL_ButtonClear(&c->botoes[i]);}
static bool uvria_tem_ataque_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,uvria_CPlayer_3 *r,unsigned lado)
{
    if(uvria_tGame.fase!=1)return lado==(unsigned)uvria_tGame.lado;
    if(j->cabeca_presa&&j->dist_bola<0x4000)return (j->dist_bola>>1)<=r->dist_bola;
    if(r->cabeca_presa)return j->dist_bola<(r->dist_bola>>1);
    int espera=j->espera_giro;
    if(uvria_tGame.bola_parada[lado].ativo&&espera<60)return true;
    if(espera<r->espera_giro&&c->numero==uvria_tGame.marcado[lado])return true;
    if(uvria_cBall.posicao.z<=0xc000){if(espera<30)return true;}
    else if(espera<60||c->numero==uvria_tGame.proximo[lado])return true;
    if(uvria_tGame.grupos[c->lado].individual==1&&uvria_tGame.lado_toque==(int)lado)return true;
    return c->botoes[0].ativo||c->botoes[1].ativo||c->botoes[2].ativo||c->botoes[3].ativo;
}
static bool uvria_tem_defesa_3(const uvria_CPlayer_3 *j,const uvria_CPlayer_3 *r,unsigned lado)
{
    if(j->cabeca_presa||uvria_cBall.posicao.z>=0x4000||uvria_tGame.tempo_equipe[lado]<31)return false;
    if(r->cabeca_presa)return r->tempo_bola<0x18000;
    return r->tempo_bola<0x10000&&r->tempo_bola<j->tempo_bola;
}
static void uvria_valida_direcoes_3(uvria_ControlePartida_3 *c,uvria_CPlayer_3 *j,unsigned lado,int numero,bool ataque)
{
    bool parada=uvria_tGame.fase==5 || (uvria_tGame.tempo<15&&uvria_tGame.etapa==1 &&
        (uvria_tGame.fase==2||uvria_tGame.fase==7||uvria_tGame.fase==4));
    bool limpa,bloqueia;
    if(c->fixo==-1){bloqueia=parada || (uvria_tGame.fase!=1&&uvria_tGame.etapa==2);limpa=true;}
    else{
        if(c->direcoes[1])c->mascara|=4;if(c->direcoes[0])c->mascara|=1;if(c->direcoes[2])c->mascara|=2;
        if(uvria_tGame.fase==1){bloqueia=true;
            if(!ataque)limpa=true;
            else if(j->cabeca_presa||(j->espera_giro<=45&&!uvria_tGame.pressao[lado]->cabeca_presa)||
                (uvria_tGame.bola_parada[lado].ativo&&uvria_tGame.bola_parada[lado].numero==numero)){
                bloqueia=parada||j->espera_giro>45;limpa=true;
            }else limpa=false;
        }else{limpa=uvria_tGame.lado==(int)lado&&uvria_tGame.numero==numero;bloqueia=parada||!limpa;}
    }
    if(limpa){for(int i=0;i<4;i++)c->direcoes[i]=0;c->mascara=0;}
    if(ataque&&numero!=uvria_tGame.numero){uvria_CPlayer_3 *dono=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
        if(dono->cabeca_presa&&dono->dist_bola<0x1000)bloqueia=true;}
    if(bloqueia)uvria_limpa_teclas_3(c,4);
    if(ataque&&j->cabeca_presa&&c->acao)c->contato=0;
}
/* _Z21CTRL_ControllerVerifyP11TController @002bf598
*/
void uvria_CTRL_ControllerVerify(uvria_ControlePartida_3 *este)
{
    unsigned lado=este->lado;int numero=este->numero,outro=1-lado;
    uvria_CPlayer_3 *j=este->jogador,*r=uvria_tGame.jogadores[outro][uvria_tGame.proximo[outro]];este->mascara=0;
    if(r!=uvria_tGame.pressao[outro]&&!uvria_PLY_RUN_OK(r))r=uvria_tGame.pressao[outro];
    bool ataque=uvria_tem_ataque_3(este,j,r,lado),defesa=uvria_tem_defesa_3(j,r,lado);
    unsigned fase=uvria_tGame.fase;if(fase<9&&((1u<<fase)&0x194))uvria_CTRL_ButtonClear(&este->botoes[3]);
    if(ataque)este->sem_ataque=0;else if(r->cabeca_presa||uvria_tGame.fase!=1)uvria_limpa_teclas_3(este,3);
    if(defesa)uvria_CTRL_ButtonClear(&este->botoes[0]);else este->bloqueio=0;
    if(j->cabeca_presa||j->espera_giro<30||(j->espera_giro<45&&j==uvria_tGame.marcador[lado]))este->pedido=0;
    uvria_CTRL_ButtonClear(&este->botoes[3]);if(!r->cabeca_presa)este->defesa=0;if(!j->cabeca_presa)este->acao=0;
    uvria_valida_direcoes_3(este,j,lado,numero,ataque);
    if(este->pausa&&!uvria_CTRL_ControllerAllowedPauseInput(este))este->pausa=0;
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup23GetPlayerControlOptionsEiR16TControlSettings) extern void uvria_CMatchSetup_GetPlayerControlOptions(int indice,uvria_TControlSettings *sai);
UVRIA_JOGO(_ZN5CTeam14GetPlayerIndexEi) extern int uvria_CTeam_GetPlayerIndex(uvria_CTeam *time,int jogador);
UVRIA_JOGO(_Z20AITEAM_StrategyReseti) extern void uvria_AITEAM_StrategyReset(int time);
UVRIA_JOGO(_Z10CPUAI_Initv) extern void uvria_CPUAI_Init(void);
UVRIA_JOGO(_Z20AITEAM_ResetPlayerAIb) extern void uvria_AITEAM_ResetPlayerAI(bool completo);
static void uvria_insere_humano_3(const uvria_TControlSettings *op,int origem,int *total)
{
    unsigned lado=op->lado;if(lado>=2)return;
    uvria_GrupoControles_3 *g=&uvria_tGame.grupos[lado];uint8_t n=g->total++;
    if(op->controle==-1)g->manual=0;
    uvria_ControlePartida_3 *c=&uvria_tGame.controles[*total];++*total;
    g->lista[n]=c;c->origem=origem;c->extra=op->desconhecido_8;memcpy(c->opcoes,op->opcoes,4);
    c->lado=lado;c->ordem=n;c->anterior=-1;
    c->fixo=g->individual==1?uvria_CTeam_GetPlayerIndex(&uvria_tGame.times[lado],op->controle):-1;
}
static void uvria_insere_cpu_3(int lado,int *total)
{
    uvria_GrupoControles_3 *g=&uvria_tGame.grupos[lado];if(g->total && g->individual!=1)return;
    uvria_ControlePartida_3 *c=&uvria_tGame.controles[*total];++*total;g->cpu=c;g->lista[g->total]=c;
    c->origem=4;c->opcoes[1]=2;c->opcoes[3]=1;c->opcoes[2]=1;c->lado=lado;c->ordem=0;c->fixo=-1;++g->total;
}
/* _Z21CTRL_SetupControllersv @002bcd20
*/
void uvria_CTRL_SetupControllers(void)
{
    uvria_TControlSettings opcoes[5];for(int i=0;i<5;i++)uvria_CMatchSetup_GetPlayerControlOptions(i,&opcoes[i]);
    /* A limpeza só preserva o inteiro no deslocamento 0x70 de cada controle. */
    for(unsigned i=0;i<sizeof uvria_tGame.controles/sizeof uvria_tGame.controles[0];i++){
        uvria_ControlePartida_3 *c=&uvria_tGame.controles[i];int salvo=c->salvo;memset(c,0,sizeof *c);c->salvo=salvo;
    }
    for(int i=0;i<2;i++){uvria_GrupoControles_3 *g=&uvria_tGame.grupos[i];g->manual=1;g->total=0;g->cpu=0;g->individual=0;}
    for(int i=0;i<5;i++){const uvria_TControlSettings *o=&opcoes[i];if(o->controle!=-1&&(unsigned)o->lado<2)uvria_tGame.grupos[o->lado].individual=1;}
    int n=0;for(int i=0;i<4;i++)uvria_insere_humano_3(&opcoes[i],i,&n);
    uvria_insere_cpu_3(0,&n);uvria_insere_cpu_3(1,&n);
    /* Depois da limpeza e dos dois instaladores, lado só pode ser 0 ou 1. A condição original permanece. */
    for(int i=0;i<6;i++){uvria_ControlePartida_3 *c=&uvria_tGame.controles[i];if(c->lado!=2){c->numero=0;c->jogador=uvria_tGame.jogadores[c->lado][10];}}
    const volatile int *indice_local=&uvria_CMatchSetup_ms_tInfo.jogador_local;
    int local=uvria_CMatchSetup_ms_tInfo.multijogador?*indice_local:0;
    uvria_tGame.local=&uvria_tGame.controles[local];uvria_tGame.lado_local=opcoes[local].lado!=0;
    for(int i=0;i<2;i++)if(uvria_tGame.grupos[i].lista[0]->origem!=4)uvria_AITEAM_StrategyReset(i);
    uvria_CPUAI_Init();uvria_AITEAM_ResetPlayerAI(false);
}
