/* Processamento da posse e das decisões da IA em campo. */
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"
typedef struct {
    uint8_t desconhecido_0[0x2c],equipe,numero,desconhecido_2e[2];
    int32_t estado;
    uint8_t desconhecido_34[0x68-0x34],cabeca_presa,desconhecido_69[0x84-0x69];
    uint32_t distancia_oponente;
    uint8_t desconhecido_88[0xd0-0x88];
    uint32_t distancia_bola,distancia_futura;
    uint8_t desconhecido_d8[0x114-0xd8 + UVRIA_PONTEIROS(1)];
    uvria_TPoint destino;
    int32_t distancia_destino,ritmo;
} uvria_JogadorPMCPU_2;
typedef struct {
    uint8_t desconhecido_0[6],tipo,equipe,desconhecido_8[4];
    uvria_JogadorPMCPU_2 *jogador;
    int8_t numero;
    uint8_t desconhecido_11[0x4f-0x11],acao_penalti,desconhecido_50[8];
    int16_t passe,cruzamento,lob;
} uvria_ControlePMCPU_2;
UVRIA_LAYOUT32(uvria_ControlePMCPU_2,acao_penalti,0x4f);
UVRIA_LAYOUT32(uvria_ControlePMCPU_2,passe,0x58);
typedef struct {
    uint8_t desconhecido_0[0x7c];int8_t alvo_frente;
    uint8_t desconhecido_7d[0xf];int8_t alvo_seguro;
    uint8_t desconhecido_8d[0xf];int32_t alvo_lob;
    uint8_t desconhecido_a0[0xec-0xa0];
    int32_t avaliacoes[17];
    uint8_t desconhecido_130[0x608-0x130];
} uvria_EstadoPMCPU_2;
UVRIA_LAYOUT32(uvria_EstadoPMCPU_2,alvo_lob,0x9c);
UVRIA_LAYOUT32(uvria_EstadoPMCPU_2,avaliacoes,0xec);
UVRIA_TAMANHO32(uvria_EstadoPMCPU_2,0x608);
typedef struct {uint8_t desconhecido_0[4];uvria_ControlePMCPU_2 *lista[6]; int32_t individual;} uvria_EquipePMCPU_2;
UVRIA_TAMANHO32(uvria_EquipePMCPU_2,0x20);
typedef struct {
    uint8_t ativa,desconhecido_1[0xf];int16_t jogador;
    uint8_t desconhecido_12[0x16 + UVRIA_PONTEIROS(1)];
} uvria_CorridaPMCPU_2;
UVRIA_TAMANHO32(uvria_CorridaPMCPU_2,0x28);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];uvria_JogadorPMCPU_2 *jogadores[2][11],*goleiro[2];
    uint8_t desconhecido_74[0x7a2c-0x74 + UVRIA_PONTEIROS(47)];uvria_EstadoPMCPU_2 ia[2];
    uint8_t desconhecido_863c[0x89bc-0x863c + UVRIA_PONTEIROS(7)];uvria_EquipePMCPU_2 equipes[2];
    uint8_t desconhecido_89fc[8];int32_t subfase;
    uint8_t desconhecido_8a08[0x30];int32_t tempo,cobrador,time_reinicio;
    uint8_t desconhecido_8a44[0x38];int32_t posse_anterior;
    uint8_t desconhecido_8a80[0x8c68-0x8a80 + UVRIA_PONTEIROS(8)];int32_t distancia_gol[2];
    uint8_t desconhecido_8c70[0x8ed4-0x8c70 + UVRIA_PONTEIROS(1)];uvria_CorridaPMCPU_2 corrida[2];
    uint8_t desconhecido_8f24[0x9170-0x8f24 + UVRIA_PONTEIROS(1)];int32_t espera_ataque,espera_defesa;
    uint8_t desconhecido_9178[0x943c-0x9178];int32_t cobrador_penalti;
    uint8_t desconhecido_9440[0x3c];int32_t penalti_x,penalti_y;
    uint8_t desconhecido_9484[0x10];int32_t penalti_forca;
} uvria_GamePMCPU_2;
UVRIA_LAYOUT32(uvria_GamePMCPU_2,ia,0x7a2c);
UVRIA_LAYOUT32(uvria_GamePMCPU_2,equipes,0x89bc);
UVRIA_LAYOUT32(uvria_GamePMCPU_2,corrida,0x8ed4);
UVRIA_LAYOUT32(uvria_GamePMCPU_2,penalti_forca,0x9494);
typedef struct {uvria_TPoint3D posicao;} uvria_BolaPMCPU_2;
UVRIA_JOGO(tGame) extern uvria_GamePMCPU_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaPMCPU_2 uvria_cBall;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z36CTRL_ControllersCanRequestCPUActionsi) extern bool uvria_CTRL_ControllersCanRequestCPUActions(int time);
UVRIA_JOGO(_Z38CTRL_GetControllerRequestingCPUActionsi) extern uvria_ControlePMCPU_2 *uvria_CTRL_GetControllerRequestingCPUActions(int time);
UVRIA_JOGO(_Z12EX_ProcessAIP11TControllerb) extern bool uvria_EX_ProcessAI(uvria_ControlePMCPU_2 *controle,bool a);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_JogadorPMCPU_2 *jogador);
UVRIA_JOGO(_Z30AIPLAYER_EvaluateOffensiveShotP7CPlayer) extern int uvria_AIPLAYER_EvaluateOffensiveShot(uvria_JogadorPMCPU_2 *este);
UVRIA_JOGO(_Z35AIPLAYER_EvaluateDefensiveClearanceP7CPlayer) extern int uvria_AIPLAYER_EvaluateDefensiveClearance(uvria_JogadorPMCPU_2 *este);
UVRIA_JOGO(_Z33AIPLAYER_EvaluateOffensivePassingP7CPlayer) extern void uvria_AIPLAYER_EvaluateOffensivePassing(uvria_JogadorPMCPU_2 *este);
UVRIA_JOGO(_Z33AIPLAYER_EvaluateOffensiveDribbleP7CPlayer) extern void uvria_AIPLAYER_EvaluateOffensiveDribble(uvria_JogadorPMCPU_2 *este);
UVRIA_JOGO(_Z30AIPLAYER_EvaluateOffensiveDeekP7CPlayerP11TController) extern void uvria_AIPLAYER_EvaluateOffensiveDeek(uvria_JogadorPMCPU_2 *este,uvria_ControlePMCPU_2 *controle);
UVRIA_JOGO(_Z26AIPLAYER_EvaluateLooseBallP7CPlayerP11TController) extern void uvria_AIPLAYER_EvaluateLooseBall(uvria_JogadorPMCPU_2 *este,uvria_ControlePMCPU_2 *controle);
static int abs_pm(int a){return a<0?(int32_t)(0u-(uint32_t)a):a;}
/* _Z28PM_OpenPlayValidateCPUActioni10ECpuAction @002ab788
*/
bool uvria_PM_OpenPlayValidateCPUAction(int time,int acao)
{
    if(uvria_CTRL_ControllersCanRequestCPUActions(time)!=1)return true;
    uvria_ControlePMCPU_2 *c=uvria_CTRL_GetControllerRequestingCPUActions(time);
    if(!c || (!c->lob && !c->passe && !c->cruzamento))return true;
    int alvo;uvria_EstadoPMCPU_2 *ia=&uvria_tGame.ia[time];
    if(acao==1){if(!c->passe)return false;alvo=ia->alvo_frente;}
    else if(acao==2){if(!c->passe)return false;alvo=ia->alvo_seguro;}
    else if(acao==3){if(!c->lob)return false;alvo=ia->alvo_lob;}
    else return true;
    return alvo==c->jogador->numero;
}
/* _Z19PM_PenaltyCPUAITakev @002b1e58
*/
void uvria_PM_PenaltyCPUAITake(void)
{
    uvria_ControlePMCPU_2 *c=uvria_tGame.equipes[uvria_tGame.time_reinicio].lista[5];
    if(!c || c->tipo!=4 || !uvria_tGame.subfase || uvria_tGame.tempo<60 || c->numero!=uvria_tGame.cobrador_penalti)return;
    if(uvria_CMatchSetup_ms_tInfo.modo==12){
        int r=uvria_EX_ProcessAI(c,false);if(uvria_tGame.tempo<240||r==1)return;
    }else if(uvria_tGame.tempo<240)return;
    uvria_tGame.penalti_x=0x1000-uvria_XSYS_Random(0x2000);
    uvria_tGame.penalti_y=0x1000-uvria_XSYS_Random(0x2000);
    uvria_tGame.penalti_forca=86-uvria_XSYS_Random(28);
    c->acao_penalti=1;
}
/* FUN_002bb11c @002ab11c
*/
bool uvria_FUN_002bb11c(uvria_JogadorPMCPU_2 *este)
{
    if(uvria_tGame.espera_ataque<=29)return false;
    int t=este->equipe,adv=1-t;
    uvria_JogadorPMCPU_2 *c=uvria_tGame.jogadores[uvria_tGame.time_reinicio][uvria_tGame.cobrador];
    int ok=uvria_PLY_ACT_OK(este);
    if(!ok && este->estado!=2 && este->estado!=5)return false;
    if(este->distancia_oponente>0x19000 && este->distancia_destino<0x8000 && !este->cabeca_presa && uvria_tGame.distancia_gol[adv]>0xc0000)return false;
    int ritmo=este->ritmo;if(ritmo>=51)return false;
    if(!este->numero && uvria_tGame.posse_anterior!=t && abs_pm(este->destino.x)<0xb0000 && (int32_t)((uint32_t)este->destino.y*(2*t-1))>0x128000)return false;
    if(uvria_tGame.corrida[t].ativa && ritmo<50)return true;
    if(este->cabeca_presa)return true;
    if(uvria_tGame.corrida[adv].ativa && ritmo>uvria_tGame.jogadores[adv][uvria_tGame.corrida[adv].jogador]->ritmo)return false;
    if(uvria_tGame.time_reinicio==adv && uvria_tGame.espera_defesa<=14)return false;
    if(este->distancia_bola>0x20000 && uvria_cBall.posicao.z<0x8000)return false;
    if(!c->cabeca_presa)return true;
    return c->distancia_futura>0x1000 && este->distancia_futura<c->distancia_futura;
}

