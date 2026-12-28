#include "uvria_CFEPanelScreen.h"
#include "uvria_TPlayerInfo.h"
typedef struct {void (*destroi)(uvria_CFEComponent *);void (*destroi_e_apaga)(uvria_CFEComponent *);int32_t (*Process)(uvria_CFEComponent *);} uvria_CoachVt_2;
typedef struct {const uvria_CoachVt_2 *vt;uvria_TRect desenho;uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;uint8_t desconhecido_1c[4];uvria_CFEPanel *painel;uint8_t desconhecido_24[0x44];int32_t ancora,desvio_x,desvio_y;uvria_TRect toque,desenho_inicial,toque_inicial;} uvria_CoachPeca_2;
typedef struct {uvria_CoachPeca_2 peca;void *brilho,*pulso;int32_t colunas,linhas,total;void *celulas,*auxiliar;int32_t tipo_selecao,tipo_destaque;uvria_TPoint selecao;} uvria_CoachTabela_2;
UVRIA_LAYOUT32(uvria_CoachTabela_2,selecao,0xc8);
typedef struct {int32_t id;uint8_t alteracoes[14],pad[2];} uvria_CoachLinha_2;
typedef struct {int32_t total;uvria_CoachLinha_2 *linhas;void *notas;} uvria_CoachLista_2;
typedef struct {uvria_CFEPanelScreen tela;int32_t modo,selecionado;uvria_TPlayerInfo *jogadores;uvria_CoachLista_2 *resultados;uvria_CoachPeca_2 *dialogo;uint8_t avisar,pad[3];uvria_CoachTabela_2 *tabela;uint8_t checado;} uvria_CoachResultados_2;
UVRIA_LAYOUT32(uvria_CoachResultados_2,tabela,0x104);
typedef struct {uint8_t desconhecido[0x8bac + UVRIA_PONTEIROS(6)];uint32_t aviso;} uvria_CoachPerfil_2;
typedef struct {uint16_t id;uvria_letra nome[128];uint8_t pad[12];uint8_t contrato;} uvria_CoachInfo_2;
UVRIA_LAYOUT_FIXO(uvria_CoachInfo_2,contrato,0x10e);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CoachPerfil_2 uvria_MP_cMyProfile;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CoachPerfil_2 *);
UVRIA_JOGO(_ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb) extern void uvria_CSeason_CheckMonthlyObjectivesComplete(bool,bool,bool);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *,int32_t,uvria_TPlayerInfo *,int32_t,void *,void *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_ZN12CCompCoaches16GetSelectedCoachEv) extern uvria_CoachInfo_2 *uvria_CCompCoaches_GetSelectedCoach(void *);
UVRIA_JOGO(_ZN12CCompCoaches27GetCoachRenewalPriceCreditsEP10TCoachInfo) extern int32_t uvria_CCompCoaches_GetCoachRenewalPriceCredits(uvria_CoachInfo_2 *);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN19CFESCoachingResults21RenewContractCallbackEiPv) extern bool uvria_CFESCoachingResults_RenewContractCallback(int32_t,void *);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
/* _ZN19CFESCoachingResults7ProcessEv @0026801c
*/
void uvria_CFESCoachingResults_Process(uvria_CoachResultados_2 *este)
{
    uvria_letra mensagem[256];
    if(!uvria_MP_cMyProfile.aviso&&este->avisar) {
        const uvria_letra *a=uvria_FTSstring(0xa4e),*b=uvria_FTSstring(0xa54);
        uvria_xsprintf_c(mensagem,"%s\n\n%s",a,b);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,uvria_FTSstring(0x93b),mensagem,0,NULL,0,128,false);
        uvria_MP_cMyProfile.aviso|=1;
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    if(!este->checado) {
        uvria_CSeason_CheckMonthlyObjectivesComplete(false,true,true);
        este->checado=1;
    }
    void *coaches=uvria_CSeason_GetCoaches();
    if(este->tabela&&este->tabela->peca.vt->Process((uvria_CFEComponent *)&este->tabela->peca)==2) {
        este->selecionado=este->tabela->selecao.y;
        int32_t id=uvria_CSeason_GetUserTeamID();
        uvria_TPlayerInfo *j=&este->jogadores[este->selecionado];
        uvria_CFEPlayerInfoDialog_SetupPlayer((uvria_CFEComponent *)este->dialogo,id,j,0,NULL,este->resultados,este->selecionado,0);
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        uvria_CFEPanel_SetTitle(p,(const uvria_letra *)((const uint8_t *)j+0x24));
    }
    if(este->dialogo) este->dialogo->vt->Process((uvria_CFEComponent *)este->dialogo);
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if(acao==0) {
        uvria_CoachInfo_2 *c=uvria_CCompCoaches_GetSelectedCoach(coaches);
        if(!c->contrato) {
            const uvria_letra *fmt=uvria_FTSstring(0x899);
            int32_t preco=uvria_CCompCoaches_GetCoachRenewalPriceCredits(c);
            int32_t moeda=uvria_CConfig_GetVar(0x9b);
            uvria_xsprintf(mensagem,fmt,c->nome,preco,moeda);
            uvria_CFEPlayerInfoDialog_Hide3DPlayer();
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCoachingResults_RenewContractCallback,c,1,uvria_FTSstring(0x7dd),mensagem,0,NULL,0,128,false);
        } else uvria_FE_FlowForward();
    } else if(acao==6) {
        const uvria_letra *titulo=uvria_FTSstring(0x93b),*texto=uvria_FTSstring(0xa54);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
    }
}

typedef struct {uint8_t desconhecido[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_CoachContexto_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CoachContexto_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *,int32_t,int32_t);
UVRIA_JOGO(_ZN18CPlayerDevelopment16ms_eTrainingTypeE) extern int32_t uvria_CPlayerDevelopment_ms_eTrainingType;
UVRIA_JOGO(_ZN18CPlayerDevelopment20ms_tStatsResultsInfoE) extern uvria_CoachLista_2 uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *,int32_t,int32_t,bool,void *,int32_t);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogC2Ev) extern uvria_CFEComponent *uvria_CFEPlayerInfoDialog_cria(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect) extern void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent *,int32_t,int32_t,uvria_TRect);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN19CFESCoachingResults10SetupTableEv) extern void uvria_CFESCoachingResults_SetupTable(uvria_CoachResultados_2 *);
/* _ZN19CFESCoachingResults4InitEPvS0_ @0026790c
*/
void uvria_CFESCoachingResults_Init(uvria_CoachResultados_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela,3,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,12,1,1.0f);
    uvria_CGfxPlayer_FreeKits();
    este->avisar=1;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x8bd,-1);
    este->resultados=&uvria_CPlayerDevelopment_ms_tStatsResultsInfo;
    este->modo=uvria_CPlayerDevelopment_ms_eTrainingType;
    if(este->resultados->total==0) {
        este->tabela=NULL;este->jogadores=NULL;este->dialogo=NULL;
    } else {
        uint64_t bytes=(uint64_t)(uint32_t)este->resultados->total*sizeof(uvria_TPlayerInfo);
        este->jogadores=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);este->selecionado=0;
        for(int32_t i=0;i<este->resultados->total;++i) {
            int32_t id=este->resultados->linhas[i].id;
            int32_t time=uvria_CSeason_GetUserTeamID();
            if(uvria_CDataBase_GetPlayerInfo(&este->jogadores[i],id,time,true,NULL,-1)&&este->avisar)
                for(int32_t j=0;j<14;++j) if(este->resultados->linhas[i].alteracoes[j]) {este->avisar=0;break;}
        }
        if(este->dialogo) este->dialogo->vt->destroi_e_apaga((uvria_CFEComponent *)este->dialogo);
        uvria_CoachPeca_2 *d=uvria_novo(sizeof *d,0,0);
        (void)uvria_CFEPlayerInfoDialog_cria((uvria_CFEComponent *)d);este->dialogo=d;
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
        uvria_CFEPlayerInfoDialog_Init((uvria_CFEComponent *)d,0,1,r);
        int32_t time=uvria_CSeason_GetUserTeamID();
        uvria_CFEPlayerInfoDialog_SetupPlayer((uvria_CFEComponent *)este->dialogo,time,&este->jogadores[este->selecionado],0,NULL,este->resultados,este->selecionado,0);
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        uvria_CFEPanel_SetTitle(p,(const uvria_letra *)((uint8_t *)&este->jogadores[este->selecionado]+0x24));
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)este->dialogo,0,0,0,false,false);
        este->tabela=NULL;
        uvria_CFESCoachingResults_SetupTable(este);
    }
    este->checado=0;
}
