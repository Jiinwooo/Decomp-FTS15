/* Painéis de resultados e estatísticas da partida. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[0xbc-0xa8];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
} uvria_MenuBaseMatchStats_2;
typedef struct { uvria_MenuBaseMatchStats_2 base; int32_t selecao,desconhecido_d4; } uvria_MenuMatchStats_2;
UVRIA_TAMANHO32(uvria_MenuMatchStats_2,0xd8);

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *extra_a,*extra_b;
    int32_t modo;
    uvria_CFEComponent *resultados[12],*classificacao[12];
    uint8_t desconhecido_158[8];
    int32_t total_grupos,grupo;
    uint8_t flag_168,flag_169,desconhecido_16a[2];
    uvria_MenuMatchStats_2 *menu;
    uvria_CFEComponent *seletor;
    int32_t aba;
    void *rodadas[12];
    uint8_t flag_1a8,flag_1a9,desconhecido_1aa[2];
    int32_t torneio;
} uvria_CFESMatchStats_2;
UVRIA_LAYOUT32(uvria_CFESMatchStats_2,resultados,0xf8);
UVRIA_LAYOUT32(uvria_CFESMatchStats_2,total_grupos,0x160);
UVRIA_LAYOUT32(uvria_CFESMatchStats_2,menu,0x16c);
UVRIA_LAYOUT32(uvria_CFESMatchStats_2,torneio,0x1ac);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN20TTournamentRoundInfoD1Ev) extern void *uvria_TTournamentRoundInfo_destroi(void *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

static void apaga_componente(uvria_CFEComponent **peca)
{
    if(*peca) {
        (*peca)->vt->destroi_e_apaga(*peca);
        *peca=NULL;
    }
}

/* _ZN14CFESMatchStats4ExitEv @00230a8c
*/
void uvria_CFESMatchStats_Exit(uvria_CFESMatchStats_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if(este->menu) {este->menu->base.peca.vt->destroi_e_apaga(&este->menu->base.peca);este->menu=NULL;}
    apaga_componente(&este->seletor);
    for(int32_t i=0;i<12;++i) {
        apaga_componente(&este->resultados[i]);
        apaga_componente(&este->classificacao[i]);
        if(este->rodadas[i]) {
            uvria_apaga(uvria_TTournamentRoundInfo_destroi(este->rodadas[i]));
            este->rodadas[i]=NULL;
        }
    }
    apaga_componente(&este->extra_a);
    apaga_componente(&este->extra_b);
}

UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t quantidade,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen11DeletePanelEii) extern void uvria_CFEPanelScreen_DeletePanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t indice);

/* _ZN14CFESMatchStats11SetupPanelsEv @0022dd2c
*/
void uvria_CFESMatchStats_SetupPanels(uvria_CFESMatchStats_2 *este)
{
    if(!este->menu) {
        int32_t total=uvria_CMatchSetup_IsAnyTournMode()?4:3;
        uvria_CFEPanelScreen_AddPanel(&este->tela,1,total,1.0f);
        if(este->aba!=3) {
            uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);
            return;
        }
    } else if(este->aba==3) {
        uvria_CFEPanelScreen_DeletePanel(&este->tela,1,0);
    } else if(este->aba==0) {
        switch(este->modo) {
            case 1:case 4:uvria_CFEPanelScreen_DeletePanel(&este->tela,1,0);break;
            case 2:case 5:uvria_CFEPanelScreen_DeletePanel(&este->tela,1,0);uvria_CFEPanelScreen_DeletePanel(&este->tela,3,0);break;
            case 3:uvria_CFEPanelScreen_DeletePanel(&este->tela,1,0);uvria_CFEPanelScreen_DeletePanel(&este->tela,1,1);break;
        }
        uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);
        return;
    } else return;
    switch(este->modo) {
        case 1:case 4:uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);break;
        case 2:case 5:uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,1.0f);uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);break;
        case 3:uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,0.6f);uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,0.4f);break;
    }
}

typedef struct { uvria_CFEPanel *itens[1]; } uvria_PaineisMatchStats_2;
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentEi) extern void *uvria_CSeason_GetSpecificTournament_turno(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *este);
UVRIA_JOGO(dado_006c4920) extern int32_t uvria_matchstats_grupos[3];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_MenuMatchStats_2 *uvria_CFEPanelMenu_cria(uvria_MenuMatchStats_2 *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenu9SetOptionEi12EButtonStylebPiiiS1_fPPKwbb) extern void uvria_CFEPanelMenu_SetOption(uvria_MenuMatchStats_2 *este,int32_t indice,int32_t estilo,bool flag,int32_t *textos,int32_t inicial,int32_t total,int32_t *valor,float escala,const uvria_letra **alternativas,bool a,bool b);

/* _ZN14CFESMatchStats16SetupGroupSelectEv @0022ecf0
*/
void uvria_CFESMatchStats_SetupGroupSelect(uvria_CFESMatchStats_2 *este)
{
    int32_t ordem=este->modo==3;
    if(este->total_grupos<2) return;
    void *t=uvria_CSeason_GetSpecificTournament_turno(este->torneio);
    bool especial=uvria_CTournament_GetID(t)==24;
    uvria_matchstats_grupos[1]=especial?0x799:0xda;
    uvria_matchstats_grupos[2]=especial?0x79a:0xdb;
    apaga_componente(&este->seletor);
    uvria_PaineisMatchStats_2 *p=uvria_novo_vetor(sizeof *p,0,0);
    p->itens[0]=NULL;
    p->itens[0]=uvria_CFEPanelScreen_GetPanel(&este->tela,1,ordem);
    uvria_MenuMatchStats_2 *m=uvria_novo(sizeof *m,0,0);
    m=uvria_CFEPanelMenu_cria(m,p->itens,uvria_matchstats_grupos,1,90,false,-1);
    este->seletor=&m->base.peca;
    uvria_CFEPanelMenu_SetOption(m,0,1,false,&uvria_matchstats_grupos[1],0,este->total_grupos,&este->grupo,1.0f,NULL,false,false);
}

UVRIA_JOGO(iMatchStatsItems) extern int32_t uvria_iMatchStatsItems[4];
typedef struct { uint8_t desconhecido_0[0x114]; } uvria_PerTurnInfoMatchStats_2;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_PerTurnInfoMatchStats_2 uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(uvria_PerTurnInfoMatchStats_2 *este);

/* _ZN14CFESMatchStats8InitMenuEv @0022dee8
*/
void uvria_CFESMatchStats_InitMenu(uvria_CFESMatchStats_2 *este)
{
    int32_t total=este->modo==0 ? 3 : 4;
    uvria_CFEPanel **p=uvria_novo_vetor((uint32_t)(total*sizeof *p),0,0);
    memset(p,0,total*sizeof *p);
    for(int32_t i=0;i<total;++i) p[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,i);
    uvria_MenuMatchStats_2 *m=uvria_novo(sizeof *m,0,0);
    m=uvria_CFEPanelMenu_cria(m,p,uvria_iMatchStatsItems,total,90,true,-1);
    este->menu=m;
    if(uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo)) {
        m->selecao=3;
        este->aba=3;
        for(int32_t i=0;i<3;++i) {
            m->base.opcoes[i].desconhecido_8[1]=1;
            m->base.paineis[i]->desconhecido_155[0]=1;
        }
    } else {
        m->selecao=0;
        este->aba=0;
    }
}

typedef struct { int32_t tipo; int32_t desconhecido_4[3]; } uvria_TScheduleTurnInfoMatchStats_2;
typedef struct { uint8_t desconhecido_0[3]; uint8_t grupos; } uvria_TournamentRoundMatchStats_2;
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_TScheduleTurnInfoMatchStats_2 *info,int32_t torneio);
UVRIA_JOGO(_Z17MCU_GetIsCupMatch18EScheduleMatchType) extern bool uvria_MCU_GetIsCupMatch(int32_t tipo);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_TournamentRoundMatchStats_2 *uvria_CTournament_GetPrevRoundInfo(void *este);
UVRIA_JOGO(_ZN14CFESMatchStats25SetupAndFillResultsTablesEv) extern void uvria_CFESMatchStats_SetupAndFillResultsTables(uvria_CFESMatchStats_2 *este);
/* O último argumento do símbolo não é usado pela rotina original. */
UVRIA_JOGO(_ZN14CFESMatchStats24SetupAndFillLeagueTablesEbi) extern void uvria_CFESMatchStats_SetupAndFillLeagueTables(uvria_CFESMatchStats_2 *este,bool flag);

/* _ZN14CFESMatchStats17InitLatestResultsEv @0022e090
*/
void uvria_CFESMatchStats_InitLatestResults(uvria_CFESMatchStats_2 *este)
{
    uvria_TScheduleTurnInfoMatchStats_2 turno;
    uvria_CSeason_GetTurnMatchInfo(&turno,este->torneio);
    bool copa=uvria_MCU_GetIsCupMatch(turno.tipo);
    void *t=uvria_CSeason_GetSpecificTournament_turno(este->torneio);
    este->total_grupos=uvria_CTournament_GetPrevRoundInfo(t)->grupos;
    uvria_CFESMatchStats_SetupAndFillResultsTables(este);
    if(!copa) uvria_CFESMatchStats_SetupAndFillLeagueTables(este,false);
    for(int32_t i=0;i<este->total_grupos;++i) {
        if(este->resultados[i]) {
            este->resultados[i]->vt->Process(este->resultados[i]);
            este->resultados[i]->desconhecido_1c[0]=0;
        }
        if(este->classificacao[i]) {
            este->classificacao[i]->vt->Process(este->classificacao[i]);
            este->classificacao[i]->desconhecido_1c[0]=0;
        }
    }
}

typedef struct { uint8_t desconhecido_0[0x12 + UVRIA_PONTEIROS(1)]; int8_t lado; } uvria_JogadorForfeit_2;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    struct { int32_t id; uint8_t desconhecido_4[0x10f8-4 + UVRIA_PONTEIROS(3)]; } times[2];
    uint8_t desconhecido_4a30[0x8640-0x4a30 + UVRIA_PONTEIROS(33)];
    uvria_JogadorForfeit_2 *jogador;
    uint8_t desconhecido_8644[0x8a91-0x8644 + UVRIA_PONTEIROS(18)];
    uint8_t forfeit;
    uint8_t desconhecido_8a92[0x8aab-0x8a92];
    bool lados_invertidos;
    uint8_t desconhecido_8aac[4];
    int32_t partida_finalizada;
    uint8_t desconhecido_8ab4[0x8abe - 0x8ab4];
    bool em_partida;
} uvria_TGameMatchStats_2;
UVRIA_LAYOUT32(uvria_TGameMatchStats_2,lados_invertidos,0x8aab);
UVRIA_LAYOUT32(uvria_TGameMatchStats_2,partida_finalizada,0x8ab0);
UVRIA_JOGO(tGame) extern uvria_TGameMatchStats_2 uvria_tGame;
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_TImageMatchStats_2;
UVRIA_TAMANHO32(uvria_TImageMatchStats_2,0x18);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_TImageMatchStats_2 *imagem,int32_t time,bool a,int32_t b,int32_t c,int32_t d);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_TImageMatchStats_2 *imagem,float x,float y,float w,float h);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);

/* _ZN14CFESMatchStats11RenderLogosEv @00231a8c
*/
void uvria_CFESMatchStats_RenderLogos(uvria_CFESMatchStats_2 *este)
{
    uvria_TImageMatchStats_2 imagem;
    for(int32_t lado=0;lado<2;++lado) {
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,lado+1);
        uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
        uvria_FETU_GetTeamLogo(&imagem,uvria_tGame.times[uvria_tGame.lados_invertidos^lado].id,false,-1,-2,3);
        uvria_FTS2D_DrawTexScale_imagem(&imagem,r.x+(r.largura-35.0f)*0.5f,r.y+((r.altura-35.0f)-20.0f)*0.5f,35.0f,35.0f);
    }
}

UVRIA_JOGO(_ZN14CFESMatchStats12ms_bGoFowardE) extern bool uvria_CFESMatchStats_ms_bGoFoward;
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(_Z27SNDGAME_Commentary_Shutdownv) extern void uvria_SNDGAME_Commentary_Shutdown(void);
UVRIA_JOGO(_ZN11CMatchSetup9MatchKillEv) extern void uvria_CMatchSetup_MatchKill(void);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN13CXNetworkGame8GameKillEv) extern void uvria_CXNetworkGame_GameKill(void);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_ZN13CXNetworkGame17SendFinishMessageEv) extern void uvria_CXNetworkGame_SendFinishMessage(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow19GameFlowStepForwardEv) extern void uvria_CXNetworkGameFlow_GameFlowStepForward(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);

/* _ZN14CFESMatchStats11GoForwardCBEiPv @00230ba8
*/
bool uvria_CFESMatchStats_GoForwardCB(int32_t opcao,void *dados)
{
    (void)dados;
    if(!uvria_CFESMatchStats_ms_bGoFoward) {
        uvria_CFESMatchStats_ms_bGoFoward=true;
        return false;
    }
    if(opcao!=0) return false;
    uvria_FE_bRewardedVideoTriggered=false;
    uvria_SNDGAME_Commentary_Shutdown();
    if(!uvria_tGame.em_partida && uvria_tGame.partida_finalizada==1) {
        uvria_CMatchSetup_MatchKill();
        if(uvria_XNET_bAreLinked) {
            uvria_CXNetworkGame_GameKill();
            uvria_FE_ResetFlow();
        }
    }
    if(uvria_XNET_bAreLinked) {
        uvria_CXNetworkGame_SendFinishMessage();
        uvria_tGame.partida_finalizada=1;
        uvria_CXNetworkGameFlow_GameFlowStepForward();
        return false;
    }
    if(uvria_FE_eMode==0) {
        uvria_FE_eMode=10;
        uvria_FE_ResetFlow();
    }
    uvria_FE_FlowForward();
    return false;
}

typedef struct {
    uvria_CFEComponent peca;
    void *mandante,*visitante;
    float largura_time,x,altura,y;
    uvria_TRect area;
} uvria_CFETeamMatchStat_2;
UVRIA_TAMANHO32(uvria_CFETeamMatchStat_2,0xcc);
typedef struct { uint32_t fundo,texto; } uvria_PaletaPartida_2;
typedef struct {
    uvria_CFEComponent peca;
    bool compacto;
    int32_t estatisticas[2][25];
    int32_t equipe_destaque,jogador_destaque;
    uvria_PaletaPartida_2 cores[2];
} uvria_CFEMatchStats_2;
UVRIA_TAMANHO32(uvria_CFEMatchStats_2,0x188);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoMatchStats_2;
typedef struct { uint8_t desconhecido_0[5]; bool recebe; } uvria_MatchStatsLink_2;
UVRIA_TAMANHO_FIXO(uvria_MatchStatsLink_2,6);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoMatchStats_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN14CFESMatchStats9s_bActiveE) extern bool uvria_CFESMatchStats_s_bActive;
UVRIA_JOGO(_ZN14CFESMatchStats12ms_bGoFowardE) extern bool uvria_CFESMatchStats_ms_bGoFoward;
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason21GetPrevActiveUserTurnEv) extern int32_t uvria_CSeason_GetPrevActiveUserTurn(void);
UVRIA_JOGO(_ZN14CFESMatchStats12SetResultsIDEv) extern void uvria_CFESMatchStats_SetResultsID(uvria_CFESMatchStats_2 *este);
UVRIA_JOGO(_ZN16CFETeamMatchStatC2Ev) extern uvria_CFETeamMatchStat_2 *uvria_CFETeamMatchStat_cria(uvria_CFETeamMatchStat_2 *este);
UVRIA_JOGO(_ZN13CFEMatchStatsC1Ev) extern uvria_CFEMatchStats_2 *uvria_CFEMatchStats_cria(uvria_CFEMatchStats_2 *este);
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_ZN16CFETeamMatchStat4InitEfb) extern void uvria_CFETeamMatchStat_Init(uvria_CFETeamMatchStat_2 *este,float y,bool partida);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN13CFEMatchStats4InitEb) extern void uvria_CFEMatchStats_Init(uvria_CFEMatchStats_2 *este,bool compacto);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z17fpForfeitCallbackiPv) extern bool uvria_fpForfeitCallback(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager17KeyShareSetActiveEbb) extern void uvria_CXNetworkKeyShareManager_KeyShareSetActive(bool a,bool b);
UVRIA_JOGO(g_cMatchStatsLink) extern uvria_MatchStatsLink_2 uvria_g_cMatchStatsLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_MatchStatsLink_2 *este);
UVRIA_JOGO(_ZN14CFESMatchStats19SetActiveComponentsEbb) extern void uvria_CFESMatchStats_SetActiveComponents(uvria_CFESMatchStats_2 *este,bool a,bool b);
UVRIA_JOGO(_ZN14CFESMatchStats13SetupScrollerEv) extern void uvria_CFESMatchStats_SetupScroller(uvria_CFESMatchStats_2 *este);
UVRIA_JOGO(_ZN14CFESMatchStats20m_bShownRewardDialogE) extern bool uvria_CFESMatchStats_m_bShownRewardDialog;

/* _ZN14CFESMatchStats4InitEPvS0_ @0022d940
*/
void uvria_CFESMatchStats_Init(uvria_CFESMatchStats_2 *este,void *dados,void *extra)
{
    (void)dados;(void)extra;
    uvria_CFESMatchStats_s_bActive=true;
    uvria_CFESMatchStats_ms_bGoFoward=false;
    if(uvria_CContext_ms_pThis->direcao==2) {
        este->menu->selecao=este->aba==0?0:3;
        return;
    }
    este->flag_1a8=0;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x54,-1);
    este->aba=uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo)?3:0;
    if(uvria_CMatchSetup_IsAnyTournMode()) este->torneio=uvria_tGame.em_partida?uvria_CSeason_GetCurrentTurn():uvria_CSeason_GetPrevActiveUserTurn();
    uvria_CFESMatchStats_SetResultsID(este);
    uvria_CFESMatchStats_SetupPanels(este);
    uvria_CFETeamMatchStat_2 *a=uvria_novo(sizeof *a,0,0);
    este->extra_a=&uvria_CFETeamMatchStat_cria(a)->peca;
    uvria_CFEMatchStats_2 *b=uvria_novo(sizeof *b,0,0);
    este->extra_b=&uvria_CFEMatchStats_cria(b)->peca;
    uvria_CFESMatchStats_InitMenu(este);
    este->flag_169=0;este->flag_168=0;
    if(uvria_CFESMatchStats_ms_eMode!=3) {
        uvria_CFETeamMatchStat_Init((uvria_CFETeamMatchStat_2 *)este->extra_a,0.0f,uvria_tGame.em_partida);
        uvria_CFEComponent_SetPosition(este->extra_a,0.0f,0.0f,0,NULL);
        uvria_CFEMatchStats_Init((uvria_CFEMatchStats_2 *)este->extra_b,false);
    }
    if(uvria_tGame.forfeit==1 && uvria_tGame.jogador->lado==-1) {
        const uvria_letra *titulo=uvria_FTSstring(0x93b);
        const uvria_letra *mensagem=uvria_FTSstring(0x297);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_fpForfeitCallback,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }
    if(uvria_tGame.partida_finalizada!=0) {
        uvria_CXNetworkKeyShareManager_KeyShareSetActive(false,false);
        uvria_g_cMatchStatsLink[0].recebe=false;
        uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[0]);
        uvria_g_cMatchStatsLink[1].recebe=false;
        uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[1]);
    }
    este->total_grupos=1;
    if(este->modo!=0) uvria_CFESMatchStats_InitLatestResults(este);
    uvria_CFESMatchStats_SetActiveComponents(este,true,true);
    uvria_CFESMatchStats_SetupScroller(este);
    este->flag_1a9=0;
    uvria_CFESMatchStats_m_bShownRewardDialog=false;
}
