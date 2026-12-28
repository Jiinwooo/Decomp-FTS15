/* Navegação do centro da temporada. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_ComponenteSeasonHub_2 uvria_ComponenteSeasonHub_2;
typedef struct {
    void (*destroi)(uvria_ComponenteSeasonHub_2 *);
    void (*destroi_e_apaga)(uvria_ComponenteSeasonHub_2 *);
    bool (*Process)(uvria_ComponenteSeasonHub_2 *);
    void (*Render)(uvria_ComponenteSeasonHub_2 *);
    void (*SetW)(uvria_ComponenteSeasonHub_2 *,float);
    void (*SetH)(uvria_ComponenteSeasonHub_2 *,float);
    float (*GetXOffset)(uvria_ComponenteSeasonHub_2 *);
    float (*GetYOffset)(uvria_ComponenteSeasonHub_2 *);
} uvria_MenuSeasonHub_vt_2;
struct uvria_ComponenteSeasonHub_2 {
    const uvria_MenuSeasonHub_vt_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
UVRIA_TAMANHO32(uvria_ComponenteSeasonHub_2,0xa4);
typedef struct {
    uvria_ComponenteSeasonHub_2 peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t escolha;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecao;
    uint8_t desconhecido_d4;
    bool flag_d5;
    uint8_t desconhecido_d6[2];
} uvria_MenuSeasonHub_2;
UVRIA_TAMANHO32(uvria_MenuSeasonHub_2,0xd8);

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_MenuSeasonHub_2 *painel_extra;
    uvria_TTurnInfo turno_info;
    uvria_CFEComponent **estatisticas;
} uvria_CFESSeasonHub_2;
UVRIA_LAYOUT32(uvria_CFESSeasonHub_2, painel_extra, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonHub_2, estatisticas, 0x100);
UVRIA_JOGO(_ZN13CFESSeasonHub14m_bManagerModeE) extern bool uvria_CFESSeasonHub_m_bManagerMode;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

/* _ZN13CFESSeasonHub4ExitEv @0024edac
*/
void uvria_CFESSeasonHub_Exit(uvria_CFESSeasonHub_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if(este->painel_extra) {
        este->painel_extra->peca.vt->destroi_e_apaga(&este->painel_extra->peca);
        este->painel_extra=NULL;
    }
    if(!este->estatisticas) return;
    int32_t total=uvria_CFESSeasonHub_m_bManagerMode ? 7 : 4;
    for(int32_t i=0;i<total;++i) {
        if(este->estatisticas[i]) {
            este->estatisticas[i]->vt->destroi_e_apaga(este->estatisticas[i]);
            este->estatisticas[i]=NULL;
        }
    }
    uvria_apaga_vetor(este->estatisticas);
    este->estatisticas=NULL;
}

UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason25GetTurnCouldHaveUserMatchEi) extern bool uvria_CSeason_GetTurnCouldHaveUserMatch(int32_t turno);
UVRIA_JOGO(_ZN7CSeason7GetDateEi) extern uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno);
UVRIA_JOGO(_ZN7CSeason9SimSeasonE12EMatchResult9CDateInfo) extern void uvria_CSeason_SimSeason(int32_t resultado,uvria_CDateInfo data);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);

/* _ZN13CFESSeasonHub17SimSeasonCallbackEiPv @0024dd78
*/
bool uvria_CFESSeasonHub_SimSeasonCallback(int32_t opcao,intptr_t cookie)
{
    int32_t quantidade=(int32_t)cookie;
    int32_t turno=103;
    if(quantidade>=0) {
        if(quantidade==0) return false;
        turno=uvria_CSeason_GetCurrentTurn();
        int32_t jogos=0;
        while(jogos<quantidade && turno<103) {
            if(uvria_CSeason_GetTurnCouldHaveUserMatch(turno)) ++jogos;
            ++turno;
        }
        if(turno>103) turno=103;
    }
    if((uint32_t)opcao<3u) {
        static const int32_t resultados[3]={0,3,1};
        uvria_CDateInfo data=uvria_CSeason_GetDate(turno);
        uvria_CSeason_SimSeason(resultados[opcao],data);
        uvria_FE_SetFlowStep(uvria_CSeason_GetIsManagerMode()==1 ? 9 : 6);
        uvria_FE_FlowForward();
    }
    return false;
}

UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa,int32_t fora);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*funcao)(void));
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int32_t tipo,int32_t a,bool b,int32_t subtipo,int32_t lado1,int32_t lado2,bool c);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z16TRAINING_SetMode13ETrainingType) extern void uvria_TRAINING_SetMode(int32_t modo);
UVRIA_JOGO(_Z19TRAINING_StateSetupv) extern void uvria_TRAINING_StateSetup(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int32_t qual,bool transicao);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
bool uvria_CFESSeasonHub_ContinueProcess(int32_t opcao,void *dados);

/* _ZN13CFESSeasonHub17PlayTutorialQueryEiPv @0024d8e4 */
bool uvria_CFESSeasonHub_PlayTutorialQuery(int32_t opcao,void *dados)
{
    (void)dados;
    if(opcao==0) {
        int32_t time=uvria_CSeason_GetUserTeamID();
        uvria_CGameSetup_SetTeams(time,time);
        uvria_CMatchSetup_MatchReset();
        uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
        uvria_CMatchSetup_SetMatchProperties(7,0,false,6,-1,-1,false);
        uvria_FE_eMode=7;
        uvria_TRAINING_SetMode(0);
        uvria_TRAINING_StateSetup();
        uvria_Context_SwitchTo(1,true);
    } else {
        const uvria_letra *titulo=uvria_FTSstring(0x229);
        const uvria_letra *mensagem=uvria_FTSstring(0x6da);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonHub_ContinueProcess,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }
    return false;
}

typedef struct { uint8_t desconhecido_0[0x8a6b + UVRIA_PONTEIROS(6)]; bool tutorial_apresentado; } uvria_PerfilSeasonHub_2;
typedef struct { uint8_t desconhecido_0[0x10f8 + UVRIA_PONTEIROS(3)]; } uvria_TeamSeasonHub_2;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilSeasonHub_2 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN13CFESSeasonHub14m_bHaveFixtureE) extern bool uvria_CFESSeasonHub_m_bHaveFixture;
UVRIA_JOGO(_ZN7CSeason8ms_cTeamE) extern uvria_TeamSeasonHub_2 uvria_CSeason_ms_cTeam;
UVRIA_JOGO(_ZN5CTeam15GetLineupStatusEv) extern uint32_t uvria_CTeam_GetLineupStatus(uvria_TeamSeasonHub_2 *este);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_PerfilSeasonHub_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub11AdvanceWeekEv) extern void uvria_CFESSeasonHub_AdvanceWeek(void);
UVRIA_JOGO(_ZN13CFESSeasonHub22InjSuspWarningCallbackEiPv) extern bool uvria_CFESSeasonHub_InjSuspWarningCallback(int32_t opcao,void *dados);

/* _ZN13CFESSeasonHub15ContinueProcessEiPv @0024d9e0
*/
bool uvria_CFESSeasonHub_ContinueProcess(int32_t opcao,void *dados)
{
    (void)opcao;(void)dados;
    const uvria_letra *titulo,*mensagem;
    bool (*callback)(int32_t,void *);
    int32_t tipo=1;
    if(!uvria_MP_cMyProfile.tutorial_apresentado) {
        uvria_MP_cMyProfile.tutorial_apresentado=true;
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        titulo=uvria_FTSstring(0x229);
        mensagem=uvria_FTSstring(0x6d9);
        callback=uvria_CFESSeasonHub_PlayTutorialQuery;
    } else {
        if(!uvria_CFESSeasonHub_m_bHaveFixture) { uvria_CFESSeasonHub_AdvanceWeek();return false; }
        uint32_t status=uvria_CTeam_GetLineupStatus(&uvria_CSeason_ms_cTeam);
        if(!status) { uvria_FE_FlowForward();return false; }
        if(status&1) {
            titulo=uvria_FTSstring(0x93b);
            mensagem=uvria_FTSstring(0x77d);
            tipo=0;callback=NULL;
        } else if(status&0xe) {
            titulo=uvria_FTSstring(0x93b);
            mensagem=uvria_FTSstring(0x77e);
            callback=uvria_CFESSeasonHub_InjSuspWarningCallback;
        } else return false;
    }
    uvria_CMessageBoxHandler_NewMessageBox(callback,NULL,tipo,titulo,mensagem,0,NULL,0,128,false);
    return false;
}

typedef struct {
    void *textura,*atlas;
    uint32_t indice;
    uint16_t flags;
    uint8_t desconhecido_e[2];
    int32_t largura,altura;
} uvria_TImageSeasonHub_2;
UVRIA_TAMANHO32(uvria_TImageSeasonHub_2,0x18);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alpha);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t sombra);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageSeasonHub_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_TImageSeasonHub_2 *imagem,float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN7CSeason19GetUnreadEmailCountEv) extern int32_t uvria_CSeason_GetUnreadEmailCount(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);

/* _ZN13CFESSeasonHub6RenderEv @0024f5e4
*/
void uvria_CFESSeasonHub_Render(uvria_CFESSeasonHub_2 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    (void)uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    if(este->painel_extra) este->painel_extra->peca.vt->Render(&este->painel_extra->peca);
    if(!uvria_CFESSeasonHub_m_bManagerMode) return;
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(0xffffffffu,0);
    uvria_TImageSeasonHub_2 imagem;
    uvria_FETU_GetImage(&imagem,"fe_circle.png",false,-1,false,false);
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,3,1);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    float x=r.x+r.largura-24.0f, y=r.y+5.0f;
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x,y,18.0f,18.0f,0xffe6293bu);
    uvria_letra texto[256];
    uvria_xsprintf_c(texto,"%i",uvria_CSeason_GetUnreadEmailCount());
    uvria_XGSFont_SetColour(0xffffffffu,0);
    uvria_CXGSVector32x2 t=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    uvria_XGSFont_PrintfUnicode(x+(18.0f-t.x)*0.5f,y+(18.0f-t.y)*0.5f,texto);
}

typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    void *estatisticas;
    int32_t total;
    uvria_TRect area;
    int32_t direcao,indice;
    bool flag_a,flag_b;
    uint8_t desconhecido_ca[2];
    uvria_TRect limite;
    int32_t desconhecido_dc;
} uvria_CFEStatsBox_2;
UVRIA_LAYOUT32(uvria_CFEStatsBox_2,estatisticas,0xa8);
UVRIA_TAMANHO32(uvria_CFEStatsBox_2,0xe0);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox_2 *uvria_CFEStatsBox_cria(uvria_CFEStatsBox_2 *este,uvria_TRect area,bool titulo);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox_2 *este,int32_t tipo,int32_t numero,void *dados,int32_t direcao);
UVRIA_JOGO(_ZN13CFESSeasonHub15GetStadiumStatsEP11CFEStatsBox) extern void uvria_CFESSeasonHub_GetStadiumStats(uvria_CFEStatsBox_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub18GetStatisticsStatsEP11CFEStatsBoxi) extern void uvria_CFESSeasonHub_GetStatisticsStats(uvria_CFEStatsBox_2 *este,int32_t tipo);
UVRIA_JOGO(_ZN13CFESSeasonHub19GetStatisticsStats2EP11CFEStatsBox) extern void uvria_CFESSeasonHub_GetStatisticsStats2(uvria_CFEStatsBox_2 *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);

/* _ZN13CFESSeasonHub15InitStadiumStatEv @00250724
*/
void uvria_CFESSeasonHub_InitStadiumStat(uvria_CFESSeasonHub_2 *este)
{
    if(!uvria_CFESSeasonHub_m_bManagerMode) return;
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,3,0);
    uvria_CFEStatsBox_2 *b=uvria_novo(sizeof *b,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    uvria_CFEStatsBox_cria(b,r,true);
    este->estatisticas[2]=&b->peca;
    uvria_CFEStatsBox_Setup(b,1,0,NULL,0);
    uvria_CFESSeasonHub_GetStadiumStats(b);
    uvria_CFEPanel_AddComponent(painel,&b->peca,0,0,7,false,false);
}

/* _ZN13CFESSeasonHub19InitStatisticsStatsEv @00250ad8
*/
void uvria_CFESSeasonHub_InitStatisticsStats(uvria_CFESSeasonHub_2 *este)
{
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    r.largura*=0.5f;
    uvria_CFEStatsBox_2 *b=uvria_novo(sizeof *b,0,0);
    b=uvria_CFEStatsBox_cria(b,r,true);
    este->estatisticas[2]=&b->peca;
    uvria_CFEStatsBox_Setup(b,0,0,NULL,-1);
    uvria_CFESSeasonHub_GetStatisticsStats(b,7);
    uvria_CFEPanel_AddComponent(painel,&b->peca,0,0,7,false,false);
    r.x+=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel)*0.5f;
    b=uvria_novo(sizeof *b,0,0);
    b=uvria_CFEStatsBox_cria(b,r,true);
    este->estatisticas[3]=&b->peca;
    uvria_CFEStatsBox_Setup(b,0,0,NULL,-1);
    uvria_CFESSeasonHub_GetStatisticsStats2(b);
    uvria_CFEPanel_AddComponent(painel,&b->peca,0,0,7,false,false);
}

typedef struct { uvria_CFEPanel *p; } uvria_PainelRefHub_2;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(dado_006c4e40) extern int32_t uvria_tournament_hub_textos[3];
UVRIA_JOGO(dado_006c4e4c) extern int32_t uvria_season_hub_textos[6];
UVRIA_JOGO(sTournamentHubImages) extern const char *uvria_sTournamentHubImages[3];
UVRIA_JOGO(sSeasonHubImages) extern const char *uvria_sSeasonHubImages[6];
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_MenuSeasonHub_2 *uvria_CFEPanelMenu_cria_imagens(uvria_MenuSeasonHub_2 *este,uvria_CFEPanel **paineis,int32_t *textos,const char **imagens,int32_t total,int32_t largura,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenu15SetOptionTextIDEii) extern void uvria_CFEPanelMenu_SetOptionTextID(uvria_MenuSeasonHub_2 *este,int32_t opcao,int32_t texto);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern int32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *a,int32_t *b);
static void bloqueia_opcao(uvria_MenuSeasonHub_2 *m,int32_t indice)
{
    m->opcoes[indice].desconhecido_8[1]=1;
    m->paineis[indice]->desconhecido_155[0]=1;
}

/* _ZN13CFESSeasonHub8InitMenuEv @0024ea0c : 0x24ea80..0x24ea8c default do jump table não atingido por índices 0..5, caso 5 encerra o laço.
*/
void uvria_CFESSeasonHub_InitMenu(uvria_CFESSeasonHub_2 *este)
{
    bool gerente=uvria_CFESSeasonHub_m_bManagerMode;
    int32_t total=gerente?6:3;
    uvria_PainelRefHub_2 *p=uvria_novo_vetor((uint32_t)(total*sizeof *p),0,0);
    for(int32_t i=0;i<total;++i) p[i].p=NULL;
    p[0].p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    if(gerente) {
        p[1].p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
        p[2].p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,0);
        p[3].p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        p[4].p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,1);
        p[5].p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,1);
    } else {
        p[1].p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        p[2].p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    }
    uvria_MenuSeasonHub_2 *m=uvria_novo(sizeof *m,0,0);
    este->painel_extra=uvria_CFEPanelMenu_cria_imagens(m,(uvria_CFEPanel **)p,gerente?uvria_season_hub_textos:uvria_tournament_hub_textos,gerente?uvria_sSeasonHubImages:uvria_sTournamentHubImages,total,90,false,0);
    if(uvria_CFESSeasonHub_m_bManagerMode) {
        uvria_CFEPanelMenu_SetOptionTextID(este->painel_extra,0,uvria_CFESSeasonHub_m_bHaveFixture?0x23b:0x802);
        if(uvria_CSeason_GetCurCompMask()==0x1000) {
            bloqueia_opcao(este->painel_extra,1);
            bloqueia_opcao(este->painel_extra,3);
            bloqueia_opcao(este->painel_extra,2);
        }
        int32_t a,b;
        if(!uvria_CSeason_GetInTransferWindow(&a,&b)) bloqueia_opcao(este->painel_extra,3);
    }
}

/* CStat local somente para construir o valor, não se consulta a união de estatísticas.
 * O passo de elementos do original é 0x7c10, com tipo em 0x7c0c. */
typedef struct { uint8_t dados[0x7c0c]; int32_t tipo; } uvria_CStatLocalHub_2;
UVRIA_TAMANHO_FIXO(uvria_CStatLocalHub_2,0x7c10);
typedef struct { uvria_CFEComponent *p; } uvria_StatsRefHub_2;
UVRIA_JOGO(_ZN5CStatC1Ev) extern uvria_CStatLocalHub_2 *uvria_CStat_cria(uvria_CStatLocalHub_2 *este);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN13CFESSeasonHub17InitPlayMatchStatEv) extern void uvria_CFESSeasonHub_InitPlayMatchStat(uvria_CFESSeasonHub_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub15InitTeamManStatEv) extern void uvria_CFESSeasonHub_InitTeamManStat(uvria_CFESSeasonHub_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub13InitEmailStatEv) extern void uvria_CFESSeasonHub_InitEmailStat(uvria_CFESSeasonHub_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub14InitMyClubStatEv) extern void uvria_CFESSeasonHub_InitMyClubStat(uvria_CFESSeasonHub_2 *este);
UVRIA_JOGO(_ZN13CFESSeasonHub17InitTransfersStatEv) extern void uvria_CFESSeasonHub_InitTransfersStat(uvria_CFESSeasonHub_2 *este);

static void destroi_stat_hub(uvria_CFESSeasonHub_2 *este,int32_t i)
{
    uvria_CFEComponent *p=este->estatisticas[i];
    if(p) p->vt->destroi_e_apaga(p);
}
static void desliga_stat_hub(uvria_CFESSeasonHub_2 *este,int32_t coluna,int32_t ordem,int32_t i)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,coluna,ordem);
    uvria_CFEPanel_NullComponent(p,este->estatisticas[i]);
}

/* _ZN13CFESSeasonHub9InitStatsEv @0024e6e4
*/
void uvria_CFESSeasonHub_InitStats(uvria_CFESSeasonHub_2 *este)
{
    uvria_CStatLocalHub_2 stat;
    uvria_CStat_cria(&stat);
    if(este->estatisticas) {
        if(!uvria_CFESSeasonHub_m_bManagerMode) {
            destroi_stat_hub(este,0);destroi_stat_hub(este,1);destroi_stat_hub(este,2);
        } else {
            destroi_stat_hub(este,0);destroi_stat_hub(este,6);destroi_stat_hub(este,1);
            destroi_stat_hub(este,4);destroi_stat_hub(este,5);destroi_stat_hub(este,2);destroi_stat_hub(este,3);
        }
        bool gerente=uvria_CFESSeasonHub_m_bManagerMode;
        desliga_stat_hub(este,0,0,0);
        if(!gerente) {
            desliga_stat_hub(este,1,0,1);
            desliga_stat_hub(este,2,0,2);
        } else {
            desliga_stat_hub(este,0,0,6);desliga_stat_hub(este,0,1,1);
            desliga_stat_hub(este,2,0,3);desliga_stat_hub(este,2,1,4);
            desliga_stat_hub(este,3,0,2);desliga_stat_hub(este,3,1,5);
        }
        if(este->estatisticas) uvria_apaga_vetor(este->estatisticas);
        este->estatisticas=NULL;
    }
    bool gerente=uvria_CFESSeasonHub_m_bManagerMode;
    int32_t total=gerente?7:4;
    uvria_StatsRefHub_2 *v=uvria_novo_vetor((uint32_t)(total*sizeof *v),0,0);
    este->estatisticas=(uvria_CFEComponent **)v;
    for(int32_t i=0;i<total;++i) v[i].p=NULL;
    if(!gerente) {
        uvria_CFESSeasonHub_InitPlayMatchStat(este);
        uvria_CFESSeasonHub_InitTeamManStat(este);
        uvria_CFESSeasonHub_InitStatisticsStats(este);
    } else {
        uvria_CFESSeasonHub_InitEmailStat(este);
        uvria_CFESSeasonHub_InitPlayMatchStat(este);
        uvria_CFESSeasonHub_InitTeamManStat(este);
        uvria_CFESSeasonHub_InitMyClubStat(este);
        uvria_CFESSeasonHub_InitStadiumStat(este);
        uvria_CFESSeasonHub_InitTransfersStat(este);
    }
}

#include "uvria_TPlayerInfo.h"
#include "uvria_CTeamManagement.h"
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoSeasonHub_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoSeasonHub_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativo);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN7CSeason19GetTurnHasUserMatchEiRb) extern bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno,bool *flag);
UVRIA_JOGO(_ZN13CFESSeasonHub12m_iMyFixtureE) extern int32_t uvria_CFESSeasonHub_m_iMyFixture[2];
UVRIA_JOGO(_ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_) extern bool uvria_CSeason_GetCurTurnTeamFixture(int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo) extern void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *info);
UVRIA_JOGO(_Z24MCU_SetupTournamentMatchiib) extern void uvria_MCU_SetupTournamentMatch(int32_t casa,int32_t fora,bool flag);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN7CSeason11ms_tPlayersE) extern uvria_TPlayerInfo uvria_CSeason_ms_tPlayers[32];
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_TeamSeasonHub_2 *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(FE_eModePrev) extern int32_t uvria_FE_eModePrev;
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_PerfilSeasonHub_2 *este,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_PerfilSeasonHub_2 *este,uint32_t id);

/* _ZN13CFESSeasonHub4InitEPvS0_ @0024e33c
*/
void uvria_CFESSeasonHub_Init(uvria_CFESSeasonHub_2 *este,void *dados,void *extra)
{
    (void)dados;(void)extra;
    uvria_CSeason_SetActive(true);
    if(uvria_CFESSeasonHub_m_bManagerMode) {
        if(uvria_CContext_ms_pThis->direcao!=1) uvria_CFEPanelScreen_Exit(&este->tela);
        uvria_CFEPanelScreen_AddPanel(&este->tela,3,2,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,4,2,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,8,2,1.0f);
    } else if(uvria_CContext_ms_pThis->direcao==1) {
        uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,2,1,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,12,1,1.0f);
    }
    uvria_CFESSeasonHub_m_bHaveFixture=false;
    bool flag;
    if(uvria_CSeason_GetTurnHasUserMatch(uvria_CSeason_GetCurrentTurn(),&flag)) {
        uvria_CFESSeasonHub_m_bHaveFixture=uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(),&uvria_CFESSeasonHub_m_iMyFixture[0],&uvria_CFESSeasonHub_m_iMyFixture[1]);
        uvria_CSeason_GetCurrentTurnMatchInfo(&este->turno_info);
        uvria_MCU_SetupTournamentMatch(uvria_CFESSeasonHub_m_iMyFixture[0],uvria_CFESSeasonHub_m_iMyFixture[1],false);
    }
    int32_t time=uvria_CSeason_GetUserTeamID();
    uvria_CTeamManagement *tecnico=uvria_CSeason_GetTeamManagement();
    uvria_CDataBase_ExpandTeam(&uvria_CSeason_ms_cTeam,uvria_CSeason_ms_tPlayers,NULL,time,tecnico,-1,false,0);
    uvria_CFESSeasonHub_InitStats(este);
    if(este->painel_extra) {
        este->painel_extra->peca.vt->destroi_e_apaga(&este->painel_extra->peca);
        este->painel_extra=NULL;
    }
    uvria_CFESSeasonHub_InitMenu(este);
    if(uvria_CContext_ms_pThis->direcao==2) {
        if(uvria_CFESSeasonHub_m_bManagerMode) {
            uvria_FE_eMode=3;
            uvria_FE_SetFlowStep(4);
        } else if(uvria_FE_eMode!=4) {
            uvria_FE_eMode=5;
            uvria_FE_SetFlowStep(3);
        }
        return;
    }
    uvria_FE_eModePrev=uvria_FE_eMode;
    uvria_CFETitle_Setup_texto(este->tela.tela.titulo,uvria_FTSstring(uvria_CFESSeasonHub_m_bManagerMode?0x794:0x16f),-1);
    uvria_CGameSetup_SetTeams(uvria_CFESSeasonHub_m_iMyFixture[0],uvria_CFESSeasonHub_m_iMyFixture[1]);
    if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x80)) {
        bool gerente=uvria_CFESSeasonHub_m_bManagerMode;
        const uvria_letra *titulo=uvria_FTSstring(gerente?0x794:0x16f);
        const uvria_letra *mensagem=uvria_FTSstring(gerente?0x8e5:0x8e6);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x80);
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}

#include "uvria_CSeasonInfo.h"
#include "uvria_CTeam.h"
typedef union {
    uvria_TSeasonMatchScoreInfo inteiro;
    struct {
        uint8_t ativo,reservado;
        uint16_t casa,fora;
        uint8_t gols_casa,gols_fora,penais_casa,penais_fora;
        uint8_t restante[0xfa-10];
    } campos;
} uvria_PlacarSimHub_2;
UVRIA_TAMANHO_FIXO(uvria_PlacarSimHub_2,0xfa);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8aac-0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t houve_penais;
    uint8_t desconhecido_8aad[7];
    uint8_t gols_casa,gols_fora;
    uint8_t desconhecido_8ab6[0x9350-0x8ab6 + UVRIA_PONTEIROS(12)];
    uint8_t ganhou_penais_casa,ganhou_penais_fora;
} uvria_TGameSimHub_2;
UVRIA_LAYOUT32(uvria_TGameSimHub_2,gols_casa,0x8ab4);
UVRIA_LAYOUT32(uvria_TGameSimHub_2,ganhou_penais_casa,0x9350);
UVRIA_JOGO(tGame) extern uvria_TGameSimHub_2 uvria_tGame;
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_Z31MCU_ShouldCurMatchGoToPenaltiesv) extern bool uvria_MCU_ShouldCurMatchGoToPenalties(void);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN7CSeason13GenerateScoreEiiiRhS0_) extern void uvria_CSeason_GenerateScore(int32_t rodada,int32_t casa,int32_t fora,uint8_t *gols_casa,uint8_t *gols_fora);
UVRIA_JOGO(_ZN11CTournament8IsLeagueEv) extern bool uvria_CTournament_IsLeague(void *torneio);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN7CSeason12IncHomeGamesEv) extern void uvria_CSeason_IncHomeGames(void);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este,bool flag);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24SetCurUserMatchScoreInfoE21TSeasonMatchScoreInfo) extern void uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este,uvria_TSeasonMatchScoreInfo placar);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *placar);
UVRIA_JOGO(_ZN11CMatchSetup8MatchEndEhh) extern void uvria_CMatchSetup_MatchEnd(uint8_t casa,uint8_t fora);
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool avancar,void *dados,void *extra);

/* _ZN13CFESSeasonHub17SimResultCallbackEiPv @0024de40
*/
bool uvria_CFESSeasonHub_SimResultCallback(int32_t opcao,void *dados)
{
    (void)dados;
    uvria_CCredits_ms_bDuringMatchCredits=false;
    if(opcao==-1) return false;
    uvria_PlacarSimHub_2 p={0};
    p.campos.ativo=1;
    p.campos.casa=(uint16_t)uvria_CFESSeasonHub_m_iMyFixture[0];
    p.campos.fora=(uint16_t)uvria_CFESSeasonHub_m_iMyFixture[1];
    if(opcao==0) {
        int32_t casa=uvria_CFESSeasonHub_m_iMyFixture[0];
        if(casa==uvria_CSeason_GetUserTeamID()) p.campos.gols_casa=5;
        else {
            int32_t fora=uvria_CFESSeasonHub_m_iMyFixture[1];
            if(fora==uvria_CSeason_GetUserTeamID()) p.campos.gols_fora=5;
        }
    } else if(opcao==1) {
        if(uvria_MCU_ShouldCurMatchGoToPenalties()) {
            int32_t casa=uvria_CFESSeasonHub_m_iMyFixture[0];
            if(casa==uvria_CSeason_GetUserTeamID()) p.campos.penais_casa=2;
            else {
                int32_t fora=uvria_CFESSeasonHub_m_iMyFixture[1];
                if(fora==uvria_CSeason_GetUserTeamID()) p.campos.penais_fora=2;
            }
        }
    } else if(opcao==2) {
        int32_t casa=uvria_CFESSeasonHub_m_iMyFixture[0];
        if(casa==uvria_CSeason_GetUserTeamID()) p.campos.gols_fora=1;
        else {
            int32_t fora=uvria_CFESSeasonHub_m_iMyFixture[1];
            if(fora==uvria_CSeason_GetUserTeamID()) p.campos.gols_casa=1;
        }
    } else if(opcao==3) {
        int32_t rodada=uvria_CTournament_GetCurRound(uvria_CSeason_GetActiveTournament());
        uvria_CSeason_GenerateScore(rodada,p.campos.casa,p.campos.fora,&p.campos.gols_casa,&p.campos.gols_fora);
        uvria_tGame.gols_casa=p.campos.gols_casa;uvria_tGame.gols_fora=p.campos.gols_fora;
        uvria_tGame.ganhou_penais_casa=0;uvria_tGame.ganhou_penais_fora=0;
        if(p.campos.gols_casa==p.campos.gols_fora && !uvria_CTournament_IsLeague(uvria_CSeason_GetActiveTournament())) {
            if(uvria_XSYS_Random(2)==0) {p.campos.penais_casa=2;uvria_tGame.ganhou_penais_casa=1;}
            else {p.campos.penais_fora=2;uvria_tGame.ganhou_penais_fora=1;}
        }
    }
    uvria_tGame.times[0].id=p.campos.casa;uvria_tGame.times[1].id=p.campos.fora;
    uvria_tGame.gols_casa=p.campos.gols_casa;uvria_tGame.gols_fora=p.campos.gols_fora;
    if(p.campos.casa==uvria_CSeason_GetUserTeamID()) uvria_CSeason_IncHomeGames();
    uvria_tGame.ganhou_penais_casa=(p.campos.penais_casa>>1)&1;
    uvria_tGame.ganhou_penais_fora=(p.campos.penais_fora>>1)&1;
    if(uvria_tGame.ganhou_penais_casa || uvria_tGame.ganhou_penais_fora) uvria_tGame.houve_penais=1;
    uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,true);
    uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo,p.inteiro);
    uvria_CSeason_GenerateCurrentTurnScores(&p.inteiro);
    uvria_MCU_SetupTournamentMatch(uvria_CFESSeasonHub_m_iMyFixture[0],uvria_CFESSeasonHub_m_iMyFixture[1],false);
    uvria_CMatchSetup_MatchEnd(p.campos.gols_casa,p.campos.gols_fora);
    uvria_CFESMatchStats_ms_eMode=3;
    uvria_FE_SetFlowStep(uvria_CSeason_GetIsManagerMode()==1?6:5);
    uvria_FE_ForwardToScreen(0x10,true,NULL,NULL);
    return false;
}
