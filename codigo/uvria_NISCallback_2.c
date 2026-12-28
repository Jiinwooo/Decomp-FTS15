/* Eventos de narração e troca de jogadores durante cenas. */
#include "uvria_CNISScene.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CTeam.h"

typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8a00-0x4a30 + UVRIA_PONTEIROS(52)];
    int32_t fase,subfase,cena;
    uint8_t desconhecido_8a0c[0x8ad4-0x8a0c],jogador_falta;
    uint8_t desconhecido_8ad5[0x8ae8-0x8ad5 + UVRIA_PONTEIROS(2)], marca_falta;
    uint8_t desconhecido_8ae9[0x91f0-0x8ae9 + UVRIA_PONTEIROS(10)];
    int32_t acrescimos;
    uint8_t desconhecido_91f4[0x920b-0x91f4],prorrogacao;
} uvria_GameNISCallback_2;
UVRIA_LAYOUT32(uvria_GameNISCallback_2,times[0].jogadores,0x392c);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,times[1].jogadores,0x4a24);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,cena,0x8a08);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,jogador_falta,0x8ad4);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,marca_falta,0x8ae8);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,acrescimos,0x91f0);
UVRIA_LAYOUT32(uvria_GameNISCallback_2,prorrogacao,0x920b);
UVRIA_JOGO(tGame) extern uvria_GameNISCallback_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z19COMM_GetDerbyStringii) extern int uvria_COMM_GetDerbyString(int time_a,int time_b);
UVRIA_JOGO(_ZN11CMatchSetup15IsTournCupMatchEv) extern bool uvria_CMatchSetup_IsTournCupMatch(void);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int atraso,int jogador,bool urgente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CGfxNIS9SetActiveENS_8ENISPropEb) extern void uvria_CGfxNIS_SetActive(int tipo,bool ativo);
UVRIA_JOGO(_Z20SUB_PendingSubsCounti) extern int uvria_SUB_PendingSubsCount(int time);
UVRIA_JOGO(_Z17SUB_GetSubPlayersiiRiS_) extern bool uvria_SUB_GetSubPlayers(int time,int indice,int *sai,int *entra);
UVRIA_JOGO(_Z26SUB_GetFirstPendingSubTeamv) extern int uvria_SUB_GetFirstPendingSubTeam(void);
UVRIA_JOGO(_ZN12CGfxSubBoard19SetPlayerSubPlayersEiii) extern void uvria_CGfxSubBoard_SetPlayerSubPlayers(int equipe,int entra,int sai);
UVRIA_JOGO(_ZN12CGfxSubBoard12SetAddedTimeEi) extern void uvria_CGfxSubBoard_SetAddedTime(int tempo);

static int diferenca_nis_2(int a,int b)
{
    int d=(int32_t)((uint32_t)a-(uint32_t)b);
    return d<0?(int32_t)(0u-(uint32_t)d):d;
}

/* _Z24NISCallback_IntroProcessP9CNISScenei @002df1ec
*/
void uvria_NISCallback_IntroProcess(uvria_CNISScene *cena,int evento)
{
    if(evento||cena->inicio!=30)return;
    int modo=uvria_CMatchSetup_ms_tInfo.modo,tipo=uvria_CMatchSetup_ms_tInfo.tipo_jogo;
    const uvria_CTeam *a=&uvria_tGame.times[0],*b=&uvria_tGame.times[1];
    int narracao=uvria_COMM_GetDerbyString(a->id,b->id),atraso=0x50;
    if(uvria_CMatchSetup_IsTournCupMatch()){
        if(modo==6)narracao=diferenca_nis_2(uvria_CMatchSetup_ms_tInfo.desconhecido_18,uvria_CMatchSetup_ms_tInfo.desconhecido_1c)<3?0x4b:0x4c;
        else if(modo==5)narracao=0x4a;
        else if(tipo==4)narracao=0x4d;
        else if(tipo==3)narracao=0x47;
        else if(narracao<0){
            if(b->rival==a->id||a->rival==b->id)narracao=0x5f;
            else narracao=diferenca_nis_2(a->nota,b->nota)<31?0x49:0x48;
        }
    }else if(modo==3){
        if(tipo==2){narracao=0x5e;atraso=0x40;}
        else if(tipo==1)narracao=0x5b;
        else if(narracao<0)narracao=uvria_XSYS_Random(2)==0?0x5a:0x5c;
    }else if(narracao<0)narracao=0x5a;
    uvria_COMM_PlayCommentary(narracao,atraso,-1,false);
}

/* _Z22NISCallback_SubProcessP9CNISScenei @002df460
*/
void uvria_NISCallback_SubProcess(uvria_CNISScene *cena,int evento)
{
    int inicio=cena->inicio,duracao=cena->duracao;
    bool falta=false;
    for(int t=0;t<2;t++){
        for(int i=0;i<uvria_SUB_PendingSubsCount(t);i++){
            int sai,entra;
            bool ok=uvria_SUB_GetSubPlayers(t,i,&sai,&entra);
            if(uvria_tGame.marca_falta&&ok)
                falta|=sai==uvria_tGame.times[t].jogadores[uvria_tGame.jogador_falta].id;
        }
    }
    if(inicio==duracao-1){
        if(evento)return;
        int narracao,atraso;
        if(falta){narracao=0x92;atraso=0x40;}
        else {
            atraso=0x44;
            if(uvria_tGame.fase!=6||uvria_tGame.cena!=9)narracao=0x91;
            else narracao=uvria_tGame.prorrogacao?0xa6:0xaa;
        }
        uvria_COMM_PlayCommentary(narracao,atraso,-1,false);
    }else {
        int t=uvria_SUB_GetFirstPendingSubTeam();
        int sai,entra;
        if(t!=-1&&uvria_SUB_GetSubPlayers(t,0,&sai,&entra))
            uvria_CGfxSubBoard_SetPlayerSubPlayers(t,entra,sai);
        uvria_CGfxNIS_SetActive(1,true);
    }
}

/* _Z28NISCallback_AddedTimeProcessP9CNISScenei @002df6f0
*/
void uvria_NISCallback_AddedTimeProcess(uvria_CNISScene *cena,int evento)
{
    (void)evento;
    int inicio=cena->inicio;
    uvria_CGfxSubBoard_SetAddedTime(uvria_tGame.acrescimos);
    uvria_CGfxNIS_SetActive(1,true);
    if(inicio!=5)return;
    int n=uvria_tGame.acrescimos,narracao=0xad;
    static const int clipes[9]={0xb2,0xb7,0xb6,0xb0,0xaf,0xb4,0xb3,0xae,0xb1};
    if(!(n<6&&uvria_XSYS_Random(4)<1)){
        n=uvria_tGame.acrescimos;
        if(n>=1&&n<=9)narracao=clipes[n-1];
    }
    uvria_COMM_PlayCommentary(narracao,0x40,-1,false);
}
